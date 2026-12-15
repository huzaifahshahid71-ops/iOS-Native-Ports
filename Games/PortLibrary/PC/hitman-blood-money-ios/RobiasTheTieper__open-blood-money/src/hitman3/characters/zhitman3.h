#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsextend/zplayer.h"
#include "hitman3/background/clothtracker.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/zstdlib/zarray.h"
#include "engine/zstdlib/zstackarray.h"
#include "hitman3/characters/zhitman3actioncontrol.h"
#include "common/zstl/zstlstring.h"
#include "engine/eventsbase/action.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"

class ZLNKWHANDS;
namespace Animation {
struct Header;
}
using Animation::Header;
class ZHM3Actor;
class ZHM3Camera;
class ZHM3HmAs;
class ZHM3ItemWeapon;
class ZHM3ItemAmmo;
class ZHM3ItemBomb;
class ZHM3ItemContainer;
class ZHM3MovementGuideList;
class ZHM3MovementGuideToMatPos;
class ZHM3SegmentedLineColi;
class ZHitman3;
class ZHitman3AutoAim;
class ZHitman3ControlBase;
class ZHitman3ControlConsole;
class ZHitman3ControlConsoleStrafe;
class ZHitman3ControlMouse;
class ZHitman3ControlMouseStrafe;
class ZBloodTrails;
class ZFootPrints;
class ZGEOM;
class ZGROUP;
class ZItem;
class ZItemContainer;
class ZParticleEmitter;
class ZROOM;
class ZSoundObject;
class ZTie;
class CEaseInOut;
class CInventory;
class ZAction;
class ZClothTracker;
class ZHM3ItemTemplateWeapon;
class ZHM3Item;
class ZHM3ItemTemplate;
class ZItemWeapon;
class ZItemTemplate;
namespace Animation { struct Header; }
typedef Animation::Header AnimHeader;
struct WeaponInfo;
struct SDoorInfoRequest;
struct REFTAB;
class ZHM3MovementKillTargetAnimLineup;
class ZHM3MovementClimbWall;
class ZHM3MovementHugWall;
class ZHM3MovementHumanShield;
class ZHM3MovementOnTable;
struct SHitInfo;

#include "hitman3/background/securityzonetype.h"

namespace Audio {
void DeleteSound(SREF &soundObject);
}

extern int g_lEnableAutoAim;
extern int g_PelvisOverride;
extern float g_PelvisUpDown;
extern float g_PelvisFrontBack;
extern float g_PelvisLeftRight;
extern float g_1PPelvis;

#include "engine/serializerlib/rtp.h"

enum HitmanStatusExtFlag {
    STATUSEXT_Bit4 = 0x10,
    STATUSEXT_Crouching = 0x20,
    STATUSEXT_MASK_CrouchSneak = 0x3c,
    STATUSEXT_Falling = 0x400,
    STATUSEXT_CrouchSneaking = 0x800,
    STATUSEXT_HumanShield = 0x2000,
    STATUSEXT_Turn180Left = 0x4000,
    STATUSEXT_Turn180Right = 0x8000,
    STATUSEXT_Turn180 = STATUSEXT_Turn180Left | STATUSEXT_Turn180Right,
    STATUSEXT_TurnLeft90 = 0x10000,
    STATUSEXT_TurnRight90 = 0x20000,
    STATUSEXT_MASK_Turn = STATUSEXT_Turn180 | STATUSEXT_TurnLeft90 | STATUSEXT_TurnRight90,
    STATUSEXT_InCloset = 0x40000,
    STATUSEXT_ForceCrouch = 0x80000,
    STATUSEXT_ForceSneak = 0x100000
};

enum ObjectVisibleFlag {
    VISIBLE_VisiblyLockpicking = 0x1,
    VISIBLE_HitmanIsNear = 0x10,
    VISIBLE_BodyStripped = 0x20,
    VISIBLE_NewBody = 0x40,
    VISIBLE_BodyMoved = 0x80,
    VISIBLE_HitmanNearBody = 0x100,
    VISIBLE_RunningTooLong = 0x200,
    VISIBLE_StealthyTooLong = 0x400,
    VISIBLE_VisiblyArmed = 0x800,
    VISIBLE_InCloset = 0x1000,
    VISIBLE_KeyholeCamera = 0x2000,
    VISIBLE_BodyUnconscious = 0x4000,
    VISIBLE_BodyNude = 0x8000,
    VISIBLE_Crouching = 0x10000,
    VISIBLE_Running = 0x20000,
    VISIBLE_Climbing = 0x40000,
    VISIBLE_HumanShield = 0x80000,
    VISIBLE_Lockpicking = 0x100000,
    VISIBLE_IntrudedFriskBox = 0x200000,
    VISIBLE_ChangingClothes = 0x400000,
    VISIBLE_Sneaking = 0x800000,
    VISIBLE_Attacking = 0x1000000,
    VISIBLE_WeaponsNotAllowed = 0x2000000,
    VISIBLE_DraggingBody = 0x4000000,
    VISIBLE_InUnallowedZone = 0x8000000,
    VISIBLE_Hitman = 0x10000000,
    VISIBLE_Body = 0x20000000,
    VISIBLE_Weapon = 0x40000000,
    VISIBLE_Item = 0x80000000
};

enum ObjectAttackFlag {
    ATTACK_Pushing = 0x1000000,
    ATTACK_Injecting = 0x2000000,
    ATTACK_Throwing = 0x4000000,
    ATTACK_Firing = 0x10000000,
    ATTACK_Strangulating = 0x20000000,
    ATTACK_Punching = 0x80000000
};

enum ZHM3MOVEMENTS {
    HM3MC_PREV = 6,
    HM3MC_FALL = 7,
    HM3MC_GUIDEMATPOS = 8,
    HM3MC_HUMANSHIELD = 9,
    HM3MC_CLIMBWALL = 10,
    HM3MC_WALLHUG = 11,
    HM3MC_CLIMBONTO = 12,
    HM3MC_PASSOBSTACLE = 13,
    HM3MC_CLIMBWINDOW = 14,
    HM3MC_PULLUPONTOWALL = 15,
    HM3MC_CARRYBODY = 16,
    HM3MC_CLIMBLADDER = 17,
    HM3MC_CLIMBDRAINPIPE = 18,
    HM3MC_DEAD = 19,
    HM3MC_KILLTARGETLINEUP = 20,
    HM3MC_CUTSEQUENCE = 21,
    HM3MC_DIALOG = 22,
    HM3MC_JUMPBALCONY = 23,
    HM3MC_M13TABLE = 24
};

class ZTimeMultEffectControl : public RTP::cBase {
public:
    ZTimeMultEffectControl();
    virtual ~ZTimeMultEffectControl();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void Activate(float fValue, float fEaseInTime, float fEaseOutTime);
    void ActivateWithTimeCheck(float fStartValue, float fEaseInTime, float fEaseOutTime, float fMinDeltaTime);
    void Stop();
    void Update();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

    float m_fOriginalTimeMult;                    // 0x04
    float m_fWantedTimeMult;                      // 0x08
    float m_fCurrentTimeMult;                     // 0x0c
    TIMETYPE m_ttEaseInStartTime;                 // 0x10
    TIMETYPE m_ttEaseInEndTime;                   // 0x14
    TIMETYPE m_ttEaseOutEndTime;                  // 0x18
    bool m_bActive;                               // 0x1c
};

typedef char check_ztimemulteffectcontrol_size[(sizeof(void *) != 4 || (sizeof(ZTimeMultEffectControl) == 0x20)) ? 1 : -1];

#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/background/hm3hmas.h"

extern ZAnimVariationHandle HitAnimHandle_HeadFront;
extern ZAnimVariationHandle HitAnimHandle_TorsoFront;
extern ZAnimVariationHandle HitAnimHandle_TorsoBack;
extern ZAnimVariationHandle HitAnimHandle_LeftShoulderFront;
extern ZAnimVariationHandle HitAnimHandle_LeftShoulderBack;
extern ZAnimVariationHandle HitAnimHandle_RightShoulderFront;
extern ZAnimVariationHandle HitAnimHandle_RightShoulderBack;
extern ZAnimVariationHandle HitAnimHandle_LeftLegFront;
extern ZAnimVariationHandle HitAnimHandle_LeftLegBack;
extern ZAnimVariationHandle HitAnimHandle_RightLegFront;
extern ZAnimVariationHandle HitAnimHandle_RightLegBack;

#include "hitman3/background/clothbundle.h"
#include "engine/system/minmaxoperator.h"

typedef ZStackArray<3, ZHM3ItemBomb *> ZStackArrayPlantedBombs;

struct ZHM3Damage;

struct SDualWeapons : ZStructureBase {
    ZHM3ItemTemplateWeapon *m_pTemplate; // 0x00
    ZHM3ItemWeapon *m_pRight; // 0x04
    ZHM3ItemWeapon *m_pLeft; // 0x08
    int32 m_nRightAmmo; // 0x0c
    int32 m_nLeftAmmo; // 0x10
    static ZPropertyInfo Info;
};

typedef ZStackArray<10, SDualWeapons> ZStackArrayDualWeaponsTemplateList;

struct SPeekKeyHoleRequest {
    REF rPeeker; // 0x00
    REF rDoor; // 0x04
    V3 vCamPos; // 0x08
    M33 mCamMat; // 0x14
    bool bDeny; // 0x38
};

typedef char check_speekkeyholerequest_size[(sizeof(void *) != 4 || (sizeof(SPeekKeyHoleRequest) == 0x3c)) ? 1 : -1];

struct ZHM3InputControl {
    ZHM3InputControl();
    ~ZHM3InputControl();
    void Update();
    void UpdateBaseMovements();
    void UpdateBaseMovementsPC();
    void UpdateBaseMovementsConsole();
    void UpdateBaseActions();
    void UpdateCameraActions();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void SetInputActive(bool bOnOff) { m_bActive = bOnOff; }
    bool IsCameraZoomIn() const { return m_bActive && m_Camera.m_bCameraZoomIn; }
    bool IsCameraZoomOut() const { return m_bActive && m_Camera.m_bCameraZoomOut; }
    bool IsCameraZoom() const { return m_bActive && m_Camera.m_bCameraZoom; }
    bool IsWeaponsFire() const {
        bool bOnOff = m_bActive && m_Weapons.m_bFire;
        return bOnOff;
    }
    bool IsWeaponsFire2() const {
        bool bOnOff = m_bActive && m_Weapons.m_bFire2;
        return bOnOff;
    }
    bool IsWeaponsReload() const {
        bool bOnOff = m_bActive && m_Weapons.m_bReload;
        return bOnOff;
    }
    bool ActionCrouchSneak() const {
        bool bOnOff = m_bActive && m_Movements.m_bCrouchSneak;
        return bOnOff;
    }
    bool ActionDropItem() const {
        bool bOnOff = m_bActive && m_bDropItem;
        return bOnOff;
    }
    bool ActionThrowItem() const {
        bool bOnOff = m_bActive && m_bThrowItem;
        return bOnOff;
    }
    bool ActionRun() const {
        bool bOnOff = m_bActive && m_Movements.m_bRun;
        return bOnOff;
    }
    bool ActionToggleCamera() const {
        bool bOnOff = m_bActive && m_Camera.m_bToggleCamera;
        return bOnOff;
    }
    bool ActionUseAction() const {
        bool bOnOff = m_bActive && m_bUseAction;
        return bOnOff;
    }
    bool CameraZoomIn() const {
        bool bOnOff = m_bActive && m_Camera.m_bCameraZoomIn;
        return bOnOff;
    }
    bool CameraZoomOut() const {
        bool bOnOff = m_bActive && m_Camera.m_bCameraZoomOut;
        return bOnOff;
    }

    struct {
        bool m_bLeanLeft : 1;
        bool m_bLeanRight : 1;
        bool m_bLeanLeftShoot : 1;
        bool m_bLeanRightShoot : 1;
        bool m_bRunToggle : 1;
        bool m_bMovementIncrease : 1;
        bool m_bMovementDecrease : 1;
        bool m_bCrouchSneak : 1;
        bool m_bRun : 1;
    } m_Movements;
    struct {
        bool m_bFire : 1;
        bool m_bFire2 : 1;
        bool m_bReload : 1;
    } m_Weapons;
    struct {
        bool m_bToggleCamera;
        bool m_bCameraZoomIn;
        bool m_bCameraZoomOut;
        bool m_bCameraZoom;
    } m_Camera;
    bool m_bDropBody; // 0x00b
    bool m_bCancelExit; // 0x00c
    bool m_bDropItem; // 0x00d
    bool m_bThrowItem; // 0x00e
    bool m_bPickupItem; // 0x00f
    bool m_bUseAction; // 0x010
    bool m_bActive; // 0x011
    float m_fCutSeqTime; // 0x014
    float m_fThrowTime; // 0x018
};

struct ZHM3MovementControl {
    ZHM3MovementControl();
    ~ZHM3MovementControl();
    void CreateControls();
    void TerminateControls();
    void Update();
    void UpdateMovementSpeedMult();
    void UpdateMovementStatus();
    bool GetTurnHitmanFaceCameraDirection() const;
    void SetMovementSpeedPrc(float fPrc) {
        fPrc = fPrc >= 0.0f ? ZMIN(fPrc, 1.0f) : 0.0f;
        m_fMovementSpeedPrc = fPrc;
    }
    void SetMovementSpeedPrcVal(float fPrc) { m_fMovementSpeedPrc = fPrc; }
    void SetTurnMultiplier(float fMultiplier) { m_vTurnMultiplier[0] = m_vTurnMultiplier[1] = fMultiplier; }
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);

    enum EMovementType {
        eHM3FirstPerson = 0,
        eHM3ThirPerson = 1
    };

    float GetMovementSpeedPrc() const;
    void Init();
    void SetTurn(V2 &v0);
    void SetMovementControlType(EMovementType eType);
    void SetStrafeModeActive(bool bOnOff) { m_bStrafeModeActive = bOnOff; }
    void SetNoTurnStrafeModeActive(bool bOnOff) { m_bNoTurnStrafeMode = bOnOff; }
    float *GetMoveSpeed() { return m_vMoveSpeed; }

    bool m_bDisableMovement; // 0x004
    V2 m_vTurn; // 0x008
    V2 m_vTurnMultiplier; // 0x010
    V3 m_vMoveSpeed; // 0x018
    float m_fMovementSpeedPrc; // 0x024
    ZHitman3ControlBase *m_pCurrentControl; // 0x028
    ZHitman3ControlMouseStrafe *m_pControlMouseStrafe; // 0x02c
    ZHitman3ControlMouse *m_pControlMouse; // 0x030
    ZHitman3ControlConsoleStrafe *m_pControlConsoleStrafe; // 0x034
    ZHitman3ControlConsole *m_pControlConsole; // 0x038
    bool m_bStrafeModeActive; // 0x03c
    bool m_bNoTurnStrafeMode; // 0x03d
    bool m_bForceFaceCamera; // 0x03e
    float m_fTurnToWalkAngle; // 0x040
    CEaseInOut *m_pTurnEaseInOut; // 0x044
};

struct ZHM3WeaponsControl {
    struct WeaponInfo : ZStructureBase {
        static ZPropertyInfo Info;
        ZLNKOBJ *m_pGround; // 0x0
        AnimHeader *m_pAnimReloadWeapon; // 0x4
        AnimHeader *m_pAnimChamberWeapon; // 0x8
        AnimHeader *m_pAnimReloadOneHand; // 0xc
    };

    ZHM3WeaponsControl();
    ~ZHM3WeaponsControl();
    void Init();
    void ControlWeaponUse();
    void WeaponRoundFire(ZHM3ItemWeapon *pWeapon);
    void ResetFireWeapon();
    bool IsFiringWeapon() const;
    void SetEnableWeaponUse(bool bEnable) { m_bEnableWeaponUse = bEnable; }
    void ControlWeapon();
    void SwitchToSniperMode(ZHM3ItemTemplateWeapon *pWeaponTemplate);
    void ToggleSniperMode(ZHM3ItemTemplateWeapon *pWeaponTemplate);
    void ToggleSniperModeGC(ZHM3ItemTemplateWeapon *pWeaponTemplate);
    bool ControlSpecialItems(ZHM3Item *pItem, ZHM3ItemTemplate *pItemTemplate);
    bool ControlSpecialWeapons(ZHM3ItemWeapon *pWeapon, ZHM3ItemTemplateWeapon *pWeaponTemplate);
    bool CanUsePoisonOnItem(ZHM3Item *pItem, EHM3ItemType eWeaponType);
    void GetPushCheckPoints(ZHM3Actor *pActor, V3 &vStart, V3 &vEnd, int &iDirection);
    bool FallCheck(ZHM3Actor *pActor, int &iDirection);
    bool ControlUnarmedCombat(EHM3ItemType ItemType);
    bool IsReloadAllowed() const;
    bool IsMovementGuideWeaponHandlingAllowed() const;
    bool IsHitmanStatusWeaponHandlingAllowed() const;
    void CheckReloadWeapon(ZItemWeapon *pWeapon, bool bForce);
    void UseWeapon(ZItem *pItem);
    int32 GetNumberOfAmmoClips(ZItemWeapon *pWeapon);
    ZHitman3 *Hitman() const { return m_pHitman; }
    void UpdateWeaponInfo(ZItem *pItem);
    void UpdateWeaponInfo(WeaponInfo *pWeaponInfo, ZHM3ItemWeapon *pWeapon);
    AnimHeader *GetRHandReloadAnim() const;
    AnimHeader *GetLHandReloadAnim() const;
    AnimHeader *GetRHandChamberAnim() const { return m_RHandWeaponInfo.m_pAnimChamberWeapon; }
    AnimHeader *GetLHandChamberAnim() const { return m_LHandWeaponInfo.m_pAnimChamberWeapon; }
    bool IsAimPossible();
    void UpdateAimColi();
    void UpdateAimingAtTarget();
    void FireWeaponAtPos(ZHM3ItemWeapon *pWeapon, float *vPos);
    void SetFireAimPos();
    void GetFireAimPos(V3 &vPos, ZHM3ItemWeapon *pWeapon);
    void CalcAutoAimFirePos(ZBaseGeom *pBaseGeom, V3 &vCoord);
    void ControlRecoil();
    void AddRecoil(V2 &v0, V2 &vScale);
    void SetHumanShieldAimModeActive(bool bOnOff) { m_bHumanShieldAimModeActive = bOnOff; }
    void SetFireLock(bool bFireLock) { m_bFireLock = bFireLock; }
    bool GetHumanShieldAimModeActive() const { return m_bHumanShieldAimModeActive; }
    bool IsHoldingFire() const { return m_bFireWeapon; }
    void UpdateLastAttackTime() { m_ttLastAttackTime = g_pSysInterface->FrameTime; }
    const V3 &GetAimPosition() const { return m_pSegAimColi->GetColiPos(); }
    const V3 &GetAimNormal() const { return m_pSegAimColi->GetColiNormal(); }
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);

    ZHitman3 *m_pHitman; // 0x004
    TIMETYPE m_ttLastAttackTime; // 0x008
    ZMSG m_msgGetInventoryListPtr; // 0x00c
    bool m_bFireWeapon : 1; // 0x00e:0
    bool m_bFireWeapon2 : 1; // 0x00e:1
    bool m_bLastFireWeapon : 1; // 0x00e:2
    bool m_bLastFireWeapon2 : 1; // 0x00e:3
    bool m_bFireWeaponRelease : 1; // 0x00e:4
    bool m_bFireWeapon2Release : 1; // 0x00e:5
    bool m_bFireWeaponTap : 1; // 0x00e:6
    bool m_bFireWeapon2Tap : 1; // 0x00e:7
    bool m_bFireLock : 1; // 0x00f:0
    bool m_bFireTargetCallBackWait : 1; // 0x00f:1
    bool m_bReloadWeapon : 1; // 0x00f:2
    bool m_bReloadCausedByEmptyWeapon : 1; // 0x00f:3
    bool m_bHumanShieldAimModeActive : 1; // 0x00f:4
    bool m_bEnableWeaponUse : 1; // 0x00f:5
    bool : 2;
    WeaponInfo m_RHandWeaponInfo; // 0x010
    WeaponInfo m_LHandWeaponInfo; // 0x020
    int32 m_iNumberOfAmmoClips; // 0x030
    int32 m_iProjectilesInMagazine; // 0x034
    int32 m_iPrevProjectilesInMagazine; // 0x038
    int32 m_iNrAmmoProjectiles; // 0x03c
    ZGEOM *m_pAimLastTarget; // 0x040
    float m_fTargetDistance; // 0x044
    ZHM3SegmentedLineColi *m_pSegAimColi; // 0x048
    bool m_bDualActionEnabled : 1; // 0x04c:0
    bool m_bDualActionAutoEnabled : 1; // 0x04c:1
    bool : 6;
};

#include "hitman3/characters/zhitman3inventory.h"

struct SRailInfo {
    ZGEOM *pRailGeom;
    V3 vP1;
    V3 vP2;
    V3 vP3;
    V3 vColiPt;

    SRailInfo() : pRailGeom(0) {
        vreset(vP1);
        vreset(vP2);
        vreset(vP3);
        vreset(vColiPt);
    }
};

struct SPlayerActionState {
    bool m_bChangingClothes;
    bool m_bChangingClothesAllowed;
    bool m_bSneaking;
    bool m_bStrangulating;
    bool m_bInjecting;
    bool m_bPunching;
    bool m_bPushing;
    bool m_bClimbingHatch;
    float m_fInjectingTime;
    bool m_bLockPicking;
    unsigned char unknown_fe9[0x3];
};

typedef char check_splayeractionstate_size[sizeof(SPlayerActionState) == 0x10 ? 1 : -1];

struct SMovementLast {
    bool m_bIsInMotion;
    bool m_bIsWalking;
    bool m_bIsRunning;
    bool m_bIsCrouching;
    bool m_bIsSneaking;
    bool m_bIsCrouchSneaking;
    bool m_bIsOnLadder;
    bool m_bIsOnDrainPipe;
    bool m_bIsOnGuide;
};

struct SForceFlags {
    bool m_bForceCrouch;
    bool m_bDragPosForced;
};

#include "engine/geomsbase/zgeomvalidator.h"

struct SNearEnemy {
    ZHM3Actor *m_pActor;
    float m_fDistance;
    float m_fAngle;
    bool m_bVisibleOnScreen;
};

typedef ZStackArrayInsert<5, SNearEnemy, float> ZStackArrayNearEnemiesList;

enum eHideStuffState {
    eHideNone = 0,
    eHideFront = 1,
    eHideBehind = 2,
    eHideSide = 3
};

class ZHitman3 : public ZPlayer, public ZHM3InputControl, public ZHM3MovementControl, public ZHM3WeaponsControl, public ZHM3Inventory, public ZHM3ActionControl {
public:
    enum ESoundType {
        ePain = 0,
        eDie = 1,
        eStealTape = 2
    };

    ZHitman3(const char *Name, ZBaseGeom *pBaseGeom);
    void GiveHealth(float fAmount, bool bAdrenaline);
    void UpdateAdrenaline();
    void OnReleaseItemFromHands(ZItem *pItem);
    void ArmBomb(ZHM3ItemBomb *pBomb);
    void StartActionPlaceBomb(ZGEOM *pAnimDestGeom, ZGEOM *pRigGeom, ZItem *pItem,
        Animation::Header *pAnim, int iCallBackFrame, bool bPickupable, bool bMirror);
    void AbortDeathSequence();
    bool IsStrangulating() const { return m_ActionState.m_bStrangulating; }
    bool IsChangingClothes() const { return m_ActionState.m_bChangingClothes; }
    bool IsInjecting() const { return m_ActionState.m_bInjecting || m_ActionState.m_fInjectingTime > 0.0f; }
    void SetPunching(bool bIs) { m_ActionState.m_bPunching = bIs; }
    void SetPushing(bool bIs) { m_ActionState.m_bPushing = bIs; }
    void SetClimbingHatch(bool bIs) { m_ActionState.m_bClimbingHatch = bIs; }
    void SetForcedMatPos(float *m0, float *v0) {
        m_bMatPosForced = true;
        mcpy(m_mForceMat, m0);
        v3copy(m_vForcePos, v0);
    }
    void SetInjecting(bool bIs) {
        m_ActionState.m_fInjectingTime = 0.0f;
        m_ActionState.m_bInjecting = bIs;
    }
    ZGEOM *GetChuteColiGeom() const { return m_pChuteColiGeom; }
    REF GetDragTarget() const { return m_rDragTarget; }
    void SetCurrentVictim(ZHM3Actor *pActor) { m_pCurrentVictim = pActor; }
    bool StopInjecting() {
        m_ActionState.m_bInjecting = false;
        m_ActionState.m_fInjectingTime = 0.0f;
        OnFirstPersonModeForceThirdPersonModeLeave();
        return true;
    }
    virtual ~ZHitman3();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void LocalStateIK();
    virtual bool GetAttachedGeomMatPos(const ZBaseGeom *pBaseGeom, float *m0, float *p0) const;
    virtual bool ChangeMesh(ZGROUP *pNewMeshGroup);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    virtual float GetElevatorDeltaY() const;
    virtual bool WantBloodOnHit() const;
    virtual void CalcAnimRemapNames();
    virtual void EnableControls();
    virtual int IKCallBackToId(ZIKCALLBACK cb);
    virtual ZIKCALLBACK IKCallBackFromId(int id);
    virtual void CreateActionDispatcher();
    virtual bool RunLnkAction(ZLnkAction *pAction);
    virtual ZLnkAction *CreateLnkAction(uint32 lActionId);
    virtual bool CanOperateObject(ZAction *pAction, M33 *m0, V3 *p0, bool bUseValues);
    virtual void OperateObject(ZAction *pAction);
    virtual void GetVisionPos(float *vPos) const;
    virtual HANDSPICKUP ControlPickup(ZItem *pPickupItem);
    virtual void ControlUseOneAlone(REF rUseItem);
    virtual void ControlDrop(ZItem *pUseItem);
    virtual Animation::Header *GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags);
    virtual void RemoveAimTarget(V1 fTime, ZIKCALLBACK CallBack);
    virtual void Reload(ZItem *pItem);
    virtual REF AttachRHandItem(REF rItem);
    virtual REF AttachLHandItem(REF rItem);
    virtual int32 GetAmmoFor(ZItemWeapon *pWeapon);
    virtual void SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo);
    virtual SREF PlayFootStep(EFootSide eSide);
    virtual float GetCombatStrength();
    virtual void DragBody(ZGEOM *pDragTarget);
    virtual void CallBackAimInPosition();
    virtual void SetGroupPos(const float *Mat, const float *Pos);
    virtual void CalcBonesFromMotion(const float *mFrom, const float *vFrom, const float *mTo, const float *vTo);
    virtual void ControlBody();
    virtual void MovementControl(float *mFrom, float *vFrom, float *mTo, float *vTo);
    virtual bool IsValidEnemy(ZGEOM *pEnemy);
    virtual void CreateMovements();
    virtual ZMovementBase *CreateMovementBaseMove();
    virtual ZMovementBase *CreateMovementGuide();
    virtual void GetCameraOrientation(float *m, float *p);
    virtual bool GetHideInThisView() const;
    virtual bool Die(bool bStartDeathSequence, bool bForceRagdoll);
    virtual Animation::ActiveAnimation *ActivateAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed);
    virtual void GetAnims();
    virtual void GetItemAssignedUBAnim(ZItem *pItem, Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc);
    virtual void StoreUBHoldAnims();
    virtual void MapUBHoldAnimsToIdx();
    virtual void DisableControls(char iExcept);
    virtual ZAction *GetNearestActionObject();
    virtual bool IsInCutsequence();
    virtual bool DetachItemFromRightHand(ZItem *pItem);
    virtual bool DetachItemFromLeftHand(ZItem *pItem);
    virtual bool DetachItemFromHitman(ZItem *pItem);
    virtual bool AttachItemToRightHand(ZItem *pItem);
    virtual bool AttachItemToLeftHand(ZItem *pItem);
    virtual bool AttachItemToHitman(ZItem *pItem);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    REF IsInElevator() const;
    void CleanupBloodTrail();
    bool IsLockpickingVision();
    bool IsInOutsideLocation() const;
    uint8 GetLODMaskOverride() const;
    bool WantViewPrimHideUnhideRequest() const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void UpdateAllDisplay();
    void AddAction(int32 lAction, REF rItem);
    void OnBoidPushing(ZLNKWHANDS *pOther);
    bool Use2Skeletons();
    bool MayUseItem(const char *szName);
    uint8 GetSortPriority();
    ZHM3ItemTemplateWeapon *DualWeaponsGetMasterWeaponTemplate(ZHM3ItemTemplateWeapon *pWeaponTemplate);
    bool IsDualWeaponsEquipped() const;
    void OnEnterCustomSecurityZone(ESecurityZone zone, ZGEOM *zone_geom);
    void OnLeaveCustomSecurityZone(ESecurityZone zone, ZGEOM *zone_geom);
    bool OnlyVerticalAim() const;
    bool IsAutoAimEnabled() const;
    void ClearKillFlags();
    void DeathSequenceActorHeadShot();
    int DontAnimateAttachers();
    void SetDontAnimateAttachers(int8 nValue) { m_DontAnimateAttachers = nValue; }
    ZHM3HmAs *GetCurrentSuit() const { return m_pCurrentSuit; }
    ZHM3HmAs *GetHMAsHM() const { return m_pHMAsHM; }
    Animation::Header *GetAnimUseSyringe(bool bQuick) const;
    Animation::Header *GetAnimUseSyringe(int eActorBodyPosition) const;
    Animation::Header *GetAnimUseSyringeOnItem(float fDistY) const;
    void GetAnimKnifeKillHeaders(Animation::Header **pAnimHero, Animation::Header **pAnimTarget, ZHM3Actor *pTarget, float *fDistance, ZHM3MovementKillTargetAnimLineup::EKillType *pKillType, int *eBloodSpurtBone, int *eBloodSpurtType);
    void ActivateTimeMultEffect(float fValue, float fTimeEaseIn, float fTimeEaseOut);
    void ActivateTimeMultEffectWithTimeCheck(float fValue, float fTimeEaseIn, float fTimeEaseOut, float fMinDeltaTime);
    void StopTimeMultEffect();
    void StopAudioEffects();
    void SetAutoAimEnabled(bool bOnOff);
    bool IsDoingItemActions();
    void UpdateActorAimOffset();
    bool IsTransTimePassed();
    bool WantViewPrimHideMirrors(uint8 lLODControl) const;
    void UpdateCurrentStatusBuffer();
    bool IsItemDropThrowable(ZItem *pItem) const;
    bool IsHideableWeapon(ZItemWeapon *pWeapon);
    bool CanActionKill(ZAction *pAction);
    void ActionChangeUsingClothbundle(ZHM3ClothBundle *pClothbundle);
    void ActionChangeUsingBody(ZHM3HmAs *pHitmanAs, ZHM3Actor *pActor);
    void OnMapEnter();
    bool HideLHItemFast();
    bool HideRHItemFast();
    bool IsCurrentLnkActionTerminated();
    void StartActionUseWeaponStorage(ZAction *pAction);
    SREF PlayHitmanSound(int32 lDefIndex);
    void UpdateHitmanSounds();
    void CalcIsCrouchingSneaking();
    ZItem *GetCombineItemInHands(ZAction *pAction) const;
    void StartActionSyringeOnItem(ZHM3ItemWeapon *pWeapon, ZHM3Item *pItem, float fDistY);
    void StartActionPoisonBottle(ZItem *pUseItem, ZGEOM *pObject);
    void StartActionPourFluidOverDevice(ZItem *pUseItem, ZGEOM *pObject);
    void StartActionStealTape(ZGEOM *pVCR);
    void StartActionUnlockDoor(ZGEOM *pDoor);
    bool StartActionPlaceItemToPos(ZGEOM *pDestGeom, ZItem *pItem, bool bPickupable);
    void StartActionPickUpBox(ZItem *pBox);
    void StartActionUseKeyCard(ZItem *pKeyCard, ZGEOM *pKeyCardReader, bool bValid);
    bool EmptyRHand(bool bUseSwap);
    bool EmptyLHand(bool bUseSwap, bool bFastEmpty);
    void EmptyHands();
    bool IsDualWeaponPickup(ZGEOM *pWeapon);
    bool IsDualWeapon(ZGEOM *pWeapon);
    bool DualWeaponsEquip(REF rUseItem, bool bDualUnequip, bool bFast);
    bool IsRighthandItem(ZItem *pItem);
    bool IsItemToolBox(ZItem *pItem);
    bool HumanShieldLockSpineToHero();
    bool IsHitmanRecognizable() const;
    void SetAccessoryGeoms(SAccessoryGeom *pAccessoryGeoms);
    bool IsOnLadder() const;
    bool IsOnDrainPipe() const;
    bool IsOnWall() const;
    bool IsOnLedge() const;
    void ControlDropBody();
    bool IsOnGuide() const;
    bool IsOnStairs() const;
    bool IsRunning() const;
    bool IsWalking() const;
    bool IsCrouching() const;
    bool IsSneaking() const;
    bool IsCrouchingMode(bool bIncludeForcedMode) const;
    bool IsSneakingMode(bool bIncludeForcedMode) const;
    bool IsCrouchSneakingMode(bool bIncludeForcedMode) const;
    bool IsRunAllowed();
    bool IsReloading();
    bool IsReloadingOnProgress();
    bool IsThereAnyPlantedBomb();
    void RemoveBombFromArmedArray(ZHM3ItemBomb *pBomb);
    void GetCurrentUBAnim(Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc);
    void GetUBAnim(Animation::Header **pAnimHeader);
    void ForceLHandItem(ZItem *pItem, bool bBruteForce);
    void ForceRHandItem(ZItem *pItem, bool bBruteForce);
    void ReadTurnInput(V3 vInput);
    void TurnTowardsPosition(const V3 &p0);
    float GetTurnSpeed();
    uint32 GetObjectVisibleFlags() const { return m_iObjectVisibleFlags[0]; }
    float GetVisionRangeMultiplier() const { return m_fVisionRangeMultiplier; }
    float GetLockPickTimeMultiplier() const { return m_fLockPickTimeMultiplier; }
    bool IsDualWeaponInBothHands();
    void OnGenericGuideEnter();
    void OnGenericGuideLeave();
    void OnClimbGuideEnter();
    void OnClimbGuideLeave();
    void OnActorBlowingHitmansCover(REF rActor);
    void OnZHM3Damage(ZHM3Damage *pDamage);
private:
    void TakeDamage(float fDamage, float *vHitLocation, float *vHitNormal, uint32 iForcedBodypart, bool bPunch);
public:
    void TakeDamageBase(float fDamage);
    void KillHitmanInCloset();
    void RegisterCombineItemInstance(EHM3ItemType eType1, EHM3ItemType eType2, ZGROUP *pGroup);
    bool IsDoorInRange(ZGEOM *pDoor, float fDistanceMult) const;
    bool IsDoorPartInRange(ZGEOM *pDoor, float fDistanceMult) const;
    ZAnimVariationHandle &GetAnimHandleFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int32 iWeaponType);
    void CombineItems(ZGEOM *pActionObject, ZItem *pItem1, ZItem *pItem2);
    void SendObjectVisibleUpdate();
    void SendCommandToSpectators(ZMSG Msg, void *pData);
    bool CanPullOutFromInventory(ZItem *pItem);
    bool IsItemThrowable(ZItem *pItem) const;
    bool IsInUnallowedZone() const;
    ESecurityZone GetCurrentZone();
    void GetSpeedModifier(float *v0);
    bool CheckActionQueueForId(uint32 iID);
#if defined(OPENBLOOD_TARGET_PS2)
    inline bool IsLockpicking();
#else
    bool IsLockpicking();
#endif
    void DeactivateDeathSequencePostFilter();
    void ActivateDeathSequencePostFilter();
    static ZMSG g_msgHitmanAboutToDie;
    void SetDeathSequencePostFilterMultiplier(float fMultiplier);
    void DualWeaponsDestroyWeapons(ZHM3ItemTemplateWeapon *pWeaponTemplate, bool bOnlyLeft);
    void DualWeaponsCreateWeapons(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon **pRight, ZHM3ItemWeapon **pLeft);
    void DualWeaponsSetAmmoForWeapon(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon *pWeapon);
    bool DualWeaponsUnEquip(bool bBruteForce);
    bool DualWeaponsUnEquipRight(ZItem *pRightHand, bool bFast);
    bool OnFirstPersonModeForceThirdPersonModeEnter();
    void OnFirstPersonModeForceThirdPersonModeLeave();
    void ChangeIntoNewClothes(ZHM3HmAs *pNewClothes, ZGEOM *pSourceGeom, bool bDressIsBloody,
        SAccessoryGeom *pAccessoryGeoms, char iNumAccessoryGeoms);
    void SetHumanShieldTarget(ZHM3Actor *pTarget);
    ZHM3MovementKillTargetAnimLineup *GetMovementKillTargetLineup() const;
    ZHM3MovementClimbWall *GetMovementClimbWall() const;
    ZHM3MovementHugWall *GetMovementHugWall() const;
    ZHM3MovementHumanShield *GetMovementHumanShield() const;
    ZHM3MovementOnTable *GetMovementOnTable() const;
    bool IsCarryingToolBox() const;
    bool IsWeaponInHands() const;
    bool IsHoldingStunGun() const;
    bool IsHoldingKnife() const;
    bool IsDoingLinkActions();
    bool IsOnMovementGuide() const;
    bool IsCarryingSuitcase(bool bCheckIsSniperSuitcase) const;
    bool IsItemSuitcase(ZItem *pItem, bool bCheckIsSniperSuitcase) const;
    ZClothTracker *GetClothTracker();
    void OnStartInspection(REF rActor);
    void OnEndInspection(REF rActor);
    bool IsKeyholeCamera() const;
    bool IsFirstPersonCamera() const;
    bool IsFirstPersonCameraAllowed() const;
    bool IsInScopeMode() const;
    bool IsInBinocularMode() const;
    bool IsMovementGuideAllowed() const;
    void ResetAllAnimBones();
    void PreDie();
    bool IsThrowingStuff() const;
    bool IsFiberwireTightened() const;
    bool IsClimbingLadderWallOrWindow() const;
    void UseItem(ZItem *pItem);
    void ForceCloseLastHitmanDoor();
    void LinkActionEnd();
    void StartActionDropWeigth(ZHM3Actor *pTarget, ZItem *pWeight);
    void StartActionPutDownBox();
    void StartActionBoxFromElevator(ZItem *pBox, ZGROUP *pElevator);
    void StartActionBoxToElevator(ZGROUP *pElevator);
    void StartActionPickUpBurgers(ZItem *pBurgers);
    void StartActionPlacePlate(ZGEOM *pGeom);
    void StartActionBreakUtilBox(ZGEOM *pUtilBox);
    void StartActionPutDownSuitcase();
    void StartActionPickupSuitcase(ZItem *pSuitcase);
    void StartActionSedateCIAAgent(ZHM3Actor *pAgent, ZItem *pSyringe);
    void StartActionReviveCIAAgent(ZHM3Actor *pAgent, ZItem *pSyringe);
    void StartActionBalconyJump(ZGEOM *pStartPoint);
    void StartActionKnockOnDoor(Animation::Header *pAnim, ZGEOM *pDoor);
    void StartActionPlayAnim(Animation::Header *pAnim, int32 nAnimFlags);
    void SlipLeftHandItem(bool bSilent);
    void SlipRightHandItem(bool bSilent);
    void StartActionPackUnpackSuitcase(ZHM3ItemContainer *pItemContainer, ZHM3ItemWeapon *pWeapon, bool bPack);
    void StartActionSuitcase(ZItem *pItem);
    void StartActionPickLock(ZGEOM *pDoor);
    void PickLockInitialize(ZGEOM *pObject);
    void UpdateDragBody();
    void StartActionUseComputer(ZGEOM *pComputer, bool bPlayFullAnim);
    void RemoveAllActions();
    void DualWeaponsFreeHands();
    bool DualWeaponsUnEquipLeft(ZItem *pLeftHand, bool bFast);
    void TransferAmmoFromPickupableWeapon(ZItem *pPickupItem, ZItem *pInventoryItem);
    ZHM3ItemAmmo *GetInventoryAmmoFor(ZHM3ItemWeapon *pWeapon);
    bool IsCloseCombatActive() const;
    void StartActionCloseCombatSword();
    void StartActionCloseCombatKnife();
    void StartActionCloseCombatHedgeCutter();
    void StartActionCloseCombatCaneSword();
    void StartActionCloseCombatPickAxe();
    void StartActionCloseCombatFireExtinguisher();
    void StartActionCloseCombatBaseballBat();
    void StartActionCloseCombatPitchfork();
    void StartActionCloseCombatShovel();
    void StartActionCloseCombatStungun();
    void StartActionCloseCombatHammer();
    void StartActionCloseCombatScrewdriver();
    void StartActionDragBody(ZHM3Actor *pActor);
    void StartActionPushActor(ZHM3Actor *pActor, bool bMayFall, int32 iDirection, bool bHumanShieldTarget);
    void StartActionHMPhoningToDiana(ZItem *pMobile);
    void ActOnAction(ZAction *pAction);
    void OnKeyholeEnter(ZGEOM *pDoor);
    void OnKeyholeLeave();
    void AddPlaceAction(int32 lAction, ZItem *pItem, ZItemContainer *pContainer);
    void AddRetrieveAction(int32 lAction, ZItem *pItem, ZItemContainer *pContainer);
    Animation::Header *GetFirstPersonAimAnim() const;
    void StartActionHideWeapon(ZItemWeapon *pWeapon);
    void StartActionOpenGas(ZMSG RelayMsg, ZHM3Actor *pTarget, ZGEOM *pGasTank, REF rSnd, bool bOpening);
    void StartActionStrangleInElevator(ZGEOM *pHatch, ZHM3Actor *pTarget);
    bool IsDropThrowItemAllowed(ZItem *pItem) const;
    bool CanOperateLidAtPoint(ZGEOM *m_pPoint);
    void SetupBloodTrail();
    bool GetMotionlessToMotionStatus() const;
    using ZHM3Inventory::GetInventoryAmmo;
    ZHM3ItemAmmo *GetInventoryAmmo(ZItemTemplateAmmo *pAmmoTemplate);
    void UpdateHumanShield();
    void UpdatePackUnpackSuitcase();
    void CalcIsCrouchingSneakingForced();
    void OnMapLeave();
    int32 GetCurrentStatusExtended() const { return m_CurrentStatusExtended; }
    void AddCurrentStatusExtended(int32 iStatus) { m_CurrentStatusExtended |= iStatus; }
    void AddCurrentStatus(int32 iStatus) { m_CurrentStatus |= iStatus; }
    ZGROUP *GetDeathSequenceIngame() const { return m_pHitmanDeathSequenceIngame; }
    bool IsDraggingBody() const {
        uint8 b = (m_CurrentStatus >> 11) & 1;
        return b;
    }
    bool IsDragging() const { return (m_CurrentStatus & PLAYER_STATUS_DraggingBody) ? true : false; }
    bool IsInCloset() const {
        uint8 b = (GetCurrentStatusExtended() >> 18) & 1;
        return b;
    }
    void OnFirstPersonModeEnter();
    void OnFirstPersonModeLeave();
    void InvalidateAttachedItems();
    void HandleTieState();
    void StartActionKill(ZAction *pAction);
    void StartActionHideBodyOnTable(ZAction *pAction);
    void StartActionHumanShieldRelease();
    void StartActionDropDeadBody(EDropBodyMode iType, REF rBody, ZGROUP *pContainer);
    int32 DualWeaponsGetAmmoForWeapon(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon *pWeapon);
    bool IsIngameMenusAllowed();
    void PickLockEnd();
    void OnPickupItem(ZItem *pItem);
    void SetIsLockpicking(bool bOnOff) { m_ActionState.m_bLockPicking = bOnOff; }
    void SetPickLockDoor(ZGEOM *pDoor) { m_pPickLockDoor = pDoor; }
    void UpdateActionControl();
    void StartActionDieSequenceIngame(bool bUseRagdoll);
    void PlaceItemToPosCallback(EActionType etype, ZGEOM *pGeom, ZItem *pItem);
    bool CanPlaceBomb(ZGEOM *pObject) const;
    bool CanPlaceItemToPos(ZGEOM *pObject) const;
    void SetIsCameraToggleAllowed(bool bOnOff) { m_bCameraToggleAllowed = bOnOff; }
    void SetVisibleToCameraUpdate(bool bOnOff) { m_bVisibleToCameraUpdate = bOnOff; }
    float GetMaxHitpoints() const { return m_fHitpointsMax; }
    void SetHitpoints(float fHitpoints) { m_fHitpoints = fHitpoints; }
    ZHM3Camera *CameraControl() const { return m_pCameraControl; }
    ZHM3Actor *GetHumanShieldTarget() const { return m_pHumanShieldTarget; }
    ZHM3Actor *GetNearestFrontEnemy() const;
    void Initialize();
    void InitializeLevelLinking();
    void ControlHands();
    void ControlActions();
    void UpdateClearance();
    HANDSPICKUP DualWeaponsPickup(ZGEOM *pGeom);
    bool DualWeaponsThrowCarryingSuitcase();
    bool DualWeaponsDropCarryingSuitcase();
    bool DualWeaponsEquipCarryingSuitcase(ZHM3ItemWeapon *pWeapon, bool bDualUnequip);
    int32 DualWeaponsUnfillMasterUpdateAmmo(ZHM3ItemWeapon *pItemMaster, ZHM3ItemWeapon *pRight, int &nAmmoRight, ZHM3ItemWeapon *pLeft, int &nAmmLeft);
    bool CanHitmanClimbHatch(ZGEOM *pHatch);
    bool CanHideBodyOnTable(ZAction *pAction) const;
    void PlayTransferWeaponAnim();
    bool CanDragBody(ZGEOM *pObject) const;
    Animation::Header *GetAnimStrangle(const char **szAnimVictim, ZHM3Actor *pTarget);
    bool IsBalconyJumpable(ZGEOM *pBJStartPos);
    bool CanUseWeaponStorage(ZAction *pAction) const;
    bool CanHitmanOperateElevatorButton(ZGEOM *pObject);
    void ActivateDeathSequence();
    void UpdateDeathSequence();
    bool IsDeathSequenceAreaGroundLevelPlane();
    void UpdateVisionRangeMultiplier();
    void StartActionUseSwitch(ZGEOM *pSwitch, EHM3Action iAction, bool bSendCommandToSwitch);
    void StartActionHumanShield(ZHM3Actor *pTarget);
    void ChangeCurrentWeaponToBloody();
    bool IsItemActionInFront(ZAction *pAction, float fAngle) const;
    bool IsItemActionInsideHMSphere(ZAction *pAction) const;
    bool IsItemActionInRange(ZAction *pAction, int iRadius) const;
    bool CanChangeClothes(ZGEOM *pObject) const;
    bool CanSyringe(ZHM3Item *pItem, float &fDistY) const;
    bool CanSyringe(ZHM3Actor *pTarget, ZHM3ItemWeapon *pWeapon) const;
    bool DressPropertyIsWeaponsAllowed();
    bool CheckCloseCombatPossible(ZHM3Actor *pActor, bool bUseChkLineColiCheck);
    bool CheckGeometryInFront(bool bBehind);
    bool CheckGeometryOnSide(bool bRight, bool bDiagonal);
    bool CanOperateKeyCardReader(ZGEOM *pKeyCardReader, ZAction *pAction) const;
    bool CanOperateSwitch(ZGEOM *pSwitch, ZAction *pAction, long iActionType) const;
    bool CanOperateLid(ZGEOM *pLid) const;
    bool CanHitmanBreakUtilBox(ZAction *pAction);
    bool CanHitmanGrabObject(const ZGEOM *pObject) const;
    bool CanHitmanStrangleInElevator(ZGEOM *pHatch);
    bool CanUnpackSniper(bool bCustom, bool bAxisAlligned);
    void StartActionFiberwireSyringe(ZHM3ItemWeapon *pWeapon, ZHM3Actor *pTarget);
    void StartActionPlaceTripwireBomb(ZItemWeapon *pBomb);
    void StartActionClimbHatch(ZGEOM *pHatch);
    void StartActionActivateRemoteBomb();
    void StartActionThrowItem(ZItem *pItem);
    void OnHideClosetEnter(ZGEOM *pDoor);
    void OnHideClosetLeave();
    void OnRoomChange(ZROOM *pRoom);
    void OnProjectileHit(SHitInfo *pHitInfo);
    void CheckDisposeGeoms();
    void UpdateBloodTrails();
    void UpdateElevatorState();
    void UpdateNearEnemiesList();
    void UpdateObjectVisibleFlags();
    bool GetUBAnimHideWeaponFromActors(ZItemWeapon *pWeapon, Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc);
    void PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    void RetrieveItemFromContainer(ZHM3ItemContainer *pItemContainer, ZItem *pItem);

    ZTimeMultEffectControl *m_pTimeMultEffectControl; // 0xafc
    ZHM3Camera *m_pCameraControl; // 0xb00
    ZHitman3AutoAim *m_pAutoAim; // 0xb04
    bool m_bAutoAimEnabled; // 0xb08
    ZHM3MovementGuideToMatPos *m_pMovementGuideToMatPos; // 0xb0c
    ZHM3MovementGuideList *m_pMovementGuideList; // 0xb10
    uint32 m_CurrentStatusExtended; // 0xb14
    uint32 m_LastStatusExtended; // 0xb18
    uint32 m_LastStatus; // 0xb1c
    bool m_bFakeScopeMode; // 0xb20
    REF m_rThis; // 0xb24
    bool bSwapBack; // 0xb28
    uint32 m_iObjectVisibleFlags[2]; // 0xb2c
    uint32 m_iLastObjectVisibleFlags[2]; // 0xb34
    bool m_bIsInWater; // 0xb3c
    float m_PelvisUpDown; // 0xb40
    float m_PelvisFrontBack; // 0xb44
    float m_PelvisLeftRight; // 0xb48
    Animation::Header *m_pAnimReloadShotgun1; // 0xb4c
    Animation::Header *m_pAnimReloadFranchi; // 0xb50
    Animation::Header *m_pAnimHolsterGunSuitcase; // 0xb54
    Animation::Header *m_pAnimPullItemRightSuitcase; // 0xb58
    Animation::Header *m_pPullItemRight; // 0xb5c
    Animation::Header *m_pAnimFirstPersonAimRifle; // 0xb60
    Animation::Header *m_pAnimFirstPersonAimGun; // 0xb64
    Animation::Header *m_pAnimFirstPersonAim2Guns; // 0xb68
    Animation::Header *m_pAnimAimAnimHumanShield; // 0xb6c
    Animation::Header *m_pAnimAimAnimHumanShieldRecoil; // 0xb70
    Animation::Header *m_pAnimUpperBodyCutThroat; // 0xb74
    Animation::Header *m_pAnimGarrot_01; // 0xb78
    Animation::Header *m_pAnimGarrot_02; // 0xb7c
    Animation::Header *m_pAnimGarrot_03; // 0xb80
    Animation::Header *m_pAnimGarrot_Costume; // 0xb84
    Animation::Header *m_pAnimStrangleQuick; // 0xb88
    Animation::Header *m_pAnimStrangleQuickHigh; // 0xb8c
    Animation::Header *m_pAnimGarrot_Chair; // 0xb90
    Animation::Header *m_pAnimDieStomac; // 0xb94
    Animation::Header *m_pAnimStabAxe; // 0xb98
    Animation::Header *m_pAnimPunchDeep; // 0xb9c
    Animation::Header *m_pAnimPunchTighten; // 0xba0
    Animation::Header *m_pAnimDisarm_Gun; // 0xba4
    Animation::Header *m_pAnimDisarm_DualGun; // 0xba8
    Animation::Header *m_pAnimDisarm_Riffle; // 0xbac
    Animation::Header *m_pAnimKnifeTighten[2]; // 0xbb0
    Animation::Header *m_pAnimKnifeHold[2]; // 0xbb8
    Animation::Header *m_pAnimKnifeHit01[2]; // 0xbc0
    Animation::Header *m_pAnimKnifeHit02[2]; // 0xbc8
    Animation::Header *m_pAnimKnifeThrowTighten; // 0xbd0
    Animation::Header *m_pAnimKnifeMiss; // 0xbd4
    Animation::Header *m_pAnimKnifeKill01; // 0xbd8
    Animation::Header *m_pAnimKnifeKill02; // 0xbdc
    Animation::Header *m_pAnimKnifeKill03; // 0xbe0
    Animation::Header *m_pAnimKnifeKillCostume; // 0xbe4
    Animation::Header *m_pAnimKnifeKillSitting; // 0xbe8
    Animation::Header *m_pAnimHedgeCutterTighten[2]; // 0xbec
    Animation::Header *m_pAnimHedgeCutterHit[2]; // 0xbf4
    Animation::Header *m_pAnimHedgeCutterHold[2]; // 0xbfc
    Animation::Header *m_pAnimHedgeCutterMiss; // 0xc04
    Animation::Header *m_pAnimHedgeCutterKill; // 0xc08
    Animation::Header *m_pAnimHedgeCutterTightenBehind; // 0xc0c
    Animation::Header *m_pAnimPickAxeTighten[2]; // 0xc10
    Animation::Header *m_pAnimPickAxeHit[2]; // 0xc18
    Animation::Header *m_pAnimPickAxeHold[2]; // 0xc20
    Animation::Header *m_pAnimPickAxeKill; // 0xc28
    Animation::Header *m_pAnimFireExtinguisherTighten[2]; // 0xc2c
    Animation::Header *m_pAnimFireExtinguisherHit[2]; // 0xc34
    Animation::Header *m_pAnimFireExtinguisherHold[2]; // 0xc3c
    Animation::Header *m_pAnimFireExtinguisherKill; // 0xc44
    Animation::Header *m_pAnimHammerTighten[2]; // 0xc48
    Animation::Header *m_pAnimHammerHit[2]; // 0xc50
    Animation::Header *m_pAnimHammerHold[2]; // 0xc58
    Animation::Header *m_pAnimHammerKill; // 0xc60
    Animation::Header *m_pAnimSyringeHold[2]; // 0xc64
    Animation::Header *m_pAnimBaseballBatTighten[2]; // 0xc6c
    Animation::Header *m_pAnimBaseballBatHit[2]; // 0xc74
    Animation::Header *m_pAnimUBBaseballBatHold[2]; // 0xc7c
    Animation::Header *m_pAnimBaseballBatKill; // 0xc84
    Animation::Header *m_pAnimPitchforkTighten[2]; // 0xc88
    Animation::Header *m_pAnimPitchforkHit[2]; // 0xc90
    Animation::Header *m_pAnimPitchforkHold[2]; // 0xc98
    Animation::Header *m_pAnimPitchforkKill; // 0xca0
    Animation::Header *m_pAnimScrewdriverTighten[2]; // 0xca4
    Animation::Header *m_pAnimScrewdriverTightenBehind; // 0xcac
    Animation::Header *m_pAnimScrewdriverHit[2]; // 0xcb0
    Animation::Header *m_pAnimScrewdriverHold[2]; // 0xcb8
    Animation::Header *m_pAnimScrewdriverKill; // 0xcc0
    Animation::Header *m_pAnimStungunTighten[2]; // 0xcc4
    Animation::Header *m_pAnimStungunHit[2]; // 0xccc
    Animation::Header *m_pAnimHoldStunGun[2]; // 0xcd4
    Animation::Header *m_pAnimStunGunTightenBehind; // 0xcdc
    Animation::Header *m_pAnimStungunKill; // 0xce0
    Animation::Header *m_pAnimShovelTighten[2]; // 0xce4
    Animation::Header *m_pAnimShovelHit[2]; // 0xcec
    Animation::Header *m_pAnimShovelHold[2]; // 0xcf4
    Animation::Header *m_pAnimShovelKill; // 0xcfc
    Animation::Header *m_pAnimCaneSwordTighten; // 0xd00
    Animation::Header *m_pAnimCaneSwordHit; // 0xd04
    Animation::Header *m_pAnimCaneSwordHold; // 0xd08
    Animation::Header *m_pAnimCaneSwordKill; // 0xd0c
    Animation::Header *m_pAnimDragBodyLeftHand; // 0xd10
    Animation::Header *m_pAnimStartDragBody; // 0xd14
    Animation::Header *m_pAnimPickLockStart; // 0xd18
    Animation::Header *m_pAnimPickLockStartSuitcase; // 0xd1c
    Animation::Header *m_pAnimPickLockLoop; // 0xd20
    Animation::Header *m_pAnimPickLockEnd; // 0xd24
    Animation::Header *m_pAnimPickLockEndSuitcase; // 0xd28
    Animation::Header *m_pAnimHMUnlockDoor; // 0xd2c
    Animation::Header *m_pAnimHoldSuitcase; // 0xd30
    Animation::Header *m_pAnimHoldSuitcaseReload; // 0xd34
    Animation::Header *m_pAnimHoldSuitcaseRun; // 0xd38
    Animation::Header *m_pAnimHoldSuitcaseDrainPipe; // 0xd3c
    Animation::Header *m_pAnimHoldSuitcaseCrouch; // 0xd40
    Animation::Header *m_pAnimHoldSuitcaseSneak; // 0xd44
    Animation::Header *m_pAnimStunFront; // 0xd48
    Animation::Header *m_pAnimDisarmTakeGun; // 0xd4c
    Animation::Header *m_pAnimDisarmTakeGunFast; // 0xd50
    Animation::Header *m_pAnimChangeClothes; // 0xd54
    Animation::Header *m_pAnimUpperBodyMissAxe; // 0xd58
    Animation::Header *m_pAnimUpperBodyUseClub; // 0xd5c
    Animation::Header *m_pAnimUpperBodyHitClub; // 0xd60
    Animation::Header *m_pAnimDieSequence; // 0xd64
    Animation::Header *m_pAnimUpperBodyHoldGun; // 0xd68
    Animation::Header *m_pAnimUpperBodyHold2Guns; // 0xd6c
    Animation::Header *m_pAnimUpperBodyHoldRifle; // 0xd70
    Animation::Header *m_pAnimUpperBodyHoldRifleLefthand; // 0xd74
    Animation::Header *m_pAnimUpperBodyHoldMP5; // 0xd78
    Animation::Header *m_pAnimUpperBodyHoldSMGHorizontalHandle; // 0xd7c
    Animation::Header *m_pAnimUpperBodyHoldCase; // 0xd80
    Animation::Header *m_pAnimUpperBodyUseGarrot; // 0xd84
    Animation::Header *m_pAnimUpperBodyTightenGarrot01; // 0xd88
    Animation::Header *m_pAnimUpperBodyTightenGarrotCrouch; // 0xd8c
    Animation::Header *m_pAnimUpperBodyMissGarrot; // 0xd90
    Animation::Header *m_pAnimUpperBodyHoldFN2000; // 0xd94
    Animation::Header *m_pAnim1StHoldCustomSMGNoUpgrade; // 0xd98
    Animation::Header *m_pAnim1StRecoilCustomSMGNoUpgrade; // 0xd9c
    Animation::Header *m_pAnim1StHoldCustomAssaultUpgrade; // 0xda0
    Animation::Header *m_pAnim1StRecoilCustomAssaultUpgrade; // 0xda4
    Animation::Header *m_pAnimUBStrechArmWhileAiming; // 0xda8
    Animation::Header *m_pAnim1StCHBSingleRecoilAuto; // 0xdac
    Animation::Header *m_pAnim1StCHBDualRecoilAuto; // 0xdb0
    Animation::Header *m_pAnimDisposeBody1; // 0xdb4
    Animation::Header *m_pAnimDisposeBody2; // 0xdb8
    Animation::Header *m_pAnimDisposeBodyTable; // 0xdbc
    Animation::Header *m_pAnimHideBodyInBed; // 0xdc0
    Animation::Header *m_pAnimPickupDeadBody; // 0xdc4
    Animation::Header *m_pAnimDisposeBody; // 0xdc8
    Animation::Header *m_pAnimHoldGunBehind; // 0xdcc
    Animation::Header *m_pAnimHoldGunFront; // 0xdd0
    Animation::Header *m_pAnimHoldGunSide; // 0xdd4
    Animation::Header *m_pAnimHoldKnifeBehind; // 0xdd8
    Animation::Header *m_pAnimHoldKnifeFront; // 0xddc
    Animation::Header *m_pAnimHoldKnifeSide; // 0xde0
    Animation::Header *m_pAnimTransKnifeBehindToSide; // 0xde4
    Animation::Header *m_pAnimTransKnifeFrontToSide; // 0xde8
    Animation::Header *m_pAnimUpperBodyCarryBody; // 0xdec
    Animation::Header *m_pAnimThrow; // 0xdf0
    Animation::Header *m_pAnimThrowLow; // 0xdf4
    Animation::Header *m_pAnimThrowTighten; // 0xdf8
    Animation::Header *m_pAnimThrowTightenBigRightHand; // 0xdfc
    Animation::Header *m_pAnimThrowSuitcaseTighten; // 0xe00
    Animation::Header *m_pAnimThrowSuitcase; // 0xe04
    Animation::Header *m_pAnimPush; // 0xe08
    Animation::Header *m_pAnimSuitcaseRetrieve; // 0xe0c
    Animation::Header *m_pAnimSuitcasePack; // 0xe10
    Animation::Header *m_pAnimHumanShieldGrab; // 0xe14
    Animation::Header *m_pAnimHumanShieldRelease; // 0xe18
    Animation::Header *m_pAnimHumanShieldLeftArmPose; // 0xe1c
    Animation::Header *m_pAnimPoisonActor; // 0xe20
    Animation::Header *m_pAnimPoisonActorCostume; // 0xe24
    Animation::Header *m_pAnimPoisonActorQuick; // 0xe28
    Animation::Header *m_pAnimPoisonActorChair; // 0xe2c
    Animation::Header *m_pAnimPoisonActorBed; // 0xe30
    Animation::Header *m_pAnimPoisonItemGround; // 0xe34
    Animation::Header *m_pAnimPoisonItemTable; // 0xe38
    Animation::Header *m_pAnimPoisonItem100cm; // 0xe3c
    Animation::Header *m_pAnimPoisonItem120cm; // 0xe40
    Animation::Header *m_pAnimUseKeycard; // 0xe44
    Animation::Header *m_pAnimClimbHatch; // 0xe48
    Animation::Header *m_pAnimStartStrangleInElev; // 0xe4c
    Animation::Header *m_pAnimUseSwitch; // 0xe50
    Animation::Header *m_pAnimUseFirealarm; // 0xe54
    Animation::Header *m_pAnimJumpBalcony; // 0xe58
    Animation::Header *m_pSedateCIAAgent; // 0xe5c
    Animation::Header *m_pPutDownSuitcase; // 0xe60
    Animation::Header *m_pPickupSuitcaseFront; // 0xe64
    Animation::Header *m_pPickupSuitcaseLeft; // 0xe68
    Animation::Header *m_pPickupSuitcaseRight; // 0xe6c
    Animation::Header *m_pReviveCIAAgent; // 0xe70
    Animation::Header *m_pDropWeigth; // 0xe74
    Animation::Header *m_pBreakUtilBox; // 0xe78
    Animation::Header *m_pPourFluidOnDevice; // 0xe7c
    Animation::Header *m_pPoisonBottle; // 0xe80
    Animation::Header *m_pOpenGasAnim; // 0xe84
    Animation::Header *m_pLaptopAnim; // 0xe88
    Animation::Header *m_pHMPhoning; // 0xe8c
    Animation::Header *m_pPickUpBox; // 0xe90
    Animation::Header *m_pPickUpBox75; // 0xe94
    Animation::Header *m_pPutDownBox; // 0xe98
    Animation::Header *m_pPickUpBurgers; // 0xe9c
    Animation::Header *m_pPutDownBurgers; // 0xea0
    Animation::Header *m_pBoxFromElevator; // 0xea4
    Animation::Header *m_pBoxToElevator; // 0xea8
    Animation::Header *m_pAnimTurnRight; // 0xeac
    Animation::Header *m_pAnimTurnLeft; // 0xeb0
    Animation::Header *m_pStandDoNothing; // 0xeb4
    Animation::Header *m_pTriggerBombAnim; // 0xeb8
    Animation::Header *m_pDualWeaponAimAnim; // 0xebc
    Animation::Header *m_pDualWeaponRecoilAnim; // 0xec0
    Animation::Header *m_pPackRifle; // 0xec4
    Animation::Header *m_pUnPackRifle; // 0xec8
    Animation::Header *m_pHoldCrate; // 0xecc
    Animation::Header *m_pHoldCake; // 0xed0
    Animation::Header *m_pHoldToolBox; // 0xed4
    Animation::Header *m_pHoldTray; // 0xed8
    Animation::Header *m_pHoldBottle; // 0xedc
    Animation::Header *m_pHoldGlass; // 0xee0
    Animation::Header *m_pHoldBible; // 0xee4
    Animation::Header *m_pHoldMobile; // 0xee8
    Animation::Header *m_pHoldBinoculars; // 0xeec
    Animation::Header *m_pHoldSausage; // 0xef0
    ZArray<Animation::Header *> m_UBAnimArray; // 0xef4
    ZFootPrints *m_pFootPrints; // 0xf10
    ZBloodTrails *m_pBloodTrails; // 0xf14
    ZMSG m_msgProjectileHit; // 0xf18
    ZMSG m_msgBite; // 0xf1a
    ZMSG m_msgDoorLocked; // 0xf1c
    ZMSG m_msgOperateObject; // 0xf1e
    ZMSG m_msgReloadWeapon; // 0xf20
    ZMSG m_msgCanOperateObject; // 0xf22
    ZMSG m_msgAction_GetActionList; // 0xf24
    ZMSG m_msgRequestKeyholePos; // 0xf26
    ZMSG m_msgPickLockReqeust; // 0xf28
    ZMSG m_msgGetCombineWithItemTemplate; // 0xf2a
    ZMSG m_msgCombineItems; // 0xf2c
    ZMSG m_msgRequestDeltaY; // 0xf2e
    ZMSG m_msgForceDie; // 0xf30
    ZMSG m_msgActivateObject; // 0xf32
    ZMSG m_msgGrab; // 0xf34
    ZMSG m_msgRelease; // 0xf36
    float m_fMapClosedTime; // 0xf38
    TIMETYPE m_ttDamageGraceTime; // 0xf3c
    TIMETYPE m_ttDeathCutsequenceTime; // 0xf40
    TIMETYPE m_ttCrouchSneakStartTime; // 0xf44
    TIMETYPE m_ttLastHitAnimTime; // 0xf48
    TIMETYPE m_ttLastUpdateActionControl; // 0xf4c
    float m_fTurnSpeed; // 0xf50
    float m_fHitpoints; // 0xf54
    float m_fHitpointsMax; // 0xf58
    float m_fAdrenalineHitpoints; // 0xf5c
    float m_fAdrenalineTimer; // 0xf60
    bool m_bPostInit; // 0xf64
    uint32 m_iKnifeCount; // 0xf68
    uint32 m_iStrangleCount; // 0xf6c
    float m_fFallingDamageMultiplier; // 0xf70
    float m_fLockPickTimeMultiplier; // 0xf74
    int m_iHitmanHitpoints; // 0xf78
    bool m_bAllowHeadShotsAgainstHitman; // 0xf7c
    ZHM3HmAs *m_pCurrentSuit; // 0xf80
    ZHM3HmAs *m_pHMAsHM; // 0xf84
    ZTie *m_pTie; // 0xf88
    SAccessoryGeom m_aAccessoryGeoms[3]; // 0xf8c
    int8 m_iNumAccessoryGeoms; // 0xfa4
    int8 m_iOnFirstPersonModeForceThirdPersonModeCount; // 0xfa5
    int8 m_DontAnimateAttachers; // 0xfa6
    ZGEOM *m_pGrab; // 0xfa8
    SBodyGMR m_GrabData; // 0xfac
    int32 m_BoneGrabIndex; // 0xfd0
    ZHM3Actor *m_pEscort; // 0xfd4
    bool m_bFireTargetCallBackWait; // 0xfd8
    bool m_bUseItemUBAnim; // 0xfd9
    bool m_bOneHandReloading; // 0xfda
    bool m_bReloadIng; // 0xfdb
    SPlayerActionState m_ActionState; // 0xfdc
    bool m_bNightVisionEnabled; // 0xfec
    bool m_bBinocularsEnabled; // 0xfed
    bool m_bFacingEnabled; // 0xfee
    SMovementLast m_MovementLast; // 0xfef
    SForceFlags m_ForceFlags; // 0xff8
    bool m_bLastCutsequence; // 0xffa
    bool m_bVisibleToCameraUpdate; // 0xffb
    bool m_bFirstPersonModeBones; // 0xffc
    bool m_bCameraToggleAllowed; // 0xffd
    ZHM3Actor *m_pHumanShieldTarget; // 0x1000
    ZHM3Actor *m_pCurrentVictim; // 0x1004
    ZStackArray<10, SCombineItems> m_CombineItems; // 0x1008
    ZStackArrayNearEnemiesList m_NearEnemiesList; // 0x1084
    ZHM3ItemWeapon *m_pDualWeaponsPickupItem; // 0x10ec
    ZStackArrayDualWeaponsTemplateList m_DualWeaponsTemplateList; // 0x10f0
    bool m_bSuitcasePackUnpackActive; // 0x11bc
    bool m_bSuitcasePackUnpackInitialPosReached; // 0x11bd
    ZHM3ItemWeapon *m_pSuitcasePackUnpackItemSniper; // 0x11c0
    ZHM3ItemContainer *m_pSuitcasePackUnpackItemSuitcase; // 0x11c4
    bool m_bPackSuitcase; // 0x11c8
    uint32 m_CurrentStatusBuffer[15]; // 0x11cc
    uint32 m_CurrentStatusExtendedBuffer[15]; // 0x1208
    ZGROUP *m_pSuitcaseUnpackSniper; // 0x1244
    ZGROUP *m_pSuitcasePackSniper; // 0x1248
    ZGROUP *m_pPackFlightCase; // 0x124c
    ZGROUP *m_pUnPackFlightCase; // 0x1250
    TIMETYPE m_ttStartBreathTime; // 0x1254
    float m_fBreathTime; // 0x1258
    bool m_bBreathIn; // 0x125c
    ZParticleEmitter *m_pBreathEmitter; // 0x1260
    bool m_bIsInOutsideLocation; // 0x1264
    ZStackArrayPlantedBombs m_PlantedBombs; // 0x1268
    ZGEOM *m_pLastPlaceBombGeom; // 0x1278
    ZItem *m_pAttachedRHandItem; // 0x127c
    ZROOM *m_pCurrentRoom; // 0x1280
    ESecurityZone m_eRoomZone; // 0x1284
    ESecurityZone m_eCustomZone; // 0x1288
    bool m_bZoneClear; // 0x128c
    bool m_bRequestZoneValidate; // 0x128d
    ZGEOM *m_pRequiredHeadwear; // 0x1290
    ZGEOM *m_pRequiredAttachedItem; // 0x1294
    ZGEOM *m_pZoneControl; // 0x1298
    ZROOM *m_pBackdropRoom; // 0x129c
    ZGEOM *m_pChuteColiGeom; // 0x12a0
    ZGEOM *m_pBedGeom; // 0x12a4
    ZGEOM *m_pCloset; // 0x12a8
    ZHM3Actor *m_pLastCloseCombatStunTarget; // 0x12ac
    Animation::Header *m_pLastUseAnims[2]; // 0x12b0
    bool m_bPlayedReverse; // 0x12b8
    bool m_bAnimSoundStartet; // 0x12b9
    V3 m_vLastValidPFPos; // 0x12bc
    bool m_bIsInValidComponent; // 0x12c8
    ZGEOM *m_pLastDoor; // 0x12cc
    V3 m_ActorAimPoint; // 0x12d0
    V3 m_ActorAimOffset; // 0x12dc
    float m_fLightMultiplier; // 0x12e8
    float m_fVisionRangeMultiplier; // 0x12ec
    ZGEOM *m_pPickLockDoor; // 0x12f0
    bool m_bBloodyDress; // 0x12f4
    bool m_bRightDualWeaponUnequipInProgress; // 0x12f5
    bool m_bLeftDualWeaponUnequipInProgress; // 0x12f6
    ZGEOM *m_pHeadWear; // 0x12f8
    ZGEOM *m_pAttachedItem; // 0x12fc
    uint32 m_lCurrentDefIndex; // 0x1300
    bool m_BloodTrailStartFlag; // 0x1304
    V3 m_BloodTrailStartPos; // 0x1308
    TIMETYPE m_LastUpdateBloodTrails; // 0x1314
    float m_NextWaitTimeBloodTrails; // 0x1318
    int m_iNumTrailsInCurrentTrail; // 0x131c
    float m_fCurrentTrailSize; // 0x1320
    REF m_rContainingElevator; // 0x1324
    ZHM3Actor *m_pElevatorStrangleTarget; // 0x1328
    bool m_bHMIsOnTopOfElevator; // 0x132c
    float m_fOldMovePoolWeight; // 0x1330
    float m_fLastEnterClosetTime; // 0x1334
    float m_fLastExitClosetTime; // 0x1338
    SRailInfo m_RailInfo; // 0x133c
    bool m_bMatPosForced; // 0x1370
    V3 m_vForcePos; // 0x1374
    M33 m_mForceMat; // 0x1380
    bool m_bDeathSequenceActive; // 0x13a4
    unsigned char unknown_13a5[0x3]; // 0x13a5
    TIMETYPE m_ttDeathSequenceStartTime; // 0x13a8
    ZGROUP *m_pHitmanDeathSequenceIngame; // 0x13ac
    float m_fDeathSequencePostFilterNrFrames; // 0x13b0
    float m_fDeathSequenceTimeMultiplier; // 0x13b4
    float m_fDeathSequenceTimeToDie; // 0x13b8
    int32 m_iDeathSequenceNrKills; // 0x13bc
    float m_fDeathSequenceNrKillsAbortSequence; // 0x13c0
    ZPostFilterAnimEvent *m_pPostFilterAnimDeathSequence; // 0x13c4
    bool m_bDiePostfilterEnabled; // 0x13c8
    SREF m_AudioEffect_Dying; // 0x13cc
    SREF m_AudioEffect_Sneaking; // 0x13d0
    bool m_bControlUseOneAloneDisabled; // 0x13d4
    bool m_bEnableControlUseOneAloneNextFrame; // 0x13d5
    ZSoundObject *m_pSoundObject_Sneaking; // 0x13d8
    V3 m_vForceDragpos; // 0x13dc
    bool m_bLandingOnLedge; // 0x13e8
    bool m_bTighteningFiberWire; // 0x13e9
    bool m_bMountingWallFromBelow; // 0x13ea
    bool m_bAutoCrouchWhenTighteningFiberWire; // 0x13eb
    float m_fLastHeadShotTime; // 0x13ec
    eHideStuffState m_eHideState; // 0x13f0
    eHideStuffState m_eHideAnimState; // 0x13f4
    float fLastTransTime; // 0x13f8
    unsigned char unknown_13fc[0x4]; // 0x13fc
};

typedef char check_zhitman3_size[(sizeof(void *) != 4 || (sizeof(ZHitman3) == 0x1400)) ? 1 : -1];

#define OPENBLOOD_ZHITMAN3_OFFSET(member) ((unsigned int)&(((ZHitman3 *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zhitman3_turn_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_vTurn) == 0x73c) ? 1 : -1];
typedef char check_zhitman3_move_speed_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_vMoveSpeed) == 0x74c) ? 1 : -1];
typedef char check_zhitman3_inventory_list_msg_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_msgGetInventoryListPtr) == 0x788) ? 1 : -1];
typedef char check_zhitman3_status_extended_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_CurrentStatusExtended) == 0xb14) ? 1 : -1];
typedef char check_zhitman3_turn_speed_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_fTurnSpeed) == 0xf50) ? 1 : -1];
typedef char check_zhitman3_escort_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_pEscort) == 0xfd4) ? 1 : -1];
typedef char check_zhitman3_human_shield_target_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_pHumanShieldTarget) == 0x1000) ? 1 : -1];
typedef char check_zhitman3_planted_bombs_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_PlantedBombs) == 0x1268) ? 1 : -1];
typedef char check_zhitman3_custom_zone_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_eCustomZone) == 0x1288) ? 1 : -1];
typedef char check_zhitman3_post_filter_offset[(OPENBLOOD_ZHITMAN3_OFFSET(m_pPostFilterAnimDeathSequence) == 0x13c4) ? 1 : -1];
#endif
#undef OPENBLOOD_ZHITMAN3_OFFSET

typedef char check_zhitman3_align[(__alignof__(ZHitman3) == 8) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zhm3inputcontrol_size[(sizeof(ZHM3InputControl) == 0x1c) ? 1 : -1];
typedef char check_zhm3movementcontrol_size[(sizeof(ZHM3MovementControl) == 0x48) ? 1 : -1];
typedef char check_zhm3weaponscontrol_size[(sizeof(ZHM3WeaponsControl) == 0x50) ? 1 : -1];
typedef char check_zhm3inventory_size[(sizeof(ZHM3Inventory) == 0xc) ? 1 : -1];
typedef char check_zhm3actioncontrol_size[(sizeof(ZHM3ActionControl) == 0x324) ? 1 : -1];
typedef char check_zhm3hmas_dressquality_offset[(((char *)&((ZHM3HmAs *)0)->m_eDressQuality - (char *)0) == 0x70) ? 1 : -1];
#endif

#endif
