#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysinput.h"
#include "engine/zstdlib/zmath.h"
#include "engine/mods/_sdl/modhooks.h"
#include "openblood/scriptlevel.h"
#include "hitman3/characters/damage.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/shared/v3copy.h"
#include "engine/system/_ps2/dot.h"

struct ZHM3HitEvent {
    float fHitPos[3];
    float fHitDir[3];
    int iDamage;
    REF rOwner;
    const char *szAnimName;
    int iBoneNum;
    int iDamageType;
    int iBigForce;
    REF rWeapon;
};

static REF s_rPlayerDamageSource;
// The kind of the damage 47 is taking (an EDamageType), for the player_damage intercept.
static int32 s_ePlayerDamageKind = UNKNOWN;

void ZHitman3::OnZHM3Damage(ZHM3Damage *pDamage)
{
    s_rPlayerDamageSource = pDamage->HitInfo.rWeaponOwner;
    s_ePlayerDamageKind = pDamage->m_eDamageType;
    TakeDamage(pDamage->m_fBaseDamage, pDamage->GetHitLocation(), pDamage->GetHitNormal(), 0, false);
    s_rPlayerDamageSource = 0;
    s_ePlayerDamageKind = UNKNOWN;
}

void ZHitman3::OnProjectileHit(SHitInfo *pHitInfo)
{
    if (m_CurrentStatus & PLAYER_STATUS_Dead) {
        return;
    }
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(pHitInfo->rWeaponOwner);
    if (!pWeaponOwner || pWeaponOwner == this) {
        return;
    }
    if (m_ttDamageGraceTime > g_pSysInterface->FrameTime) {
        return;
    }
    float fDamage = 0.0f;
    ZHM3Damage *pDamage = reinterpret_cast<ZHM3Damage *>(pHitInfo);
    if (pDamage->GetDamageType() == EXPLOSIVE) {
        fDamage = pDamage->GetBaseDamage();
        if (fDamage < 50.0f) {
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_EXPLOSION_SMALL, 0.0f, 1.0f, false);
        } else {
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_EXPLOSION_LARGE, 0.0f, 1.0f, false);
        }
    } else {
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(pHitInfo->rWeapon));
        if (!pWeapon) {
            return;
        }
        ZItemTemplateWeapon *pTW = pWeapon->GetWeaponTemplate();
        if (!pTW) {
            return;
        }
        V3 p0;
        V3 p1;
        zmath::vset(p0, 0.0f, 0.0f, 0.0f);
        zmath::vset(p1, 0.0f, 0.0f, 0.0f);
        pWeaponOwner->GetRootPoint(p0);
        GetRootPoint(p1);
        float fRange = vdist(p0, p1);
        fDamage = pTW->CalcDamage(pWeapon, fRange);
        switch (pTW->GetWeaponType()) {
        case WT_PUMPGUN:
        case WT_SHOTGUN:
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_PROJECTILEHIT_LARGE, 0.0f, 1.0f, false);
            break;
        default:
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_PROJECTILEHIT_SMALL, 0.0f, 1.0f, false);
            break;
        }
    }
    sSuitcaseItem suitcaseItem;
    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3ItemVestKevlar, suitcaseItem)) {
        static const float fNormalVest = 0.85f;
        static const float fFlakVest = 0.65f;
        if (m_pCurrentSuit != m_pHMAsHM) {
            if (suitcaseItem.lUpgradeMask & (1 << IU_FLEXIBLE_FLAK_VEST)) {
                fDamage *= fFlakVest;
            }
        } else if (suitcaseItem.lUpgradeMask & ((1 << IU_FLAK_VEST) | (1 << IU_FLEXIBLE_FLAK_VEST))) {
            fDamage *= fFlakVest;
        } else {
            fDamage *= fNormalVest;
        }
    }
    s_rPlayerDamageSource = pHitInfo->rWeaponOwner;
    s_ePlayerDamageKind = pDamage->GetDamageType() == EXPLOSIVE ? EXPLOSIVE : PROJECTILE;
    TakeDamage(fDamage, pHitInfo->pColi->cp, pHitInfo->pColi->ln, 0, false);
    s_rPlayerDamageSource = 0;
    s_ePlayerDamageKind = UNKNOWN;
}

void ZHitman3::TakeDamageBase(float fDamage)
{
    if (m_bDeathSequenceActive) {
        return;
    }
    // Port: the Lua mods can change or cancel the damage (obm.intercept "player_damage").
    if (!PortModInterceptPlayerDamage(&fDamage, s_rPlayerDamageSource, s_ePlayerDamageKind))
        return;
    if (!GodMode()) {
        m_fHitpoints -= fDamage;
    }
    PortModOnPlayerDamaged(fDamage, s_rPlayerDamageSource);
    int32 iCurrentLevel = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum();
    if (!iCurrentLevel && m_fHitpoints < 2.0f) {
        GetHM3GameData()->GetLevelControl()->HitmanNearDeath();
    }
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetHitpoints(static_cast<int32>(m_fHitpoints * 100.0f / m_fHitpointsMax));
    }
    if (m_fHitpoints < 0.0f && GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetHitpoints(0);
    }
    if (!m_bDeathSequenceActive && m_fHitpoints <= 0.0f) {
        if (m_CurrentStatusExtended & STATUSEXT_InCloset) {
            m_pCameraControl->PopCameraMode(ZHM3Camera::eClosetCamera);
        }
        if (iCurrentLevel && (m_CurrentStatusExtended & STATUSEXT_Falling)) {
            Die(true, false);
        } else {
            ActivateDeathSequence();
        }
        return;
    }
    PlayHitmanSound(0);
    if (m_HitAnimHandle.IsValid() && g_pSysInterface->FrameTime - m_ttLastHitAnimTime > 0.5f) {
        m_ttLastHitAnimTime = g_pSysInterface->FrameTime;
        Animation::Header *pAnimHeader = GetAnimHeaderFromVariation(m_HitAnimHandle);
        if (pAnimHeader && IsCurrentLnkActionTerminated()) {
            ActivateAnim(pAnimHeader, ANIMCON_StopMatching);
        }
    }
}

void ZHM3Actor::ManageDamage(ZHM3Damage *pDamage)
{
    SIKBoneCollision BoneColi;
    int iAnimMode;
    float fDamage;
    flags.bits.m_bLastDamageWeaponOwnerIsHitman = true;
    BoneColi = GetBoneCollision(pDamage->GetHitLocation(), pDamage->GetHitNormal());
    if (pDamage->m_eDamageType == CLOSECOMBAT || pDamage->m_eDamageType == PROJECTILE) {
        ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(pDamage->HitInfo.rWeapon));
        if (pWeapon) {
            if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CC_StunGun_01) {
                SendCommand(ZMSG_ActorUnconscious, 0, 0);
                return;
            }
            if (CCWeaponTriggersBloodSpray(pWeapon)) {
                GetHM3GameData()->GetHitman()->ChangeCurrentWeaponToBloody();
                V3 normal;
                v3copy(normal, pDamage->GetHitNormal());
                vneg(normal);
                V3 location;
                v3copy(location, pDamage->GetHitLocation());
                ActivateBloodSpurt(location, normal, eKnifeImpact);
            }
        }
    }
    fDamage = CalcDamage(&BoneColi, pDamage->m_eDamageType, pDamage->m_fBaseDamage);
    ZHM3HitEvent HitEvent;
    HitEvent.iDamage = static_cast<int>(fDamage);
    v3copy(HitEvent.fHitPos, pDamage->GetHitLocation());
    v3copy(HitEvent.fHitDir, pDamage->GetHitNormal());
    HitEvent.rOwner = pDamage->HitInfo.rWeaponOwner;
    HitEvent.rWeapon = pDamage->HitInfo.rWeapon;
    HitEvent.iDamageType = pDamage->m_eDamageType;
    HitEvent.szAnimName = GetAnimNameFromCollision(&BoneColi, false, iAnimMode);
    HitEvent.iBoneNum = CalcBoneNumber(pDamage->GetHitLocation(), BoneColi);
    zmsg_actordamage _xmit_data;
    _xmit_data.vhitlocationx = HitEvent.fHitPos[0];
    _xmit_data.vhitlocationy = HitEvent.fHitPos[1];
    _xmit_data.vhitlocationz = HitEvent.fHitPos[2];
    _xmit_data.vhitdirectionx = HitEvent.fHitDir[0];
    _xmit_data.vhitdirectiony = HitEvent.fHitDir[1];
    _xmit_data.vhitdirectionz = HitEvent.fHitDir[2];
    _xmit_data.idamage = HitEvent.iDamage;
    _xmit_data.rowner = HitEvent.rOwner;
    _xmit_data.shitanim = HitEvent.szAnimName;
    _xmit_data.ihitlink = HitEvent.iBoneNum;
    _xmit_data.idamagetype = HitEvent.iDamageType;
    _xmit_data.ibigforce = HitEvent.iBigForce;
    _xmit_data.rweapon = HitEvent.rWeapon;
    _xmit_data.ianimmode = iAnimMode;
    SendCommand(MSG_ActorDamage, &_xmit_data, 0);
    PortModNoteDamageSource(GetRef(), pDamage->HitInfo.rWeaponOwner);
    if (pDamage->m_eDamageType == STRANGULATE || pDamage->m_eDamageType == FALL || pDamage->m_eDamageType == POISON)
        GetHM3GameData()->GetLevelControl()->IncCleanKills(GetRef());
    m_pLastDamageFromWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(pDamage->HitInfo.rWeapon));
}

float ZHM3Actor::TakeDamage(float fDamage)
{
    // Port: the Lua mods can change or cancel the damage (obm.intercept "damage",
    // obm.ai.set_invulnerable).
    if (!PortModInterceptActorDamage(this, &fDamage))
        return m_fHitpoints;
    m_fHitpoints -= fDamage;
    PortModOnActorDamaged(GetRef(), fDamage, flags.bits.m_bLastDamageWeaponOwnerIsHitman);
    return m_fHitpoints;
}

void ZHM3LevelControl::IncBodiesFound(ZHM3Actor *pActor)
{
    if (!(pActor))
        return;
    PortModOnBodyFound(pActor->GetRef(), ScriptRunningObject());
    if (pActor->IsAccidentKilled())
        return;
    uint32 iType = pActor->m_eCharacterType;
    if (iType == 3u || iType == 6u)
        m_stats.lTargetBodiesFound++;
    else
        m_stats.lBodiesFound++;
}
