// The environment lights' port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): in the PC version, the PC's light record fix for four
// scenes (docs/development/pc-differences/engine-core.md, ZENVIRONMENT).
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/replaceable.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/system/_sdl/portstring.h"
#include <SDL3/SDL.h>

// The PC compares the scene's name with striwcmp against "*M00_MAIN.zip",
// "*M01_MAIN.zip", "*M04_MAIN.zip" and "*M05_MAIN.zip" (PC 0x4e4bf0). The
// port's scene name is the .gms inside the archive (host0:SCENES\M04\M04_Main.gms),
// so its file name is compared without the extension.
static bool PcStaticShadowColorScene()
{
    static const char *const s_apszScenes[] = { "M00_MAIN", "M01_MAIN", "M04_MAIN", "M05_MAIN" };
    const char *pszScene = g_pEngineData ? g_pEngineData->GetSceneName() : 0;
    if (!pszScene)
        return false;
    const char *pszFile = PortBaseName(pszScene);
    const char *pszDot = SDL_strrchr(pszFile, '.');
    const size_t lLength = pszDot ? static_cast<size_t>(pszDot - pszFile) : SDL_strlen(pszFile);
    for (const char *pszName : s_apszScenes) {
        if (SDL_strlen(pszName) == lLength && SDL_strncasecmp(pszFile, pszName, lLength) == 0)
            return true;
    }
    return false;
}

// Port copy of 0x0017a000: ZENVIRONMENT::ClassInit (360 bytes) (src/engine/geomsbase/zenvironment.cpp)
void ZENVIRONMENT::ClassInit()
{
    if (!(m_lLightCon & ((1 << LIGHT_CHARACTER_LIGHT_BIT) | (1 << LIGHT_CHARACTER_SHADOW_BIT)))) {
        ZGEOM *pEnvLight;
        ZBaseGeom *pContinue = 0;
        // Port: the PC version (PC 0x4e4bf0) gives the character shadow
        // environment of M00, M01, M04 and M05 this environment's static
        // shadow colour (SPrimLight::lStaticShadowColor, when it is not 0)
        // as it finds it. The PC's drop shadows leave that colour's share of
        // the light (shadowmapsdl.cpp), so the fix sets how dark the
        // characters' shadows are in those scenes.
        const bool bPcCopy = PcLightingActive() && PcStaticShadowColorScene();
        while ((pEnvLight = Parent()->FindGeom("*_env_character*", pContinue)) != 0) {
            if (pEnvLight->Parent() == Parent() && (pEnvLight->GetObjectId() & m_Mask) == m_Id) {
                ZENVIRONMENT *pEnvironment = static_cast<ZENVIRONMENT *>(pEnvLight);
                if (pEnvironment->m_lLightCon & (1 << LIGHT_CHARACTER_LIGHT_BIT))
                    m_pCharacterLight = pEnvironment;
                if (pEnvironment->m_lLightCon & (1 << LIGHT_CHARACTER_SHADOW_BIT)) {
                    m_pCharacterShadow = pEnvironment;
                    if (bPcCopy) {
                        const SPrimLight *pOwn = static_cast<const SPrimLight *>(ResolvePrim(PrimHandle()));
                        SPrimLight *pShadow = const_cast<SPrimLight *>(static_cast<const SPrimLight *>(ResolvePrim(pEnvironment->PrimHandle())));
                        if (pOwn && pShadow && pOwn->lStaticShadowColor != 0)
                            pShadow->lStaticShadowColor = pOwn->lStaticShadowColor;
                    }
                }
            }
            pContinue = pEnvLight->BaseGeom();
        }
        if (!m_OnColor || !m_OffColor) {
            SPrimLightEnvironment PrimLight;
            g_pRenderDll->m_pPrimControl->GetEnvironmentLightData(PrimHandle(), &PrimLight);
            if (!m_OnColor)
                m_OnColor = PrimLight.lDiffuseColor;
            if (!m_OnBackColor)
                m_OnBackColor = PrimLight.lDiffuseColorBack;
            if (!m_OffColor)
                m_OffColor = PrimLight.lDiffuseColor;
            if (!m_OffBackColor)
                m_OffBackColor = PrimLight.lDiffuseColorBack;
        }
    }
}
