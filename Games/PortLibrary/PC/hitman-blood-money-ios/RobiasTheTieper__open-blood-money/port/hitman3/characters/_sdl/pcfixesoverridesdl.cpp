// 47's port behaviour for the PC version's fixes (Settings().bPcFixes, pc_fixes;
// docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
// Each function is the game's text with the PC version's change marked "Port:".
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/background/inventory.h"
#include "hitman3/gui/gui.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// Port copy of 0x00316900: ZHitman3::IsItemActionInRange (1732 bytes) (src/hitman3/characters/zhitman3.cpp)
bool ZHitman3::IsItemActionInRange(ZAction *pAction, int iRadius) const
{
    // Port: REPRISAL HANDLING picks up loose items from Reprisal's
    // PickupRadiusNormal (140; half off to the side), where CanOperateObject asks
    // for 80 (40). Ammunition (PickupRadiusAmmo 60, three quarters off to the
    // side) and items taken from people (PickupRadiusFromActor 140, half off to
    // the side) are the game's own reach in Reprisal too.
    if (pAction->GetType() == AT_PICKUP && (iRadius == 80 || iRadius == 40) && ReprisalHandling())
        iRadius = static_cast<int>(iRadius == 80 ? REPRISAL_PICKUP_RADIUS_NORMAL : REPRISAL_PICKUP_RADIUS_NORMAL * 0.5f);
    ZGEOM *pObject = pAction->m_pBaseGeom;
    ZItem *pZItem;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 v0;
    bool bCheck;
    mreset(m0);
    if (IsGeomType<ZItem>(pObject)) {
        pZItem = static_cast<ZItem *>(pObject);
        if (Settings().bPcFixes && ZHM3ItemTool::GetHM3Type(pZItem) == eHM3ContainerSuitcaseSniper01) {
            // Port: the PC version (0x005f3ae0) measures the sniper case from the
            // centre of its prim's bounding box (ZHM3ItemTool::GetCenSize)
            // instead of the item's GetCen.
            V3 vSize;
            ZHM3ItemTool::GetCenSize(pZItem, p0, vSize);
        } else {
            pZItem->GetCen(p0);
        }
        pZItem->GetRootPoint(p0);
    } else if (pObject->Parent() && IsGeomType<ZItem>(pObject->Parent())) {
        pZItem = static_cast<ZItem *>(pObject->Parent());
        pZItem->GetCen(p0);
        pZItem->GetRootPoint(p0);
    } else if (ZGEOM::RefToPtr(pAction->UserData)) {
        vsetzero(p0);
        mreset(m0);
        if (IsGeomType<ZIKLNKOBJ>(pObject)) {
            ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pObject);
            pLnkObj->GetIKBoneMatPos(pLnkObj->PelvisBoneIndex(), m0, p0);
            if (IsGeomType<ZHM3Actor>(pObject) && static_cast<ZHM3Actor *>(pObject)->m_eBodyPosition == ZHM3Actor::eLyingDown) {
                p0[1] += 20.0f;
            }
        }
        pObject->GetRootMatPos(m0, p0);
        pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
    } else {
        return false;
    }
    if (!pZItem) {
        return false;
    }
    ZItemTemplate *pTemplate = IsGeomType<ZItemTemplate>(pZItem) ? reinterpret_cast<ZItemTemplate *>(pZItem) : pZItem->GetItemTemplate();
    bCheck = true;
    if (pAction->GetType() == AT_PICKUP) {
        if (!pTemplate || !pTemplate->GetItemHands()) {
            bCheck = false;
        }
    }
    if (!bCheck) {
        return false;
    }
    if (!IsFirstPersonCamera()) {
        GetIKBoneMatPos(PelvisBoneIndex(), m1, p1);
        GetRootMatPos(m1, p1);
    } else {
        GetRootCenter(m1, p1);
    }
    GetRootTM(m1, v0);
    V3 vTmp;
    vTmp[0] = v0[0] - p0[0];
    vTmp[1] = 0.0f;
    vTmp[2] = v0[2] - p0[2];
    vnorm(vTmp);
    vscalar(vTmp, 10.0f);
    vadd(p0, vTmp);
    vsub(v0, p0, p1);
    vmtmul(v0, m1);
    if (-120.0f < v0[1] && v0[1] < 155.0f) {
        v0[1] = 0.0f;
        if (vlen2(v0) < static_cast<float>(iRadius * iRadius)) {
            COLI Coli;
            Coli.m_bBothSides = true;
            Coli.ColiRef = 0;
            if (!IsFirstPersonCamera()) {
                GetIKBonePos(HeadBoneIndex(), Coli.lp);
                GetRootPoint(Coli.lp);
            } else {
                vreset(Coli.lp);
                GetRootPoint(Coli.lp);
                Coli.lp[1] += GetCenterHeight() * 2.0f - 20.0f;
            }
            vsub(Coli.ln, p0, Coli.lp);
            float d0 = vlen(Coli.ln);
            vsetlen(Coli.ln, d0 - 5.0f < 0.0001220703125f ? 0.0001220703125f : d0 - 5.0f);
            g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false);
            ZBaseGeom *pHit = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef);
            if (pHit == 0 || pHit == pObject->BaseGeom()) {
                return true;
            }
            Coli.ColiRef = 0;
            Coli.t = 1.0f;
            Coli.m_bBothSides = true;
            if (!IsFirstPersonCamera()) {
                GetIKBonePos(PelvisBoneIndex(), Coli.lp);
                GetRootPoint(Coli.lp);
            } else {
                vreset(Coli.lp);
                GetRootPoint(Coli.lp);
                Coli.lp[1] += GetCenterHeight();
            }
            vsub(Coli.ln, p0, Coli.lp);
            d0 = vlen(Coli.ln);
            vsetlen(Coli.ln, d0 - 5.0f < 0.0001220703125f ? 0.0001220703125f : d0 - 5.0f);
            g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false);
            pHit = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef);
            if (pHit == 0 || pHit == pObject->BaseGeom()) {
                return true;
            }
            return false;
        }
    }
    return false;
}

// Port copy of 0x0031e900: ZHitman3::CanPullOutFromInventory (292 bytes) (src/hitman3/characters/zhitman3.cpp)
bool ZHitman3::CanPullOutFromInventory(ZItem *pItem)
{
    switch (ZHM3Inventory::GetItemType(pItem)) {
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3Key:
    case eHM3M03KeycardLightControlRoom:
    case eHM3M03WardropeTicket:
    case eHM3M03NoteExecutioner:
    case eHM3M11KeyStorage:
    case eHM3M11KeyCardElevator:
    case eHM3M11KeyOffice:
    case eHM3ItemKeyBoat:
    case eHM3ItemKeyCard:
    case eHM3ItemKeyCard_Cabin_01:
    case eHM3ItemKeyCard_Cabin_02:
    case eHM3ItemKeyCard_Cabin_03:
    case eHM3ItemKeyCard_Cabin_Master_01:
    case eHM3ItemKeyCard_Universal:
    case eHM3ItemKeyCard_WH:
    case eHM3ItemKeyCard_WH_Senior:
    case eHM3ItemKeyClinicCells:
    case eHM3ItemKeyClinicRoom:
    case eHM3ItemKeyCrew:
    case eHM3ItemKeyHelicopter:
    case eHM3ItemKeyMansion:
    case eHM3ItemKeyPoolHouse:
    case eHM3ItemKeySedanLuxury:
    case eHM3ItemNecklace:
    case eHM3ItemParcelPictures:
    case eHM3ItemPartyInvitation:
    case eHM3ItemKeyStorage01:
    case eHM3ItemKeyCardUniversal02:
    case eHM3ItemKeyCardHitman:
    case eHM3ItemKeyCardAfrikaaner:
    case eHM3ItemKeyCard_Rehab:
    case eHM3ItemKeyCard_RatClub:
    case eHM3ItemKeyCardScientist:
    case eHM3ItemKeyCardSamantha:
    case eHM3ItemKeyCardUniversal_03:
    case eHM3ItemKeyCardUniversal_02:
    case eHM3ItemKeyCardChemist_01:
    case eHM3ItemKeyCardUniversal_04:
    case eHM3ItemPhotoBoy:
    case eHM3ItemAirgunDarts:
    case eHM3CC_Syringe_Antidote_01:
        return false;
    case eHM3ItemVHSCassette:
        // Port: the PC version (0x005ebd50) adds M02's videotape to the mission
        // items that stay in the inventory, as the keys and papers do.
        return !Settings().bPcFixes;
    default:
        return true;
    }
}

// Port copy of 0x0032904c: ZHitman3::CanUnpackSniper (2548 bytes) (src/hitman3/characters/zhitman3.cpp)
bool ZHitman3::CanUnpackSniper(bool bCustom, bool bAxisAlligned)
{
    M33 m0;
    M33 mHitman;
    V3 p0;
    V3 vHitman;
    V3 s0;
    bool bCanUnpackSniper;
    uint32 iCount;
    if (IsInCutsequence() || IsInElevator()) {
        return false;
    }
    if (m_bHMIsOnTopOfElevator || IsOnStairs()) {
        return false;
    }
    // Port: the PC version (0x005ee730) does not unpack the sniper case while 47
    // stands in water (UpdateObjectVisibleFlags sets m_bIsInWater).
    if (Settings().bPcFixes && m_bIsInWater) {
        return false;
    }
    bCanUnpackSniper = false;
    iCount = 0;
    zmath::vset(s0, 40.0f, 50.0f, bCustom ? 55.0f : 60.0f);
    mreset(mHitman);
    GetRootMat(mHitman);
    vreset(vHitman);
    GetRootPoint(vHitman);
    int32 iControl = m_pBaseGeom->m_lControl & (COLIMASK_All | COLIMASK_Sight);
    m_pBaseGeom->SetControl(0, iControl);
    {
        COLI coli;
        v3copy(coli.lp, vHitman);
        coli.lp[1] = vHitman[1] + 10.0f;
        zmath::vset(coli.ln, 0.0f, -20.0f, 0.0f);
        bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
        m_pBaseGeom->SetControl(iControl, 0);
        if (!bColi) {
            return false;
        }
    }
    while (!bCanUnpackSniper && iCount < 8) {
        V3 vDir;
        char Data[102400];
        ZCollisionBox *pCollisionBox;
        V3 p1;
        V3 p2;
        V3 p3;
        V3 p4;
        V3 p5;
        V3 p6;
        V3 p7;
        V3 v1;
        V3 v2;
        V3 v3;
        V3 v4;
        SExtendedImpactInfo Impact;
        switch (iCount) {
        case 0:
            zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
            break;
        case 1:
            zmath::vset(vDir, 1.0f, 0.0f, -1.0f);
            break;
        case 2:
            zmath::vset(vDir, 1.0f, 0.0f, 0.0f);
            break;
        case 3:
            zmath::vset(vDir, 1.0f, 0.0f, 1.0f);
            break;
        case 4:
            zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
            break;
        case 5:
            zmath::vset(vDir, -1.0f, 0.0f, 1.0f);
            break;
        case 6:
            zmath::vset(vDir, -1.0f, 0.0f, 0.0f);
            break;
        case 7:
            zmath::vset(vDir, -1.0f, 0.0f, -1.0f);
            break;
        }
        if (!bAxisAlligned) {
            GetRootVect(vDir);
            vnorm(vDir);
            vneg(vDir);
        } else {
            vnorm(vDir);
        }
        createmat(m0, vDir, 0);
        p0[1] = p0[0] = 0.0f;
        p0[2] = -s0[2];
        vmmul(p0, m0);
        vadd(p0, vHitman);
        pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
        pCollisionBox->SetBox(m0, p0, s0);
        pCollisionBox->GetStrips(COLIMASK_Sight | COLIMASK_Hero);
        zmath::vset(p1, 0.0f, 7.0f, 0.0f);
        zmath::vset(p2, 0.0f, 7.0f, -s0[2] * 2.0f);
        zmath::vset(p3, s0[0], 7.0f, 0.0f);
        zmath::vset(p4, s0[0], 7.0f, -s0[2] * 2.0f);
        zmath::vset(p5, -s0[0], 7.0f, 0.0f);
        zmath::vset(p6, -s0[0], 7.0f, -s0[2] * 2.0f);
        zmath::vset(p7, 0.0f, 32.0f, -s0[2] * 2.0f);
        vmmul(p1, m0);
        vmmul(p2, m0);
        vmmul(p3, m0);
        vmmul(p4, m0);
        vmmul(p5, m0);
        vmmul(p6, m0);
        vmmul(p7, m0);
        vadd(p1, vHitman);
        vadd(p2, vHitman);
        vadd(p3, vHitman);
        vadd(p4, vHitman);
        vadd(p5, vHitman);
        vadd(p6, vHitman);
        vadd(p7, vHitman);
        vsub(v1, p2, p1);
        vsub(v2, p4, p3);
        vsub(v3, p6, p5);
        zmath::vset(v4, 0.0f, -50.0f, 0.0f);
        Impact.Reset();
        bool bColi1 = pCollisionBox->CalcLineCollision(&Impact, p1, v1, true);
        Impact.Reset();
        bool bColi2 = pCollisionBox->CalcLineCollision(&Impact, p3, v2, true);
        Impact.Reset();
        bool bColi3 = pCollisionBox->CalcLineCollision(&Impact, p5, v3, true);
        Impact.Reset();
        bool bColi4 = pCollisionBox->CalcLineCollision(&Impact, p7, v4, true);
        if (!bColi1 && !bColi2 && !bColi3 && bColi4) {
            bCanUnpackSniper = true;
        }
        iCount++;
        ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    }
    if (bCanUnpackSniper) {
        if (iCount >= 2 || bAxisAlligned) {
            if (!m_bPackSuitcase) {
                Animation::Header *pAnim = iCount < 5 ? m_pAnimTurnLeft : m_pAnimTurnRight;
                if (!m_pMovementGuideToMatPos->GuideToMatPos(m0, vHitman, pAnim, 0.0f)) {
                    return false;
                }
                m_pMovementGuideToMatPos->UseColi(true);
                GetHM3GameData()->GetGUI()->DisableInventory();
                DisableControls(0);
                SetInputActive(true);
                m_bSuitcasePackUnpackActive = true;
                m_bSuitcasePackUnpackInitialPosReached = false;
            } else {
                SetRootTMParent(m0, vHitman);
            }
        } else {
            if (!m_bPackSuitcase) {
                m_pMovementGuideToMatPos->m_bPosReached = false;
                m_bSuitcasePackUnpackActive = true;
                m_bSuitcasePackUnpackInitialPosReached = true;
            }
        }
    } else if (!bAxisAlligned) {
        return CanUnpackSniper(bCustom, true);
    }
    return bCanUnpackSniper;
}
