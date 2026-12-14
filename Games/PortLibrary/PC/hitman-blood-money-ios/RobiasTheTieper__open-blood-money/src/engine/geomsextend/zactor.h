#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZACTOR_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZACTOR_H

class ZLnkAction;
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/geomsextend/ziklnkobj.h"

struct REFTAB;
class TAnimHeader;

class SExtendedImpactInfo;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;
class ZGEOM;
class ZHM3Actor;
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/pathfinder4/pf4interface.h"

namespace Locomotion { struct ZTransition; }

struct ZLocomotionState {
    enum ELocomotionState {
        LOCOSTATE_DISABLED = 0,
        LOCOSTATE_STAND = 1,
        LOCOSTATE_ACTIVEANIM = 2,
        LOCOSTATE_MANUALANIM = 3,
        LOCOSTATE_MOVEFORWARD = 4
    };

    enum ELookingMode {
        None = 0,
        Path = 1,
        Actor = 2,
        Hero = 3,
        InterestPoint = 4
    };

    V2 m_ActiveAnimPostTransitionDir;             // 0x00
    Locomotion::ZTransition *m_CurrentTransition; // 0x08
    Animation::Header *m_CurrentAnim;             // 0x0c
    Animation::ActiveAnimation *m_ActiveAnim;     // 0x10
    PF4::ZMetaNode *m_LookAtTarget;               // 0x14
    float m_LastDistanceToMotionChange;           // 0x18
    float m_BlendOutAtFramePct;                   // 0x1c
    float m_BlendOutToFramePct;                   // 0x20
    float m_BlendFrames;                          // 0x24
    float m_LastFramePrc;                         // 0x28
    float m_ExpectedMoveStopDist;                 // 0x2c
    float m_ShortestMoveStopDist;                 // 0x30
    float m_MoveCycleCorrectionSpeed;             // 0x34
    int8 m_MoveSetNr;                             // 0x38
    int8 m_PreferredState;                        // 0x39
    int8 m_LastPreferredState;                    // 0x3a
    int8 m_LookMode;                              // 0x3b
    int8 m_LocomotionSetEntry;                    // 0x3c
    int8 m_LocomotionSetTransition;               // 0x3d
    int8 m_CurrentTransitionSub;                  // 0x3e
    struct {
        ELocomotionState m_State : 4;             // 0x40
        ELocomotionState m_NextState : 4;
        bool m_CurrentAnimMirrored : 1;           // 0x41
        bool m_UseGroundAnimFully : 1;
        bool m_InControlThisFrame : 1;
        bool m_OffScreenLastFrame : 1;
        bool m_AbortTransitionOnDistanceGrow : 1;
        bool m_PerformQuickStart : 1;
        bool m_LookAtEnabled : 1;
        bool m_TurnToEndDir : 1;
        bool m_CycleCorrectionAllowPct0 : 1;      // 0x42
        bool m_CycleCorrectionAllowPct50 : 1;
    } bits;
};

typedef char check_zlocomotionstate_size[(sizeof(void *) != 4 || (sizeof(ZLocomotionState) == 0x44)) ? 1 : -1];

namespace Locomotion { struct ZSet; }

struct LocomotionInfo {
    LocomotionInfo();

    float fDeltaTime;                             // 0x00
    int stateChangeCount;                         // 0x04
    bool allowActiveAnims;                        // 0x08
    bool allowActiveAnimsBase;                    // 0x09
    bool beingPushed;                             // 0x0a
    float currentSpeed;                           // 0x0c
    V2 currentDir;                                // 0x10
    V2 currentAcc;                                // 0x18
    float wantedSpeed;                            // 0x20
    V2 wantedDir;                                 // 0x24
    float nextSpeed;                              // 0x2c
    V2 nextDir;                                   // 0x30
    float distanceToMotionChange;                 // 0x38
    bool directLineToWaypoint;                    // 0x3c
    int stairsMode;                               // 0x40
    V3 actorPos;                                  // 0x44
    M33 actorMat;                                 // 0x50
    V2 actorDir;                                  // 0x74
    V2 dirToTarget;                               // 0x7c
    Locomotion::ZSet *locomotionSet;              // 0x84
    ZLocomotionState::ELocomotionState m_SwitchedFromState; // 0x88
    float secondsToTransfer;                      // 0x8c
    float animationSpeedMultiplier;               // 0x90
    float rotationModifier;                       // 0x94
    bool skipFramePctIncrease;                    // 0x98
};

typedef char check_locomotioninfo_size[(sizeof(void *) != 4 || (sizeof(LocomotionInfo) == 0x9c)) ? 1 : -1];

#if !defined(OPENBLOOD_HOST_TEST)
typedef PF4::ZMetaNode ZEntity;

struct ProgramQueEntry {
    uint8 m_StartIndex;
    uint8 m_EndIndex;
    int8 m_Program;
    int8 m_PathAction;
};

typedef char check_programqueentry_size[(sizeof(ProgramQueEntry) == 4) ? 1 : -1];
#endif

typedef char check_zmessageresolver_size[(sizeof(void *) != 4 || (sizeof(ZMessageResolver) == 0xc)) ? 1 : -1];

struct ZSetBindings {
    float m_VariationSeed;                        // 0x000
    int32 m_VariationMask;                        // 0x004
    float m_MoveSpeed;                            // 0x008
    float m_PreferredSpeed;                       // 0x00c
    float m_MaxSpeed;                             // 0x010
    float m_Speed[10];                            // 0x014
    float m_PhaseShift[10];                       // 0x03c
    float m_LongestStoppingDistance;              // 0x064
    float m_Distance[20];                         // 0x068
    float m_TransitionRotation[20];               // 0x0b8
    V2 m_TransitionEndDirection[20];              // 0x108
    float m_BlendInFromPhase[20];                 // 0x1a8
    float m_BlendOutToPhase[20];                  // 0x1f8
    float m_QuickStartFramePct[20];               // 0x248
    float m_EndFramePct[20];                      // 0x298
};

typedef char check_zsetbindings_size[(sizeof(ZSetBindings) == 0x2e8) ? 1 : -1];

class ZInterface;
class ZHumanBoid;

#if !defined(OPENBLOOD_HOST_TEST)
#include "engine/geomsextend/zlnkwhands.h"
class ZActor : public ZLNKWHANDS {
#else
class ZActor {
#endif
public:
    enum ACTORSTATE {
        ACTORSTATE_DEAD = 0,
        ACTORSTATE_AWAKE = 1,
        ACTORSTATE_UNCONSCIOUS = 2,
        ACTORSTATE_SLEEPING = 3
    };

    enum PATH_ERRORS {
        NO_PATH = 0,
        EXEEDED_STOP_DIST = 1,
        EXEEDED_MAX_LEN = 2
    };

    enum PATH_CANCEL_REASONS {
        eNONE = 0,
        eANIMATION = 1,
        eMOVED_TO_POS = 2,
        eREQUEST = 3,
        eUNSPECIFIED = 4
    };

    enum PATHDONEFLAG {
        PATH_RESERVED = 0,
        PATH_FINISHED = 1,
        PATH_CANCELED = 2,
        PATH_CANCELED_LOCKED_DOOR = 3,
        PATH_ERROR = 4
    };

#if !defined(OPENBLOOD_HOST_TEST)
    ZActor(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZActor();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual void SetWorldPosition(const float *v0);
    virtual void SetRootTM(const float *m, const float *v);
    virtual void Hide(bool bOnOff);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void OnCameraEnter();
    virtual Animation::ActiveAnimation *ActivateAnimSegment(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed);
    virtual void MoveToMatPos(const float *m0, const float *p0);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    virtual void UpdateFacing();
    virtual void SetActorRootTM(const float *m, const float *p);
    virtual void SetActorPosDir(const float *pos, const float *dir);
    virtual void GetActorRootTM(float *m, float *p) const;
    virtual void GetActorWorldPosition(float *v0) const;
    virtual void SetActorWorldPosition(const float *v0);
    virtual bool CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo, const float *m0, const float *p0, bool bMirror, float fGroundCheckHeight, float fGroundCheckLength);
    virtual bool IsUnconscious() const;
    virtual bool IsAwake() const;
    virtual bool IsSleeping() const;
    virtual void SetHero(unsigned int rHero);
    virtual ACTORSTATE SetActorState(const ACTORSTATE ActorState);
    virtual void OnViewEnter();
    virtual void OnViewLeave();
    virtual PF4::ZInterface *GetPathFinder4() const;
    virtual void EnablePathFinder(bool bEnable);
    virtual void SetStopDistance(float fDist);
    virtual void SetEndDir(const float *vEndDir);
    virtual const V3 &GetEndDir() const;
    virtual int MoveToPosition(const float *vTo, const float *vEndDir);
    virtual void SlideToPosition(const float *vTo, const float *vEndDir);
    virtual void SetPathNotify(float fLen);
    virtual void SetPathNotifySyncToCycle(bool nSync);
    virtual void SetEndAction(char iAction);
    virtual void RemovePath(uint8 lPathDoneFlag, PATH_CANCEL_REASONS ePathCancelReason, bool bKeepOutstandingRequests);
    virtual void SendPathDone(bool bUpdatePosition);
    virtual void GetMoveFromPos(float *vPos) const;
    virtual void FindNextPathBlocker();
    virtual void SetShootIntoGround(bool bOnOff);
    virtual void SetShootIntoGroundInFullbody(bool enabled);
    virtual void SetStayInsidePath(bool enabled);
    virtual void ShootIntoGround(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint);
    virtual void ShootIntoGroundRegularly(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint, float fDeltaTime);
    virtual void SetMoveSpeedMultiplier(float fMultiplier);
    virtual void SetPathFinderEnabled(const bool bEnabled);
    virtual void OnPathRequest(uint32 lReason);
    virtual void OnPathFinished(uint32 lReason);
    virtual void OnPathCanceled(PATH_CANCEL_REASONS lReason);
    virtual void OnPathCanceledLockedDoor(uint32 lReason);
    virtual void OnPathError(PATH_ERRORS lReason);
    virtual void OnPathNotify();
    virtual void OnNewPath();
    virtual void OnSound(REFTAB *pTab);
    virtual void Die();
    virtual void DieByForce(const float *vHitPos, const float *vHitDir, float fForce, REF rKiller);
    virtual void Resurrect();
    virtual void Knockout();
    virtual void Revive();
    virtual bool GetKnockedOut() const;
    virtual unsigned int GetActorList() const;
    virtual void SetDisableIdleAnimation(bool bDisable);
    virtual REFTAB *GetAudibleRoomList();
    virtual void LookAt(REF rGeom);
    virtual bool IsSeeing() const;
    virtual void SetSeeing(bool bIsSeeing);
    virtual bool IsVisible() const;
    virtual void SetVisible(bool bVisible);
    virtual bool WantToLookAt(ZGEOM *pSeeable, uint8 iSeeableType);
    virtual bool VerifyPlayerVisible();
    virtual void DeterminePathLookAt(LocomotionInfo *info, float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir);
    virtual bool CanLookAt(ZGEOM *geom) const;
    virtual bool IsOnStairs() const;
    virtual float UpdatePositionOffScreen();
    virtual float UpdatePosition();
    virtual Animation::Header *GetCurrentUBAnim(ZItem *pRHandItem, ZItem *pLHandItem, bool &bRightHanded) const;
    virtual void SetHoldWeaponUBAnim(Animation::Header *pAnimHeader);
    virtual uint32 GetAnimOffset(const char *pszAnimName);
    virtual uint32 GetAnimOffset(Animation::Header *pAnimHeader);
    virtual Animation::Header *GetAnimHeader(uint32 lAnimOffset);
    virtual void ShootIntoGroundCallback(SExtendedImpactInfo *pImpact);
#else
    bool WantToLookAt(ZGEOM *pSeeable, uint8 iSeeableType);
    bool CanLookAt(ZGEOM *geom) const;
    void ShootIntoGroundCallback(SExtendedImpactInfo *pImpact);
    REFTAB *GetAudibleRoomList();
    void LookAt(REF rGeom);
    void FindNextPathBlocker();
    void OnNewPath();
    bool VerifyPlayerVisible();
    void SetHero(unsigned int rHero);
    void EnablePathFinder(bool bEnable);
    void SetStopDistance(float fDist);
    void SetPathNotify(float fLen);
    void SetShootIntoGroundInFullbody(bool enabled);
    void SetPathNotifySyncToCycle(bool nSync);
    void SetStayInsidePath(bool enabled);
    void SetMoveSpeedMultiplier(float fMultiplier);
    unsigned int GetActorList() const;
    bool IsOnStairs() const;
#if defined(OPENBLOOD_HOST_TEST)
    void SetEndAction(char iAction);
#endif
    void SetEndDir(const float *vEndDir);
    bool GetKnockedOut() const;
    bool IsUnconscious() const;
    bool IsAwake() const;
    bool IsSleeping() const;
    const V3 &GetEndDir() const;
    void SetPathFinderEnabled(const bool bEnabled);
    void SetDisableIdleAnimation(bool bDisable);
    bool IsSeeing() const;
    void SetSeeing(bool bIsSeeing);
    bool IsVisible() const;
    void SetVisible(bool bVisible);
    void SetShootIntoGround(bool bOnOff);
    void SetHoldWeaponUBAnim(Animation::Header *pAnimHeader);
#endif
    void SetForceOnScreen(bool bForceOnScreen) { flags.bits.m_bForceOnScreen = bForceOnScreen; }
    bool IsLookAtEnabled() const { return flags.bits.m_bEnableLookAt; }
    bool IsScared() const { return flags.bits.m_bIsScared; }
    void SetUpdatePosition(bool on) { flags.bits.m_bUpdatePosition = on; }
#if !defined(OPENBLOOD_HOST_TEST)
    unsigned char IsRagdollActive(REF rActor) const { return m_pBoneModify->IsRagdollActive(); }
    unsigned char IsRagdollActive() const { return m_pBoneModify->IsRagdollActive(); }
#endif
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZMessageResolver m_msgPathResponse;
    static ZMessageResolver m_msgCanPenetrate;
    static ZMessageResolver m_msgPathRequest;
    static ZMessageResolver m_msgPathFinished;
    static ZMessageResolver m_msgPathCanceled;
    static ZMessageResolver m_msgPathCanceledLockedDoor;
    static ZMessageResolver m_msgPathError;
    static ZMessageResolver m_msgPathOpenDoor;
    static ZMessageResolver m_msgEnterCamera;
    static ZMessageResolver m_msgPathNotify;
    static ZMessageResolver m_msgEnterView;
    static ZMessageResolver m_msgLeaveView;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Initialize(const char *Name, ZBaseGeom *pBaseGeom);
    int8 GetBestFitAnimation(Locomotion::ZSet *locomotionSet, float desiredSpeed, int flags);
    void SetMovePoolWeight(float w);
    void StopMovementAtDistance(float distance);
    int32 SetScriptUBAnimToPlay(Animation::Header *pAnim, float pitch, bool mirror);
    ACTORSTATE GetActorState() const;
    bool IsDead() const;
    void CancelPathWhenPossible();
    bool HasScriptUBAnim();
    void ResetLocomotionSystem();
    void RestartLocomotionSystem();
    void GoToState(LocomotionInfo *info, ZLocomotionState::ELocomotionState newState, ZLocomotionState::ELocomotionState nextState);
    void HandleState(LocomotionInfo *info);
    void UpdateBanking(LocomotionInfo *info);
    void FadeOutBanking(LocomotionInfo *info);
    void FadeOutBanking(float fDeltaTime);
    void PathChanged();
    void SetCurrentAnimation(ZAnimVariationHandle animHandle, int32 variationMask, float variationSeed);
    void SetCurrentAnimation(ZAnimVariationHandle animHandle);
    int GetNumOfTransitions(int iSetNr);
    void SetNumOfTransitions(int iSetNr, int nNum);
    int32 StopScriptUBAnimPlay();
    void PreparePath();
    int8 GetCurrentAction();
    void FadeOutLookAt(float fDeltaTime);
    void CheckForProgramSwitch();
    void CheckForPathProgramSwitch();
    void ClearReservation();
    void UpdateFootDust(const float *vPos, float fMoveLen);
    void SetMoveSet(int iSetNr, int iPreferredState, bool bKeepVariations);
    void ResetCurrentAnimation();
    float GetPreferredSpeed(LocomotionInfo *info, int flags);
    int8 GetBestFitTransition(Locomotion::ZSet *locomotionSet, char oldEntry, char newEntry, bool allowMultipleSubs, bool allowUseGroundFully, float phase, const float *newDirection, float desiredTransitionDist);
    void HandleStateAfterMovement(LocomotionInfo *info);
    bool SharpTurnCheck(LocomotionInfo *info);
    void DetermineBanking(LocomotionInfo *info);
    void LookAtCounterRotate(float angle, bool allowTurningAway);
    void LocoFromMotion(float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir, bool allowActiveAnims, float fDeltaTime);
    void FallbackBehavior(LocomotionInfo *info, float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir, float fDeltaTime);
    void LocoFromMotionOffScreen(float fDeltaTime);
    float GetBoidSpeed();

#if defined(OPENBLOOD_HOST_TEST)
    unsigned char unknown_000[0x39c];
#else
    V3 m_ContactNormal; // 0x384
    V3 m_LastShootIntoGroundPosition; // 0x390
#endif
    float m_LastShootIntoGroundHeight; // 0x39c
    float m_InterpolatedHeightError; // 0x3a0
    unsigned int m_rHero;                         // 0x3a4
#if !defined(OPENBLOOD_HOST_TEST)
    ZHumanBoid *m_pkBoid; // 0x3a8
    ZHumanBoid *GetBoid() { return m_pkBoid; }
    ZEntity m_Entity; // 0x3ac
    ZEntity m_Reservation; // 0x3d4
    ZLocomotionState m_Locomotion; // 0x3fc
    int16 m_iQuePos; // 0x440
    int16 m_iProgramQueSize; // 0x442
    ProgramQueEntry m_ProgramQue[40]; // 0x444
    PF4::ZPath m_Path; // 0x4e4
    int8 m_Action[2]; // 0x52c
#else
    unsigned char unknown_3a8[0x52e - 0x3a8];
#endif
    int8 m_iEndAction; // 0x52e
    unsigned char unknown_52f[0x1];
    int16 m_iNextPathTarget; // 0x530
    unsigned char unknown_532[0x2];
#if !defined(OPENBLOOD_HOST_TEST)
    REFTAB *m_pAudibleRoomList; // 0x534
    float m_fOldFootStepFrame; // 0x538
    uint32 m_iPathfinderDoorKeyMask; // 0x53c
    V3 m_vInitialPos; // 0x540
    V3 m_vInitialDir; // 0x54c
    uint32 m_lInsideView; // 0x558
    REF m_rHeadTarget; // 0x55c
#else
    unsigned char unknown_534[0x560 - 0x534];
#endif
    float m_fMoveSpeedMultiplier;                 // 0x560
    float m_FrameTimeAccumulator;                 // 0x564
    float m_FrameTimeAccumulatorBound;            // 0x568
    V3 m_vEndDir;                                 // 0x56c
    V3 m_vEndPos;                                 // 0x578
    float m_fEndDist;                             // 0x584
    float m_fPathNotify;                          // 0x588
    float m_fPathNotifyNext;                      // 0x58c
    unsigned char m_lPathDoneFlag;                // 0x590
    unsigned char m_ePathCancelReason;            // 0x591
    int8 m_ActorState;                            // 0x592
    unsigned char unknown_593[0x594 - 0x593];
    ZSetBindings m_MoveSetBindings;               // 0x594
    float m_fCurrentBaseMoveFramePrc;             // 0x87c
    float m_fCurrentBaseMoveDuration;             // 0x880
    float m_Banking;                              // 0x884
    union {
        unsigned int m_Mask1;
        struct {
            bool m_bShootIntoGround : 1;
            bool m_bShootIntoGroundFailed : 1;
            bool m_bShootIntoGroundInFullbody : 1;
            bool m_bShootIntoDynamic : 1;
            bool m_bShootIntoGroundAlways : 1;
            bool m_bPathRequest : 1;
            bool m_bPathNotifySyncToCycle : 1;
            bool m_bPathFinderEnabled : 1;
            bool m_bUseEndDir : 1;
            bool m_bStayInsidePath : 1;
            bool m_bMoveBackward : 1;
            bool m_bDisableIdleAnimation : 1;
            bool m_bWounded : 1;
            bool m_bPositionLock : 1;
            bool m_bDontStop : 1;
            bool m_bEnableLookAt : 1;
            bool m_bPathDone : 1;
            bool m_bIgnoreReservations : 1;
            bool m_bUpdatePosition : 1;
            bool m_bIsSeeing : 1;
            bool m_bIsVisible : 1;
            bool m_bScriptUBAnimLoop : 1;
            bool m_bScriptUBAnimMirrored : 1;
            bool m_bPathNotifyMsgSent : 1;
            bool m_bPathDoneMsgSent : 1;
            bool m_bCancelPathWhenPossible : 1;
            bool m_bPerformedFullUpdateLastFrame : 1;
            bool m_bForceOnScreen : 1;
            bool m_bIsScared : 1;
        } bits;
    } flags;                                     // 0x888
    union {
        unsigned int m_Mask2;
        struct {
            bool m_bScriptPaused : 1;
            bool m_bStopMovement : 1;
        } bits;
    } flags2;                                    // 0x88c
    uint32 m_lShootIntoGroundFlag;                // 0x890
    unsigned int m_rActorList;                    // 0x894
#if !defined(OPENBLOOD_HOST_TEST)
    Animation::Header *m_pAnimUBHoldRifle; // 0x898
    float m_fRunDustDist; // 0x89c
    Animation::Header *m_pScriptUBAnimToPlay; // 0x8a0
    float m_fScriptUBAnimToPlayPrct; // 0x8a4
    int32 m_nCurrentScriptUBAnimID; // 0x8a8
    float m_fScriptUBAnimPitch; // 0x8ac
#else
    unsigned char unknown_898[0x8b0 - 0x898];
#endif

    bool IsScriptPaused() const { return flags2.bits.m_bScriptPaused; }
};

typedef char check_actor_size[(sizeof(void *) != 4 || (sizeof(ZActor) == 0x8b0)) ? 1 : -1];

struct SubInfo {
    Animation::Header *anim;                      // 0x00
    Animation::Header *header;                    // 0x04
    float frameCount;                             // 0x08
    float fromFrame;                              // 0x0c
    float toFrame;                                // 0x10
    Q4 q1;                                        // 0x14
    Q4 q2;                                        // 0x24
    V3 p1;                                        // 0x34
    V3 p2;                                        // 0x40
};

typedef char check_subinfo_size[(sizeof(void *) != 4 || (sizeof(SubInfo) == 0x4c)) ? 1 : -1];

namespace Locomotion {

struct ZEntry {
    enum EEntryFlags {
        FLAG_NONE = 0,
        FLAG_STAIRSUP = 1,
        FLAG_STAIRSDOWN = 2
    };

    float m_SpeedThreshold[2];                    // 0x00
    float m_Direction[2];                         // 0x08
    float m_DistanceThreshold[2];                 // 0x10
    float m_CycleCorrectionSpeed;                 // 0x18
    ZAnimVariationHandle m_AnimHandle;            // 0x1c
    int8 m_Flags;                                 // 0x1e
    int8 m_CompanionEntryTo;                      // 0x1f
    bool m_bSeekFullMoveCycles : 1;               // 0x20

    ZEntry();
    ZEntry *Init(ZAnimTemplatesNames &tnames, float fDirectionForward, float fDirectionLeft, float fDistThresholdMin, float fDistThresholdMax, char *name);
    ZEntry *SetFlags(char flags);
    ZEntry *SetCompanionEntryTo(char index);
    ZEntry *SeekFullMoveCycles(bool value);
    ZEntry *SetCycleCorrectionSpeed(float value);
};

struct ZSubTransition {
    ZAnimVariationHandle m_AnimHandle;            // 0x00
    float m_StartFramePct;                        // 0x04
    float m_EndFramePct;                          // 0x08
    bool m_Mirrored;                              // 0x0c
    float m_BlendFrames;                          // 0x10
};

struct ZTransition {
    int8 m_Transition[2];                         // 0x00
    V2 m_Direction;                               // 0x04
    float m_BlendInFromPhase;                     // 0x0c
    float m_BlendOutToPhase;                      // 0x10
    float m_QuickStartFramePct;                   // 0x14
    int8 m_SubCount;                              // 0x18
    int8 pad;                                     // 0x19
    ZSubTransition *m_Sub[1];                     // 0x1c
    bool m_UseGroundAnimFully;                    // 0x20

    ZTransition();
    int addSubTransition(ZAnimTemplatesNames &tnames, const char *name);
    ZTransition *Init(ZAnimTemplatesNames &tnames, int iFrom, int iTo, const char *name, float newDirX, float newDirY);
    ZTransition *Init(ZAnimTemplatesNames &tnames, int iFrom, int iTo, const char *name, const float *newDir);
    ZTransition *SetBlendIn(float blendInPct);
    ZTransition *SetBlendOut(float blendOutAtPct, float blendOutToPct);
    ZTransition *SetManualAnimStart(float startPct);
    ZTransition *SetMirrored(bool mirror);
};

struct ZSet {
    int m_iEntries;                               // 0x000
    int m_iTransitions;                           // 0x004
    float m_fTurnSpeed;                           // 0x008
    int m_DefaultState;                           // 0x00c
    float m_AccelerationFactor;                   // 0x010
    float m_DecelerationFactor;                   // 0x014
    ZEntry m_Entries[10];                         // 0x018
    ZTransition m_Transitions[20];                // 0x180
    ZAnimVariationHandle m_OpenDoorAnim;          // 0x450
    ZAnimVariationHandle m_OpenDoubleDoorAnim;    // 0x452
    ZAnimVariationHandle m_RunOpenDoorAnim;       // 0x454
    ZAnimVariationHandle m_RunOpenDoubleDoorAnim; // 0x456

    ZSet();
    void SetOpenDoorAnim(ZAnimTemplatesNames &tnames, const char *name);
    void SetOpenDoubleDoorAnim(ZAnimTemplatesNames &tnames, const char *name);
    void SetRunOpenDoorAnim(ZAnimTemplatesNames &tnames, const char *name);
    void SetRunOpenDoubleDoorAnim(ZAnimTemplatesNames &tnames, const char *name);
};

struct ZMoveSets {
    static ZSet *m_pSets[15];
    static int m_iSize;
};

typedef char check_zentry_size[(sizeof(void *) != 4 || (sizeof(ZEntry) == 0x24)) ? 1 : -1];
typedef char check_zsubtransition_size[(sizeof(void *) != 4 || (sizeof(ZSubTransition) == 0x14)) ? 1 : -1];
typedef char check_ztransition_size[(sizeof(void *) != 4 || (sizeof(ZTransition) == 0x24)) ? 1 : -1];
typedef char check_zset_size[(sizeof(void *) != 4 || (sizeof(ZSet) == 0x458)) ? 1 : -1];

class ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime) = 0;
    virtual bool TakeControl(ZActor *pActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
    virtual float ApproachSpeed(ZActor *pActor);
    virtual float ApproachDirection(ZActor *pActor, float *vDir);
    virtual bool Interruptable(ZActor *pActor);
    virtual bool Breakable(ZActor *pActor);
    virtual void AnimEnd(ZActor *pActor, Animation::ActiveAnimation *pBoneAnim);
    virtual void Initialize();
};

class ZSpecialLink : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
};

class ZDead : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pActor, bool bForce);
};

class ZWounded : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
};

class ZIdle : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
};

class ZFullBody : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
};

class ZFollowPath : public ZState {
public:
    virtual void UpdatePosition(ZActor *pActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
    virtual void Initialize();
    void SetBoidTargets(ZActor *pActor, int iQuePos);
};

class ZTravelInElevator : public ZState {
public:
    virtual void UpdatePosition(ZActor *pEngineActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pEngineActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pEngineActor, bool bForce);
    virtual bool Interruptable(ZActor *pActor);
};

class ZUseDoor : public ZState {
public:
    static ZMessageResolver m_msgDoorStatus;
    static ZMessageResolver m_msgRequestDoorInfo;
    static ZMessageResolver m_msgRegisterNearbyUser;
    static ZMessageResolver m_msgGetUserInFrontOfMe;
    static ZMessageResolver m_msgPathClosedDoor;
    virtual void UpdatePosition(ZActor *pEngineActor, float fDeltaTime);
    virtual bool TakeControl(ZActor *pEngineActor, bool bForce);
    virtual bool ReleaseControl(ZActor *pActor, bool bForce);
    virtual float ApproachSpeed(ZActor *pBaseActor);
    bool WaitForOtherActor(ZHM3Actor *pActor);
    bool CheckSetDoor(ZActor *pActor, ZGEOM **pDoorGeom);
    bool IsLeftHingeDoor(ZHM3Actor *pActor);
    bool IsDoorOpen(ZHM3Actor *pActor);
    void FetchDoorInfo(ZHM3Actor *pActor);
    void FindDoorType(ZHM3Actor *pActor);
    void FindOurMoveThroughDirection(ZHM3Actor *pActor);
};

struct ZStates {
    static ZState *m_States[20];
    static int m_PathAction2Program[20];
    static ZFollowPath m_FollowPath;
    static ZSpecialLink m_SpecialLink;
    static ZFullBody m_FullBody;
    static ZDead m_Dead;
    static ZWounded m_Wounded;
    static ZIdle m_Idle;
    static void SetActionMap(int iPathfinderAction, int nr) { m_PathAction2Program[iPathfinderAction] = nr; }
    static void SetState(int nr, ZState *pState) { m_States[nr] = pState; }
};

}

namespace Animation {
struct ActiveAnimation;
}
using Animation::ActiveAnimation;
struct ZMetaNode;
struct ZTransition;

#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/geomsextend/zlnkwhands.h"

namespace Locomotion {
enum EStates {
    eNone = -1,
    eFollowPath = 0,
    eFullBody = 1,
    eDead = 2,
    eWounded = 3,
    eSpecialLink = 4,
    eIdle = 5,
    eFirstCustom = 6,
    eMaxStates = 20
};
}

struct SPathWayReserved {
    ZActor *pReserver;                            // 0x0
    uint32 lPathWayId;                            // 0x4
};

struct ZPathWayReserver {
    void Clear() { m_lNumPathWayReserved = 0; }
protected:
    SPathWayReserved m_PathWayReserved[10];       // 0x00
    uint32 m_lNumPathWayReserved;                 // 0x50
    friend class ZActor;
};

extern ZPathWayReserver g_PathwayReserver;

#endif
