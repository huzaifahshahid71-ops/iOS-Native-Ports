// The PC version's HUD size (pc_hud_size; pchudsdl.h).
#include "hitman3/gui/_sdl/pchudsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/enginedata/gamedata.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

static const ZCAMERA *s_pHudCamera;

// The HUD area: its left edge in logical pixels, its width in logical pixels and
// its size in window pixels.
static bool HudArea(float *pfLeft, float *pfWidth, float *pfPixelsW, float *pfPixelsH)
{
    if (!Settings().bPcHudSize)
        return false;
    return GpuHudArea(pfLeft, pfWidth, pfPixelsW, pfPixelsH) && *pfPixelsW > 0.0f && *pfPixelsH > 0.0f;
}

bool PortPcHudSize()
{
    float fLeft, fWidth, fPixelsW, fPixelsH;
    return HudArea(&fLeft, &fWidth, &fPixelsW, &fPixelsH);
}

void PortPcHudResolution(float *pfWidth, float *pfHeight)
{
    float fLeft, fWidth;
    if (HudArea(&fLeft, &fWidth, pfWidth, pfHeight))
        return;
    *pfWidth = static_cast<float>(g_pSysInterface->m_lResolution[0]);
    *pfHeight = static_cast<float>(g_pSysInterface->m_lResolution[1]);
}

void PortPcHudFromLogical(float *pfX, float *pfY)
{
    float fLeft, fWidth, fPixelsW, fPixelsH;
    if (!HudArea(&fLeft, &fWidth, &fPixelsW, &fPixelsH))
        return;
    *pfX = (*pfX - fLeft) * fPixelsW / fWidth;
    *pfY = *pfY * fPixelsH / static_cast<float>(g_pSysInterface->m_lResolution[1]);
}

static float s_fPlacedWidth;
static float s_fPlacedHeight;

void PortPcHudPlaced(float fWidth, float fHeight)
{
    s_fPlacedWidth = fWidth;
    s_fPlacedHeight = fHeight;
}

bool PortPcHudPlacedFor(float fWidth, float fHeight, float *pfOldWidth, float *pfOldHeight)
{
    if (fWidth == s_fPlacedWidth && fHeight == s_fPlacedHeight)
        return false;
    *pfOldWidth = s_fPlacedWidth;
    *pfOldHeight = s_fPlacedHeight;
    s_fPlacedWidth = fWidth;
    s_fPlacedHeight = fHeight;
    return true;
}

void PortPcHudSetCamera(const ZCAMERA *pCamera)
{
    s_pHudCamera = pCamera;
}

bool PortPcHudCameraScale(const ZCAMERA *pCamera, float *pfLeft, float *pfScaleX, float *pfScaleY)
{
    if (!pCamera || pCamera != s_pHudCamera)
        return false;
    float fWidth, fPixelsW, fPixelsH;
    if (!HudArea(pfLeft, &fWidth, &fPixelsW, &fPixelsH))
        return false;
    *pfScaleX = fWidth / fPixelsW;
    *pfScaleY = static_cast<float>(g_pSysInterface->m_lResolution[1]) / fPixelsH;
    return true;
}

OBM_PRIVATE_MEMBER(XmlGuiBackgroundCam, ZXMLGUISystem, ZCAMERA *, m_pBackgroundCam);
OBM_PRIVATE_MEMBER(XmlGuiMenuCam, ZXMLGUISystem, ZCAMERA *, m_pMenuCam);
OBM_PRIVATE_MEMBER(XmlGuiDialogCam, ZXMLGUISystem, ZCAMERA *, m_pDialogCam);
OBM_PRIVATE_MEMBER(XmlGuiTrcCam, ZXMLGUISystem, ZCAMERA *, m_pTRCCam);
OBM_PRIVATE_MEMBER(XmlGuiGot3dBackground, ZXMLGUISystem, bool, m_bGot3dBackground);

bool PortMenuShows3DItems(const char *pszName)
{
    if (!pszName || !*pszName)
        return false;
    return strcmp(pszName, "InventoryMenu") == 0 ||
        strcmp(pszName, "WeaponSelectMenu") == 0 ||
        strcmp(pszName, "WeaponDetailsMenu") == 0 ||
        strcmp(pszName, "CustomWeaponMenu") == 0 ||
        strcmp(pszName, "WeaponUpgradeMenu") == 0 ||
        strcmp(pszName, "ItemUpgradeMenu") == 0;
}

bool PortPcMenuCameraScale(const ZCAMERA *pCamera, float *pfScaleX, float *pfScaleY)
{
    if (!pCamera || !Settings().bPcHudSize || !g_pGameData || !g_pGameData->GetMenuElements())
        return false;
    ZXMLGUISystem *pMenus = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    if (!pMenus || pMenus->GetNumOfWindows() <= 0)
        return false;
    const bool bIsBackground = (pCamera == pMenus->*OBM_PRIVATE(XmlGuiBackgroundCam)) &&
        !(pMenus->*OBM_PRIVATE(XmlGuiGot3dBackground));
    if (!bIsBackground &&
        pCamera != pMenus->*OBM_PRIVATE(XmlGuiMenuCam) &&
        pCamera != pMenus->*OBM_PRIVATE(XmlGuiDialogCam) &&
        pCamera != pMenus->*OBM_PRIVATE(XmlGuiTrcCam))
        return false;
    IWindowInterface *pTop = pMenus->GetTopWindow();
    if (pTop && PortMenuShows3DItems(pTop->GetName()))
        return false;
    float fLeft, fWidth, fPixelsW, fPixelsH;
    if (!HudArea(&fLeft, &fWidth, &fPixelsW, &fPixelsH))
        return false;
    const float fScaleX = SDL_min(fWidth / fPixelsW, 1.0f);
    const float fScaleY = SDL_min(static_cast<float>(g_pSysInterface->m_lResolution[1]) / fPixelsH, 1.0f);
    if (fScaleX >= 0.999f && fScaleY >= 0.999f)
        return false;
    *pfScaleX = fScaleX;
    *pfScaleY = fScaleY;
    return true;
}

bool PortPcMenuScale(float *pfScaleX, float *pfScaleY)
{
    if (!g_pGameData || !g_pGameData->GetMenuElements())
        return false;
    ZXMLGUISystem *pMenus = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    return pMenus && PortPcMenuCameraScale(pMenus->*OBM_PRIVATE(XmlGuiMenuCam), pfScaleX, pfScaleY);
}
