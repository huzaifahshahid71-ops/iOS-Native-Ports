#include "engine/system/_ps2/dot.h"
#include "openblood/replaceable.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zwindows/xmlinterface/system/menu3dcam.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "hitman3/gui/menu/elements/weapondetails.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/gui/guitool.h"
#include "engine/zwindows/interface.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/system/minmaxoperator.h"

static const char *WEAPONDETAILS =
    "WEAPONDETAILS_1={WeaponDetailsPanX=ana(gc,leftx);"
    "WeaponDetailsPanY=ana(gc,lefty);"
    "WeaponDetailsRotateX=ana(gc,rightx);"
    "WeaponDetailsRotateY=ana(gc,righty);"
    "WeaponDetailsZoomIn=hold(gc,up);"
    "WeaponDetailsZoomOut=hold(gc,down);};";
static Action::ZStaticBinds ZWeaponDetailsBinds(WEAPONDETAILS);

// 0x003d4584: ZWeaponDetails::ZWeaponDetails (184 bytes)
ZWeaponDetails::ZWeaponDetails()
    : m_pWeaponDetailsGroup(0), m_pItem(0), m_bShowViewSpace(false),
      m_PanX("WeaponDetailsPanX"), m_PanY("WeaponDetailsPanY"),
      m_RotateX("WeaponDetailsRotateX"), m_RotateY("WeaponDetailsRotateY"),
      m_ZoomIn("WeaponDetailsZoomIn"), m_ZoonOut("WeaponDetailsZoomOut") {
    m_v2ViewPortSize[1] = 0.0f;
    m_fLastMoveTime = 0.0f;
    m_v2ViewPortSize[0] = 0.0f;
    m_fIdleTime = 2.0f;
}

// 0x003d463c: ZWeaponDetails::Setup (552 bytes)
ZGUIElementLink ZWeaponDetails::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pWeaponCam = pResourceManager->GetMenu3DCam();
    V3 v3ParentPos;
    pParent->GetPos(v3ParentPos);
    V2 v2ViewPortPos = { v3ParentPos[0] + v2Pos[0], v3ParentPos[1] + v2Pos[1] };
    m_pWeaponCam->SetViewPort(v2ViewPortPos, m_v2ViewPortSize);
    m_pWeaponCam->ClearBackground(m_bShowViewSpace);
    m_pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    SCurrentDetailedWeapon DetailedWeapon = SCurrentDetailedWeapon(m_pHM3MenuElements->GetCurrentDetailedWeapon());
    EHM3ItemType eItemType = static_cast<EHM3ItemType>(DetailedWeapon.iCurrentDetailedWeapon);
    m_pWeaponDetailsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "WeaponDetails")));
    m_pItem = GetItem(eItemType);
    if (m_pItem) {
        V3 v3Cen;
        ZGUITool::GetCenSize(m_pItem, v3Cen, m_v3Size);
        vneg(v3Cen);
        m_pItem->SetPos(v3Cen);
        m_pWeaponDetailsGroup->AttachGeom(m_pItem, true);
        m_pWeaponCam->AttachGeomToCamParent(m_pWeaponDetailsGroup);
    }
    Reset();
    AddEquippedUpgrades(eItemType, 0);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->AddRecieveAllInput(this);
    m_fLastMoveTime = m_fIdleTime;
    ZGUIElementLink link;
    return link;
}

// 0x003d4864: ZWeaponDetails::Reset (260 bytes)
void ZWeaponDetails::Reset() {
    M33 m33;
    V3 v0 = { 1.0f, 0.0f, 0.0f };
    V3 vup = { 0.0f, 1.0f, 0.0f };
    V3 v3Pos;
    m_fLastMoveTime = 0.0f;
    m_fDeltaX = 0.0f;
    m_fDeltaY = 0.0f;
    createmat(m33, v0, vup);
    m_pWeaponDetailsGroup->SetMat(m33);
    vmmul(m_v3SizeTransformed, m_v3Size, m33);
    vabs(m_v3SizeTransformed);
    ZGUITool::FitInFrustum(v3Pos, m_v3SizeTransformed, m_pWeaponCam->GetCamera(), m_v2ViewPortSize, 1.0f, true);
    m_pWeaponDetailsGroup->SetPos(v3Pos);
    m_fMaxZoomOut = v3Pos[2];
}

// 0x003d4968: ZWeaponDetails::ReleaseResources (116 bytes)
void ZWeaponDetails::ReleaseResources(ZResourceManager *pResourceManager) {
    m_pWeaponCam->DetachGeom(g_pEngineData->m_pRoot);
    if (m_pItem) {
        m_pItem->Delete();
        m_pItem = 0;
    }
    m_pWeaponCam->SetReserved(false);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->RemoveRecieveAllInput(this);
}

// 0x003d49dc: ZWeaponDetails::GetItemTemplate (196 bytes)
ZItemTemplate *ZWeaponDetails::GetItemTemplate(EHM3ItemType eItemType) {
    const char *pszName = ZHM3ItemTool::GetHM3ItemName(eItemType);
    ZItemTemplate *pItemTemplate = 0;
    const char *pszGroups[4] = { "WeaponsGroup", "ItemsGroup", "EquipmentsGroup", 0 };
    const char **pszGroup = pszGroups;
    while (*pszGroup && !pItemTemplate) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), *pszGroup)));
        pszGroup++;
        pItemTemplate = ZHM3ItemTemplate::FindInGroup(pGroup, pszName);
    }
    return pItemTemplate;
}

// 0x003d4aa0: ZWeaponDetails::GetItem (84 bytes)
ZItem *ZWeaponDetails::GetItem(EHM3ItemType eItemType) {
    ZItemTemplate *itemTemplate = GetItemTemplate(eItemType);
    if (itemTemplate) {
        return itemTemplate->CreateItemAndActuallyUseDestinationParameter(m_pWeaponDetailsGroup, ITEM_RESOURCE_ID, false, false);
    }
    return 0;
}

// 0x003d4af4: ZWeaponDetails::readParams (132 bytes)
void ZWeaponDetails::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadFloat(m_v2ViewPortSize[0], atts, "W");
    ReadFloat(m_v2ViewPortSize[1], atts, "H");
    ReadFloat(m_fIdleTime, atts, "IdleTime");
    ReadBool(m_bShowViewSpace, atts, "ShowViewSpace", false);
}

// 0x003d4b78: ZWeaponDetails::Update (1032 bytes)
OBM_FN void ZWeaponDetails::Update(bool bPushed) {
    V3 v3Pos;
    float fDeltaX;
    float fDeltaY;
    M33 m33;

    m_fLastMoveTime += g_pSysInterface->m_fActualTimeDelta;
    m_pWeaponDetailsGroup->GetPos(v3Pos);
    fDeltaX = m_fDeltaX;
    fDeltaY = m_fDeltaY;
    if (m_RotateX.Analog() != 0.0f || m_RotateY.Analog() != 0.0f) {
        m_fLastMoveTime = 0.0f;
    }
    fDeltaX += m_RotateX.Analog();
    fDeltaY += m_RotateY.Analog();
    if (fDeltaX < 0.0f) {
        fDeltaX += 360.0f;
    }
    if (360.0f < fDeltaX) {
        fDeltaX -= 360.0f;
    }
    if (fDeltaY < 0.0f) {
        fDeltaY += 360.0f;
    }
    if (360.0f < fDeltaY) {
        fDeltaY -= 360.0f;
    }
    if (m_PanX.Analog() != 0.0f || m_PanY.Analog() != 0.0f) {
        m_fLastMoveTime = 0.0f;
    }
    float fPoxX = v3Pos[0] + m_PanX.Analog() * 0.2f;
    if (fPoxX < m_v3SizeTransformed[0] && -m_v3SizeTransformed[0] < fPoxX) {
        v3Pos[0] = fPoxX;
    }
    float fPosY = v3Pos[1] - m_PanY.Analog() * 0.2f;
    if (fPosY < m_v3SizeTransformed[1] && -m_v3SizeTransformed[1] < fPosY) {
        v3Pos[1] = fPosY;
    }
    if (m_ZoomIn.Digital()) {
        m_fLastMoveTime = 0.0f;
        v3Pos[2] -= 2.0f;
    }
    if (m_ZoonOut.Digital()) {
        if (v3Pos[2] < m_fMaxZoomOut) {
            v3Pos[2] += 2.0f;
        }
        m_fLastMoveTime = 0.0f;
    }
    V3 v0 = { 1.0f, 0.0f, 0.0f };
    V3 vup = { 0.0f, 1.0f, 0.0f };
    M33 m33RotX;
    M33 m33RotY;
    createmat(m33, v0, vup);
    mrotaxis(fDeltaY, 1.0f, 0.0f, 0.0f, m33RotX);
    mrotaxis(fDeltaX, 0.0f, 1.0f, 0.0f, m33RotY);
    mmmul(m33RotX, m33RotY);
    mmmul(m33, m33RotX);
    CollideWithCamNearPlane(v3Pos, m33);
    m_pWeaponDetailsGroup->SetMat(m33);
    m_pWeaponDetailsGroup->SetPos(v3Pos);
    m_fDeltaX = fDeltaX;
    m_fDeltaY = fDeltaY;
    SCurrentDetailedWeapon CurrentDetailWeapon = SCurrentDetailedWeapon(m_pHM3MenuElements->GetCurrentDetailedWeapon());
    if (CurrentDetailWeapon.bReset) {
        Reset();
        CurrentDetailWeapon.bReset = false;
        m_pHM3MenuElements->SetCurrentDetailedWeapon(CurrentDetailWeapon);
    }
    if (m_fLastMoveTime > m_fIdleTime) {
        m_fLastMoveTime = 2.0f;
        m_fDeltaX += g_pSysInterface->m_fActualTimeDelta * 10.0f;
        if (180.0f < m_fDeltaY) {
            m_fDeltaY += g_pSysInterface->m_fActualTimeDelta * 10.0f;
        } else {
            m_fDeltaY -= g_pSysInterface->m_fActualTimeDelta * 10.0f;
        }
    }
}

// 0x003d4f80: ZWeaponDetails::CollideWithCamNearPlane (592 bytes)
void ZWeaponDetails::CollideWithCamNearPlane(V3 &v3Pos, const float (&aBounds)[9]) {
    ZCAMERA *pCamera = m_pWeaponCam->GetCamera();
    V3 v3PointOnNearPlane;
    pCamera->GetPos(v3PointOnNearPlane);
    V3 v3NearPlaneNormal = { 0.0f, 0.0f, 1.0f };
    M33 m33Cam;
    V3 v3VectorToNearPlan;
    V3 aVertices[8];
    bool bCollideWithPlane = false;
    float fDistanceToPlane = 0.0f;
    int i;

    pCamera->GetMat(m33Cam);
    vmmul(v3NearPlaneNormal, m33Cam);
    vscalar(v3VectorToNearPlan, v3NearPlaneNormal, pCamera->Near + 5.0f);
    vadd(v3PointOnNearPlane, v3VectorToNearPlan);

    float fSizeX = m_v3Size[0];
    float fSizeY = m_v3Size[1];
    float fSizeZ = m_v3Size[2];
    aVertices[0][0] = fSizeX;
    aVertices[0][1] = fSizeY;
    aVertices[0][2] = fSizeZ;
    aVertices[1][0] = fSizeX;
    aVertices[1][1] = fSizeY;
    aVertices[1][2] = -fSizeZ;
    aVertices[2][0] = fSizeX;
    aVertices[2][1] = -fSizeY;
    aVertices[2][2] = fSizeZ;
    aVertices[3][0] = fSizeX;
    aVertices[3][1] = -fSizeY;
    aVertices[3][2] = -fSizeZ;
    aVertices[4][0] = -fSizeX;
    aVertices[4][1] = fSizeY;
    aVertices[4][2] = fSizeZ;
    aVertices[5][0] = -fSizeX;
    aVertices[5][1] = fSizeY;
    aVertices[5][2] = -fSizeZ;
    aVertices[6][0] = -fSizeX;
    aVertices[6][1] = -fSizeY;
    aVertices[6][2] = fSizeZ;
    aVertices[7][0] = -fSizeX;
    aVertices[7][1] = -fSizeY;
    aVertices[7][2] = -fSizeZ;

    for (i = 0; i < 8; i++) {
        V3 v3VectorBoxVertexNearPlane;
        vmmul(aVertices[i], aBounds);
        vadd(aVertices[i], v3Pos);
        vsub(v3VectorBoxVertexNearPlane, aVertices[i], v3PointOnNearPlane);
        float fDistance = ZDot(v3VectorBoxVertexNearPlane, v3NearPlaneNormal);
        if (fDistance < 0.0f) {
            fDistanceToPlane = ZMIN(fDistanceToPlane, fDistance);
            bCollideWithPlane = true;
        }
    }
    if (bCollideWithPlane) {
        v3Pos[2] = v3Pos[2] - fDistanceToPlane;
    }
}

// 0x003d51d0: ZWeaponDetails::AddEquippedUpgrades (216 bytes)
void ZWeaponDetails::AddEquippedUpgrades(EHM3ItemType eItemType, int iSingleUpgrade) {
    if (!ZHM3ItemTool::IsCustomWeapon(eItemType)) {
        return;
    }
    ZHM3ItemWeaponCustom *pCustomWeapon = static_cast<ZHM3ItemWeaponCustom *>(m_pItem);
    pCustomWeapon->ClearUpgrades();
    if (iSingleUpgrade) {
        pCustomWeapon->AddUpgrade(static_cast<EUpgradeType>(iSingleUpgrade));
        pCustomWeapon->ApplyUpgrades(true);
        return;
    }
    sSuitcaseItem SuitcaseItem;
    GetHM3GameData()->GetLevelLinking()->GetAvailableItem(eItemType, SuitcaseItem);
    if (SuitcaseItem.lUpgradeMask) {
        ZWeaponUpgradeUtils WeaponUpgrades;
        EUpgradeType upgradeType;
        bool bFirst = true;
        while (WeaponUpgrades.GetNextEnabledUpgrade(SuitcaseItem.ItemType, upgradeType, bFirst)) {
            pCustomWeapon->AddUpgrade(upgradeType);
            bFirst = false;
        }
    }
    pCustomWeapon->ApplyUpgrades(true);
}

// 0x003d52a8: ZResetWeaponDetails::Click (104 bytes)
void ZResetWeaponDetails::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
        SCurrentDetailedWeapon CurrentDetailedWeapon = SCurrentDetailedWeapon(pHM3MenuElements->GetCurrentDetailedWeapon());
        CurrentDetailedWeapon.bReset = true;
        pHM3MenuElements->SetCurrentDetailedWeapon(CurrentDetailedWeapon);
    }
}

// 0x003d5310: __static_initialization_and_destruction_0 (64 bytes)

// 0x003d5350: global constructors keyed to ZWeaponDetails::ZWeaponDetails() (28 bytes)

// 0x0046bec0: ZResetWeaponDetails::SetFocus (8 bytes)
bool ZResetWeaponDetails::SetFocus(bool bForce) { return false; }

