// pc_models in a disc run (pcmodelssdl.h).
#include "engine/system/_sdl/pcmodelssdl.h"
#include "engine/system/_sdl/pcdata/pcmodels.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/zstdlib/filesystem.h"
#include <SDL3/SDL.h>
#include <stdlib.h>

namespace {

enum {
    MODELS_NAME_MAX = 260,
    MODELS_PATH_MAX = SETTINGS_PATH_MAX + 260
};

// The last scene's merged .PRM; bTried also keeps a failure, so GetSize and
// Load do not merge twice.
struct SModelsCache {
    IOLegacyFilesystem_t *pZip;
    char szName[MODELS_NAME_MAX];
    bool bTried;
    uint8 *pData;
    size_t lSize;
};

SModelsCache s_Cache;
SDL_InitState s_MutexInit;
SDL_Mutex *s_pMutex;

// Loader threads can ask for their first .PRM at the same time.
SDL_Mutex *ModelsMutex()
{
    if (SDL_ShouldInit(&s_MutexInit)) {
        s_pMutex = SDL_CreateMutex();
        SDL_SetInitialized(&s_MutexInit, true);
    }
    return s_pMutex;
}

void NormaliseName(const char *pszName, char *pszOut)
{
    uint32 i = 0;
    for (; pszName[i] && i + 1 < MODELS_NAME_MAX; i++)
        pszOut[i] = pszName[i] == '\\' ? '/' : static_cast<char>(SDL_tolower(pszName[i]));
    pszOut[i] = 0;
}

void Drop()
{
    free(s_Cache.pData);
    SDL_zero(s_Cache);
}

void LogLine(void *, const char *pszLine)
{
    SDL_Log("pc models: %s", pszLine);
}

uint8 *ReadPs2Member(IOLegacyFilesystem_t *pZip, const char *pszPath, size_t *plSize)
{
    const long int lSize = pZip->GetSize(pszPath);
    if (lSize <= 0)
        return 0;
    uint8 *pData = static_cast<uint8 *>(malloc(static_cast<size_t>(lSize)));
    if (pData && pZip->Load(pszPath, pData, lSize, 0) != lSize) {
        free(pData);
        return 0;
    }
    *plSize = static_cast<size_t>(lSize);
    return pData;
}

// Merges the PC LOD 0 meshes into the PS2 member; 0 when anything fails.
uint8 *Merge(IOLegacyFilesystem_t *pZip, const char *pszPath, size_t *plSize)
{
    char szZip[MODELS_PATH_MAX];
    if (!PcSceneZipPath(pszPath, szZip, sizeof(szZip))) {
        SDL_Log("pc models: no PC scene for %s", pszPath);
        return 0;
    }
    const uint64 lStart = SDL_GetTicksNS();
    size_t lPs2Size = 0;
    uint32 lPcSize = 0, lMatSize = 0;
    uint8 *pPs2 = ReadPs2Member(pZip, pszPath, &lPs2Size);
    uint8 *pPc = PcSceneZipMember(szZip, ".prm", &lPcSize);
    uint8 *pMat = PcSceneZipMember(szZip, ".mat", &lMatSize);
    uint8 *pOut = 0;
    size_t lOut = 0;
    if (!pPs2 || !pPc || !pMat) {
        SDL_Log("pc models: cannot read %s", !pPs2 ? pszPath : szZip);
    } else {
        SPcModelsReport Report;
        if (PcMergeCharacterModels(pPs2, lPs2Size, pPc, lPcSize, pMat, lMatSize, &pOut, &lOut, &Report, LogLine, 0)) {
            SDL_Log("pc models: %s: %u of %u characters with the PC LOD 0 meshes (%u stay PS2), LOD 0 %u -> %u triangles, %u sub-prims, "
                    "%u PC-only layers left out, handles %u -> %u, %u to %u bytes, %.0f ms",
                pszPath, Report.lMerged, Report.lCharacters, Report.lRejected, Report.lTrianglesPs2, Report.lTrianglesPc,
                Report.lSubPrimsAdded, Report.lObjectsLeftOut, Report.lHandlesIn, Report.lHandlesOut, static_cast<uint32>(lPs2Size),
                static_cast<uint32>(lOut), (SDL_GetTicksNS() - lStart) / 1e6);
        } else {
            SDL_Log("pc models: %s stays the PS2's: %s", pszPath, Report.szError);
        }
    }
    SDL_free(pPc);
    SDL_free(pMat);
    free(pPs2);
    *plSize = lOut;
    return pOut;
}

} // namespace

const uint8 *PcModelsMember(IOLegacyFilesystem_t *pZip, const char *pszPath, size_t *plSize)
{
    const SSettingsSDL &S = Settings();
    if (!S.bPcModels || !SettingsPcInstall()[0] || PcDataActive() || !pZip || !pszPath)
        return 0;
    if (!PortEndsWithNoCase(pszPath, ".prm"))
        return 0;
    SDL_Mutex *pMutex = ModelsMutex();
    char szKey[MODELS_NAME_MAX];
    NormaliseName(pszPath, szKey);
    SDL_LockMutex(pMutex);
    if (!s_Cache.bTried || s_Cache.pZip != pZip || SDL_strcmp(s_Cache.szName, szKey) != 0) {
        Drop();
        s_Cache.pZip = pZip;
        SDL_strlcpy(s_Cache.szName, szKey, sizeof(s_Cache.szName));
        s_Cache.bTried = true;
        s_Cache.pData = Merge(pZip, pszPath, &s_Cache.lSize);
    }
    const uint8 *pData = s_Cache.pData;
    if (pData)
        *plSize = s_Cache.lSize;
    SDL_UnlockMutex(pMutex);
    return pData;
}

void PcModelsReleaseMember(IOLegacyFilesystem_t *pZip, const char *pszPath)
{
    if (!pszPath)
        return;
    char szKey[MODELS_NAME_MAX];
    NormaliseName(pszPath, szKey);
    SDL_Mutex *pMutex = ModelsMutex();
    SDL_LockMutex(pMutex);
    // A merged member is merged again when the scene loads again; a failure
    // stays marked until another .PRM is asked for.
    if (s_Cache.pZip == pZip && SDL_strcmp(s_Cache.szName, szKey) == 0 && s_Cache.pData)
        Drop();
    SDL_UnlockMutex(pMutex);
}
