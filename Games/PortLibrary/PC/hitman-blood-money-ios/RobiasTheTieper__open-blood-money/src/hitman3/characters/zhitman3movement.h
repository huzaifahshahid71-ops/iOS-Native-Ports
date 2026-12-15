#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3MOVEMENT_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3MOVEMENT_H

#include "openblood/engine_types.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/geomsbase/zpropertyinfo.h"
class ZHitman3;
class ZHM3Actor;
class ZLNKWHANDS;
#include "engine/geomsextend/zmovement.h"
#include "engine/zstdlib/zstackarray.h"
#include "hitman3/background/hitmanguide.h"

namespace RTP { struct ZPropertyInfo; }

void NearestPointToGeom(ZGEOM *pGeom, V3 &vPoint);

#include "engine/serializerlib/serializerstream.h"

enum ZMOVEMENTS {
    MC_NONE = 0,
    MC_ANIMATION = 1,
    MC_STAND = 2,
    MC_BASEMOVE = 3,
    MC_ACTION = 4,
    MC_GUIDE = 5,
    MC_LAST = 6
};

class ZHM3MovementCutsequence : public ZMovementBase {
public:
    ZHM3MovementCutsequence(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementCutsequence();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    static ZPropertyInfo Info;
private:
    ZHitman3 *m_pHitman; // 0x54
};

typedef char check_zhm3movementcutsequence_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementCutsequence) == 0x58)) ? 1 : -1];

class ZLNKOBJ;

class ZHM3AnimationSoundEventTrigger {
public:
    ZHM3AnimationSoundEventTrigger();
    struct SSoundEvent {
        uint32 m_eAudioType; // 0x00
        uint32 m_eAudioEvent; // 0x04
        ZLNKWHANDS *m_pCharacter; // 0x08
    };
    void AddSoundEvent(float fFramePrc, ZLNKWHANDS *pCharacter, uint32 eAudioType, uint32 eAudioEvent);
    void Update(float fAnimPrc);
    void TriggerSoundEvent(SSoundEvent *pEvent);
private:
    ZStackArrayInsert<5, SSoundEvent, float> m_SoundEvents; // 0x00
};

typedef char check_zhm3animationsoundeventtrigger_size[(sizeof(void *) != 4 || (sizeof(ZHM3AnimationSoundEventTrigger) == 0x54)) ? 1 : -1];

class ZAnimMoveBlend {
public:
    void InitAnims(ZAnimVariationDefs *pAnimSlow, ZAnimVariationDefs *pAnimFast);
    float GetSpeed(float fPrc);
    void CalcAnims(Animation::Header **pAnim, float fPrc, int32 iIdx);
    void GetCycleDirFromAnim(V3 &v0, int32 iIdx);
private:
    ZAnimVariationDefs *m_pAnimDefs[2]; // 0x0
};

class ZMoveBlendTypeList {
public:
    enum EMoveType {
        eNormal = 0,
        eSneak = 1,
        eDrag = 2,
        eLast = 3
    };
    ZMoveBlendTypeList();
    void Add(ZAnimMoveBlend *pMovement, EMoveType eType);
    ZAnimMoveBlend *GetMove();
private:
    ZAnimMoveBlend *m_pList[3]; // 0x0
};

class ZHM3MovementGuideTools {
public:
    ZHM3MovementGuideTools();
    virtual ZHM3HitmanMovementGuide *CheckMoveToNewGuide(V3 &vOffset, float fTriggerDist);
    virtual void AttachToGuidePlayAnim(ZHM3HitmanMovementGuide *pGuide, Animation::Header *pAnim, float *mTo, float *vTo, const float *mFrom, const float *vFrom);
    virtual void AttachToGuidePlayAnimMatPos(ZHM3HitmanMovementGuide *pGuide, Animation::Header *pAnim, float *mTo, float *vTo, const float *mFrom, const float *vFrom, float *mDest, float *vDest);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);

    void SetActiveGuide(ZHM3HitmanMovementGuide *pGuide);
    void SetActiveGuideFromTo(ZHM3HitmanMovementGuide *pGuide, float *mTo, float *vTo, const float *mFrom, const float *vFrom);
    bool IsPlayerMoving(ZHitman3 *pHitman, const float *vSpeed);
    ZHM3HitmanMovementGuide *GetNearbyGuide(V3 &vPosition, ZHM3HitmanMovementGuide::EHM3GuideType eType, float fMaxDistance, float fMaxAngle, V3 &p0, ZHM3HitmanMovementGuide *pNotCurrentGuide);
    bool IsPlayerMovingInDirection(V3 &v0, float fCosAngleMax);
    bool IsPlayerMovingTowardsGuide(V3 &vNearestGuidePos, float fCosAngleMax, bool bCanMountIn1stPersonBacking);
    bool IsPlayerMovingStoodStill(ZHitman3 *pHitman, const float *vSpeed);
    void InitGuideEnter();
    void InitGuideLeave();
    static ZHM3HitmanMovementGuide *m_pActiveGuide;
    static ZHM3HitmanMovementGuide *m_pPreviousGuide;
private:
    ZHitman3 *m_pHitman; // 0x04
    V3 m_vHitmanLastSpeed; // 0x08
};

typedef char check_zhm3movementguidetools_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementGuideTools) == 0x14)) ? 1 : -1];

class ZHM3MovementBaseMove : public ZMovementBaseMove {
public:
    ZHM3MovementBaseMove(ZHitman3 *pHitman, ZMOVEMENTS lType);
    virtual ~ZHM3MovementBaseMove() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward);
    enum EAnimMetaValue {
        eMetaStartFrame = 1,
        eMetaContactFrame = 5,
        eMetaJumpContactFrame = 6,
        eMetaSoundStartFrame = 9,
        eMetaAlignEndFrame = 14,
        eMetaImpactBloodCloudFrame = 15
    };
    static ZPropertyInfo Info;
    ZHitman3 *Hitman() const;
    void GetNearestWorldPosToGeom(ZGEOM *pGeom, V3 &p0);
    float GetContactFrame(Animation::Header *pAnim);
    float GetJumpContactFrame(Animation::Header *pAnim);
    void AddCenterHeight(V3 &p0);
    bool CheckColi(V3 &vFrom, V3 &v0);
    void SubCenterHeight(V3 &p0);
};

class ZCollisionBox;

class ZChangeDimensionHelper {
public:
    ZChangeDimensionHelper();
    enum ELastValidDimensionStatus {
        eStand = 0,
        eCrouch = 1,
        eSneak = 2
    };
    bool ChangeDimensions(ZHitman3 *pHitman, ZCollisionBox *pCollissionBox, float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const;
    ELastValidDimensionStatus GetLastValidDimensionStatus() const { return m_eLastValidSphereDimensionStatus; }
    bool IsForcedSphereDimension() { return m_bForcedSphereDimension; }
private:
    mutable ELastValidDimensionStatus m_eLastValidSphereDimensionStatus; // 0x00
    mutable bool m_bForcedSphereDimension; // 0x04
    unsigned char unknown_005[3];
};

class ZHM3MovementClimbThroughWindow : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementClimbThroughWindow(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementClimbThroughWindow();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    enum EClimbWindowStatus {
        eInactive = 0,
        eStartMatPos = 1,
        eTurningOnLedge = 2,
        eClimbing = 3
    };
    static ZPropertyInfo Info;
    void CalcWindowMatPos();
    void CalcLargeWindowProperties();
    bool CheckForWindowFrame(float *p0);
private:
    float m_fAlignPrc; // 0x4e8
    EClimbWindowStatus m_eStatus; // 0x4ec
    M33 m_mStart; // 0x4f0
    V3 m_vStart; // 0x514
    M33 m_mWindowMat; // 0x520
    V3 m_vWindowPos; // 0x544
    V3 m_vCameraPos1; // 0x550
    V3 m_vCameraPos2; // 0x55c
    bool m_bPlayAnimMirrored; // 0x568
    unsigned char unknown_569[3];
    Animation::Header *m_pAnim; // 0x56c
    M33 m_mLedge; // 0x570
    Animation::Header *m_pAnimClimbThroughWindow; // 0x594
    Animation::Header *m_pAnimClimbThroughWindowLow; // 0x598
    Animation::Header *m_pAnimClimbThroughWindowLeft; // 0x59c
    Animation::Header *m_pAnimClimbThroughWindowTurn180; // 0x5a0
    float m_fAnimPrc; // 0x5a4
};

typedef char check_zhm3movementclimbthroughwindow_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbThroughWindow) == 0x5a8)) ? 1 : -1];

class ZHM3MovementJumpBalcony : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementJumpBalcony(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementJumpBalcony();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    void InitializeCamera();
    void AllignCameraColi();
    void CalcBalconyMatPos(V3 &p0);
    static ZPropertyInfo Info;
private:
    M33 m_mBalcony; // 0x4e8
    V3 m_vBalcony; // 0x50c
    V3 m_vCameraPos1; // 0x518
    V3 m_vCameraPos2; // 0x524
    bool m_bForward; // 0x530
    bool m_bInitial1stPerson; // 0x531
    unsigned char unknown_532[2];
    int32 m_iCameraCount; // 0x534
    float m_fContactFrame; // 0x538
    float m_fContactFramePrc; // 0x53c
    float m_fNoReturnFramePrc; // 0x540
    Animation::Header *m_pAnim; // 0x544
};

typedef char check_zhm3movementjumpbalcony_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementJumpBalcony) == 0x548)) ? 1 : -1];

class ZHM3MovementPassObstacle : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementPassObstacle(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementPassObstacle();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void GetAnims();
    static ZPropertyInfo Info;
    bool IsPassingOnRightSide(V3 &vPassPoint);
    void SetupAnimAndDest(ZHM3HitmanMovementGuide *pGuide, V3 &vNearestPointToGuide);
private:
    bool m_bActive; // 0x4e8
    unsigned char unknown_4e9[3];
    Animation::Header *m_pAnim; // 0x4ec
    Animation::Header *m_pAnimPassRightRun; // 0x4f0
    Animation::Header *m_pAnimPassRightWalk; // 0x4f4
    Animation::Header *m_pAnimPassLeftRun; // 0x4f8
    Animation::Header *m_pAnimPassLeftWalk; // 0x4fc
    Animation::Header *m_pAnimPassRight40cm; // 0x500
    int32 m_iActiveAnimSequenceId; // 0x504
};

typedef char check_zhm3movementpassobstacle_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementPassObstacle) == 0x508)) ? 1 : -1];

class ZHM3MovementPrimaryMove : public ZHM3MovementBaseMove, public ZChangeDimensionHelper {
    friend struct cProperties;
public:
    bool CheckShootPoseConditions();
    ZHM3MovementPrimaryMove(ZHitman3 *pHitman, ZMOVEMENTS lType);
    void Initialize(ZHitman3 *pHitman, ZMOVEMENTS lType);
    virtual ~ZHM3MovementPrimaryMove();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual bool ChangeDimensions(float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const;
    virtual ZAnimVariationMoveset *GetActiveWalkDefsList();
    virtual void MoveAlign(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetGroundMovement(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bMirror);
    virtual Animation::Header *GetAmbientAnim(float *pAnimPrc);
    virtual Animation::Header *GetSpecialMovementAnim();
    float GetBanking() const { return m_fBanking; }
    void SetBanking(float f) { m_fBanking = f; }
    enum EMovementMode {
        eNormal = 0,
        eStandToCrouchTransition = 1,
        eCrouchToStandTransition = 2,
        eRunStopForward = 3,
        eRunStartForward = 4,
        eRunStartBackward = 5,
        eRunStartLeft = 6,
        eRunStartRight = 7,
        eSneakStartForward = 8,
        eSneakStartBackward = 9,
        eAlignForward = 10,
        eAlignLeft = 11,
        eAlignRight = 12,
        eAlignBack = 13,
        eDragStartForward = 14
    };
    static ZPropertyInfo Info;
    bool IsMoveBlocked(const float *vToPreColi, const float *vToPostColi, const float *vFrom);
    void SetupMovementBlends();
    float GetActiveAnimSpecial(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    float GetActiveAnimStand(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    void AddCameraAngleRotation(float *mTo, const float *vFrom, float *vTo);
    void ActorCollision(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    float CalcSetAnimPrcFromDeltaTime(Animation::Header *pAnim);
    void CalcMovementAnimPrc(float &fAnimPrc, Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo);
private:
    ZAnimVariationDefs m_SneakTurnLeft; // 0x4dc
    ZAnimVariationDefs m_SneakTurnRight; // 0x4fc
    ZAnimVariationDefs m_SneakForwardLeft; // 0x51c
    ZAnimVariationDefs m_SneakForwardRight; // 0x53c
    ZAnimVariationDefs m_SneakBackwardRight; // 0x55c
    ZAnimVariationDefs m_SneakBackwardLeft; // 0x57c
    ZAnimVariationMoveset m_CrouchWalk; // 0x59c
    ZAnimVariationDefs m_CrouchForward; // 0x5c4
    ZAnimVariationDefs m_CrouchTurnRight; // 0x5e4
    ZAnimVariationDefs m_CrouchTurnLeft; // 0x604
    ZAnimVariationDefs m_CrouchStrafeLeft; // 0x624
    ZAnimVariationDefs m_CrouchStrafeRight; // 0x644
    ZAnimVariationDefs m_CrouchBackwards; // 0x664
    ZAnimVariationDefs m_CrouchForwardLeft; // 0x684
    ZAnimVariationDefs m_CrouchForwardRight; // 0x6a4
    ZAnimVariationDefs m_CrouchBackwardRight; // 0x6c4
    ZAnimVariationDefs m_CrouchBackwardLeft; // 0x6e4
    ZAnimVariationDefs m_RunStrafeLeft; // 0x704
    ZAnimVariationDefs m_RunStrafeRight; // 0x724
    ZAnimVariationDefs m_RunStop; // 0x744
    ZAnimVariationDefs m_RunBackwardLeft; // 0x764
    ZAnimVariationDefs m_RunBackwardRight; // 0x784
    ZAnimVariationDefs m_RunTurnLeft; // 0x7a4
    ZAnimVariationDefs m_RunTurnRight; // 0x7c4
    ZAnimVariationDefs m_RunStairsUp; // 0x7e4
    ZAnimVariationDefs m_RunStairsDown; // 0x804
    ZAnimVariationDefs m_WalkForwardLeft; // 0x824
    ZAnimVariationDefs m_WalkForwardRight; // 0x844
    ZAnimVariationDefs m_WalkBackwardRight; // 0x864
    ZAnimVariationDefs m_WalkBackwardLeft; // 0x884
    ZAnimVariationDefs m_WalkTurnLeft; // 0x8a4
    ZAnimVariationDefs m_WalkTurnRight; // 0x8c4
    ZAnimVariationDefs m_WalkStairsUp; // 0x8e4
    ZAnimVariationDefs m_WalkStairsDown; // 0x904
    ZAnimVariationDefs m_DragForwardLeft; // 0x924
    ZAnimVariationDefs m_DragForwardRight; // 0x944
    ZAnimVariationDefs m_DragBackwardRight; // 0x964
    ZAnimVariationDefs m_DragBackwardLeft; // 0x984
    ZAnimVariationDefs m_DragTurnLeft; // 0x9a4
    ZAnimVariationDefs m_DragTurnRight; // 0x9c4
    ZAnimVariationDefs m_DragStartForward; // 0x9e4
    ZAnimVariationDefs m_NormalStand; // 0xa04
    ZAnimVariationDefs m_AmbientStand; // 0xa24
    ZAnimVariationDefs m_DragStand; // 0xa44
    ZAnimVariationDefs m_CrouchStand; // 0xa64
    ZAnimVariationDefs m_SneakStand; // 0xa84
    ZAnimVariationDefs m_AnimStandToCrouch; // 0xaa4
    ZAnimVariationDefs m_AnimCrouchToStand; // 0xac4
    ZAnimVariationDefs m_AnimRunStopForward; // 0xae4
    ZAnimVariationDefs m_AnimRunStartForward; // 0xb04
    ZAnimVariationDefs m_AnimRunStartBackwards; // 0xb24
    ZAnimVariationDefs m_AnimRunStartLeft; // 0xb44
    ZAnimVariationDefs m_AnimRunStartRight; // 0xb64
    ZAnimVariationDefs m_AnimSneakStartForward; // 0xb84
    ZAnimVariationDefs m_AnimSneakStartBackwards; // 0xba4
    ZAnimVariationDefs m_AnimShuffleForward; // 0xbc4
    ZAnimVariationDefs m_AnimShuffleLeft; // 0xbe4
    ZAnimVariationDefs m_AnimShuffleRight; // 0xc04
    ZAnimVariationDefs m_AnimShuffleBackward; // 0xc24
    ZAnimVariationDefs m_AnimStandShootPose; // 0xc44
    uint32 m_lLastStatus; // 0xc64
    ZMoveBlendTypeList m_BlendMoveAmbient; // 0xc68
    ZMoveBlendTypeList m_BlendMoveForward; // 0xc74
    ZMoveBlendTypeList m_BlendMoveBackward; // 0xc80
    ZMoveBlendTypeList m_BlendMoveRight; // 0xc8c
    ZMoveBlendTypeList m_BlendMoveLeft; // 0xc98
    ZMoveBlendTypeList m_BlendMoveTurnRight; // 0xca4
    ZMoveBlendTypeList m_BlendMoveTurnLeft; // 0xcb0
    ZMoveBlendTypeList m_BlendMoveForwardRight; // 0xcbc
    ZMoveBlendTypeList m_BlendMoveForwardLeft; // 0xcc8
    ZMoveBlendTypeList m_BlendMoveBackwardRight; // 0xcd4
    ZMoveBlendTypeList m_BlendMoveBackwardLeft; // 0xce0
    ZMoveBlendTypeList m_BlendMoveStairsUp; // 0xcec
    ZMoveBlendTypeList m_BlendMoveStairsDown; // 0xcf8
    ZAnimMoveBlend m_BlendNormalAmbient; // 0xd04
    ZAnimMoveBlend m_BlendNormalForward; // 0xd0c
    ZAnimMoveBlend m_BlendNormalBackwards; // 0xd14
    ZAnimMoveBlend m_BlendNormalRight; // 0xd1c
    ZAnimMoveBlend m_BlendNormalLeft; // 0xd24
    ZAnimMoveBlend m_BlendNormalTurnRight; // 0xd2c
    ZAnimMoveBlend m_BlendNormalTurnLeft; // 0xd34
    ZAnimMoveBlend m_BlendNormalForwardRight; // 0xd3c
    ZAnimMoveBlend m_BlendNormalForwardLeft; // 0xd44
    ZAnimMoveBlend m_BlendNormalBackwardRight; // 0xd4c
    ZAnimMoveBlend m_BlendNormalBackwardLeft; // 0xd54
    ZAnimMoveBlend m_BlendNormalStairsUp; // 0xd5c
    ZAnimMoveBlend m_BlendNormalStairsDown; // 0xd64
    ZAnimMoveBlend m_BlendSneakAmbient; // 0xd6c
    ZAnimMoveBlend m_BlendSneakForward; // 0xd74
    ZAnimMoveBlend m_BlendSneakBackward; // 0xd7c
    ZAnimMoveBlend m_BlendSneakRight; // 0xd84
    ZAnimMoveBlend m_BlendSneakLeft; // 0xd8c
    ZAnimMoveBlend m_BlendSneakTurnRight; // 0xd94
    ZAnimMoveBlend m_BlendSneakTurnLeft; // 0xd9c
    ZAnimMoveBlend m_BlendSneakForwardRight; // 0xda4
    ZAnimMoveBlend m_BlendSneakForwardLeft; // 0xdac
    ZAnimMoveBlend m_BlendSneakBackwardRight; // 0xdb4
    ZAnimMoveBlend m_BlendSneakBackwardLeft; // 0xdbc
    ZAnimMoveBlend m_BlendDragAmbient; // 0xdc4
    ZAnimMoveBlend m_BlendDragForward; // 0xdcc
    ZAnimMoveBlend m_BlendDragBackward; // 0xdd4
    ZAnimMoveBlend m_BlendDragRight; // 0xddc
    ZAnimMoveBlend m_BlendDragLeft; // 0xde4
    ZAnimMoveBlend m_BlendDragTurnRight; // 0xdec
    ZAnimMoveBlend m_BlendDragTurnLeft; // 0xdf4
    ZAnimMoveBlend m_BlendDragForwardRight; // 0xdfc
    ZAnimMoveBlend m_BlendDragForwardLeft; // 0xe04
    ZAnimMoveBlend m_BlendDragBackwardRight; // 0xe0c
    ZAnimMoveBlend m_BlendDragBackwardLeft; // 0xe14
    ZAnimMoveBlend *m_pCurrentBlendMove; // 0xe1c
    int32 m_iGetActiveAnimIdx; // 0xe20
    float m_fAnimPrc2; // 0xe24
    float m_fAlignMoveFrame; // 0xe28
    float m_fBanking; // 0xe2c
    EMovementMode m_eMovementMode; // 0xe30
    uint32 m_lCurrentStatus; // 0xe34
    uint32 m_lCurrentStatusExtended; // 0xe38
    V3 m_vMoveSpeed; // 0xe3c
    float m_fMovementSpeedPrc; // 0xe48
    V3 m_vAlignAngleTurnSpeed; // 0xe4c
    bool m_bShootPoseActive; // 0xe58
    bool m_bMoveBlocked; // 0xe59
    bool m_bMirrorAnimation; // 0xe5a
    bool m_bSetZeroPrc; // 0xe5b
    TIMETYPE m_ttLastStandStillTime; // 0xe5c
    TIMETYPE m_ttAlignStartTime; // 0xe60
    TIMETYPE m_ttLastNoMotion; // 0xe64
    TIMETYPE m_ttShootPoseStopTime; // 0xe68
    TIMETYPE m_ttMoveNotBlocked; // 0xe6c
    TIMETYPE m_ttTriggerMotionFromMotionless; // 0xe70
};

typedef char check_zhm3movementprimarymove_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementPrimaryMove) == 0xe74)) ? 1 : -1];

class ZHM3MovementFall : public ZHM3MovementBaseMove {
    friend struct cProperties;
public:
    ZHM3MovementFall(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementFall();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    enum ELanding {
        ELANDHARD = 0,
        ELANDSOFT = 1,
        ELANDNORMAL = 2,
        ELANDSTANDUP = 3
    };
    static ZPropertyInfo Info;
    friend class ZHitman3;
private:
    Animation::Header *m_pFallAnim; // 0x4d4
    Animation::Header *m_pLandAnim; // 0x4d8
    Animation::Header *m_pLandSoftAnim; // 0x4dc
    float m_fDamagePerMeter; // 0x4e0
    bool m_bHasControl; // 0x4e4
    bool m_bFalling; // 0x4e5
    bool m_bLanding; // 0x4e6
    float m_fHeight; // 0x4e8
    TIMETYPE m_fFallingTime; // 0x4ec
    TIMETYPE m_fLandingTime; // 0x4f0
    ELanding m_eLanding; // 0x4f4
    V3 m_vInitialMomentum; // 0x4f8
    float m_fDamage; // 0x504
    bool m_bHMisGoingToDie; // 0x508
};

typedef char check_zhm3movementfall_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementFall) == 0x50c)) ? 1 : -1];

class ZHM3MovementKillTargetAnimLineup : public ZHM3MovementBaseMove {
    friend struct cProperties;
    friend class ZHitmanActionSyringe;
    friend class ZHitmanActionCloseCombatHit;
    friend class ZHitmanActionCloseCombatStunTarget;
    friend class ZHitmanActionCloseCombatDisarmTarget;
    friend class ZHitmanActionChargeHitKnife;
public:
    ZHM3MovementKillTargetAnimLineup(ZHitman3 *pHitman, uint32 lType);
    float GetAnimPrc() const { return m_fAnimPrc; }
    virtual ~ZHM3MovementKillTargetAnimLineup();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool PostProcess(const uint32 filter, const uint32 pass);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    enum EKillType {
        eNormal = 0,
        eQuick = 1,
        eQuickHigh = 2,
        eQuickRagdoll = 3,
        eChair = 4
    };
    static ZPropertyInfo Info;
    bool ActivateMovement(Animation::Header *pAnim, ZHM3Actor *pTarget, REF rWeaponTemplate, const char *szAnim, EKillType eKillType);
    bool ActivateMovement(Animation::Header *pAnim, ZHM3Actor *pTarget, REF rWeaponTemplate, Animation::Header *pAnimTarget, EKillType eKillType);
    void ForceEnd();
    bool CheckVictimColi(bool bCheckAgainstOldPelvis);
    void SendDamageCommand();
    void ForceTargetRagdoll();
    void ActivateQuickKill();
    void QuickKillPositionRagdoll();
    void PlayTargetKillSound();
    void AlignTargetToHitmanOrientation(const float *m0);
    void MoveAlignTargetToHitman(const float *mHitman, const float *vHitman);
    void ReleaseRagdoll();
    void ReleaseNailedVictim();
    void NailDownVictim();
    M33 &AlignMatrix() { return m_mAlign; }
    V3 &AlignPos() { return m_vAlign; }
    void SetUseHitmanTargetAlign(bool bOnOff) { m_bUseHitmanTargetAlign = bOnOff; }
    void SetKillTarget(bool bOnOff) { m_bKillTarget = bOnOff; }
    void SetUnconsciousInsteadOfKill(bool bOnOff) { m_bUnconsciousInsteadOfKill = bOnOff; }
    void SetForce3rdPersonOnEnter(bool bOnOff) { m_bForce3rdPersonOnEnter = bOnOff; }
    void SetAlignPos(V3 &vPos) {
        mreset(m_mAlign);
        v3copy(m_vAlign, vPos);
        m_bUseHitmanTargetAlign = true;
    }
    void SetAlignPos(M33 &m0, V3 &vPos) {
        mcpy(m_mAlign, m0);
        v3copy(m_vAlign, vPos);
        m_bUseHitmanTargetAlign = true;
    }
    void SetupBloodSpurt(int eBloodSpurtBone, int eBloodSpurtType, float *vBloodSpurtDir) {
        m_eBloodSpurtBone = eBloodSpurtBone;
        m_eBloodSpurtType = eBloodSpurtType;
        v3copy(m_vBloodSpurtDir, vBloodSpurtDir);
    }
private:
    bool m_bActive; // 0x4d4
    bool m_bRagdollReleased; // 0x4d5
    bool m_bForceTargetRagdoll; // 0x4d6
    EKillType m_eKillType; // 0x4d8
    ZHitman3 *m_pHitman; // 0x4dc
    ZHM3Actor *m_pTarget; // 0x4e0
    Animation::Header *m_pAnim; // 0x4e4
    Animation::Header *m_pAnimTarget; // 0x4e8
    TIMETYPE m_ttSafeStrangleStartTime; // 0x4ec
    TIMETYPE m_ttSafeStrangeEndTime; // 0x4f0
    TIMETYPE m_ttTargetRagdollTime; // 0x4f4
    Animation::ActiveAnimation *m_pBoneAnim; // 0x4f8
    int32 m_iActiveAnimSequenceId; // 0x4fc
    bool m_bUseHitmanTargetAlign; // 0x500
    bool m_bAlignTargetToHitman; // 0x501
    bool m_bMoveAlignTargetToHitman; // 0x502
    bool m_bKillTarget; // 0x503
    bool m_bUnconsciousInsteadOfKill; // 0x504
    bool m_bCheckForDistToAlignPos; // 0x505
    bool m_bForce3rdPersonOnEnter; // 0x506
    float m_fHitmanAlignPrc; // 0x508
    float m_fTargetAlignPrc; // 0x50c
    float m_fAlignEndKey; // 0x510
    float m_fDistToAlignPos; // 0x514
    bool m_bNailVicitmAss; // 0x518
    float m_fNailingTime; // 0x51c
    bool m_bCalc; // 0x520
    V3 mp0; // 0x524
    V3 mp1; // 0x530
    V3 mp2; // 0x53c
    V3 mp3; // 0x548
    M33 m_mAlign; // 0x554
    V3 m_vAlign; // 0x578
    V3 m_vOldPelvisPos; // 0x584
    ZHM3AnimationSoundEventTrigger m_AnimationSoundEvents; // 0x590
    bool m_bKillSoundPlayed; // 0x5e4
    float m_fSoundStartFrame; // 0x5e8
    REF m_rWeaponTemplate; // 0x5ec
    int32 m_eBloodSpurtBone; // 0x5f0
    int32 m_eBloodSpurtType; // 0x5f4
    float m_fBloodStartFrame; // 0x5f8
    V3 m_vBloodSpurtDir; // 0x5fc
};

typedef char check_zhm3movementkilltargetanimlineup_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementKillTargetAnimLineup) == 0x608)) ? 1 : -1];

class ZHM3MovementClimbVerticalLine : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementClimbVerticalLine(ZHitman3 *pHitman, uint32 lType);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual void GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward);
    virtual void MoveLeanFall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void OnMountAbove();
    virtual void OnMountBelow();
    virtual float GetTriggerDist();
    virtual float GetTriggerAngle();
    virtual float GetTopGuideHitmanHeightDelta();
    virtual float GetMountAddHeight();
    virtual bool CanMountFromTop(ZHM3HitmanMovementGuide *pGuide);
    virtual Animation::Header *GetAnimDismount() = 0;
    virtual Animation::Header *GetAnimMount() = 0;
    virtual Animation::Header *GetAnimLean() = 0;
    virtual Animation::Header *GetAnimFall() = 0;
    virtual void CalcDismountPosVect();
    virtual bool CanDismountDown();
    virtual bool CanDismountUp();
    void PullHitmanMatrixTowardGuideZAxis(float *mTo, const float *mFrom);
    static ZPropertyInfo Info;
    enum EClimbStatus {
        eInactive = 0,
        eMountBelow = 1,
        eMountAbove = 2,
        eDismountBelow = 3,
        eDismountAbove = 4,
        eAmbient = 5,
        eClimbUp = 6,
        eClimbDown = 7,
        eLean = 8,
        eFall = 9
    };
protected:
    ZHM3HitmanMovementGuide::EHM3GuideType m_eType; // 0x4e8
    EClimbStatus m_eStatus; // 0x4ec
    V3 m_vMountDismountPos; // 0x4f0
    V3 m_vMountDismountVect; // 0x4fc
    float m_fMountDismountAnimPrc; // 0x508
    float m_fClimbPrc; // 0x50c
    float m_fCompleteAnimPrc; // 0x510
    Animation::Header *m_pAnim; // 0x514
};

typedef char check_zhm3movementclimbverticalline_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbVerticalLine) == 0x518)) ? 1 : -1];

class ZHM3MovementClimbBox : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementClimbBox(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementClimbBox();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void GetAnims();
    void SetupAnimationAndMatPos(V3 &vNearestPointToGuide);
    static ZPropertyInfo Info;
private:
    bool m_bActive; // 0x4e8
    unsigned char unknown_4e9[3];
    M33 m_mBox; // 0x4ec
    V3 m_vBox; // 0x510
    float m_fContactFrame; // 0x51c
    Animation::Header *m_pAnim; // 0x520
    Animation::Header *m_pAnimClimb; // 0x524
    int32 m_iActiveAnimSequenceId; // 0x528
};

class ZHM3MovementClimbWall : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementClimbWall(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementClimbWall();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual Animation::Header *GetCurrentUBAnim(uint32 *pFrameControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual float CalcMovementAnimPrc(Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, bool bLimitPrc);
    float GetActiveAnimClimbing(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    bool CanMountAbove(ZHM3HitmanMovementGuide *pGuide);
    void CalcAboveMountMatPos();
    void MountWallFromLedgeAbove(ZHM3HitmanMovementGuide *pGuide, const float *vFrom, const float *mFrom, float *vTo, float *mTo);
    void InitActiveGuide(ZGEOM *pGuide, bool bCalcMountDismountPos);
    void CalcMountDismountMatPos();
    void MoveClimbingOnGuide(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void MoveLeanFall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void MoveDismountTop(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void SnapToDismountTop(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    bool CanDismountTop();
    bool CanPlayFromLeanToFallAnim();
    enum EClimbStatus {
        eOffGuide = 0,
        eMountFromBelow = 1,
        eMountFromAbove = 2,
        eMountFromRight = 3,
        eMountFromLeft = 4,
        eDismountTop = 5,
        eDismountBottom = 6,
        eDismountRight = 7,
        eDismountLeft = 8,
        eClimbingGuide = 9,
        eLean = 10,
        eFall = 11,
        eFirstFrameMounting = 12,
        eMountFromLedge = 13
    };
    enum EMovementStatus {
        eIdle = 0,
        eUp = 1,
        eDown = 2,
        eLeft = 3,
        eLeftUp = 4,
        eLeftDown = 5,
        eRight = 6,
        eRightUp = 7,
        eRightDown = 8,
        eLeanOut = 9
    };
    static ZPropertyInfo Info;
private:
    V3 m_vCurrentGuidePos; // 0x4e8
    EClimbStatus m_eClimbStatus; // 0x4f4
    M33 m_mMountDismountMat; // 0x4f8
    V3 m_vMountDismountPos; // 0x51c
    EMovementStatus m_eMovementStatus; // 0x528
    ZAnimVariationDefs m_pClimbUp; // 0x52c
    ZAnimVariationDefs m_pClimbDown; // 0x54c
    ZAnimVariationDefs m_pClimbLeft; // 0x56c
    ZAnimVariationDefs m_pClimbLeftDown; // 0x58c
    ZAnimVariationDefs m_pClimbLeftUp; // 0x5ac
    ZAnimVariationDefs m_pClimbRight; // 0x5cc
    ZAnimVariationDefs m_pClimbRightDown; // 0x5ec
    ZAnimVariationDefs m_pClimbRightUp; // 0x60c
    ZAnimVariationDefs m_pClimbMountBottom; // 0x62c
    ZAnimVariationDefs m_pClimbMountBottomSuitcase; // 0x64c
    ZAnimVariationDefs m_pClimbDismountBottom; // 0x66c
    ZAnimVariationDefs m_pClimbDismountTop; // 0x68c
    ZAnimVariationDefs m_pClimbLean; // 0x6ac
    ZAnimVariationDefs m_pClimbFall; // 0x6cc
    ZAnimVariationDefs m_pAnimMountFromRoof; // 0x6ec
    Animation::Header *m_pAnimUBSuitcaseUp; // 0x70c
    Animation::Header *m_pAnimUBSuitcaseDown; // 0x710
    Animation::Header *m_pAnimUBSuitcaseLeft; // 0x714
    Animation::Header *m_pAnimUBSuitcaseLeftUp; // 0x718
    Animation::Header *m_pAnimUBSuitcaseLeftDown; // 0x71c
    Animation::Header *m_pAnimUBSuitcaseRight; // 0x720
    Animation::Header *m_pAnimUBSuitcaseRightUp; // 0x724
    Animation::Header *m_pAnimUBSuitcaseRightDown; // 0x728
    Animation::Header *m_pAnimDismountTopToRoof; // 0x72c
};

typedef char check_zhm3movementclimbwall_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbWall) == 0x730)) ? 1 : -1];

class ZHM3MovementHugWall : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementHugWall(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementHugWall();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual void GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward);
    static ZPropertyInfo Info;
    enum ELedgeStatus {
        eInactive = 0,
        eAttached = 1,
        eMounting = 2,
        eDismountForward = 3,
        eDismountForwardFall = 4,
        eDismountRight = 5,
        eDismountLeft = 6,
        eMountLedge90DegLeft = 7,
        eMountLedge90DegRight = 8,
        eDismountToDrainPipe = 9
    };
    void AdjustGroundToColiAtFeet(float *vTo);
    void MountLedgeFromWallBelow(ZHM3HitmanMovementGuide *pActiveGuide);
    void MoveMount90DegWall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void MoveDismountLeftRight(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void MoveDismountForward(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    friend class ZHM3MovementClimbThroughWindow;
    ELedgeStatus GetLedgeStatus() const { return m_eStatus; }
private:
    ELedgeStatus m_eStatus; // 0x4e8
    float m_fAnimPrcAmbient; // 0x4ec
    float m_fDismountNoReturn; // 0x4f0
    bool m_bDismountHalfway; // 0x4f4
    bool m_bIsMoving; // 0x4f5
    unsigned char unknown_4f6[2];
    ZAnimVariationDefs m_pMoveLeft; // 0x4f8
    ZAnimVariationDefs m_pMoveRight; // 0x518
    ZAnimVariationDefs m_pMoveAmbient; // 0x538
    ZAnimVariationDefs m_pMoveDismount; // 0x558
    ZAnimVariationDefs m_pAnimDismountLedgeLeft; // 0x578
    ZAnimVariationDefs m_pAnimDismountLedgeRight; // 0x598
    ZAnimVariationDefs m_pAnimDismountForwardLean; // 0x5b8
    ZAnimVariationDefs m_pAnimDismountForwardLeanFall; // 0x5d8
    ZAnimVariationDefs m_pAnimMountLedge90DegLeft; // 0x5f8
    ZAnimVariationDefs m_pAnimMountLedge90DegRight; // 0x618
    Animation::Header *m_pAnimLedgeToPipeLeft; // 0x638
    Animation::Header *m_pAnimLedgeToPipeRight; // 0x63c
    Animation::Header *m_pMountFromWallBelow; // 0x640
};

typedef char check_zhm3movementhugwall_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementHugWall) == 0x644)) ? 1 : -1];

class ZHM3MovementScaleWall : public ZHM3MovementBaseMove, public ZHM3MovementGuideTools {
    friend struct cProperties;
public:
    ZHM3MovementScaleWall(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementScaleWall();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void GetAnims();
    void CalcStartPos(float *p0);
    enum EPullUpStatus {
        eInactive = 0,
        ePullingUp = 1
    };
    static ZPropertyInfo Info;
private:
    float m_fGuideTriggerHeight; // 0x4e8
    EPullUpStatus m_eStatus; // 0x4ec
    V3 m_vAnimDest; // 0x4f0
    M33 m_mAnimDest; // 0x4fc
    float m_fAnimDestFrame; // 0x520
    Animation::Header *m_pAnim; // 0x524
    Animation::Header *m_pAnimPullUpWall230; // 0x528
    Animation::Header *m_pAnimPullUpWall180; // 0x52c
    Animation::Header *m_pAnimPullUpWall100; // 0x530
    Animation::Header *m_pAnimJumpDownWall230; // 0x534
    Animation::Header *m_pAnimJumpDownWall180; // 0x538
};

typedef char check_zhm3movementscalewall_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementScaleWall) == 0x53c)) ? 1 : -1];

typedef char check_zhm3movementclimbbox_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbBox) == 0x52c)) ? 1 : -1];

class ZHM3MovementClimbLadder : public ZHM3MovementClimbVerticalLine {
    friend struct cProperties;
public:
    ZHM3MovementClimbLadder(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementClimbLadder();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void OnMountBelow();
    virtual float GetTriggerDist();
    virtual float GetTriggerAngle();
    virtual float GetTopGuideHitmanHeightDelta();
    virtual float GetMountAddHeight();
    virtual Animation::Header *GetAnimDismount();
    virtual Animation::Header *GetAnimMount();
    virtual Animation::Header *GetAnimLean();
    virtual Animation::Header *GetAnimFall();
    static ZPropertyInfo Info;
private:
    static const float m_fGuideTriggerDist;
    static const float m_fGuideTriggerAngle;
    static const float m_fTopGuideHitmanHeightDelta;
    static const float m_fMountAnimEndHeightAdd;
    ZAnimVariationDefs m_pAnimClimbLadder; // 0x518
    Animation::Header *m_pAnimClimbLadderUnMount; // 0x538
    Animation::Header *m_pAnimClimbLadderMount; // 0x53c
    Animation::Header *m_pAnimClimbLadderAmbient; // 0x540
    Animation::Header *m_pAnimClimbLadderLean; // 0x544
    Animation::Header *m_pAnimClimbLadderFall; // 0x548
    float m_fAmbientAnimPrc; // 0x54c
    int32 m_iRestSequenceNr; // 0x550
    bool m_bSetContactMaterial; // 0x554
    bool m_bWasInMap; // 0x555
    unsigned char unknown_556[2];
};

typedef char check_zhm3movementclimbladder_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbLadder) == 0x558)) ? 1 : -1];

class ZHM3MovementClimbDrainPipe : public ZHM3MovementClimbVerticalLine {
    friend struct cProperties;
public:
    ZHM3MovementClimbDrainPipe(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementClimbDrainPipe();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void OnMountAbove();
    virtual float GetTriggerDist();
    virtual float GetTriggerAngle();
    virtual float GetTopGuideHitmanHeightDelta();
    virtual float GetMountAddHeight();
    virtual bool CanMountFromTop(ZHM3HitmanMovementGuide *pGuide);
    virtual Animation::Header *GetAnimDismount();
    virtual Animation::Header *GetAnimMount();
    virtual Animation::Header *GetAnimLean();
    virtual Animation::Header *GetAnimFall();
    virtual bool CanDismountDown();
    virtual bool CanDismountUp();
    static ZPropertyInfo Info;
private:
    static const float m_fGuideTriggerDist;
    static const float m_fGuideTriggerAngle;
    static const float m_fTopGuideHitmanHeightDelta;
    static const float m_fMountAnimEndHeightAdd;
    bool m_bDismountToLedge; // 0x518
    unsigned char unknown_519[3];
    int32 m_iRestSequenceNr; // 0x51c
    ZAnimVariationDefs m_pAnimClimbUp; // 0x520
    Animation::Header *m_pAnimPipeToLedgeLeft; // 0x540
    Animation::Header *m_pAnimPipeToLedgeRight; // 0x544
    Animation::Header *m_pAnimDismountUp; // 0x548
    Animation::Header *m_pAnimDismountUpLedge; // 0x54c
    Animation::Header *m_pAnimPipeLean; // 0x550
    Animation::Header *m_pAnimPipeFall; // 0x554
    Animation::Header *m_pAnimPipeMount; // 0x558
    Animation::Header *m_pAnimPipeFromRoof; // 0x55c
};

typedef char check_zhm3movementclimbdrainpipe_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementClimbDrainPipe) == 0x560)) ? 1 : -1];

class ZHM3MovementGuide : public ZMovementGuide {
    friend struct cProperties;
public:
    ZHM3MovementGuide(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementGuide();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    static ZPropertyInfo Info;
private:
    bool m_bLastWantControl; // 0x530
};

typedef char check_zhm3movementguide_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementGuide) == 0x534)) ? 1 : -1];

class ZHM3MovementGuideToMatPos : public ZMovementBase {
    friend class ZHitman3;
    friend class ZHitmanActionPickLock;
public:
    ZHM3MovementGuideToMatPos(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementGuideToMatPos();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    bool GuideToMatPos(float *mTo, float *vTo, Animation::Header *pAnimHeader, float fFrames);
    void UseColi(bool bOnOff) { m_bUseSphereColi = bOnOff; }
    static ZPropertyInfo Info;
private:
    bool m_bGuideActive; // 0x51
    unsigned char unknown_052[2];
    Animation::Header *m_pGuideAnim; // 0x54
    bool m_bUseSphereColi; // 0x58
    unsigned char unknown_059[3];
    M33 m_mTo; // 0x5c
    V3 m_vTo; // 0x80
    bool m_bPosReached; // 0x8c
    unsigned char unknown_08d[3];
};

typedef char check_zhm3movementguidetomatpos_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementGuideToMatPos) == 0x90)) ? 1 : -1];

class ZHM3MovementHumanShield : public ZHM3MovementBaseMove {
    friend struct cProperties;
    friend struct ZHM3ActionControl;
public:
    ZHM3MovementHumanShield(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementHumanShield();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    enum EStatus {
        eNormal = 0,
        eEnterAim = 1,
        eExitAim = 2,
        eStandAim = 3,
        eTurnLeftAim = 4,
        eTurnRightAim = 5,
        eKnockout = 6,
        eReloadDown = 7,
        eReload = 8,
        eReloadUp = 9
    };
    static ZPropertyInfo Info;
    bool IsReloading() const { return m_eStatus == eReloadDown || m_eStatus == eReload; }
    bool IsReloadActive() const { return bReloadActive; }
    void SetTerminateResumeFromZombieState(bool bOnOff) { m_bTerminateResumeFromZombieState = bOnOff; }
    void ActivateReload();
    void UpdateCrossHairStatus();
    void MoveHumanShieldAim(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    void MoveHumanShieldKnockout(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    float GetActiveAnimAimMode(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    float GetActiveAnimReload(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
private:
    ZAnimVariationDefs m_StandAmbient; // 0x4d4
    ZAnimVariationDefs m_AnimAimTurnRight; // 0x4f4
    ZAnimVariationDefs m_AnimAimTurnLeft; // 0x514
    ZAnimVariationDefs m_AnimAimWalkForward; // 0x534
    ZAnimVariationDefs m_AnimKnockoutTarget; // 0x554
    Animation::Header *m_pAnimEnterAimMode; // 0x574
    Animation::Header *m_pAnimExitAimMode; // 0x578
    Animation::Header *m_pAnimReloadDown; // 0x57c
    Animation::Header *m_pAnimReloadUp; // 0x580
    Animation::Header *m_pAnimReloadAmbient; // 0x584
    ZHM3Actor *m_pTarget; // 0x588
    float m_fAmbientAnimPrc; // 0x58c
    float m_fTargetAnimPrc; // 0x590
    bool m_bCenterHitmanToCamera; // 0x594
    bool m_bTerminateResumeFromZombieState; // 0x595
    unsigned char unknown_596[2];
    EStatus m_eStatus; // 0x598
    bool bReloadActive; // 0x59c
    unsigned char unknown_59d[3];
};

typedef char check_zhm3movementhumanshield_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementHumanShield) == 0x5a0)) ? 1 : -1];

class ZHM3MovementDead : public ZMovementBase {
    friend struct cProperties;
public:
    ZHM3MovementDead(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementDead();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    static ZPropertyInfo Info;
private:
    V3 m_RagdollPositions[2]; // 0x54
    int32 m_iRagdollPositions; // 0x6c
    ZHitman3 *m_pHitman; // 0x70
};

typedef char check_zhm3movementdead_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementDead) == 0x74)) ? 1 : -1];

class ZHM3MovementDialog : public ZMovementStand {
public:
    ZHM3MovementDialog(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementDialog();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    static ZPropertyInfo Info;
private:
    ZHitman3 *m_pHitman; // 0xd4
};

typedef char check_zhm3movementdialog_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementDialog) == 0xd8)) ? 1 : -1];

class ZHM3MovementOnTable : public ZHM3MovementBaseMove {
    friend struct cProperties;
public:
    ZHM3MovementOnTable(ZHitman3 *pHitman, uint32 lType);
    virtual ~ZHM3MovementOnTable();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    static ZPropertyInfo Info;
    void StartGetUp();
    bool IsPriestInPositionForHumanShield();
private:
    ZHitman3 *m_pHitman; // 0x4d4
    ZGEOM *m_pBed; // 0x4d8
    int32 m_iCurrentlevel; // 0x4dc
    Animation::Header *m_pDeadAnim; // 0x4e0
    bool m_bDone; // 0x4e4
    bool m_bGettingUp; // 0x4e5
    bool m_bMadeVisible; // 0x4e6
    bool m_bHumanShieldGetup; // 0x4e7
};

typedef char check_zhm3movementontable_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementOnTable) == 0x4e8)) ? 1 : -1];

#endif
