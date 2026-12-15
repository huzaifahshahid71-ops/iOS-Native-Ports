#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/serializerlib/inputstreambase.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

int g_lHM3UseKeyboardAsMouse = 0;
static const char *HitmanControlDefs =
    "HMControl={ReloadWeapon=tap(kb,r);"
    "FireWeapon=hold(ms,left);"
    "FireWeapon2=|hold(ms,mb4) hold(kb,x);"
    "CrouchSneak=hold(kb,lctrl);"
    "MoveLeft=hold(kb,a);"
    "MoveRight=hold(kb,d);"
    "MoveUp=hold(kb,w);"
    "MoveDown=hold(kb,s);"
    "MoveHor=- get(MoveRight) get(MoveLeft);"
    "MoveVer=- get(MoveUp) get(MoveDown);"
    "TurnHor=rel(mouse,x);"
    "TurnVer=rel(mouse,y);"
    "Stick1h=ana(gc,leftx);"
    "Stick1v=ana(gc,lefty);"
    "Stick2h=ana(gc,rightx);"
    "Stick2v=ana(gc,righty);"
    "UseAction=fasttap(kb,e);"
    "LeanOutLeftShoot=clickhold(kb,z);"
    "LeanOutRightShoot=clickhold(kb,c);"
    "LeanOutLeft=& hold(kb,z) ! get(LeanOutLeftShoot);"
    "LeanOutRight=& hold(kb,c) ! get(LeanOutRightShoot);"
    "CancelExit=tap(mouse,right);"
    "MovementIncrease=tap(mouse,wheelup);"
    "MovementDecrease=tap(mouse,wheeldown);"
    "DropItem=fasttap(kb,g);"
    "ThrowItem=holddown(kb,g);"
    "PickupItem=fasttap(kb,space);"
    "Run=hold(kb,lshift);"
    "ToggleCamera=tap(kb,f1);"
    "ToggleBinoculars=tap(kb,5);"
    "CameraZoomIn=tap(ms,wheelup);"
    "CameraZoomOut=tap(ms,wheeldown);"
    "CameraZoom=tap(kb,v);"
    "CycleInventory=tap(kb,i);"
    "BocTest=tap(kb,t);"
    "Swap=tap(kb,q);"
    "WeaponStatus=tap(kb,b);"
#if defined(OPENBLOOD_TARGET_PS2)
    // Unread debug actions; the port's weapon quick keys use 1 to 4, as the
    // PC version's map, which drops them.
    "Test1=tap(kb,1);"
    "Test2=tap(kb,2);"
    "Test3=tap(kb,3);"
    "Test4=tap(kb,4);"
#endif
    "};";
static const char *HitmanControlDefsDebug =
    "DebugAlways={};";
static Action::ZStaticBinds HitmanControlDefsBinding(HitmanControlDefs);
static Action::ZStaticBinds HitmanControlDefsDebugBinding(HitmanControlDefsDebug);
OBM_STATIC Action::ZHandle a_crouch("CrouchSneak");
static Action::ZHandle a_use("UseAction");
OBM_STATIC Action::ZHandle a_LeanOutLeftShoot("LeanOutLeftShoot");
OBM_STATIC Action::ZHandle a_LeanOutRightShoot("LeanOutRightShoot");
OBM_STATIC Action::ZHandle a_LeanOutLeft("LeanOutLeft");
OBM_STATIC Action::ZHandle a_LeanOutRight("LeanOutRight");
static Action::ZHandle a_MovementIncrease("MovementIncrease");
static Action::ZHandle a_MovementDecrease("MovementDecrease");
static Action::ZHandle a_FireWeapon("FireWeapon");
static Action::ZHandle a_FireWeapon2("FireWeapon2");
static Action::ZHandle a_ReloadWeapon("ReloadWeapon");
static Action::ZHandle a_DropBody("DropBody");
static Action::ZHandle a_CancelExit("CancelExit");
static Action::ZHandle a_DropItem("DropItem");
static Action::ZHandle a_ThrowItem("ThrowItem");
static Action::ZHandle a_PickupItem("PickupItem");
static Action::ZHandle a_UseAction("UseAction");
OBM_STATIC Action::ZHandle a_Run("Run");
static Action::ZHandle a_ToggleCamera("ToggleCamera");
static Action::ZHandle a_CameraZoomIn("CameraZoomIn");
static Action::ZHandle a_CameraZoomOut("CameraZoomOut");
static Action::ZHandle a_CameraZoom("CameraZoom");

// 0x0034af5c: ZHM3InputControl::ZHM3InputControl (180 bytes)
ZHM3InputControl::ZHM3InputControl() {
    if (g_pSysInterface->m_bUseGameController) {
        Action::instance->AddBindings("HMControl={UseGameController=true;};");
    }
    memset(&m_Movements, 0, sizeof(m_Movements));
    memset(&m_Weapons, 0, sizeof(m_Weapons));
    memset(&m_Camera, 0, sizeof(m_Camera));
    m_bActive = true;
    m_bDropBody = false;
    m_bCancelExit = false;
    m_bDropItem = false;
    m_bThrowItem = false;
    m_bPickupItem = false;
    m_bUseAction = false;
    m_fCutSeqTime = 0.0f;
    m_fThrowTime = 0.0f;
}

// 0x0034b010: ZHM3InputControl::~ZHM3InputControl (16 bytes)
ZHM3InputControl::~ZHM3InputControl() {}

// 0x0034b020: ZHM3InputControl::Update (48 bytes)
OBM_FN void ZHM3InputControl::Update() {
    UpdateCameraActions();
    UpdateBaseMovements();
    UpdateBaseActions();
}

// 0x0034b050: ZHM3InputControl::UpdateBaseMovements (44 bytes)
void ZHM3InputControl::UpdateBaseMovements() {
    if (g_pSysInterface->m_bUseGameController) {
        UpdateBaseMovementsConsole();
    } else {
        UpdateBaseMovementsPC();
    }
}

// 0x0034b07c: ZHM3InputControl::UpdateBaseMovementsPC (348 bytes)
void ZHM3InputControl::UpdateBaseMovementsPC() {
    m_Movements.m_bLeanLeftShoot = a_LeanOutLeftShoot.Digital();
    m_Movements.m_bLeanRightShoot = a_LeanOutRightShoot.Digital();
    m_Movements.m_bLeanLeft = a_LeanOutLeft.Digital();
    m_Movements.m_bLeanRight = a_LeanOutRight.Digital();
    m_Movements.m_bCrouchSneak = a_crouch.Digital();
    m_Movements.m_bRun = a_Run.Digital();
    m_Movements.m_bMovementIncrease = a_MovementIncrease.Digital();
    m_Movements.m_bMovementDecrease = a_MovementDecrease.Digital();
}

// 0x0034b1d8: ZHM3InputControl::UpdateBaseMovementsConsole (244 bytes)
OBM_FN void ZHM3InputControl::UpdateBaseMovementsConsole() {
    m_Movements.m_bLeanLeftShoot = a_LeanOutLeftShoot.Digital();
    m_Movements.m_bLeanRightShoot = a_LeanOutRightShoot.Digital();
    m_Movements.m_bLeanLeft = a_LeanOutLeft.Digital();
    m_Movements.m_bLeanRight = a_LeanOutRight.Digital();
    m_Movements.m_bCrouchSneak = a_crouch.Digital();
    m_Movements.m_bMovementIncrease = false;
    m_Movements.m_bMovementDecrease = false;
}

// 0x0034b2cc: ZHM3InputControl::UpdateBaseActions (652 bytes)
void ZHM3InputControl::UpdateBaseActions() {
    bool bThrow = m_bThrowItem;
    m_Weapons.m_bFire = a_FireWeapon.Digital();
    m_Weapons.m_bFire2 = a_FireWeapon2.Digital();
    m_Weapons.m_bReload = a_ReloadWeapon.Digital();
    m_bDropBody = a_DropBody.Digital();
    m_bCancelExit = a_CancelExit.Digital();
    m_bDropItem = a_DropItem.Digital();
    m_bThrowItem = a_ThrowItem.Digital();
    m_bPickupItem = a_PickupItem.Digital();
    m_bUseAction = a_UseAction.Digital();
    if (g_pSysInterface->m_bUseGameController) {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman) {
            if (pHitman->IsInCutsequence()) {
                m_fCutSeqTime = g_pSysInterface->FrameTime;
            }
            if (m_fCutSeqTime != 0.0f && g_pSysInterface->FrameTime < m_fCutSeqTime + 0.5f) {
                m_bDropBody = false;
                m_bDropItem = false;
            } else {
                m_fCutSeqTime = 0;
            }
        }
        if (!m_bThrowItem) {
            m_fThrowTime = 0;
        } else if (!bThrow && m_fThrowTime == 0.0f) {
            m_bThrowItem = false;
            m_fThrowTime = g_pSysInterface->FrameTime;
        } else if (m_fThrowTime != 0.0f && m_bThrowItem && g_pSysInterface->FrameTime > m_fThrowTime + 0.5f) {
            m_bThrowItem = true;
        } else {
            m_bThrowItem = false;
        }
    }
}

// 0x0034b558: ZHM3InputControl::UpdateCameraActions (96 bytes)
void ZHM3InputControl::UpdateCameraActions() {
    m_Camera.m_bToggleCamera = a_ToggleCamera.Digital();
    m_Camera.m_bCameraZoomIn = a_CameraZoomIn.Digital();
    m_Camera.m_bCameraZoomOut = a_CameraZoomOut.Digital();
    m_Camera.m_bCameraZoom = a_CameraZoom.Digital();
}

// 0x0034b5b8: ZHM3InputControl::LoadObject (128 bytes)
void ZHM3InputControl::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        stream.Exchange("m_bActive", m_bActive);
        stream.Exchange("m_fCutSeqTime", m_fCutSeqTime);
    }
}

// 0x0034b638: ZHM3InputControl::SaveObject (168 bytes)
void ZHM3InputControl::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        bool &bActive = m_bActive;
        stream.Exchange(stream.GetToken("m_bActive"), bActive);
        float &fCutSeqTime = m_fCutSeqTime;
        stream.Exchange(stream.GetToken("m_fCutSeqTime"), fCutSeqTime);
    }
}

// 0x0034b6e0: __static_initialization_and_destruction_0 (1808 bytes)

// 0x0034bdf0: global constructors keyed to g_lHM3UseKeyboardAsMouse (28 bytes)

// 0x0034be0c: global destructors keyed to g_lHM3UseKeyboardAsMouse (28 bytes)
