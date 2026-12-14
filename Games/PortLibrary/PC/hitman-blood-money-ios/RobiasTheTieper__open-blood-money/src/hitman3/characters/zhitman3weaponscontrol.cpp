#include "engine/geomsextend/zlnkwhandsactions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/zhitman3autoaim.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/serializerlib/inputstreambase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/gui/osd.h"
#include "engine/system/sysinput.h"
#include "engine/globals/globals.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/replaceable.h"

// 0x00365a54: ZHM3WeaponsControl::ZHM3WeaponsControl (332 bytes)
ZHM3WeaponsControl::ZHM3WeaponsControl() : m_ttLastAttackTime(0), m_bFireLock(false), m_bFireTargetCallBackWait(false) {
    m_ttLastAttackTime = 0;
    m_fTargetDistance = 0;
    m_pAimLastTarget = 0;
    m_bDualActionEnabled = false;
    m_bDualActionAutoEnabled = false;
    m_bReloadWeapon = false;
    m_bFireWeapon = false;
    m_bFireWeapon2 = false;
    m_bLastFireWeapon = false;
    m_bFireWeaponTap = false;
    m_bFireWeaponRelease = false;
    m_bReloadCausedByEmptyWeapon = false;
    m_bHumanShieldAimModeActive = false;
    m_bEnableWeaponUse = true;
    m_msgGetInventoryListPtr = g_pEngineData->RegisterZMsg("MSG_GETINVENTORYLISTPTR", 0, 0, 0);
    m_pSegAimColi = new ZHM3SegmentedLineColi;
    m_pSegAimColi->m_bWorkColiDynamic = true;
    m_pSegAimColi->m_bWorkColiStatic = true;
    m_pSegAimColi->m_bAlternateDynamicStatic = false;
}

static const float AIM_COLI_END_OFFSET = 10000.0f;
static const float AIM_TIME_AT_POS = 0.3f;
static const float AIM_TIME_DEFAULT = 0.1f;
static const float AIM_TIME_SNIPER = 1.5f;
static const float AIM_TIME_HUMAN_SHIELD = 0.5f;

// 0x00365ba0: ZHM3WeaponsControl::~ZHM3WeaponsControl (56 bytes)
ZHM3WeaponsControl::~ZHM3WeaponsControl() {
    if (m_pSegAimColi) {
        delete m_pSegAimColi;
    }
}

// 0x00365bd8: ZHM3WeaponsControl::Init (20 bytes)
void ZHM3WeaponsControl::Init() {
    m_pHitman = GetHM3GameData()->GetHitman();
}

// 0x00365bec: ZHM3WeaponsControl::ControlWeaponUse (820 bytes)
void ZHM3WeaponsControl::ControlWeaponUse() {
    if (!m_bEnableWeaponUse) {
        m_bReloadWeapon = false;
        m_bFireWeapon = false;
        m_bFireWeapon2 = false;
        m_bLastFireWeapon = false;
        m_bFireWeaponTap = false;
        m_bFireWeaponRelease = false;
        return;
    }
    m_bLastFireWeapon = m_bFireWeapon;
    m_bLastFireWeapon2 = m_bFireWeapon2;
    m_bFireWeapon = m_pHitman->IsWeaponsFire();
    m_bFireWeapon2 = m_pHitman->IsWeaponsFire2();
    if (!m_bLastFireWeapon && m_bFireWeapon) {
        m_bFireWeaponTap = true;
    } else {
        m_bFireWeaponTap = false;
    }
    if (!m_bLastFireWeapon2 && m_bFireWeapon2) {
        m_bFireWeapon2Tap = true;
    } else {
        m_bFireWeapon2Tap = false;
    }
    if (m_bLastFireWeapon && !m_bFireWeapon) {
        m_bFireWeaponRelease = true;
    } else {
        m_bFireWeaponRelease = false;
    }
    if (m_bLastFireWeapon2 && !m_bFireWeapon2) {
        m_bFireWeapon2Release = true;
    } else {
        m_bFireWeapon2Release = false;
    }
    if (!IsReloadAllowed()) {
        return;
    }
    if (!m_pHitman->IsWeaponsReload()) {
        return;
    }
    ZItemWeapon *pRight = m_pHitman->GetRHandWeapon();
    if (!pRight) {
        return;
    }
    if (pRight->GetProjectilesInMagazine() >= pRight->GetProjectilesPerMagazine()) {
        return;
    }
    m_pHitman->GetLHandWeapon();
    if (pRight->GetWeaponTemplate()->CanHaveMagazines()) {
        CheckReloadWeapon(pRight, true);
    }
}

// 0x00365f20: ZHM3WeaponsControl::WeaponRoundFire (376 bytes)
OBM_FN void ZHM3WeaponsControl::WeaponRoundFire(ZHM3ItemWeapon *pWeapon) {
    if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera) {
        m_pHitman->m_pCameraControl->BumpPerturbationValue(2.0f);
        if (m_pHitman->m_pCameraControl->GetCurrentCamera() && !static_cast<ZHM3CameraScope *>(m_pHitman->m_pCameraControl->GetCurrentCamera())->IsUsingCenterCamera()) {
            m_pHitman->m_pCameraControl->BumpOverlayFire();
        }
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->IncShotCount(pWeapon);
    }
    m_pHitman->FireShotNotify();
    switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
    case WT_REVOLVER:
        SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
            ->StartHaptic(HE_FIRESHOT_REVOLVER, 0.0f, 1.0f, false);
        break;
    case WT_PUMPGUN:
    case WT_SHOTGUN:
        SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
            ->StartHaptic(HE_FIRESHOT_PUMPGUN, 0.0f, 1.0f, false);
        break;
    default:
        SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
            ->StartHaptic(HE_FIRESHOT, 0.0f, 1.0f, false);
        break;
    }
}

// 0x00366098: ZHM3WeaponsControl::ResetFireWeapon (268 bytes)
void ZHM3WeaponsControl::ResetFireWeapon() {
    ZItemWeapon *pRHandWeapon = m_pHitman->GetRHandWeapon();
    ZItemWeapon *pLHandWeapon = m_pHitman->GetLHandWeapon();
    if (pRHandWeapon && pRHandWeapon->GetState() == IS_ACTIVATE) {
        pRHandWeapon->SetState(IS_NORMAL, 0);
    }
    if (pLHandWeapon && pLHandWeapon->GetState() == IS_ACTIVATE) {
        pLHandWeapon->SetState(IS_NORMAL, 0);
    }
    m_bLastFireWeapon = false;
    m_bFireWeapon = false;
    m_bFireWeaponTap = false;
    m_bFireWeaponRelease = true;
}

// 0x003661a4: ZHM3WeaponsControl::IsFiringWeapon (88 bytes)
bool ZHM3WeaponsControl::IsFiringWeapon() const {
    if (m_pHitman->GetRHandWeapon() && m_bFireWeapon) {
        return true;
    }
    return false;
}

// 0x003661fc: ZHM3WeaponsControl::ControlWeapon (2472 bytes)
void ZHM3WeaponsControl::ControlWeapon() {
    ZItem *pItem = Hitman()->GetRHandItem();
    ZHM3ItemWeapon *pWeaponSecondary;
    ZItemTemplate *pItemTemplate;
    if (!IsMovementGuideWeaponHandlingAllowed() || !IsHitmanStatusWeaponHandlingAllowed()) {
        if (Hitman()->m_AimTarget.IsEnabled()) {
            Hitman()->RemoveAimTarget(0.0f, 0);
        }
        if (pItem && IsGeomType<ZItemWeapon>(pItem) && pItem->GetState() == IS_ACTIVATE) {
            pItem->SetState(IS_NORMAL, 0);
        }
        if (GetHM3GameData()->GetOSD()) {
            GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_NONE, 0xffffff);
        }
        return;
    }
    if (!pItem || !IsGeomType<ZItemWeapon>(pItem)) {
        ControlUnarmedCombat(eHM3NoType);
        return;
    }
    {
        EHM3ItemType ItemType = ZHM3ItemTool::GetHM3Type(pItem);
        bool bCanFire = static_cast<ZItemWeapon *>(pItem)->GetWeaponTemplate()->CanFireProjectiles();
        bool bTotalEmpty = false;
        if (bCanFire && GetNumberOfAmmoClips(static_cast<ZItemWeapon *>(pItem)) == 0) {
            bTotalEmpty = static_cast<ZItemWeapon *>(pItem)->GetProjectilesInMagazine() == 0;
        }
        bool bSpecCloseCombat = false;
        if (ItemType == eHM3RemoteBomb || ItemType == eHM3CC_FiberWire_01 || ItemType == eHM3CC_Syringe_Poison_01 || ItemType == eHM3CC_Syringe_Anastetic_01 || (ItemType == eHM3RemoteControl && !Hitman()->IsThereAnyPlantedBomb())) {
            bSpecCloseCombat = true;
        }
        if ((bCanFire && bTotalEmpty) || bSpecCloseCombat) {
            bool bRet = ControlUnarmedCombat(ItemType);
            if (bSpecCloseCombat) {
                if (bRet) {
                    return;
                }
            } else if (bRet) {
                if (Hitman()->m_AimTarget.IsEnabled()) {
                    Hitman()->RemoveAimTarget(0.0f, 0);
                }
                m_ttLastAttackTime = 0;
                return;
            }
        }
    }
    Hitman()->GetRHandItem();
    pItemTemplate = pItem->GetItemTemplate();
    if (IsGeomType<ZHM3ItemTemplate>(pItemTemplate) && ControlSpecialItems(static_cast<ZHM3Item *>(pItem), static_cast<ZHM3ItemTemplate *>(pItemTemplate))) {
        return;
    }
    if (!IsGeomType<ZHM3ItemWeapon>(pItem)) {
        return;
    }
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pItem);
    ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pItemTemplate);
    if (ControlSpecialWeapons(pWeapon, pWeaponTemplate)) {
        return;
    }
    pWeaponSecondary = static_cast<ZHM3ItemWeapon *>(Hitman()->GetLHandWeapon());
    if (IsReloadAllowed() && pWeapon && pWeaponTemplate && pWeaponTemplate->CanHaveMagazines() && pWeaponTemplate->CanFireProjectiles()) {
        CheckReloadWeapon(pWeapon, false);
        m_bReloadWeapon = false;
    }
    if (!Hitman()->CurrentLnkActionId()) {
        if (pWeapon) {
            EHM3ItemType weaponType = ZHM3ItemTool::GetHM3Type(pWeapon);
            bool bNoOsd = false;
            bool bNoLaser = false;
            if (Hitman()->IsAiming() && !IsAimPossible()) {
                bNoOsd = true;
                bNoLaser = true;
            }
            if (IsGeomType<ZHM3ItemWeaponCustom>(pWeapon)) {
                ZHM3ItemTemplateWeapon *pCustomTemplate = pWeapon->GetHM3WeaponTemplate();
                if (!bNoOsd && pCustomTemplate->GetLaserIndicator() && !Hitman()->IsInScopeMode()) {
                    if (Hitman()->IsFirstPersonCamera() || Hitman()->GetHumanShieldTarget()) {
                        bNoOsd = true;
                    } else {
                        bNoOsd = Hitman()->IsAiming() != 0;
                    }
                }
                if (pCustomTemplate->GetLaserIndicator() && !Hitman()->IsInScopeMode()) {
                    REF rLaserAim = CComRead(g_pEngineData->GetSceneCom(), "rLaserAim");
                    if (rLaserAim) {
                        static_cast<ZLaserAim *>(ZGEOM::RefToPtr(rLaserAim))->bNoLaser = bNoLaser;
                    }
                }
            }
            if (GetHM3GameData()->GetOSD() && !Hitman()->IsDoingLinkActions()) {
                if (bNoOsd) {
                    GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_NONE, 0xffffff);
                } else if (Hitman()->IsAutoAimEnabled() && Hitman()->m_pAutoAim->GetAimTarget()) {
                    if (weaponType == eHM3CustomSG || weaponType == eHM3Rifle_Remington_01) {
                        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_LESSACCURATE_RED, 0xffffff);
                    } else {
                        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_RED, 0xffffff);
                    }
                } else {
                    if (weaponType == eHM3CustomSG || weaponType == eHM3Rifle_Remington_01) {
                        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_LESSACCURATE_WHITE, 0xffffff);
                    } else {
                        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_WHITE, 0xffffff);
                    }
                }
            }
            if (m_bFireWeapon) {
                UseWeapon(pWeapon);
            } else if (pWeaponTemplate->CanFireProjectiles()) {
                if (m_ttLastAttackTime > 0) {
                    if (pWeapon->GetState() == IS_ACTIVATE) {
                        pWeapon->SetState(IS_NORMAL, 0);
                    }
                    if (pWeaponSecondary && pWeaponSecondary->GetState() == IS_ACTIVATE) {
                        pWeaponSecondary->SetState(IS_NORMAL, 0);
                    }
                    if (!Hitman()->GetHumanShieldTarget() || GetHumanShieldAimModeActive()) {
                        if (m_ttLastAttackTime + 1 > g_pSysInterface->FrameTime) {
                            SetFireAimPos();
                        } else {
                            if (Hitman()->m_AimTarget.IsEnabled()) {
                                Hitman()->RemoveAimTarget(0.0f, 0);
                            }
                            m_ttLastAttackTime = 0;
                        }
                    } else if (Hitman()->m_AimTarget.IsEnabled()) {
                        Hitman()->RemoveAimTarget(0.0f, 0);
                    }
                } else if (Hitman()->IsFirstPersonCamera() || GetHumanShieldAimModeActive()) {
                    if (!Hitman()->CurrentLnkActionId()) {
                        if (pWeapon->GetState() == IS_ACTIVATE) {
                            pWeapon->SetState(IS_NORMAL, 0);
                        }
                        if (pWeaponSecondary && pWeaponSecondary->GetState() == IS_ACTIVATE) {
                            pWeaponSecondary->SetState(IS_NORMAL, 0);
                        }
                        SetFireAimPos();
                    }
                } else if (Hitman()->GetHumanShieldTarget()) {
                    V1 fTime = 0.0f;
                    if (Hitman()->m_AimTarget.IsEnabled()) {
                        Hitman()->RemoveAimTarget(fTime, 0);
                    }
                }
            } else if (Hitman()->m_AimTarget.IsEnabled()) {
                Hitman()->RemoveAimTarget(0.0f, 0);
            }
        }
        if (m_ttLastAttackTime + 3 < g_pSysInterface->FrameTime && m_bFireTargetCallBackWait) {
            m_bFireTargetCallBackWait = false;
        }
        if (m_bFireWeapon2Tap && !g_pSysInterface->m_bUseGameController && pWeaponTemplate->HasSniperMode()) {
            ToggleSniperMode(pWeaponTemplate);
        }
    } else if (Hitman()->m_AimTarget.IsEnabled()) {
        Hitman()->RemoveAimTarget(0.0f, 0);
    }
    if (pWeapon) {
        UpdateWeaponInfo(pWeapon);
    }
}

// 0x00366ba4: ZHM3WeaponsControl::SwitchToSniperMode (284 bytes)
void ZHM3WeaponsControl::SwitchToSniperMode(ZHM3ItemTemplateWeapon *pWeaponTemplate) {
    pWeaponTemplate->GetSoundDef().PlaySound(ZHM3ItemTemplateWeapon::eZoomIn);
    if (m_pHitman->IsDragging()) {
        m_pHitman->DragBody(0);
    }
    if (IsFiringWeapon()) {
        ResetFireWeapon();
    }
    m_pHitman->m_pCameraControl->PushCameraMode(ZHM3Camera::eSniperScopeCamera);
    if (m_pHitman->IsDualWeaponsEquipped() || ZHM3ItemTool::GetHM3Type(m_pHitman->GetRHandWeapon()) == eHM3CustomHardballer) {
        if (m_pHitman->IsDualWeaponInBothHands()) {
            m_pHitman->DualWeaponsUnEquipLeft(m_pHitman->GetLHandWeapon(), true);
        }
    } else {
        m_pHitman->EmptyLHand(false, true);
    }
}

// 0x00366cc0: ZHM3WeaponsControl::ToggleSniperMode (184 bytes)
void ZHM3WeaponsControl::ToggleSniperMode(ZHM3ItemTemplateWeapon *pWeaponTemplate) {
    if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::eSniperScopeCamera) {
        if (m_pHitman->GetActiveMovementType() == MC_BASEMOVE) {
            SwitchToSniperMode(pWeaponTemplate);
        }
    } else {
        if (IsFiringWeapon()) {
            ResetFireWeapon();
        }
        m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    }
}

// 0x00366d78: ZHM3WeaponsControl::ToggleSniperModeGC (188 bytes)
void ZHM3WeaponsControl::ToggleSniperModeGC(ZHM3ItemTemplateWeapon *pWeaponTemplate) {
    ZHM3Camera::ECameraMode eCameraMode = m_pHitman->m_pCameraControl->GetCurrentCameraMode();
    if (eCameraMode == ZHM3Camera::e3rdPersonCamera) {
        if (m_pHitman->IsFirstPersonCameraAllowed()) {
            m_pHitman->m_pCameraControl->SetCurrentCameraMode(ZHM3Camera::e1stPersonCamera);
        } else {
            SwitchToSniperMode(pWeaponTemplate);
        }
    } else if (eCameraMode == ZHM3Camera::e1stPersonCamera) {
        SwitchToSniperMode(pWeaponTemplate);
    } else if (eCameraMode == ZHM3Camera::eSniperScopeCamera) {
        if (IsFiringWeapon()) {
            ResetFireWeapon();
        }
        m_pHitman->m_pCameraControl->SetCurrentCameraMode(ZHM3Camera::e3rdPersonCamera);
    }
}

// 0x00366e34: ZHM3WeaponsControl::ControlSpecialItems (8 bytes)
bool ZHM3WeaponsControl::ControlSpecialItems(ZHM3Item *pItem, ZHM3ItemTemplate *pItemTemplate) {
    return false;
}

// 0x00366e3c: ZHM3WeaponsControl::ControlSpecialWeapons (4568 bytes)
bool ZHM3WeaponsControl::ControlSpecialWeapons(ZHM3ItemWeapon *pWeapon, ZHM3ItemTemplateWeapon *pWeaponTemplate) {
    if (Hitman()->IsDoingLinkActions()) {
        return false;
    }
    if (pWeaponTemplate->GetLaserIndicator() && !Hitman()->IsInScopeMode()) {
        REF rLaserAim = CComRead(g_pEngineData->GetSceneCom(), "rLaserAim");
        if (rLaserAim) {
            ZLaserAim *pLaserAim = static_cast<ZLaserAim *>(ZGEOM::RefToPtr(rLaserAim));
            bool bSecAimAdded = false;
            M33 m0;
            M33 m1;
            V3 p0;
            V3 p1;
            V3 vFrom;
            V3 vTo;
            V3 vFrom2;
            V3 vTo2;
            if (!Hitman()->IsAiming() || Hitman()->IsFirstPersonCamera()) {
                pWeapon->GetFirePosition(m0, p0);
                pWeapon->GetItemRootTM(m1, p1);
                vmmul(p0, m1);
                mmmul(m0, m1);
                vadd(p0, p1);
                v3copy(vFrom, p0);
                if (Hitman()->IsFirstPersonCamera() && Hitman()->IsDualWeaponInBothHands()) {
                    if (Hitman()->m_fRecoil > 0.0f) {
                        vaddscalar(vTo, vFrom, &m0[6], -4000.0f);
                    } else {
                        V3 vCam;
                        zmath::vset(vCam, 0.0f, 0.0f, 1.0f);
                        Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootVect(vCam);
                        vaddscalar(vTo, vFrom, vCam, 4000.0f);
                    }
                } else {
                    vaddscalar(vTo, vFrom, &m0[6], -4000.0f);
                }
                if (Hitman()->IsDualWeaponInBothHands()) {
                    ZHM3ItemWeapon *pLeftWeapon = static_cast<ZHM3ItemWeapon *>(Hitman()->GetLHandWeapon());
                    pLeftWeapon->GetFirePosition(m0, p0);
                    pLeftWeapon->GetItemRootTM(m1, p1);
                    vmmul(p0, m1);
                    mmmul(m0, m1);
                    vadd(p0, p1);
                    v3copy(vFrom2, p0);
                    if (Hitman()->IsFirstPersonCamera()) {
                        if (Hitman()->m_fRecoil > 0.0f) {
                            vaddscalar(vTo2, vFrom2, &m0[6], -4000.0f);
                        } else {
                            V3 vCam;
                            zmath::vset(vCam, 0.0f, 0.0f, 1000.0f);
                            Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vCam);
                            vsub(vCam, vCam, vFrom2);
                            vnorm(vCam);
                            vaddscalar(vTo2, vFrom2, vCam, 4000.0f);
                        }
                    } else {
                        vaddscalar(vTo2, vFrom2, &m0[6], -4000.0f);
                    }
                    bSecAimAdded = true;
                }
            } else {
                float fDy = Hitman()->m_fRecoil * 40.0f;
                if (Hitman()->IsDualWeaponInBothHands()) {
                    zmath::vset(vFrom, 0.0f, 0.0f, 0.0f);
                    zmath::vset(vFrom2, 15.0f, 0.0f, 0.0f);
                    Hitman()->GetRootPoint(vFrom);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetLocalPoint(vFrom);
                    Hitman()->GetRootPoint(vFrom2);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetLocalPoint(vFrom2);
                    vFrom[0] = vFrom[1] = vFrom2[1] = 0.0f;
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vFrom);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vFrom2);
                    zmath::vset(vTo, -fDy, fDy, 4000.0f);
                    zmath::vset(vTo2, fDy, fDy + -15.0f, 4000.0f);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vTo);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vTo2);
                    bSecAimAdded = true;
                } else {
                    zmath::vset(vFrom, 0.0f, 0.0f, 0.0f);
                    Hitman()->GetRootPoint(vFrom);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetLocalPoint(vFrom);
                    vFrom[0] = vFrom[1] = 0.0f;
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vFrom);
                    zmath::vset(vTo, -fDy, fDy, 4000.0f);
                    Hitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vTo);
                }
            }
            pLaserAim->AddAim(vFrom, vTo);
            if (bSecAimAdded) {
                pLaserAim->AddAim(vFrom2, vTo2);
            }
        }
    }
    EHM3ItemType eWeaponType = pWeapon->GetHM3ItemType();
    switch (eWeaponType) {
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3CC_Syringe_Laxative_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3CC_Syringe_Antidote_01:
    case eHM3FoodAphrodiciac: {
        if (m_pHitman->IsInjecting() || m_pHitman->IsDoingItemActions() || (GetHM3GameData()->GetLevelControl() && !GetHM3GameData()->GetLevelControl()->CanHitmanUseSyringe(eWeaponType))) {
            return true;
        }
        GetHM3GameData()->GetOSD()->ShowCrosshair(true);
        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_WHITE, 0xffffff);
        ZGEOM *pCameraGeom = Hitman()->CameraControl()->GetCameraGeom();
        COLI coli;
        vreset(coli.lp);
        zmath::vset(coli.ln, 0.0f, 0.0f, 1000.0f);
        pCameraGeom->BaseGeom()->GetRootPointVect(coli.lp, coli.ln);
        uint32 iColiBits = Hitman()->Control() & COLIMASK_Background;
        Hitman()->BaseGeom()->SetControl(0, iColiBits);
        bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true);
        Hitman()->BaseGeom()->SetControl(iColiBits, 0);
        if (!bColi) {
            return true;
        }
        ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
        ZBaseGeom *pBaseTarget = pGeom->BaseGeom();
        while (pBaseTarget && pBaseTarget->GetGeom() != g_pEngineData->m_pRoot) {
            if (IsGeomType<ZHM3Item>(pBaseTarget->GetGeom())) {
                ZHM3Item *pItem = static_cast<ZHM3Item *>(pBaseTarget->GetGeom());
                pItem->Name();
                float fDistY = 0.0f;
                if (pItem && CanUsePoisonOnItem(pItem, eWeaponType) && Hitman()->CanSyringe(pItem, fDistY)) {
                    GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_RED, 0xffffff);
                    if (m_bFireWeapon && !m_bFireLock) {
                        Hitman()->StartActionSyringeOnItem(pWeapon, pItem, fDistY);
                    }
                }
                return true;
            }
            if (IsGeomType<ZHM3Actor>(pBaseTarget->GetGeom())) {
                ZHM3Actor *pTarget = static_cast<ZHM3Actor *>(pBaseTarget->GetGeom());
                pTarget->Parent();
                if (pTarget != static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(Hitman()->m_rNearestFrontEnemy))) {
                    pTarget = 0;
                }
                if (pTarget && Hitman()->CanSyringe(pTarget, pWeapon) && !m_bFireLock && g_pSysInterface->FrameTime > m_ttLastAttackTime + 1) {
                    GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_RED, 0xffffff);
                    if (m_bFireWeapon) {
                        Hitman()->StartActionFiberwireSyringe(pWeapon, pTarget);
                    }
                }
                return true;
            }
            pBaseTarget = pBaseTarget->m_pParent;
        }
        return true;
    }
    case eHM3CC_FiberWire_01:
        if (m_bFireWeapon && !m_bFireLock && g_pSysInterface->FrameTime > m_ttLastAttackTime + 0.5f) {
            Hitman()->StartActionFiberwireSyringe(pWeapon, 0);
        }
        return true;
    case eHM3CloseCombatSword:
    case eHM3CloseCombatGolfclub:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatSword();
        }
        return true;
    case eHM3CC_HedgeCutter_01:
    case eHM3CC_HedgeCutter_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatHedgeCutter();
        }
        return true;
    case eHM3CC_PickAxe_01:
    case eHM3CC_PickAxe_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatPickAxe();
        }
        return true;
    case eHM3CC_FireExtinguisher_01:
    case eHM3CC_FireExtinguisher_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatFireExtinguisher();
        }
        return true;
    case eHM3CC_BaseballBat_01:
    case eHM3CC_BaseballBat_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatBaseballBat();
        }
        return true;
    case eHM3CC_PitchFork_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatPitchfork();
        }
        return true;
    case eHM3CCHammer:
    case eHM3CC_Hammer_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatHammer();
        }
        return true;
    case eHM3CCScrewdriver01:
    case eHM3CC_Screwdriver_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatScrewdriver();
        }
        return true;
    case eHM3CC_StunGun_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatStungun();
        }
        return true;
    case eHM3CCShovel:
    case eHM3CC_Shovel_Used_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatShovel();
        }
        return true;
    case eHM3CC_Sword_Cane_01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatCaneSword();
        }
        return true;
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Butterfly_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CloseCombatKnife:
    case eHM3CCKnifeStiletto01:
    case eHM3CCKnifeMeatCleaver01:
        if (m_bFireWeapon && !m_bFireLock) {
            Hitman()->StartActionCloseCombatKnife();
        }
        return true;
    case eHM3RemoteControl:
        if (m_bFireWeaponTap && !m_bFireLock && g_pSysInterface->FrameTime > m_ttLastAttackTime + 1) {
            Hitman()->StartActionActivateRemoteBomb();
        }
        return true;
    case eHM3RemoteBomb: {
        ZGEOM *pAimGeom = Hitman()->m_pSegAimColi->GetColiGeom();
        if (!pAimGeom || (pAimGeom->Control() & BASEGEOM_Dynamic) || (pAimGeom->Parent()->Control() & BASEGEOM_Dynamic)) {
            return true;
        }
        if (pAimGeom->FindEvent("MatPosAnim") || pAimGeom->FindEvent("SingleDoor") || pAimGeom->Parent()->FindEvent("MultiDoor") || pAimGeom->FindEvent("WindowNormal")) {
            return false;
        }
        V3 aimPos;
        V3 vHitmanPos;
        V3 vAimNormal;
        V3 vBombHMDir;
        V3 vlocalAimPos;
        v3copy(aimPos, Hitman()->GetAimPosition());
        Hitman()->GetIKBonePos(Hitman()->PelvisBoneIndex(), vHitmanPos);
        Hitman()->GetRootPoint(vHitmanPos);
        v3copy(vAimNormal, Hitman()->GetAimNormal());
        vsub(vBombHMDir, vHitmanPos, aimPos);
        vnorm(vBombHMDir);
        if (ZDot(vBombHMDir, vAimNormal) <= 0.0f) {
            return false;
        }
        vsub(vlocalAimPos, aimPos, vHitmanPos);
        Hitman()->GetLocalVect(vlocalAimPos);
        vnorm(vlocalAimPos);
        bool bTargetInRange = vdist(vHitmanPos, aimPos) < 100.0f && vlocalAimPos[2] < -0.707f && vlocalAimPos[1] < 0.5f;
        if (GetHM3GameData()->GetOSD()) {
            if (bTargetInRange) {
                GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_RED, 0xffffff);
            } else {
                GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_ACCURATE_WHITE, 0xffffff);
            }
        }
        if (m_bFireWeaponTap && bTargetInRange) {
            Hitman()->StartActionPlaceTripwireBomb(pWeapon);
        }
        return true;
    }
    }
    return false;
}

// 0x00368014: ZHM3WeaponsControl::CanUsePoisonOnItem (208 bytes)
bool ZHM3WeaponsControl::CanUsePoisonOnItem(ZHM3Item *pItem, EHM3ItemType eWeaponType) {
    bool aphrodiciacInfected = false;
    bool anasteticInfected = false;
    bool poisonInfected = false;
    pItem->GetPropertyAphrodiciacInfected(aphrodiciacInfected);
    pItem->GetPropertyAnasteticInfected(anasteticInfected);
    pItem->GetPropertyPoisonInfected(poisonInfected);
    switch (eWeaponType) {
    case eHM3CC_Syringe_Anastetic_01:
        if (anasteticInfected || poisonInfected) {
            return false;
        }
        return true;
    case eHM3CC_Syringe_HeartAttack_01:
        return true;
    case eHM3CC_Syringe_Poison_01:
        return poisonInfected == 0;
    case eHM3FoodAphrodiciac:
        if (aphrodiciacInfected || anasteticInfected || poisonInfected) {
            return false;
        }
        return true;
    default:
        return false;
    }
}

// 0x003680e4: ZHM3WeaponsControl::GetPushCheckPoints (388 bytes)
void ZHM3WeaponsControl::GetPushCheckPoints(ZHM3Actor *pActor, V3 &vStart, V3 &vEnd, int &iDirection) {
    M33 mMat;
    mreset(mMat);
    float fDistance = 190.0f;
    float fSideDistance = 160.0f;
    pActor->GetMatPos(mMat, vStart);
    float fX = vStart[0];
    float fZ = vStart[2];
    float fY = vStart[1];
    zmath::vset(vEnd, fX, fY, fZ);
    float fAssailantAngle = pActor->GetAngleToObject(m_pHitman);
    if (ZAbs(fAssailantAngle) < 45.0f) {
        iDirection = 2;
        vEnd[2] += fDistance;
    } else if (ZAbs(fAssailantAngle) > 135.0f) {
        iDirection = 3;
        vEnd[2] -= fDistance;
    } else if (fAssailantAngle <= 135.0f && fAssailantAngle >= 45.0f) {
        iDirection = 1;
        vEnd[0] += fSideDistance;
    } else {
        iDirection = 0;
        vEnd[0] -= fSideDistance;
    }
    pActor->GetRootMatPos(mMat, vEnd);
    pActor->GetRootPoint(vStart);
    vEnd[1] += 110.0f;
    vStart[1] += 110.0f;
}

// 0x00368268: ZHM3WeaponsControl::FallCheck (392 bytes)
bool ZHM3WeaponsControl::FallCheck(ZHM3Actor *pActor, int &iDirection) {
    V3 vStart;
    V3 vEnd;
    GetPushCheckPoints(pActor, vStart, vEnd, iDirection);
    COLI coli;
    uint32 iColiBits = pActor->m_pBaseGeom->m_lControl & (COLIMASK_Background | COLIMASK_Sight);
    v3copy(coli.lp, vStart);
    vsub(coli.ln, vEnd, vStart);
    pActor->m_pBaseGeom->SetControl(0, iColiBits);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
    pActor->m_pBaseGeom->SetControl(iColiBits, 0);
    if (bColi) {
        return false;
    }
    V3 vDown;
    zmath::vset(vDown, 0.0f, -200.0f, 0.0f);
    vcopy(coli.lp, vEnd);
    vcopy(coli.ln, vDown);
    coli.t = 1.0f;
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
    return !bColi;
}

// 0x003683f0: ZHM3WeaponsControl::ControlUnarmedCombat (412 bytes)
bool ZHM3WeaponsControl::ControlUnarmedCombat(EHM3ItemType ItemType) {
    if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::e3rdPersonCamera && m_pHitman->m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::e1stPersonCamera) {
        return false;
    }
    if (m_pHitman->m_pHumanShieldTarget) {
        return false;
    }
    if (!m_bFireWeapon) {
        return false;
    }
    if (m_bFireLock) {
        return false;
    }
    if (m_pHitman->CurrentLnkActionId()) {
        return false;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_pHitman->m_rNearestFrontEnemy));
    if (pActor && pActor->m_eActorSpecies == eHuman && pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE && !pActor->IsBeingPushed() && pActor->m_eBodyPosition == ZHM3Actor::eNormal) {
        int iDirection;
        bool bWillFall = FallCheck(pActor, iDirection);
        if (ItemType == eHM3CC_FiberWire_01 || ItemType == eHM3CC_Syringe_Poison_01 || ItemType == eHM3CC_Syringe_Anastetic_01) {
            bool bAllowOtherDirThan2 = false;
            if (ItemType == eHM3CC_Syringe_Poison_01 || ItemType == eHM3CC_Syringe_Anastetic_01) {
                ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
                if (pLevelControl) {
                    bAllowOtherDirThan2 = pLevelControl->GetSyringeUsed(ItemType) == 0;
                }
            }
            if (iDirection != 2 && !bAllowOtherDirThan2) {
                return false;
            }
        }
        m_pHitman->StartActionPushActor(pActor, bWillFall, iDirection, false);
        return true;
    }
    return false;
}

// 0x0036858c: ZHM3WeaponsControl::IsReloadAllowed (160 bytes)
bool ZHM3WeaponsControl::IsReloadAllowed() const {
    if (m_pHitman->CheckActionQueueForId(LNKACTION_SwapItems) || m_pHitman->CheckActionQueueForId(LNKACTION_DropItemAlt) || m_pHitman->CheckActionQueueForId(LNKACTION_PutItemAlt)) {
        return false;
    }
    if (m_pHitman->CurrentLnkActionId()) {
        return false;
    }
    if (!IsMovementGuideWeaponHandlingAllowed() || !IsHitmanStatusWeaponHandlingAllowed()) {
        return false;
    }
    return true;
}

// 0x0036862c: ZHM3WeaponsControl::IsMovementGuideWeaponHandlingAllowed (104 bytes)
bool ZHM3WeaponsControl::IsMovementGuideWeaponHandlingAllowed() const {
    if (m_pHitman->m_bMountingWallFromBelow) {
        return false;
    }
    switch (m_pHitman->GetActiveMovementType()) {
    case HM3MC_CLIMBWALL:
    case HM3MC_WALLHUG:
    case HM3MC_CLIMBONTO:
    case HM3MC_PASSOBSTACLE:
    case HM3MC_CLIMBWINDOW:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
    case HM3MC_DEAD:
    case HM3MC_KILLTARGETLINEUP:
    case HM3MC_CUTSEQUENCE:
    case HM3MC_DIALOG:
    case HM3MC_JUMPBALCONY:
        return false;
    default:
        return true;
    }
}

// 0x00368694: ZHM3WeaponsControl::IsHitmanStatusWeaponHandlingAllowed (100 bytes)
bool ZHM3WeaponsControl::IsHitmanStatusWeaponHandlingAllowed() const {
    if (m_pHitman->IsInCloset() || m_pHitman->IsKeyholeCamera() || m_pHitman->IsInBinocularMode()) {
        return false;
    }
    return true;
}

// 0x003686f8: ZHM3WeaponsControl::CheckReloadWeapon (596 bytes)
OBM_FN void ZHM3WeaponsControl::CheckReloadWeapon(ZItemWeapon *pWeapon, bool bForce) {
    if (!pWeapon) {
        ZItem *pItem = m_pHitman->GetRHandItem();
        if (!IsGeomType<ZItemWeapon>(pItem)) {
            return;
        }
        pWeapon = static_cast<ZItemWeapon *>(pItem);
    }
    if ((bForce || !pWeapon->GetProjectilesInMagazine()) && (GetNumberOfAmmoClips(pWeapon) || g_pEngineData->m_bInfAmmo)) {
        if (m_pHitman->m_pHumanShieldTarget && !m_pHitman->GetMovementHumanShield()->IsReloading()) {
            m_pHitman->GetMovementHumanShield()->ActivateReload();
            return;
        }
        if (m_pHitman->CurrentLnkActionId() == LNKACTION_ReloadItem || m_pHitman->CurrentLnkActionId() == LNKACTION_ReloadWeapon) {
            return;
        }
        if ((bForce && m_pHitman->m_pHumanShieldTarget) || !m_pHitman->m_pHumanShieldTarget) {
            if (!pWeapon->GetProjectilesInMagazine()) {
                m_bReloadCausedByEmptyWeapon = true;
            }
            m_pHitman->Reload(pWeapon);
            UpdateWeaponInfo(pWeapon);
        }
    } else if (!pWeapon->GetBulletInChamber() && m_iProjectilesInMagazine && m_pHitman->CurrentLnkActionId() != LNKACTION_ChamberItem && m_pHitman->CurrentLnkActionId() != LNKACTION_ChamberItemAlt) {
        m_pHitman->Chamber(pWeapon);
    }
}

// 0x0036894c: ZHM3WeaponsControl::UseWeapon (520 bytes)
void ZHM3WeaponsControl::UseWeapon(ZItem *pItem) {
    bool bDualWeapon = false;
    ZItem *pLeftItem = m_pHitman->GetLHandItem();
    if (pLeftItem && IsGeomType<ZHM3ItemWeapon>(pLeftItem)) {
        bDualWeapon = static_cast<ZHM3ItemWeapon *>(pLeftItem)->m_bDualWeapon != 0;
    }
    m_pHitman->GetRHandItem();
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pItem->GetItemTemplate());
    if (m_pHitman->IsOnLadder() && pTemplate && pTemplate->GetItemHands() == IH_TWOHANDED) {
        return;
    }
    if (m_pHitman->IsDragging()) {
        m_pHitman->ControlDrop(0);
    }
    if (pLeftItem && pTemplate && pTemplate->GetItemHands() == IH_TWOHANDED && !bDualWeapon) {
        m_pHitman->ForceLHandItem(0, true);
        pLeftItem->SetItemOwner(0, 0, true, true);
        m_pHitman->PerformDrop(pLeftItem, true, false);
    }
    WEAPONTYPE eType = pTemplate->GetWeaponType();
    if (eType != WT_KNIFE && eType != WT_OTHER) {
        if (m_pHitman->m_pHumanShieldTarget) {
            uint32 uAimModeActive = m_bHumanShieldAimModeActive ? 1u : 0u;
            if (!uAimModeActive) {
                return;
            }
        }
        {
            V3 vAimPos;
            GetFireAimPos(vAimPos, static_cast<ZHM3ItemWeapon *>(pItem));
            FireWeaponAtPos(static_cast<ZHM3ItemWeapon *>(pItem), vAimPos);
        }
    }
}

// 0x00368b54: ZHM3WeaponsControl::GetNumberOfAmmoClips (516 bytes)
int32 ZHM3WeaponsControl::GetNumberOfAmmoClips(ZItemWeapon *pWeapon) {
    REFTAB *pInventory;
    Hitman()->SendCommand(Hitman(), m_msgGetInventoryListPtr, &pInventory);
    if (!pInventory->Count()) {
        return 0;
    }
    ZItemTemplateWeapon *pItemTemplate = pWeapon->GetWeaponTemplate();
    if (!pItemTemplate) {
        return 0;
    }
    if (!pItemTemplate->CanHaveMagazines()) {
        return 0;
    }
    ZItemTemplateAmmo *pAmmoGroup = pItemTemplate->GetAmmoTemplate(0);
    int32 iNumberOfClips = 0;
    REF rItem;
    RefRun RRun;
    if (pInventory) {
        pInventory->RunInitNxtRef(&RRun);
        rItem = pInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
            if (pGeom && IsGeomType<ZItemAmmo>(pGeom)) {
                if (static_cast<ZItemAmmo *>(pGeom)->GetItemTemplate() == pAmmoGroup) {
                    m_iNrAmmoProjectiles = static_cast<ZItemAmmo *>(pGeom)->GetNrProjectiles();
                    if (static_cast<ZItemAmmo *>(pGeom)->GetNrProjectiles() > 0 && static_cast<ZItemAmmo *>(pGeom)->GetNrProjectiles() < pWeapon->GetProjectilesPerMagazine()) {
                        iNumberOfClips = 1;
                    } else {
                        iNumberOfClips = static_cast<ZItemAmmo *>(pGeom)->GetNrProjectiles() / pWeapon->GetProjectilesPerMagazine();
                    }
                    break;
                }
            }
            rItem = pInventory->RunNxtRef(&RRun);
        }
    }
    return iNumberOfClips;
}

// 0x00368d58: ZHM3WeaponsControl::UpdateWeaponInfo (408 bytes)
void ZHM3WeaponsControl::UpdateWeaponInfo(ZItem *pItem) {
    if (pItem && IsGeomType<ZItemWeapon>(pItem) && pItem == m_pHitman->GetRHandItem()) {
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(pItem);
        if (pWeapon->GetWeaponTemplate()->GetWeaponType() == WT_OTHER) {
            return;
        }
        if (pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
            int32 lNumSpareBullets = 999;
            m_iProjectilesInMagazine = pWeapon->GetProjectilesInMagazine();
            pWeapon->GetBulletInChamber();
            if (!g_pEngineData->m_bInfAmmo) {
                lNumSpareBullets = m_pHitman->GetInventoryAmmo(pItem);
            }
            if (m_pHitman->IsDualWeaponInBothHands()) {
                m_iProjectilesInMagazine += m_pHitman->GetLHandWeapon()->GetProjectilesInMagazine();
            }
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            if (pOSD) {
                pOSD->UpdateWeaponBullets(m_iProjectilesInMagazine, lNumSpareBullets);
            }
        }
    }
}

// 0x00368ef0: ZHM3WeaponsControl::UpdateWeaponInfo (636 bytes)
void ZHM3WeaponsControl::UpdateWeaponInfo(WeaponInfo *pWeaponInfo, ZHM3ItemWeapon *pWeapon) {
    pWeaponInfo->m_pAnimReloadWeapon = 0;
    pWeaponInfo->m_pAnimChamberWeapon = 0;
    pWeaponInfo->m_pAnimReloadOneHand = 0;
    int32 nNUmofReloads = 0;
    if (IsGeomType<ZHM3ItemWeaponCustom>(pWeapon)) {
        nNUmofReloads = static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->m_nNumOfReloads;
    }
    ZHM3ItemTemplateWeapon *pWeaponTemplate = pWeapon->GetHM3WeaponTemplate();
    const char *szReloadAnim = pWeaponTemplate->GetAnimNameActorReload(nNUmofReloads);
    const char *szChamberAnim = pWeaponTemplate->GetAnimNameActorChamber();
    pWeaponInfo->m_pGround = static_cast<ZLNKOBJ *>(pWeapon->FindGeom("Ground*", 0));
    if (pWeaponInfo->m_pGround && IsGeomType<ZLNKOBJ>(pWeaponInfo->m_pGround)) {
        if (szReloadAnim && strlen(szReloadAnim)) {
            pWeaponInfo->m_pAnimReloadWeapon = Hitman()->GetAnimHeaderFromHandleName(szReloadAnim);
        }
        if (szChamberAnim && strlen(szChamberAnim)) {
            pWeaponInfo->m_pAnimChamberWeapon = Hitman()->GetAnimHeaderFromHandleName(szChamberAnim);
        }
    }
    if (!pWeaponInfo->m_pAnimReloadWeapon) {
        switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
        case WT_PISTOL:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadPistolRight);
            break;
        case WT_REVOLVER:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadRevolverRight);
            break;
        case WT_SUBMACHINEGUN:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadSubMachineGunRight);
            break;
        case WT_MACHINEGUN:
        case WT_RIFLE:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadRifle);
            break;
        case WT_PUMPGUN:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadShotgun);
            break;
        case WT_SHOTGUN:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadShotgun);
            break;
        case WT_ROCKETLAUNCHER:
            pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadRPG);
            break;
        }
    }
    switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER:
        pWeaponInfo->m_pAnimReloadOneHand = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadGunOneHand);
        break;
    default:
        pWeaponInfo->m_pAnimReloadOneHand = 0;
        break;
    }
    if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3Gun_NailGun_01) {
        pWeaponInfo->m_pAnimReloadWeapon = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadGunOneHand);
        pWeaponInfo->m_pAnimReloadOneHand = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pReloadGunOneHand);
    }
}

// 0x0036916c: ZHM3WeaponsControl::GetRHandReloadAnim (196 bytes)
AnimHeader *ZHM3WeaponsControl::GetRHandReloadAnim() const {
    if (m_pHitman->GetLHandItem()) {
        ITEMSIZE eSize = m_pHitman->GetLHandItem()->GetItemTemplate()->GetItemSize();
        if (eSize == ITEMSIZE_LARGE && m_RHandWeaponInfo.m_pAnimReloadOneHand && !m_pHitman->CheckActionQueueForId(9)) {
            m_pHitman->m_bOneHandReloading = eSize;
            return m_RHandWeaponInfo.m_pAnimReloadOneHand;
        }
    }
    m_pHitman->m_bOneHandReloading = false;
    return m_RHandWeaponInfo.m_pAnimReloadWeapon;
}

// 0x00369230: ZHM3WeaponsControl::GetLHandReloadAnim (8 bytes)
AnimHeader *ZHM3WeaponsControl::GetLHandReloadAnim() const {
    return m_LHandWeaponInfo.m_pAnimReloadWeapon;
}

// 0x00369238: ZHM3WeaponsControl::IsAimPossible (464 bytes)
bool ZHM3WeaponsControl::IsAimPossible() {
    if (m_pHitman->IsInScopeMode()) {
        return true;
    }
    COLI coli;
    ZHitman3 *pHitman = m_pHitman;
    pHitman->GetIKBonePos(pHitman->HeadBoneIndex(), coli.lp);
    m_pHitman->GetRootPoint(coli.lp);
    ZItemWeapon *pWeapon = m_pHitman->GetRHandWeapon();
    if (!pWeapon) {
        return false;
    }
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    pWeapon->GetFirePosition(m0, p0);
    pWeapon->GetItemRootTM(m1, p1);
    vmmul(p0, m1);
    mmmul(m0, m1);
    vadd(p0, p0, p1);
    vsub(coli.ln, p0, coli.lp);
    uint32 iColiBits = m_pHitman->m_pBaseGeom->m_lControl & COLIMASK_Background;
    m_pHitman->m_pBaseGeom->SetControl(0, iColiBits);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, GEOMCLASS_StdObj, true, false);
    m_pHitman->m_pBaseGeom->SetControl(iColiBits, 0);
    return !bColi;
}

// 0x00369408: ZHM3WeaponsControl::UpdateAimColi (560 bytes)
void ZHM3WeaponsControl::UpdateAimColi() {
    if (m_pSegAimColi->GetLastUpdateTime() == g_pSysInterface->FrameTime) {
        return;
    }
    ZCAMERA *pCamera = static_cast<ZCAMERA *>(Hitman()->m_pCameraControl->GetBaseGeom());
    uint32 iColiBits = Hitman()->m_pBaseGeom->m_lControl & COLIMASK_Background;
    Hitman()->m_pBaseGeom->SetControl(0, iColiBits);
    uint32 iColiBitsHumanShield;
    ZHM3Actor *pHumanShield = Hitman()->m_pHumanShieldTarget;
    if (pHumanShield) {
        iColiBitsHumanShield = pHumanShield->m_pBaseGeom->m_lControl & COLIMASK_Background;
        pHumanShield->m_pBaseGeom->SetControl(0, iColiBitsHumanShield);
    }
    V3 p0;
    V3 p1;
    vreset(p0);
    zmath::vset(p1, 0.0f, 0.0f, AIM_COLI_END_OFFSET);
    pCamera->GetRootPoint(p0);
    pCamera->GetRootPoint(p1);
    if (!Hitman()->IsInScopeMode()) {
        V3 vFocalPoint;
        V3 v0;
        Hitman()->m_pCameraControl->GetCameraFocalPoint(vFocalPoint);
        vsub(v0, vFocalPoint, p0);
        float fDistCameraHitman = vlen(v0);
        vsub(v0, p1, p0);
        vnorm(v0);
        vsetlen(v0, fDistCameraHitman);
        vadd(p0, p0, v0);
    }
    vcopy(m_pSegAimColi->m_vStart, p0);
    vcopy(m_pSegAimColi->m_vEnd, p1);
    m_pSegAimColi->Update();
    Hitman()->m_pBaseGeom->SetControl(iColiBits, 0);
    if (pHumanShield) {
        pHumanShield->m_pBaseGeom->SetControl(iColiBitsHumanShield, 0);
    }
}

// 0x00369638: ZHM3WeaponsControl::UpdateAimingAtTarget (224 bytes)
void ZHM3WeaponsControl::UpdateAimingAtTarget() {
    if (!m_pSegAimColi->m_pColiGeom) {
        m_pAimLastTarget = 0;
        return;
    }
    if (!m_pHitman->m_AimTarget.IsEnabled()) {
        return;
    }
    if (m_pAimLastTarget == m_pSegAimColi->m_pColiGeom) {
        return;
    }
    ZBaseGeom *pBaseGeom = m_pSegAimColi->m_pColiGeom ? m_pSegAimColi->m_pColiGeom->m_pBaseGeom : 0;
    if (!pBaseGeom) {
        return;
    }
    if (IsGeomType<ZIKLNKOBJ>(pBaseGeom)) {
        m_pAimLastTarget = m_pSegAimColi->m_pColiGeom;
    } else if (pBaseGeom) {
        m_pAimLastTarget = m_pSegAimColi->m_pColiGeom;
    }
}

// 0x00369718: ZHM3WeaponsControl::FireWeaponAtPos (220 bytes)
void ZHM3WeaponsControl::FireWeaponAtPos(ZHM3ItemWeapon *pWeapon, float *vPos) {
    if (!m_pHitman->m_bFireTargetCallBackWait) {
        float fAimTime = AIM_TIME_DEFAULT;
        m_bFireTargetCallBackWait = true;
        m_pHitman->GetLocalPoint(vPos);
        if (pWeapon->GetHM3ItemType() == eHM3Sniper) {
            fAimTime = AIM_TIME_SNIPER;
        } else if (m_pHitman->m_pHumanShieldTarget) {
            fAimTime = AIM_TIME_HUMAN_SHIELD;
        }
        m_pHitman->SetAimTarget(vPos, fAimTime, static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition));
    }
}

// 0x003697f4: ZHM3WeaponsControl::SetFireAimPos (100 bytes)
void ZHM3WeaponsControl::SetFireAimPos() {
    V3 vAimPos;
    GetFireAimPos(vAimPos, 0);
    m_pHitman->GetLocalPoint(vAimPos);
    m_pHitman->SetAimTarget(vAimPos, AIM_TIME_AT_POS, 0);
}

// 0x00369858: ZHM3WeaponsControl::GetFireAimPos (368 bytes)
void ZHM3WeaponsControl::GetFireAimPos(V3 &vPos, ZHM3ItemWeapon *pWeapon) {
    ZBaseGeom *pBaseTarget = 0;
    bool bLaserTarget = false;
    V3 vLaserAim;
    if (pWeapon && pWeapon->GetHM3WeaponTemplate()->GetLaserIndicator() && !m_pHitman->IsInScopeMode() && m_pHitman->IsAimInPosition()) {
        REF rLaserAim = CComRead(g_pEngineData->GetSceneCom(), "rLaserAim");
        if (rLaserAim) {
            ZLaserAim *pLaserAim = static_cast<ZLaserAim *>(ZGEOM::RefToPtr(rLaserAim));
            bLaserTarget = pLaserAim->GetAimPos(vLaserAim, 0);
        }
    }
    if (m_pHitman->IsAutoAimEnabled()) {
        pBaseTarget = m_pHitman->m_pAutoAim->GetAimTarget();
    }
    if (!pBaseTarget) {
        if (bLaserTarget) {
            vcopy(vPos, vLaserAim);
        } else {
            vcopy(vPos, m_pSegAimColi->GetColiPos());
        }
    } else {
        CalcAutoAimFirePos(pBaseTarget, vPos);
    }
}

// 0x003699c8: ZHM3WeaponsControl::CalcAutoAimFirePos (312 bytes)
void ZHM3WeaponsControl::CalcAutoAimFirePos(ZBaseGeom *pBaseGeom, V3 &vCoord) {
    ZBaseGeom *pColiBaseGeom = m_pSegAimColi->m_pColiGeom ? m_pSegAimColi->m_pColiGeom->m_pBaseGeom : 0;
    if (pBaseGeom == pColiBaseGeom) {
        vcopy(vCoord, m_pSegAimColi->GetColiPos());
        return;
    }
    if (IsGeomType<ZIKLNKOBJ>(pBaseGeom)) {
        ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pBaseGeom->m_pExtraGeom);
        pLnkObj->GetIKBonePos(pLnkObj->GetBoneNrFromId(Animation::Neck), vCoord);
        pLnkObj->GetRootPoint(vCoord);
    } else {
        vcopy(vCoord, pBaseGeom->m_vCen);
        pBaseGeom->GetRootPoint(vCoord);
    }
}

// 0x00369b00: ZHM3WeaponsControl::ControlRecoil (224 bytes)
void ZHM3WeaponsControl::ControlRecoil() {
    ZItem *pRightHandItem = m_pHitman->GetRHandItem();
    if (pRightHandItem && IsGeomType<ZHM3ItemWeapon>(pRightHandItem)) {
        static_cast<ZHM3ItemWeapon *>(pRightHandItem)->UpdateRecoil();
    }
    ZItem *pLeftHandItem = m_pHitman->GetLHandItem();
    if (pLeftHandItem && IsGeomType<ZHM3ItemWeapon>(pLeftHandItem)) {
        static_cast<ZHM3ItemWeapon *>(pLeftHandItem)->UpdateRecoil();
    }
}

// 0x00369be0: ZHM3WeaponsControl::AddRecoil (380 bytes)
void ZHM3WeaponsControl::AddRecoil(V2 &v0, V2 &vScale) {
    uint32 uStatusFlags = m_pHitman->m_CurrentStatusExtended & STATUSEXT_Falling;
    bool bFalling = uStatusFlags != 0;
    ZItem *pRightHandItem = m_pHitman->GetRHandItem();
    if (pRightHandItem && IsGeomType<ZHM3ItemWeapon>(pRightHandItem)) {
        V2 vRecoil;
        static_cast<ZHM3ItemWeapon *>(pRightHandItem)->GetRecoil(vRecoil);
        if (bFalling) {
            vRecoil[0] = vRecoil[1] = 0.0f;
        }
        vRecoil[0] *= vScale[0];
        vRecoil[1] *= vScale[1];
        v2add(v0, vRecoil);
    }
    ZItem *pLeftHandItem = m_pHitman->GetLHandItem();
    if (pLeftHandItem && IsGeomType<ZHM3ItemWeapon>(pLeftHandItem)) {
        V2 vRecoil;
        static_cast<ZHM3ItemWeapon *>(pLeftHandItem)->GetRecoil(vRecoil);
        if (bFalling) {
            vRecoil[0] = vRecoil[1] = 0.0f;
        }
        vRecoil[0] *= vScale[0];
        vRecoil[1] *= vScale[1];
        v2add(v0, vRecoil);
    }
}

// 0x00369d5c: ZHM3WeaponsControl::LoadObject (496 bytes)
void ZHM3WeaponsControl::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        float fLastAttackTime;
        stream.Exchange("m_ttLastAttackTime", fLastAttackTime);
        m_ttLastAttackTime = fLastAttackTime;
        bool bValue;
        stream.Exchange("m_bFireLock", bValue);
        m_bFireLock = bValue;
        stream.Exchange("m_bFireTargetCallBackWait", bValue);
        m_bFireTargetCallBackWait = bValue;
        stream.Exchange("m_bHumanShieldAimModeActive", bValue);
        m_bHumanShieldAimModeActive = bValue;
        stream.Exchange("m_bDualActionEnabled", bValue);
        m_bDualActionEnabled = bValue;
        stream.Exchange("m_iNumberOfAmmoClips", m_iNumberOfAmmoClips);
        stream.Exchange("m_iProjectilesInMagazine", m_iProjectilesInMagazine);
        stream.Exchange("m_iPrevProjectilesInMagazine", m_iPrevProjectilesInMagazine);
        stream.Exchange("m_iNrAmmoProjectiles", m_iNrAmmoProjectiles);
        REF rAimLastTarget;
        stream.Exchange("m_pAimLastTarget", rAimLastTarget);
        m_pAimLastTarget = ZGEOM::RefToPtr(rAimLastTarget);
        stream.Exchange("m_fTargetDistance", m_fTargetDistance);
    }
}

// 0x00369f4c: ZHM3WeaponsControl::SaveObject (668 bytes)
void ZHM3WeaponsControl::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        int32 &iNumberOfAmmoClips = m_iNumberOfAmmoClips;
        int32 &iProjectilesInMagazine = m_iProjectilesInMagazine;
        int32 &iPrevProjectilesInMagazine = m_iPrevProjectilesInMagazine;
        int32 &iNrAmmoProjectiles = m_iNrAmmoProjectiles;
        float &fTargetDistance = m_fTargetDistance;
        float fLastAttackTime = m_ttLastAttackTime;
        stream.Exchange(stream.GetToken("m_ttLastAttackTime"), fLastAttackTime);
        bool bValue = m_bFireLock;
        stream.Exchange(stream.GetToken("m_bFireLock"), bValue);
        bValue = m_bFireTargetCallBackWait;
        stream.Exchange(stream.GetToken("m_bFireTargetCallBackWait"), bValue);
        bValue = m_bHumanShieldAimModeActive;
        stream.Exchange(stream.GetToken("m_bHumanShieldAimModeActive"), bValue);
        bValue = m_bDualActionEnabled;
        stream.Exchange(stream.GetToken("m_bDualActionEnabled"), bValue);
        stream.Exchange(stream.GetToken("m_iNumberOfAmmoClips"), iNumberOfAmmoClips);
        stream.Exchange(stream.GetToken("m_iProjectilesInMagazine"), iProjectilesInMagazine);
        stream.Exchange(stream.GetToken("m_iPrevProjectilesInMagazine"), iPrevProjectilesInMagazine);
        stream.Exchange(stream.GetToken("m_iNrAmmoProjectiles"), iNrAmmoProjectiles);
        REF rAimLastTarget = m_pAimLastTarget->GetRef();
        stream.Exchange(stream.GetToken("m_pAimLastTarget"), rAimLastTarget);
        stream.Exchange(stream.GetToken("m_fTargetDistance"), fTargetDistance);
    }
}

