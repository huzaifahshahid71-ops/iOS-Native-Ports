// Port functions that read private state of the game's menus (docs/development/port/overrides.md):
// the menu mouse's hit test (menumousesdl.cpp) and the coin quick key
// (weaponhotkeyssdl.cpp).
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/interface.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "hitman3/gui/_sdl/pchudsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/enginedata/gamedata.h"
#include "hitman3/gui/gfxhandler_hitman3.h"

OBM_PRIVATE_MEMBER(WindowsCameras, ZWINDOWS, LINKSORTREFTAB, m_Cameras);
OBM_PRIVATE_MEMBER(WindowsExternalColi, ZWINDOWS, ZWINGROUP *, m_pExternalMouseColiGroup);

// Whether a group's hidden pieces count for the mouse: the button of a navigator
// with MouseColiOnHiddenObjects (the PC's ZWINGROUP flag +0x50).
static bool GroupMouseColiOnHidden(ZWINGROUP *pGroup)
{
    if (!IsGeomType<ZCONTROL>(pGroup) || !g_pGameData || !g_pGameData->GetMenuElements())
        return false;
    const int32 iId = static_cast<ZCONTROL *>(pGroup)->GetControlId();
    if (iId == -1)
        return false;
    return PortElementMouseColiOnHidden(g_pGameData->GetMenuElements()->GetGUIElement(iId & 0xffff));
}

// ZWINGROUP::GetMouseColi (0x00202504) as the PC version has it (PC 0x54ec90):
// the same walk, but a group with the flag also tests its hidden children.
static void PortGroupMouseColi(ZWINGROUP *pGroup, SMouseColi *pColi, float *p0, float *m0)
{
    if (IsGeomType<ZHM3Button>(pGroup)) {
        pGroup->GetMouseColi(pColi, p0, m0);
        return;
    }
    const bool bHidden = GroupMouseColiOnHidden(pGroup);
    float vPos[3];
    float mMat[9];
    const float *vBasePos = pGroup->m_pBaseGeom->m_vPos;
    vadd(vPos, p0, vBasePos);
    vmmul(vPos, pGroup->m_pBaseGeom->m_mMat);
    mmmul(mMat, m0, pGroup->m_pBaseGeom->m_mMat);
    for (ZBaseGeom *pChild = pGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (pChild->m_lControl & BASEGEOM_Inactive)
            continue;
        if (!bHidden && (pChild->m_lControl & BASEGEOM_Hidden))
            continue;
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (!pGeom)
            continue;
        if (IsGeomType<ZWINGROUP>(pGeom)) {
            ZWINGROUP *pChildGroup = static_cast<ZWINGROUP *>(pGeom);
            if (!(pChildGroup->m_lGroupCon & GROUP_CONTROL_NO_RECURSION))
                PortGroupMouseColi(pChildGroup, pColi, vPos, mMat);
        } else if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->GetMouseColi(pColi, vPos, mMat);
        }
    }
}

// The geom under a position in screen pixels, as the PC version's menu mouse found
// it: each camera's root group (or the external mouse group) tested in the camera's
// viewport.
REF PortMouseHit(ZWINDOWS *pWindows, const float *v2MousePos)
{
    const float fResX = static_cast<float>(g_pSysInterface->m_lResolution[0]);
    const float fResY = static_cast<float>(g_pSysInterface->m_lResolution[1]);
    REF rMouseColi = 0;
    RefRun RRun;
    (pWindows->*OBM_PRIVATE(WindowsCameras)).RunInitPrevRef(&RRun);
    for (REF rCam = (pWindows->*OBM_PRIVATE(WindowsCameras)).RunPrevRef(&RRun); RRun._RunPtr; rCam = (pWindows->*OBM_PRIVATE(WindowsCameras)).RunPrevRef(&RRun)) {
        ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam));
        if (!pCamera)
            continue;
        float fViewport[4];
        pCamera->GetViewport(fViewport);
        V2 vCameraMouse;
        vCameraMouse[0] = v2MousePos[0];
        vCameraMouse[1] = v2MousePos[1];
        float fMenuScaleX, fMenuScaleY;
        if (PortPcMenuCameraScale(pCamera, &fMenuScaleX, &fMenuScaleY)) {
            vCameraMouse[0] = fResX * 0.5f + (v2MousePos[0] - fResX * 0.5f) / fMenuScaleX;
            vCameraMouse[1] = fResY * 0.5f + (v2MousePos[1] - fResY * 0.5f) / fMenuScaleY;
        }
        if (vCameraMouse[0] < fResX * fViewport[0] || fResX * (fViewport[0] + fViewport[2]) < vCameraMouse[0] ||
            fResY * (1.0f - fViewport[1]) < vCameraMouse[1] || vCameraMouse[1] < fResY * ((1.0f - fViewport[1]) - fViewport[3]))
            continue;
        V2 vTransMousePos;
        vTransMousePos[0] = vCameraMouse[0] - fResX * fViewport[2] * 0.5f;
        vTransMousePos[1] = vCameraMouse[1] - fResY * fViewport[3] * 0.5f;
        SMouseColi sColi;
        sColi.rGeom = 0;
        sColi.vColi[2] = 1e38f;
        sColi.pCamera = pCamera;
        ZWINGROUP *pCameraRoot = static_cast<ZWINGROUP *>(pCamera->GetCameraRoot());
        if (!pCameraRoot && !(pWindows->*OBM_PRIVATE(WindowsExternalColi)))
            continue;
        M33 m0;
        V3 p0;
        pCamera->GetRootTM(m0, p0);
        if (pCameraRoot)
            pCameraRoot->GetLocalMatPos(m0, p0);
        vneg(p0);
        v2sub(p0, vTransMousePos);
        mreset(m0);
        ZWINGROUP *pRoot = pWindows->*OBM_PRIVATE(WindowsExternalColi) ? pWindows->*OBM_PRIVATE(WindowsExternalColi) : pCameraRoot;
        // With MouseColiOnHiddenObjects in the menus the port walks the groups
        // itself, as the PC's ZWINGROUP::GetMouseColi does.
        if (PortAnyMouseColiOnHidden())
            PortGroupMouseColi(pRoot, &sColi, p0, m0);
        else
            pRoot->GetMouseColi(&sColi, p0, m0);
        if (sColi.rGeom)
            rMouseColi = sColi.rGeom;
    }
    return rMouseColi;
}

typedef void PortAddCoinFunction();
OBM_PRIVATE_MEMBER(InventoryAddCoin, ZHM3InventoryMenu, PortAddCoinFunction, AddCoin);

// The coin quick key takes the next coin as the PC version does.
void PortAddCoin(ZHM3InventoryMenu *pMenu)
{
    (pMenu->*OBM_PRIVATE(InventoryAddCoin))();
}
