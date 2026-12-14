#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZPLAYER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZPLAYER_H

namespace Animation {
struct Header;
}
using Animation::Header;
class ZBaseGeom;
class ZGEOMCLASSINFO;
class ZPlayer;
struct ZMoveNotify;
class ZAction;

#include "openblood/engine_types.h"
#include "engine/geomsextend/zactor.h"
#include "engine/pathfinder4/tracker.h"
#include "engine/collision/old/zcollisionboxold.h"

class ZMovementBase;
class ZHumanBoid;
class ZItem;

// Flags in ZPlayer::m_CurrentStatus, taken from the status readers IsWalking,
// IsRunning, IsSneaking, IsDead and ZPlayer::DragBody (which sets and clears
// bit 11; ZHitman3::IsRunAllowed also rejects running while dragging a body).
enum PlayerStatusFlag {
    PLAYER_STATUS_Walking = 0x1,
    PLAYER_STATUS_Running = 0x2,
    PLAYER_STATUS_Backward = 0x4,
    PLAYER_STATUS_StrafeLeft = 0x8,
    PLAYER_STATUS_StrafeRight = 0x10,
    PLAYER_STATUS_MASK_RunMovement = 0x19,
    PLAYER_STATUS_TurnLeft = 0x20,
    PLAYER_STATUS_TurnRight = 0x40,
    PLAYER_STATUS_TurnAround = 0x80,
    PLAYER_STATUS_Turning = 0x100,
    PLAYER_STATUS_ControlsLocked = 0x200,
    PLAYER_STATUS_Sneaking = 0x400,
    PLAYER_STATUS_DraggingBody = 0x800,
    PLAYER_STATUS_LeanLeft = 0x2000,
    PLAYER_STATUS_LeanRight = 0x4000,
    PLAYER_STATUS_LeanReturn = 0x8000,
    PLAYER_STATUS_LeanShoot = 0x10000,
    PLAYER_STATUS_MASK_Locomotion = 0x1e01f,
    PLAYER_STATUS_MASK_Moving = 0x1e07f,
    PLAYER_STATUS_KillTargetLineup = 0x20000,
    PLAYER_STATUS_Dead = 0x40000,
    PLAYER_STATUS_AttachedToGuide = 0x400000,
    PLAYER_STATUS_StairsUp = 0x10000000,
    PLAYER_STATUS_StairsDown = 0x20000000,
    PLAYER_STATUS_StairsContact = 0x40000000,
    PLAYER_STATUS_StairsMask = 0x70000000
};

enum PlayerMovementType {
    PLAYER_MOVEMENT_Animation = 1,
    PLAYER_MOVEMENT_Stand = 2,
    PLAYER_MOVEMENT_BaseMove = 3,
    PLAYER_MOVEMENT_Guide = 5
};

// m_CurrentStatus is the status word GetStatus returns; IsSneaking and IsDead
// read bits of it in the same reference unit. It sits after the drag-target
// handle at 0x384 and before the entity at 0x38c.
// m_fSpeed is the scalar speed read by GetActualSpeed; it sits after the
// center-speed vector at 0x53c and before the center height at 0x54c.
// m_pActiveMovement is the movement selected by SetActiveMovement and read back
// by GetActiveMovement. m_bGroundContact is the one-byte flag SetGroundContact
// writes and GetGroundContact reads. m_bT1Disabled is the flag DisableT1 sets
// and EnableT1 clears.
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOM;
#include "engine/geomsbase/zgeomvalidator.h"

class ZPlayer : public ZLNKWHANDS {
public:
    ZPlayer(const char *Name, ZBaseGeom *pBaseGeom);
    void Initialize(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZPlayer();
    virtual void PreLoad(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool PostProcess(const FILTER filter, const uint32 pass);
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void PushState();
    virtual void PopState();
    virtual void CopyData(const ZGEOM *pZSource);
    virtual void MoveToMatPos(const float *m0, const float *p0);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    virtual void EnableControls();
    virtual void GetRootCenter(float *m0, float *p0) const;
    virtual void SetContactGeom(const REF rContactGeom);
    virtual void SetDialog(const bool bEnable);
    virtual void DisableControls();
    virtual void OperateObject(ZAction *pAction);
    virtual void DisplayCollisionsBounds(bool bEnabled);
    virtual void DisableCollision();
    virtual void EnableCollision();
    virtual void DisableT1();
    virtual void EnableT1();
    virtual void DragBody(ZGEOM *pDragTarget);
    virtual void GetCenterMatPos(float *m0, float *p0) const;
    virtual void GetCenterSphere(float *m0, float *p0, float *s0) const;
    virtual bool GetGroundContact() const;
    virtual void SetGroundContact(bool bGroundContact);
    virtual const char *GetSuit();
    virtual void MoveCenterToMatPos(const float *m0, const float *p0);
    virtual float GetCenterHeight() const;
    virtual const V3 &CenterSpeed() const;
    virtual bool GodMode() const;
    virtual void SetGodMode(bool bGodMode);
    virtual void Die(const float (&vPos)[3], const float (&vDir)[3], const float fDamage);
    virtual void SetMoveSpeeds(const float *vMoveSpeed);
    virtual void GetMoveSpeeds(float *vMoveSpeed) const;
    virtual float GetActualSpeed();
    virtual bool ControlsEnabled() const;
    virtual int32 GetStatus() const;
    virtual bool IsWalking() const;
    virtual uint32 GetActiveMovementType() const;
    virtual ZMovementBase *GetActiveMovement() const;
    virtual void SetMovementStatePointer(ZMovementBase *(*pMovementStatePointer)[32]);
    virtual void SetActiveMovement(uint32 lType);
    virtual const char *GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int32 iWeaponType);
    virtual void ReloadRHandItem(ZItem *pReloadItem);
    virtual void ReloadLHandItem(ZItem *pReloadItem);
    virtual float GetLastAnimPrc() const;
    virtual bool GetActiveAnimMovement(float *mGroundMatrix, float *vGroundPosition) const;
    bool UseMovementAnimation();
    virtual void SetLastAnimPrc(float fPrc);
    virtual void CallBackAimInPosition();
    virtual bool HumanShieldLockSpineToHero();
    virtual void UpdateBreathing();
    virtual void SetGroupPos(const float *Mat, const float *Pos);
    virtual void UpdateAllDisplay();
    virtual void SetActiveUpperBody(V1 fAnimPrc);
    virtual void GetCurrentUBAnim(Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc);
    virtual Animation::Header *GetCurrentUBAnim(uint32 *pFrameControl);
    virtual void CalcBonesFromMotion(const float *mFrom, const float *vFrom, const float *mTo, const float *vTo);
    virtual void ControlBody() = 0;
    virtual void GetSpeedModifier(float *v0);
    virtual void OnCollision(const float *p0, const float *s0, ZMoveNotify *pMoveModify);
    virtual bool IsCollisionEnabled() const;
    virtual void OnMoveNotifyLargeObj(ZMoveNotify *pMoveModify);
    virtual void MovementControl(float *mFrom, float *vFrom, float *mTo, float *vTo);
    virtual REF GetNearestEnemy(const float *v0, const float *s0);
    virtual bool IsValidEnemy(ZGEOM *pEnemy);
    virtual void RegisterMovement(ZMovementBase *pMovementBase);
    virtual void CreateMovements();
    virtual ZMovementBase *CreateMovementBaseMove();
    virtual ZMovementBase *CreateMovementStand();
    virtual ZMovementBase *CreateMovementGuide();
    virtual ZMovementBase *CreateMovementAnimation();
    virtual ZMovementBase *GetMovement(uint32 lType) const;
    virtual void GetCameraOrientation(float *m, float *p);
    virtual ZCAMERA *GetCamera() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void PositionCollisionBox(ZCollisionBox *pCollisionBox, ZBaseGeom *pDynamicParent, const float *vFrom, const float *vTo, const float *vCenterSize);
    V1 CheckMoveObjectTorso(float *cp, float *cm, ZBaseGeom *pBaseGeom, const float *m0, const float *p0, const float *m1, const float *p1, const float *m2, const float *p2);
    void AdjustMovePoolSpeed(const float *vFrom, float *vSpeed, float fFramesPassed);
    void CalcAnimRemapNames();
    void SetMovePoolWeight(float w);
    float GetMovePoolWeight();
    bool IsRunning() const;
    bool IsSneaking() const;
    bool IsDead() const;
    const V3 &CenterSize() const { return m_vCenterSize; }
    void ForceLHandItem(ZItem *pItem, bool bBruteForce);
    void ForceRHandItem(ZItem *pItem, bool bBruteForce);

    bool m_bReady;
    REF m_rDragTarget; // 0x384
    int32 m_CurrentStatus; // 0x388
    ZEntity m_Entity;
    ZHumanBoid *m_pkBoid; // 0x3b4
    int32 m_iPlayerNum; // 0x3b8
    ZSphereImpact m_SphereImpact; // 0x3c0
    Animation::Header *m_pRemLastAnim; // 0x518
    float m_fRemLastAnimStartTime; // 0x51c
    bool m_bGroundContact; // 0x520
    V3 m_vGravity; // 0x524
    V3 m_vCenterSize; // 0x530
    V3 m_vCenterSpeed; // 0x53c
    float m_fSpeed; // 0x548
    V1 m_fCenterHeight; // 0x54c
    int32 m_lControlsLockCount; // 0x550
    bool m_bBreathe_Inhale; // 0x554
    float m_fBreathe_Interval; // 0x558
    float m_fBreathe_Intensity; // 0x55c
    float m_fBreathe_WantedIntensity; // 0x560
    float m_PelvisBobPhase; // 0x564
    float m_PelvisBobAmplitude; // 0x568
    float m_StrideLength; // 0x56c
    float m_PelvisBob; // 0x570
    bool m_UseCamFacing; // 0x574
    float m_CamHorizontalDelta; // 0x578
    float m_CamVerticalDelta; // 0x57c
    ZMovementBase *m_Movements[32]; // 0x580
    ZMovementBase *(*m_pMovements)[32]; // 0x600
    ZMovementBase *m_pActiveMovement; // 0x604
    uint32 m_lHighestMovementType; // 0x608
    M33 m_mPrevContact; // 0x60c
    V3 m_vPrevContact; // 0x630
    M33 m_mPushBoxMatrixFrom; // 0x63c
    V3 m_vPushBoxPositionFrom; // 0x660
    M33 m_mPushBoxMatrixTo; // 0x66c
    V3 m_vPushBoxPositionTo; // 0x690
    V3 m_vPushBoxSize; // 0x69c
    bool m_bPushBox; // 0x6a8
    float m_fLastUpdateTime; // 0x6ac
    V3 m_RealPos; // 0x6b0
    bool m_RealPosSet; // 0x6bc
    REF m_rRemContactGeom; // 0x6c0
    M33 m_mRemPush; // 0x6c4
    V3 m_vRemPush; // 0x6e8
    bool m_bT1Disabled; // 0x6f4
    bool m_bCollisionEnabled; // 0x6f5
    bool m_bControlsEnabled; // 0x6f6
    bool m_bDisplayCollisionsBounds; // 0x6f7
    int32 m_lCollisionLockCount; // 0x6f8
    int32 m_lPushPopStateLockCount; // 0x6fc
    float m_fLastAnimPrc; // 0x700
    ZMSG m_msgDragDeadBody; // 0x704
    ZMSG m_msgDestroyDrag; // 0x706
    ZMSG m_msgEnableControls; // 0x708
    ZMSG m_msgDisableControls; // 0x70a
    ZMSG m_msgMoveModify; // 0x70c
    uint32 m_iDisplayParentBox; // 0x710
    bool m_bControlGotDisabled; // 0x714
};

typedef char check_zplayer_size[(sizeof(void *) != 4 || (sizeof(ZPlayer) == 0x718)) ? 1 : -1];
typedef char check_zplayer_align[(__alignof__(ZPlayer) == 8) ? 1 : -1];

#define OPENBLOOD_ZPLAYER_OFFSET(member) ((unsigned int)&(((ZPlayer *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zplayer_ready_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_bReady) == 0x381) ? 1 : -1];
#endif
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zplayer_ground_contact_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_bGroundContact) == 0x520) ? 1 : -1];
typedef char check_zplayer_active_movement_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_pActiveMovement) == 0x604) ? 1 : -1];
typedef char check_zplayer_current_status_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_CurrentStatus) == 0x388) ? 1 : -1];
typedef char check_zplayer_center_height_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_fCenterHeight) == 0x54c) ? 1 : -1];
typedef char check_zplayer_speed_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_fSpeed) == 0x548) ? 1 : -1];
typedef char check_zplayer_drag_target_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_rDragTarget) == 0x384) ? 1 : -1];
typedef char check_zplayer_boid_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_pkBoid) == 0x3b4) ? 1 : -1];
typedef char check_zplayer_center_speed_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_vCenterSpeed) == 0x53c) ? 1 : -1];
typedef char check_zplayer_movements_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_Movements) == 0x580) ? 1 : -1];
typedef char check_zplayer_movement_state_pointer_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_pMovements) == 0x600) ? 1 : -1];
typedef char check_zplayer_collision_lock_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_lCollisionLockCount) == 0x6f8) ? 1 : -1];
typedef char check_zplayer_last_anim_prc_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_fLastAnimPrc) == 0x700) ? 1 : -1];
typedef char check_zplayer_t1_disabled_offset[(OPENBLOOD_ZPLAYER_OFFSET(m_bT1Disabled) == 0x6f4) ? 1 : -1];
#endif
#undef OPENBLOOD_ZPLAYER_OFFSET

void NukeZPlayer();

// The move notification the collision code fills in and hands to the player
// with SendCommand. Offsets from analysis/recovered-types.h.
struct ZMoveNotify {
    bool m_bDeny;               // 0x00
    ZBaseGeom *m_pBaseGeom;     // 0x04
    V1 m_fWeight;               // 0x08
    V3 m_vSize;                 // 0x0c
    M33 m_m0;                   // 0x18
    V3 m_p0;                    // 0x3c
    M33 m_m1;                   // 0x48
    V3 m_p1;                    // 0x6c
    V1 m_t;                     // 0x78
};

typedef char check_zmovenotify_size[(sizeof(void *) != 4 || (sizeof(ZMoveNotify) == 0x7c)) ? 1 : -1];

#endif
