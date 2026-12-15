// 47's weapon control's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the Lua mods hear of each
// round 47 fires (the weapon_fired event), and the Reprisal options' out-of-ammo
// hot-swap, manual reload and aim assist and the aim slowdown mod's auto-aim apply.
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/zhitman3autoaim.h"
#include "hitman3/camera/_sdl/reprisalcamerasdl.h"
#include "engine/system/_sdl/portoverride.h"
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
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "hitman3/background/humanflow.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/activecontrollersdl.h"
#include "engine/globals/globals.h"
#include "engine/system/_ps2/dot.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/mods/_sdl/modmanager.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "hitman3/hitman3/_sdl/reprisalrulessdl.h"

// Port copy of 0x00365f20: ZHM3WeaponsControl::WeaponRoundFire (376 bytes) (src/hitman3/characters/zhitman3weaponscontrol.cpp)
void ZHM3WeaponsControl::WeaponRoundFire(ZHM3ItemWeapon *pWeapon)
{
    if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera) {
        m_pHitman->m_pCameraControl->BumpPerturbationValue(2.0f);
        if (m_pHitman->m_pCameraControl->GetCurrentCamera() &&
            !static_cast<ZHM3CameraScope *>(m_pHitman->m_pCameraControl->GetCurrentCamera())->IsUsingCenterCamera()) {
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
        PortActiveController()->StartHaptic(HE_FIRESHOT_REVOLVER, 0.0f, 1.0f, false);
        break;
    case WT_PUMPGUN:
    case WT_SHOTGUN:
        PortActiveController()->StartHaptic(HE_FIRESHOT_PUMPGUN, 0.0f, 1.0f, false);
        break;
    default:
        PortActiveController()->StartHaptic(HE_FIRESHOT, 0.0f, 1.0f, false);
        break;
    }
    // Port: OUT-OF-AMMO HOT-SWAP starts its wait, as Reprisal's WeaponRoundFire
    // does, once the right hand's firearm has one round left in all (the weapon
    // removes this one after the callback), or when it holds none.
    if (BuiltinModOption("openblood.reprisal_weapons", "hot_swap")) {
        ZItem *pRight = m_pHitman->GetRHandItem();
        bool bLast = true;
        if (pRight && IsGeomType<ZItemWeapon>(pRight)) {
            ZItemWeapon *pRightWeapon = static_cast<ZItemWeapon *>(pRight);
            if (pRightWeapon->GetWeaponTemplate() && pRightWeapon->GetWeaponTemplate()->CanFireProjectiles())
                bLast = ReprisalHotSwapLastRound(pRightWeapon->GetProjectilesInMagazine(), pRightWeapon->GetProjectilesPerMagazine(),
                    GetNumberOfAmmoClips(pRightWeapon));
        }
        if (bLast)
            PortRequestAmmoInventory();
    }
    PortModOnWeaponFired(pWeapon->GetRef());
}

// Port copy of 0x003686f8: ZHM3WeaponsControl::CheckReloadWeapon (596 bytes) (src/hitman3/characters/zhitman3weaponscontrol.cpp)
void ZHM3WeaponsControl::CheckReloadWeapon(ZItemWeapon *pWeapon, bool bForce)
{
    if (!pWeapon) {
        ZItem *pItem = m_pHitman->GetRHandItem();
        if (!IsGeomType<ZItemWeapon>(pItem)) {
            return;
        }
        pWeapon = static_cast<ZItemWeapon *>(pItem);
    }
    const bool autoReload = !pWeapon->GetProjectilesInMagazine() && !BuiltinModOption("openblood.reprisal_weapons", "manual_reload");
    if ((bForce || autoReload) && (GetNumberOfAmmoClips(pWeapon) || g_pEngineData->m_bInfAmmo)) {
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

// The auto-aim's target, which Reprisal's Standard aim assist supplies.
OBM_PRIVATE_MEMBER(ReprisalAutoAimTarget, ZHitman3AutoAim, ZBaseGeom *, m_pAimTarget);

// Port copy of 0x00322a74: ZHitman3::IsAutoAimEnabled (40 bytes) (src/hitman3/characters/zhitman3.cpp)
bool ZHitman3::IsAutoAimEnabled() const
{
    // Port: the launcher's aim assist (openblood.reprisal_aim, reprisalcamerasdl.h).
    // With Reprisal's Standard, shots bend to the neck of its search's target as
    // the PS2's auto-aim bends them; with Lock-on (the camera aims) or None they
    // follow the aim line.
    const int32 lReprisal = ReprisalAimAssistMode();
    if (lReprisal >= 0) {
        if (lReprisal != 1 || !m_pAutoAim)
            return false;
        m_pAutoAim->*OBM_PRIVATE(ReprisalAutoAimTarget) = ReprisalAimAssistTarget();
        return true;
    }
    // Classic: the game's own auto-aim, whatever the profile's option says. A
    // profile with it off skips the game's per-frame target scan, so run it here.
    if (!m_bAutoAimEnabled && !g_lEnableAutoAim && m_pAutoAim) {
        static const ZHitman3AutoAim *lastAim;
        static uint32 lastFrame;
        const uint32 frame = g_pSysInterface->m_lFrameCount;
        if (lastAim != m_pAutoAim || lastFrame != frame) {
            lastAim = m_pAutoAim;
            lastFrame = frame;
            m_pAutoAim->Update();
        }
    }
    return true;
}

// Port copy of 0x0038acbc: ZHM3ItemWeapon::FireRound (336 bytes) (src/hitman3/characters/hm3items.cpp)
void ZHM3ItemWeapon::FireRound()
{
    ZItemWeapon::FireRound();
    ZGEOM *pOwner = GetItemOwner();
    if (pOwner) {
        if (IsGeomType<ZHitman3>(pOwner)) {
            FireRecoil();
            static_cast<ZHitman3 *>(pOwner)->WeaponRoundFire(this);
        } else {
            // Port: the mods hear of every other shooter's shots (actor_fired).
            PortModOnActorFired(pOwner->GetRef(), GetRef());
        }
    }
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(GetItemTemplate());
    switch (pTemplate->GetSilencerType()) {
    case ZHM3ItemTemplateWeapon::eNotSilent:
        PlaySound(ZItemTemplateWeapon::eShot, eAudioEvent_SHOT);
        if ((rand() & 0xf) == 0) {
            PlaySound(ZHM3ItemTemplateWeapon::eShotClank, eAudioEvent_NONE);
        }
        break;
    case ZHM3ItemTemplateWeapon::eSilentLowVelocityAmmo:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_SHOT_LOWVELAMMO);
        break;
    case ZHM3ItemTemplateWeapon::eSilentUpTo20:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_SHOT_SILENCED1);
        break;
    case ZHM3ItemTemplateWeapon::eSilentOver20:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced2, eAudioEvent_SHOT_SILENCED2);
        break;
    case ZHM3ItemTemplateWeapon::eSilentWithNoEvent:
        PlaySound(ZHM3ItemTemplateWeapon::eSilenced1, eAudioEvent_NONE);
        break;
    }
}

// The bomb's centre, which the copy's target sort measures from: the game's own one is
// private to hm3items.cpp, so this file keeps its own with a copy of that comparator.
static V3 s_vBombCenter = { 0.0f, 0.0f, 0.0f };

// hm3items.cpp's QSortCompareFunc (0x0038eeac), measuring from s_vBombCenter.
static int BombTargetCompare(const void *elem1, const void *elem2)
{
    ZBaseGeom *pFirst = *static_cast<ZBaseGeom *const *>(elem1);
    ZBaseGeom *pSecond = *static_cast<ZBaseGeom *const *>(elem2);
    V3 vFirst;
    vcopy(vFirst, pFirst->m_vCen);
    pFirst->GetRootPoint(vFirst);
    V3 vSecond;
    vcopy(vSecond, pSecond->m_vCen);
    pSecond->GetRootPoint(vSecond);
    vsub(vFirst, vFirst, s_vBombCenter);
    vsub(vSecond, vSecond, s_vBombCenter);
    float fFirstDistance = vlen(vFirst);
    float fSecondDistance = vlen(vSecond);
    if (fFirstDistance < fSecondDistance) {
        return -1;
    }
    if (fSecondDistance < fFirstDistance) {
        return 1;
    }
    return 0;
}

// Port copy of 0x0038e87c: ZHM3ItemBomb::Explode (1584 bytes) (src/hitman3/characters/hm3items.cpp)
void ZHM3ItemBomb::Explode()
{
    float fMaxRange;
    M33 m0;
    V3 p0;
    V3 s0;
    ZBaseGeom *pTargets[30];
    int32 iNumberOfTargets;
    int32 j;
    EnablePickup(false);
    Hide(true);
    if (m_bVisibleToNPCs) {
        ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(this);
    }
    m_bExploding = true;
    m_bExploded = true;
    m_bTimerActivated = false;
    fMaxRange = static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_fMaxRange;
    m_iTargetCheck = 0;
    GetMainItemRootTM(m0, p0);
    // Port: the mods hear of the explosion (explosion).
    PortModOnExplosion(p0, fMaxRange, GetRef());
    mreset(m0);
    p0[1] += fMaxRange / 5.0f;
    zmath::vset(s0, fMaxRange, fMaxRange / 2.0f + fMaxRange / 5.0f, fMaxRange);
    iNumberOfTargets = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pTargets, pTargets + 30,
        GT_StdObjs, m0, p0, s0, COLIMASK_Background, false, true, true);
    m_iNumberOfTargets = 0;
    for (j = 0; j < iNumberOfTargets; j++) {
        if (pTargets[j] && (IsGeomType<ZIKLNKOBJ>(pTargets[j]) || pTargets[j]->m_pExtraGeom->FindEvent("ExplosionController"))) {
            m_pTargets[m_iNumberOfTargets++] = pTargets[j];
        }
    }
    REF rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    if (rCrowd) {
        static_cast<ZHFlow *>(ZGEOM::RefToPtr(rCrowd))->ExplodeBomb(p0, 500.0f);
    }
    v3copy(s_vBombCenter, Parent()->m_pBaseGeom->m_vCen);
    GetRootPoint(s_vBombCenter);
    qsort(m_pTargets, m_iNumberOfTargets, sizeof(m_pTargets[0]), BombTargetCompare);
    g_pEngineData->RegisterZMsg("MSG_NOTIFYDUPLICATEGEOM", 0, 0, 0);
    ZROOM *InnerRoomList[32];
    uint32 lNrInnerRooms;
    uint32 i;
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(InnerRoomList,
        &InnerRoomList[32], m0, p0, s0, false);
    if (g_pSysInterface->m_pSoundDll && lNrInnerRooms) {
        M33 mTemp;
        V3 vTemp;
        mcpy(mTemp, m0);
        v3copy(vTemp, p0);
        InnerRoomList[0]->GetLocalMatPos(mTemp, vTemp);
        InnerRoomList[0]->AddSound3d(mTemp, vTemp, 0, eAudioEvent_EXPLOSION, 0, 0);
    }
    for (i = 0; i < lNrInnerRooms; i++) {
        REFTAB *pReftab = 0;
        SendCommand(InnerRoomList[i], m_msgGetRoomShatterList, &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    v3copy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
        SendCommand(InnerRoomList[i], m_msgGetRoomShotActivateList, &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom && pGeom->Active()) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    v3copy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
    }
    if (static_cast<ZHM3ItemTemplateBomb *>(GetItemTemplate())->m_pEffectGroup) {
        ActivateEffect();
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->BombExploded(this);
    }
}
