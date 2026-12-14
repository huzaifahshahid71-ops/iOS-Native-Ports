// Test hook for pc_animations (docs/guide/enhancements.md#pc-animations,
// docs/internals/formats/anm.md). OPENBLOOD_PCANIM_TEST=airrifle gives 47 the
// air rifle (Rifle_Airrifle_Tranquilizer_01) and its darts, puts it in his
// hands, reloads it, and then turns to the first-person camera, logging
// "pcanim test:" lines with the animations the game picks:
//   - the weapon template's reload and first-person names (from the .PRP),
//   - whether the scene's templates have them (ZAnimTemplatesNames),
//   - ZHM3WeaponsControl's reload animation (UpdateWeaponInfo: the
//     template's, or the weapon type's default /Reload/Rifle_AK),
//   - ZHitman3::GetAimAnim in first person (the template's
//     /FirstPerson/UB_1P_Hold_AirRifle, or ZLNKWHANDS::GetAimAnim's).
// The reload starts at frame 300 and the first-person camera at 520, so
// OPENBLOOD_CAPTURE_DIR captures around those frames show them. Without the
// variable nothing here runs.
#include "engine/debug/_sdl/pcanimtestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zanimfile.h"
#include "engine/animation/animation.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

OBM_PRIVATE_MEMBER(PcAnimFirstPersonAim, ZHM3ItemTemplateWeapon, ZRTString, m_pAnimName1stPersonAim);

namespace {

const char *const s_pszAirRifle = "Rifle_Airrifle_Tranquilizer_01";

const char *s_pszScenario;
uint32 s_lHitmanFrames;
ZItem *s_pRifle;
const Animation::Header *s_pLastReload;
bool s_bReloading;

const char *HeaderName(const Animation::Header *pHeader)
{
    return pHeader && pHeader->m_Name ? pHeader->m_Name : "none";
}

ZItemTemplate *TemplateNamed(ZHM3GameData *pData, const char *pszName)
{
    for (int32 i = 0; pData && i < pData->GetNumItemTemplates(); i++) {
        ZGEOM *pGeom = pData->GetItemTemplate(i);
        if (pGeom && pGeom->Name() && SDL_strcasecmp(pGeom->Name(), pszName) == 0)
            return static_cast<ZItemTemplate *>(pGeom);
    }
    return 0;
}

void LogTemplate(const char *pszName)
{
    ZAnimTemplatesNames Names = ZAnimTemplatesNames();
    ZAnimVariationHandle Handle;
    Handle.iIndex = -1;
    bool bFound = pszName && pszName[0] && Names.Init() && Names.FindAnimVariationHandle(Handle, pszName);
    SDL_Log("pcanim test: template %s: %s (id %d)", pszName && pszName[0] ? pszName : "(none)", bFound ? "in the scene" : "missing",
        static_cast<int>(Handle.iIndex));
}

void RunAirRifle(ZHM3GameData *pData, ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame == 90) {
        // Air rifles lying in the scene (not carried).
        int32 lLying = 0;
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pGeom = pBase->m_pExtraGeom;
            if (!pGeom || !IsGeomType<ZItem>(pGeom))
                continue;
            ZItem *pItem = static_cast<ZItem *>(pGeom);
            const ZItemTemplate *pTemplate = pItem->GetItemTemplate();
            if (pTemplate && pTemplate->Name() && SDL_strcasecmp(pTemplate->Name(), s_pszAirRifle) == 0) {
                V3 vPos;
                pItem->GetWorldPosition(vPos);
                SDL_Log("pcanim test: air rifle %s in the scene at %.0f, %.0f, %.0f%s", pItem->Name(), vPos[0], vPos[1], vPos[2],
                    pItem->GetItemOwner() ? " (carried)" : "");
                lLying++;
            }
        }
        SDL_Log("pcanim test: %d air rifles in the scene", static_cast<int>(lLying));
    } else if (lFrame == 100) {
        // The air rifle is a template of the scene's weapon groups, which
        // AddItemToInventory creates by name.
        s_pRifle = pHitman->AddItemToInventory(s_pszAirRifle, true);
        ZItemTemplate *pTemplate = s_pRifle ? s_pRifle->GetItemTemplate() : TemplateNamed(pData, s_pszAirRifle);
        SDL_Log("pcanim test: gave %s: %s; %d animations in the scene", s_pszAirRifle, s_pRifle ? "yes" : "no",
            Animation::manager ? Animation::manager->m_Animcount : -1);
        if (!pTemplate)
            return;
        ZHM3ItemTemplateWeapon *pWeapon = static_cast<ZHM3ItemTemplateWeapon *>(pTemplate);
        const char *pszReload = pWeapon->GetAnimNameActorReload(0);
        SDL_Log("pcanim test: reload %s, first person %s, weapon type %d", pszReload ? pszReload : "(none)",
            (pWeapon->*OBM_PRIVATE(PcAnimFirstPersonAim)).GetString(), static_cast<int>(pWeapon->GetWeaponType()));
        LogTemplate(pszReload);
        LogTemplate((pWeapon->*OBM_PRIVATE(PcAnimFirstPersonAim)).GetString());
        SDL_Log("pcanim test: 1st person aim handle %d", static_cast<int>(pWeapon->Get1stPersonAimId().iIndex));
        ZItemTemplateAmmo *pAmmo = pWeapon->GetAmmoTemplate(0);
        ZItem *pDarts = pAmmo ? pHitman->AddItemToInventory(pAmmo) : 0;
        SDL_Log("pcanim test: ammunition %s", pDarts ? pDarts->Name() : "none");
    } else if (lFrame == 175 && s_pRifle && pHitman->GetRHandItem() != s_pRifle) {
        pHitman->UseItem(s_pRifle);
    } else if (lFrame == 290) {
        ZItem *pHand = pHitman->GetRHandItem();
        SDL_Log("pcanim test: right hand %s; reload animation %s; chamber %s", pHand ? pHand->Name() : "empty",
            HeaderName(pHitman->m_RHandWeaponInfo.m_pAnimReloadWeapon), HeaderName(pHitman->m_RHandWeaponInfo.m_pAnimChamberWeapon));
    } else if (lFrame == 300 && s_pRifle && pHitman->GetRHandItem() == s_pRifle) {
        // The darts given at frame 100 are not always counted as a clip of
        // this rifle; the cheat menu's infinite ammunition makes the reload
        // always possible.
        g_pEngineData->m_bInfAmmo = true;
        SDL_Log("pcanim test: reload (%d darts in the magazine, %d for the rifle)",
            static_cast<int>(static_cast<ZItemWeapon *>(s_pRifle)->GetProjectilesInMagazine()),
            static_cast<int>(pHitman->GetAmmoFor(static_cast<ZItemWeapon *>(s_pRifle))));
        // As if the dart had been fired: a reload of a full magazine does
        // not start.
        static_cast<ZItemWeapon *>(s_pRifle)->SetProjectilesInMagazine(0);
        pHitman->CheckReloadWeapon(static_cast<ZItemWeapon *>(s_pRifle), true);
    } else if (lFrame > 300 && lFrame < 500) {
        bool bReloading = pHitman->CurrentLnkActionId() == LNKACTION_ReloadItem || pHitman->CheckActionQueueForId(LNKACTION_ReloadItem);
        if (bReloading != s_bReloading || pHitman->m_RHandWeaponInfo.m_pAnimReloadWeapon != s_pLastReload) {
            SDL_Log("pcanim test: frame %u: %s, reload animation %s", lFrame, bReloading ? "reloading" : "not reloading",
                HeaderName(pHitman->m_RHandWeaponInfo.m_pAnimReloadWeapon));
            s_bReloading = bReloading;
            s_pLastReload = pHitman->m_RHandWeaponInfo.m_pAnimReloadWeapon;
        }
    }
    if ((lFrame == 302 || lFrame == 340 || lFrame == 500) && s_pRifle)
        SDL_Log("pcanim test: frame %u: %d darts in the magazine", lFrame,
            static_cast<int>(static_cast<ZItemWeapon *>(s_pRifle)->GetProjectilesInMagazine()));
    if (lFrame == 520) {
        SDL_Log("pcanim test: first-person camera");
        pHitman->CameraControl()->SetCurrentCameraMode(ZHM3Camera::e1stPersonCamera);
    } else if (lFrame == 560 || lFrame == 640) {
        Animation::Header *pRecoil = 0;
        uint32 lFlags = 0;
        Animation::Header *pAim = pHitman->GetAimAnim(&pRecoil, lFlags);
        SDL_Log("pcanim test: frame %u: first person %s; aim %s, recoil %s", lFrame, pHitman->IsFirstPersonCamera() ? "on" : "off",
            HeaderName(pAim), HeaderName(pRecoil));
    }
}

} // namespace

void PcAnimationsTestFrame()
{
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_PCANIM_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (!s_pszScenario[0])
        return;
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive) {
        s_lHitmanFrames = 0;
        return;
    }
    const uint32 lFrame = ++s_lHitmanFrames;
    if (SDL_strcmp(s_pszScenario, "airrifle") == 0)
        RunAirRifle(pData, pHitman, lFrame);
}
