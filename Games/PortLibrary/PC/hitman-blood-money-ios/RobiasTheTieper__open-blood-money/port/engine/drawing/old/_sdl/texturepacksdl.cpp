#include "engine/drawing/old/_sdl/texturepacksdl.h"
#include "engine/drawing/old/_sdl/texturemipsdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/settingssdl.h"

enum {
    PACK_PATH_MAX = 1280,
    PACK_SCENE_MAX = 64,
    PACK_ID_COUNT = 65536,
    PACK_MAX_SIZE = 4096,
    PACK_BYTES_PER_PIXEL = 4
};

static const char PACK_HASH_FOLDER[] = "hash";

struct STexturePack {
    char szScene[PACK_SCENE_MAX];
    uint32 aIds[PACK_ID_COUNT / 32];
    uint32 *pHashes;
    uint32 lNrHashes;
    uint32 lHashCapacity;
    bool bHashesListed;
    uint32 lAvailable;
    uint32 lReplaced;
    const char *pszDump;
};

static STexturePack s_Pack;

static const char *PackPath()
{
    return Settings().szTexturePackPath;
}

static bool PackEnabled()
{
    return PackPath()[0] != 0;
}

// The scene key: the scene file's base name without its extension, in lower
// case, so the pack works on case-sensitive file systems.
static void SceneKey(const char *pszSceneFile, char *pszKey, uint32 lKeySize)
{
    pszKey[0] = 0;
    if (!pszSceneFile)
        return;
    const char *pszName = pszSceneFile;
    for (const char *p = pszSceneFile; *p; p++) {
        if (*p == '\\' || *p == '/' || *p == ':')
            pszName = p + 1;
    }
    uint32 lLength = 0;
    for (; pszName[lLength] && pszName[lLength] != '.' && lLength + 1 < lKeySize; lLength++)
        pszKey[lLength] = static_cast<char>(SDL_tolower(static_cast<unsigned char>(pszName[lLength])));
    pszKey[lLength] = 0;
}

static bool ParseNumber(const char *pszName, uint32 lBase, uint32 *plValue)
{
    char *pszEnd = 0;
    unsigned long lValue = SDL_strtoul(pszName, &pszEnd, static_cast<int>(lBase));
    if (pszEnd == pszName || SDL_strcasecmp(pszEnd, ".png") != 0)
        return false;
    *plValue = static_cast<uint32>(lValue);
    return true;
}

static SDL_EnumerationResult SDLCALL ListSceneFile(void *, const char *, const char *pszName)
{
    uint32 lId;
    if (ParseNumber(pszName, 10, &lId) && lId < PACK_ID_COUNT) {
        s_Pack.aIds[lId / 32] |= 1u << (lId % 32);
        s_Pack.lAvailable++;
    }
    return SDL_ENUM_CONTINUE;
}

static SDL_EnumerationResult SDLCALL ListHashFile(void *, const char *, const char *pszName)
{
    uint32 lHash;
    if (SDL_strlen(pszName) != 12 || !ParseNumber(pszName, 16, &lHash))
        return SDL_ENUM_CONTINUE;
    if (s_Pack.lNrHashes == s_Pack.lHashCapacity) {
        s_Pack.lHashCapacity = s_Pack.lHashCapacity ? s_Pack.lHashCapacity * 2 : 256;
        s_Pack.pHashes = static_cast<uint32 *>(SDL_realloc(s_Pack.pHashes, s_Pack.lHashCapacity * sizeof(uint32)));
    }
    s_Pack.pHashes[s_Pack.lNrHashes++] = lHash;
    return SDL_ENUM_CONTINUE;
}

static int SDLCALL CompareHashes(const void *pA, const void *pB)
{
    uint32 lA = *static_cast<const uint32 *>(pA);
    uint32 lB = *static_cast<const uint32 *>(pB);
    return lA < lB ? -1 : lA > lB ? 1
                                  : 0;
}

static bool HasHash(uint32 lHash)
{
    return s_Pack.lNrHashes && SDL_bsearch(&lHash, s_Pack.pHashes, s_Pack.lNrHashes, sizeof(uint32), CompareHashes) != 0;
}

static bool IsFolder(const char *pszPath)
{
    SDL_PathInfo Info;
    return SDL_GetPathInfo(pszPath, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY;
}

void TexturePackBeginScene(const char *pszSceneFile)
{
    if (s_Pack.szScene[0] && (s_Pack.lAvailable || s_Pack.lReplaced))
        SDL_Log("texture pack: %s used %u of %u replacements", s_Pack.szScene, s_Pack.lReplaced, s_Pack.lAvailable);
    SDL_memset(s_Pack.aIds, 0, sizeof(s_Pack.aIds));
    s_Pack.lAvailable = 0;
    s_Pack.lReplaced = 0;
    s_Pack.pszDump = SDL_getenv("OPENBLOOD_TEXTURE_DUMP");
    SceneKey(pszSceneFile, s_Pack.szScene, sizeof(s_Pack.szScene));
    if (!PackEnabled())
        return;
    char szPath[PACK_PATH_MAX];
    if (!s_Pack.bHashesListed) {
        s_Pack.bHashesListed = true;
        SDL_snprintf(szPath, sizeof(szPath), "%s/%s", PackPath(), PACK_HASH_FOLDER);
        if (IsFolder(szPath))
            SDL_EnumerateDirectory(szPath, ListHashFile, 0);
        if (s_Pack.lNrHashes)
            SDL_qsort(s_Pack.pHashes, s_Pack.lNrHashes, sizeof(uint32), CompareHashes);
        SDL_Log("texture pack %s: %u textures by hash", PackPath(), s_Pack.lNrHashes);
    }
    if (!s_Pack.szScene[0])
        return;
    SDL_snprintf(szPath, sizeof(szPath), "%s/%s", PackPath(), s_Pack.szScene);
    if (IsFolder(szPath))
        SDL_EnumerateDirectory(szPath, ListSceneFile, 0);
    SDL_Log("texture pack: %s has %u textures by ID", s_Pack.szScene, s_Pack.lAvailable);
}

// The hash covers the size and level 0 of the decoded RGBA, so it does not
// depend on where the texture sits in its buffer or how the GS stored it.
static uint32 TextureHash(const STextureImageSDL *pDecoded, const uint8 *pPixels)
{
    uint32 Size[2] = { pDecoded->LevelWidth[0], pDecoded->LevelHeight[0] };
    uint32 lCrc = SDL_crc32(0, Size, sizeof(Size));
    return SDL_crc32(lCrc, pPixels + pDecoded->LevelOffset[0], static_cast<size_t>(Size[0]) * Size[1] * PACK_BYTES_PER_PIXEL);
}

static bool IsOpaque(const STextureImageSDL *pDecoded, const uint8 *pPixels)
{
    const uint8 *pLevel = pPixels + pDecoded->LevelOffset[0];
    const uint32 lPixels = pDecoded->LevelWidth[0] * pDecoded->LevelHeight[0];
    for (uint32 i = 0; i != lPixels; i++) {
        if (pLevel[i * PACK_BYTES_PER_PIXEL + 3] != 0xff)
            return false;
    }
    return true;
}

static void SavePng(const char *pszFolder, const char *pszName, const uint8 *pPixels, uint32 lWidth, uint32 lHeight)
{
    char szPath[PACK_PATH_MAX];
    SDL_snprintf(szPath, sizeof(szPath), "%s/%s", s_Pack.pszDump, pszFolder);
    SDL_CreateDirectory(szPath);
    SDL_snprintf(szPath, sizeof(szPath), "%s/%s/%s", s_Pack.pszDump, pszFolder, pszName);
    SDL_Surface *pSurface = SDL_CreateSurfaceFrom(static_cast<int>(lWidth), static_cast<int>(lHeight), SDL_PIXELFORMAT_RGBA32,
        const_cast<uint8 *>(pPixels), static_cast<int>(lWidth * PACK_BYTES_PER_PIXEL));
    if (pSurface) {
        SDL_SavePNG(pSurface, szPath);
        SDL_DestroySurface(pSurface);
    }
}

static void DumpTexture(const ZTextureSDL *pTexture, const STextureImageSDL *pDecoded, const uint8 *pPixels, uint32 lHash)
{
    const uint8 *pLevel = pPixels + pDecoded->LevelOffset[0];
    char szName[32];
    if (s_Pack.szScene[0]) {
        SDL_snprintf(szName, sizeof(szName), "%u.png", static_cast<unsigned>(pTexture->m_lTextureId));
        SavePng(s_Pack.szScene, szName, pLevel, pDecoded->LevelWidth[0], pDecoded->LevelHeight[0]);
    }
    SDL_snprintf(szName, sizeof(szName), "%08x.png", lHash);
    SavePng(PACK_HASH_FOLDER, szName, pLevel, pDecoded->LevelWidth[0], pDecoded->LevelHeight[0]);
}

static uint8 *LoadReplacementSurface(SDL_Surface *pLoaded, const char *pszLabel, bool bOpaque, STextureImageSDL *pImage)
{
    if (!pLoaded) {
        SDL_Log("texture pack: %s: %s", pszLabel, SDL_GetError());
        return 0;
    }
    SDL_Surface *pSurface = SDL_ConvertSurface(pLoaded, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(pLoaded);
    if (!pSurface)
        return 0;
    const uint32 lWidth = static_cast<uint32>(pSurface->w);
    const uint32 lHeight = static_cast<uint32>(pSurface->h);
    if (!lWidth || !lHeight || lWidth > PACK_MAX_SIZE || lHeight > PACK_MAX_SIZE) {
        SDL_Log("texture pack: %s: %u x %u is not between 1 and %d", pszLabel, lWidth, lHeight, PACK_MAX_SIZE);
        SDL_DestroySurface(pSurface);
        return 0;
    }
    const uint32 lSize = TextureMipLayout(lWidth, lHeight, pImage);
    uint8 *pPixels = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pPixels) {
        SDL_DestroySurface(pSurface);
        return 0;
    }
    for (uint32 y = 0; y != lHeight; y++)
        SDL_memcpy(pPixels + y * lWidth * PACK_BYTES_PER_PIXEL, static_cast<const uint8 *>(pSurface->pixels) + y * pSurface->pitch,
            lWidth * PACK_BYTES_PER_PIXEL);
    SDL_DestroySurface(pSurface);
    // A PS2 texture without transparency stays opaque: the PC's textures use
    // their alpha for other things (specular masks) that the PS2 draw would
    // take as transparency.
    if (bOpaque) {
        for (uint32 i = 0; i != lWidth * lHeight; i++)
            pPixels[i * PACK_BYTES_PER_PIXEL + 3] = 0xff;
    }
    TextureBuildMips(pPixels, pImage, false);
    return pPixels;
}

static uint8 *LoadReplacement(const char *pszPath, bool bOpaque, STextureImageSDL *pImage)
{
    return LoadReplacementSurface(SDL_LoadPNG(pszPath), pszPath, bOpaque, pImage);
}

static uint8 *LoadReplacementMemory(const void *pData, size_t lSize, const char *pszLabel, bool bOpaque, STextureImageSDL *pImage)
{
    SDL_IOStream *pIo = SDL_IOFromConstMem(pData, lSize);
    if (!pIo)
        return 0;
    return LoadReplacementSurface(SDL_LoadPNG_IO(pIo, true), pszLabel, bOpaque, pImage);
}

bool TexturePackActive()
{
    return PackEnabled() || ModVfsHasPrefix("assets/textures/") || s_Pack.pszDump;
}

uint8 *TexturePackReplace(const ZTextureSDL *pTexture, const STextureImageSDL *pDecoded, const uint8 *pDecodedPixels,
    STextureImageSDL *pImage)
{
    // Only when an active mod ships textures: otherwise every texture would
    // be hashed and looked up twice for nothing.
    const bool bModActive = ModVfsHasPrefix("assets/textures/");
    const bool bEnabled = PackEnabled();
    if ((!bEnabled && !bModActive && !s_Pack.pszDump) || !pDecoded->lLevels)
        return 0;
    // The dot3 pass reads normal maps as (nx, ny, nz, w); a colour picture in
    // their place would light the surface wrongly.
    if (pTexture->m_bIsNormalMap)
        return 0;
    const bool bHashes = s_Pack.lNrHashes != 0;
    const uint32 lHash = (bHashes || bModActive || s_Pack.pszDump) ? TextureHash(pDecoded, pDecodedPixels) : 0;
    if (s_Pack.pszDump)
        DumpTexture(pTexture, pDecoded, pDecodedPixels, lHash);
    const uint32 lId = pTexture->m_lTextureId;

    // 1. Active mods VFS (supports .zip/.obmod and folder mods in load order).
    if (bModActive) {
        char szRel[160];
        void *pModPng = 0;
        size_t lModSize = 0;
        if (s_Pack.szScene[0]) {
            SDL_snprintf(szRel, sizeof(szRel), "assets/textures/%s/%u.png", s_Pack.szScene, static_cast<unsigned>(lId));
            pModPng = ModVfsReadFile(szRel, &lModSize);
        }
        if (!pModPng) {
            SDL_snprintf(szRel, sizeof(szRel), "assets/textures/%s/%08x.png", PACK_HASH_FOLDER, lHash);
            pModPng = ModVfsReadFile(szRel, &lModSize);
        }
        if (pModPng) {
            *pImage = *pDecoded;
            uint8 *pPixels = LoadReplacementMemory(pModPng, lModSize, szRel, IsOpaque(pDecoded, pDecodedPixels), pImage);
            SDL_free(pModPng);
            if (pPixels) {
                s_Pack.lReplaced++;
                return pPixels;
            }
            *pImage = *pDecoded;
        }
    }

    if (!bEnabled)
        return 0;
    char szPath[PACK_PATH_MAX];
    if (lId < PACK_ID_COUNT && (s_Pack.aIds[lId / 32] >> (lId % 32)) & 1)
        SDL_snprintf(szPath, sizeof(szPath), "%s/%s/%u.png", PackPath(), s_Pack.szScene, static_cast<unsigned>(lId));
    else if (bHashes && HasHash(lHash))
        SDL_snprintf(szPath, sizeof(szPath), "%s/%s/%08x.png", PackPath(), PACK_HASH_FOLDER, lHash);
    else
        return 0;
    *pImage = *pDecoded;
    uint8 *pPixels = LoadReplacement(szPath, IsOpaque(pDecoded, pDecodedPixels), pImage);
    if (!pPixels) {
        *pImage = *pDecoded;
        return 0;
    }
    s_Pack.lReplaced++;
    return pPixels;
}
