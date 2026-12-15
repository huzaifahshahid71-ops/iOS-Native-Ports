#include "engine/drawing/old/_sdl/texturecachesdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/texturepacksdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "astcwrap/astcwrap.h"

// A scene's cache file: the header, an entry per installed texture (in the
// order ZRenderDllSDL installs them), then each converted texture's levels,
// ASTC 4 x 4 blocks, largest level first. All little-endian, as every target is.
enum {
    CACHE_MAGIC = 0x4354424f,   // "OBTC"
    // Raise when the conversion or the layout changes, to make every cache
    // again.
    CACHE_VERSION = 1,
    CACHE_SCENE_KEY = 64
};

struct SCacheHeader {
    uint32 lMagic;
    uint32 lVersion;
    uint64 lKey;
    uint32 lCount;
    uint32 lCodec;
};

struct SCacheEntry {
    uint64 lOffset;
    uint32 lSize;
    uint16 usWidth;
    uint16 usHeight;
    uint8 lLevels;
    uint8 bLinear;
    uint8 bPresent;
    uint8 lPad[5];
};

typedef char check_cache_entry_size[(sizeof(SCacheEntry) == 24) ? 1 : -1];
typedef char check_cache_header_size[(sizeof(SCacheHeader) == 24) ? 1 : -1];

struct STextureCacheSDL {
    SDL_Mutex *pMutex;
    // Set once the scene's file can be read: pFile and pEntries stay put
    // until TextureCacheEndScene.
    SDL_AtomicInt Ready;
    SDL_IOStream *pFile;
    SCacheEntry *pEntries;
    uint32 lCount;
    ZTextureSDL *pTextures;
    // The texture data and the conversion working on it.
    const char *pBuffer;
    SDL_GPUDevice *pDevice;
    SDL_Thread *pThread;
    SDL_AtomicInt Cancel;
    SAstcCoder *pCoder;
    uint64 lKey;
    char szScene[CACHE_SCENE_KEY];
    char szPath[USER_FILE_MAX_PATH];
    // OPENBLOOD_TEXTURE_CACHE_TEST: decode what is read back to RGBA8.
    bool bDecodeOnRead;
    SAstcCoder *pDecoder;
};

static STextureCacheSDL s_Cache;

static SDL_Mutex *CacheMutex()
{
    if (!s_Cache.pMutex)
        s_Cache.pMutex = SDL_CreateMutex();
    return s_Cache.pMutex;
}

// m06_main from host0:SCENES\M06\M06_Main.gms.
static void SceneName(const char *pszScene, char *pszOut, size_t lOut)
{
    const char *pszBase = pszScene ? pszScene : "";
    for (const char *p = pszBase; *p; p++) {
        if (*p == '\\' || *p == '/' || *p == ':')
            pszBase = p + 1;
    }
    size_t n = 0;
    for (const char *p = pszBase; *p && *p != '.' && n + 1 < lOut; p++) {
        const char c = static_cast<char>(SDL_tolower(static_cast<unsigned char>(*p)));
        pszOut[n++] = (SDL_isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-') ? c : '_';
    }
    pszOut[n] = 0;
}

static void CacheFolder(char *pszPath)
{
    UserCachePath("texturecache", pszPath);
}

// The scene's texture data and what changes the conversion: generated mips
// and which textures the GPU reads as DXT (those are left out).
static uint64 CacheKey(const char *pBuffer, uint32 lSize, uint32 lCount, bool bBc1, bool bBc2)
{
    uint64 lHash = 0xcbf29ce484222325ull ^ lSize;
    uint32 i = 0;
    for (; i + 8 <= lSize; i += 8) {
        uint64 lWord;
        SDL_memcpy(&lWord, pBuffer + i, 8);
        lHash = (lHash ^ lWord) * 0x100000001b3ull;
        lHash ^= lHash >> 29;
    }
    for (; i != lSize; i++)
        lHash = (lHash ^ static_cast<uint8>(pBuffer[i])) * 0x100000001b3ull;
    const uint64 lFlags = (Settings().bMipmaps ? 1u : 0u) | (bBc1 ? 2u : 0u) | (bBc2 ? 4u : 0u);
    return (lHash ^ (static_cast<uint64>(lCount) << 32) ^ (lFlags << 8) ^ CACHE_VERSION) * 0x9e3779b97f4a7c15ull;
}

// Reads the header and the index of the finished file at s_Cache.szPath, and
// makes them the scene's cache. False when there is none, or it is for other
// data.
static bool OpenCache()
{
    SDL_IOStream *pFile = SDL_IOFromFile(s_Cache.szPath, "rb");
    if (!pFile)
        return false;
    SCacheHeader Header;
    const Sint64 lFileSize = SDL_GetIOSize(pFile);
    bool bValid = SDL_ReadIO(pFile, &Header, sizeof(Header)) == sizeof(Header) && Header.lMagic == CACHE_MAGIC &&
        Header.lVersion == CACHE_VERSION && Header.lKey == s_Cache.lKey && Header.lCount == s_Cache.lCount &&
        Header.lCodec == TEXTURE_CODEC_ASTC_4X4;
    SCacheEntry *pEntries = 0;
    if (bValid) {
        pEntries = static_cast<SCacheEntry *>(SDL_calloc(s_Cache.lCount ? s_Cache.lCount : 1, sizeof(SCacheEntry)));
        bValid = pEntries && SDL_ReadIO(pFile, pEntries, s_Cache.lCount * sizeof(SCacheEntry)) == s_Cache.lCount * sizeof(SCacheEntry);
        for (uint32 i = 0; bValid && i != s_Cache.lCount; i++) {
            const SCacheEntry &Entry = pEntries[i];
            bValid = !Entry.bPresent || (Entry.lLevels && Entry.lLevels <= TEXTURE_MAX_MIPS && Entry.lOffset + Entry.lSize <= static_cast<uint64>(lFileSize));
        }
    }
    if (!bValid) {
        SDL_free(pEntries);
        SDL_CloseIO(pFile);
        return false;
    }
    SDL_LockMutex(CacheMutex());
    s_Cache.pFile = pFile;
    s_Cache.pEntries = pEntries;
    SDL_SetAtomicInt(&s_Cache.Ready, 1);
    SDL_UnlockMutex(CacheMutex());
    return true;
}

static bool WriteZeros(SDL_IOStream *pOut, uint64 lBytes)
{
    static const uint8 s_aZeros[4096] = { 0 };
    while (lBytes) {
        const size_t lChunk = static_cast<size_t>(SDL_min(lBytes, static_cast<uint64>(sizeof(s_aZeros))));
        if (SDL_WriteIO(pOut, s_aZeros, lChunk) != lChunk)
            return false;
        lBytes -= lChunk;
    }
    return true;
}

// Compresses the RGBA8 levels in pPixels to ASTC 4 x 4, malloc'd; *plSize
// gives its size.
static uint8 *Compress(SAstcCoder *pCoder, uint8 *pPixels, const STextureImageSDL &Image, uint32 *plSize)
{
    uint32 lSize = 0;
    for (uint32 i = 0; i != Image.lLevels; i++)
        lSize += TextureCodecLevelSize(TEXTURE_CODEC_ASTC_4X4, Image.LevelWidth[i], Image.LevelHeight[i]);
    uint8 *pOut = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pOut)
        return 0;
    uint32 lOffset = 0;
    for (uint32 i = 0; i != Image.lLevels; i++) {
        const uint32 lLevelSize = TextureCodecLevelSize(TEXTURE_CODEC_ASTC_4X4, Image.LevelWidth[i], Image.LevelHeight[i]);
        if (!AstcCompress(pCoder, pPixels + Image.LevelOffset[i], Image.LevelWidth[i], Image.LevelHeight[i], pOut + lOffset, lLevelSize)) {
            SDL_free(pOut);
            return 0;
        }
        lOffset += lLevelSize;
    }
    *plSize = lSize;
    return pOut;
}

// The conversion: every installed texture the GPU does not read as DXT,
// decoded as it is drawn and compressed, into szPath.part, renamed to szPath
// when all are done, then opened as the scene's cache. A cancelled one is
// deleted, and the scene is converted again the next time it is loaded.
static int SDLCALL ConvertThread(void *)
{
    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_LOW);
    const uint64 lStart = SDL_GetTicksNS();
    char szPart[USER_FILE_MAX_PATH];
    SDL_snprintf(szPart, sizeof(szPart), "%s.part", s_Cache.szPath);
    const uint32 lCount = s_Cache.lCount;
    SCacheEntry *pEntries = static_cast<SCacheEntry *>(SDL_calloc(lCount ? lCount : 1, sizeof(SCacheEntry)));
    SDL_IOStream *pOut = pEntries ? SDL_IOFromFile(szPart, "wb") : 0;
    const uint64 lDataStart = sizeof(SCacheHeader) + static_cast<uint64>(lCount) * sizeof(SCacheEntry);
    bool bOk = pOut && WriteZeros(pOut, lDataStart);
    SAstcCoder *pCoder = bOk ? AstcCoderCreate(0) : 0;
    bOk = bOk && pCoder;
    SDL_LockMutex(CacheMutex());
    s_Cache.pCoder = pCoder;
    SDL_UnlockMutex(CacheMutex());
    uint64 lOffset = lDataStart;
    uint32 lConverted = 0;
    for (uint32 i = 0; bOk && i != lCount && !SDL_GetAtomicInt(&s_Cache.Cancel); i++) {
        const ZTextureSDL *pTexture = &s_Cache.pTextures[i];
        if (!pTexture->m_pRecord || TextureDrawnAsDxt(s_Cache.pDevice, pTexture))
            continue;
        STextureImageSDL Image;
        uint8 *pPixels = TextureDecodeLevels(pTexture, &Image);
        if (!pPixels || Image.lWidth > 0xffff || Image.lHeight > 0xffff) {
            SDL_free(pPixels);
            continue;
        }
        uint32 lSize = 0;
        uint8 *pData = Compress(pCoder, pPixels, Image, &lSize);
        SDL_free(pPixels);
        if (!pData)
            continue;
        bOk = SDL_WriteIO(pOut, pData, lSize) == lSize;
        SDL_free(pData);
        SCacheEntry &Entry = pEntries[i];
        Entry.lOffset = lOffset;
        Entry.lSize = lSize;
        Entry.usWidth = static_cast<uint16>(Image.lWidth);
        Entry.usHeight = static_cast<uint16>(Image.lHeight);
        Entry.lLevels = static_cast<uint8>(Image.lLevels);
        Entry.bLinear = Image.bLinear ? 1 : 0;
        Entry.bPresent = bOk ? 1 : 0;
        lOffset += lSize;
        lConverted++;
    }
    SDL_LockMutex(CacheMutex());
    s_Cache.pCoder = 0;
    SDL_UnlockMutex(CacheMutex());
    AstcCoderFree(pCoder);
    const bool bCancelled = SDL_GetAtomicInt(&s_Cache.Cancel) != 0;
    if (bOk && !bCancelled) {
        SCacheHeader Header;
        SDL_zero(Header);
        Header.lMagic = CACHE_MAGIC;
        Header.lVersion = CACHE_VERSION;
        Header.lKey = s_Cache.lKey;
        Header.lCount = lCount;
        Header.lCodec = TEXTURE_CODEC_ASTC_4X4;
        bOk = SDL_SeekIO(pOut, 0, SDL_IO_SEEK_SET) == 0 && SDL_WriteIO(pOut, &Header, sizeof(Header)) == sizeof(Header) &&
            SDL_WriteIO(pOut, pEntries, lCount * sizeof(SCacheEntry)) == lCount * sizeof(SCacheEntry);
    }
    if (pOut && !SDL_CloseIO(pOut))
        bOk = false;
    SDL_free(pEntries);
    if (!bOk || bCancelled) {
        SDL_RemovePath(szPart);
        if (!bCancelled)
            SDL_Log("texture cache: converting %s failed: %s", s_Cache.szScene, SDL_GetError());
        else
            SDL_Log("texture cache: converting %s stopped with the scene, %u textures in", s_Cache.szScene, lConverted);
        return 0;
    }
    SDL_RemovePath(s_Cache.szPath);
    if (!SDL_RenamePath(szPart, s_Cache.szPath) || !OpenCache()) {
        SDL_Log("texture cache: keeping %s failed: %s", s_Cache.szScene, SDL_GetError());
        SDL_RemovePath(szPart);
        return 0;
    }
    SDL_Log("texture cache: converted %s, %u textures, %.1f MB, in %.1f s", s_Cache.szScene, lConverted,
        static_cast<double>(lOffset) / (1024.0 * 1024.0), static_cast<double>(SDL_GetTicksNS() - lStart) / SDL_NS_PER_SECOND);
    return 0;
}

void TextureCacheBeginScene(SDL_GPUDevice *pDevice, const char *pszScene, const char *pBuffer, uint32 lBufferSize, ZTextureSDL *pTextures,
    uint32 lNrTextures)
{
    TextureCacheEndScene();
    static const bool s_bTest = SDL_getenv("OPENBLOOD_TEXTURE_CACHE_TEST") != 0;
    if (!Settings().bTextureCache || !pDevice || !pBuffer || !lNrTextures || TexturePackActive())
        return;
    const bool bAstc = TextureCodecSupported(pDevice, TEXTURE_CODEC_ASTC_4X4);
    if (!bAstc && !s_bTest)
        return;
    SceneName(pszScene, s_Cache.szScene, sizeof(s_Cache.szScene));
    if (!s_Cache.szScene[0])
        return;
    char szFolder[USER_FILE_MAX_PATH];
    CacheFolder(szFolder);
    SDL_snprintf(s_Cache.szPath, sizeof(s_Cache.szPath), "%s/%s.obmtex", szFolder, s_Cache.szScene);
    s_Cache.bDecodeOnRead = !bAstc;
    s_Cache.pDevice = pDevice;
    s_Cache.pBuffer = pBuffer;
    s_Cache.pTextures = pTextures;
    s_Cache.lCount = lNrTextures;
    const uint64 lHashStart = SDL_GetTicksNS();
    s_Cache.lKey = CacheKey(pBuffer, lBufferSize, lNrTextures, TextureCodecSupported(pDevice, TEXTURE_CODEC_BC1),
        TextureCodecSupported(pDevice, TEXTURE_CODEC_BC2));
    const double dHashMs = static_cast<double>(SDL_GetTicksNS() - lHashStart) / SDL_NS_PER_MS;
    if (OpenCache()) {
        SDL_Log("texture cache: %s from %s (key %.1f ms)%s", s_Cache.szScene, s_Cache.szPath, dHashMs,
            s_Cache.bDecodeOnRead ? ", decoded on read (test)" : "");
        return;
    }
    // A deterministic run must draw the same frames each time, and the
    // conversion finishes at a time of its own.
    if (DeterministicSDL())
        return;
    if (!UserFileMakeParent(s_Cache.szPath)) {
        SDL_Log("texture cache: %s: %s", szFolder, SDL_GetError());
        return;
    }
    SDL_SetAtomicInt(&s_Cache.Cancel, 0);
    s_Cache.pThread = SDL_CreateThread(ConvertThread, "obm-texcache", 0);
    SDL_Log("texture cache: converting %s in the background (key %.1f ms)", s_Cache.szScene, dHashMs);
}

void TextureCacheEndScene()
{
    if (s_Cache.pThread) {
        SDL_SetAtomicInt(&s_Cache.Cancel, 1);
        SDL_LockMutex(CacheMutex());
        AstcCancel(s_Cache.pCoder);
        SDL_UnlockMutex(CacheMutex());
        SDL_WaitThread(s_Cache.pThread, 0);
        s_Cache.pThread = 0;
    }
    SDL_LockMutex(CacheMutex());
    SDL_SetAtomicInt(&s_Cache.Ready, 0);
    if (s_Cache.pFile)
        SDL_CloseIO(s_Cache.pFile);
    s_Cache.pFile = 0;
    SDL_free(s_Cache.pEntries);
    s_Cache.pEntries = 0;
    s_Cache.pTextures = 0;
    s_Cache.pBuffer = 0;
    s_Cache.lCount = 0;
    SDL_UnlockMutex(CacheMutex());
}

static const SCacheEntry *Entry(const ZTextureSDL *pTexture)
{
    if (!SDL_GetAtomicInt(&s_Cache.Ready) || !s_Cache.pTextures || pTexture < s_Cache.pTextures ||
        pTexture >= s_Cache.pTextures + s_Cache.lCount)
        return 0;
    const SCacheEntry *pEntry = &s_Cache.pEntries[pTexture - s_Cache.pTextures];
    return pEntry->bPresent ? pEntry : 0;
}

bool TextureCacheHas(const ZTextureSDL *pTexture)
{
    return Entry(pTexture) != 0;
}

// The test's way back to RGBA8, one texture at a time.
static uint8 *Decompress(const uint8 *pData, STextureImageSDL *pImage)
{
    if (!s_Cache.pDecoder)
        s_Cache.pDecoder = AstcCoderCreate(1);
    if (!s_Cache.pDecoder)
        return 0;
    uint32 lSize = 0;
    uint32 alOffsets[TEXTURE_MAX_MIPS];
    for (uint32 i = 0; i != pImage->lLevels; i++) {
        alOffsets[i] = lSize;
        lSize += pImage->LevelWidth[i] * pImage->LevelHeight[i] * 4;
    }
    uint8 *pPixels = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pPixels)
        return 0;
    for (uint32 i = 0; i != pImage->lLevels; i++) {
        const uint32 lLevelSize = TextureCodecLevelSize(TEXTURE_CODEC_ASTC_4X4, pImage->LevelWidth[i], pImage->LevelHeight[i]);
        if (!AstcDecompress(s_Cache.pDecoder, pData + pImage->LevelOffset[i], lLevelSize, pImage->LevelWidth[i], pImage->LevelHeight[i],
                pPixels + alOffsets[i])) {
            SDL_free(pPixels);
            return 0;
        }
    }
    pImage->lCodec = TEXTURE_CODEC_RGBA8;
    pImage->lSize = lSize;
    for (uint32 i = 0; i != pImage->lLevels; i++)
        pImage->LevelOffset[i] = alOffsets[i];
    return pPixels;
}

uint8 *TextureCacheRead(const ZTextureSDL *pTexture, STextureImageSDL *pImage)
{
    SDL_LockMutex(CacheMutex());
    const SCacheEntry *pEntry = Entry(pTexture);
    uint8 *pData = pEntry ? static_cast<uint8 *>(SDL_malloc(pEntry->lSize)) : 0;
    bool bRead = pData && SDL_SeekIO(s_Cache.pFile, static_cast<Sint64>(pEntry->lOffset), SDL_IO_SEEK_SET) >= 0 &&
        SDL_ReadIO(s_Cache.pFile, pData, pEntry->lSize) == pEntry->lSize;
    if (bRead) {
        SDL_zerop(pImage);
        pImage->lCodec = TEXTURE_CODEC_ASTC_4X4;
        pImage->lWidth = pEntry->usWidth;
        pImage->lHeight = pEntry->usHeight;
        pImage->lLevels = pEntry->lLevels;
        pImage->bLinear = pEntry->bLinear != 0;
        for (uint32 i = 0; i != pImage->lLevels; i++) {
            pImage->LevelWidth[i] = SDL_max(pImage->lWidth >> i, 1u);
            pImage->LevelHeight[i] = SDL_max(pImage->lHeight >> i, 1u);
            pImage->LevelOffset[i] = pImage->lSize;
            pImage->lSize += TextureCodecLevelSize(TEXTURE_CODEC_ASTC_4X4, pImage->LevelWidth[i], pImage->LevelHeight[i]);
        }
        bRead = pImage->lSize == pEntry->lSize;
    }
    if (bRead && s_Cache.bDecodeOnRead) {
        uint8 *pPixels = Decompress(pData, pImage);
        SDL_free(pData);
        pData = pPixels;
        bRead = pData != 0;
    }
    SDL_UnlockMutex(CacheMutex());
    if (!bRead) {
        SDL_free(pData);
        return 0;
    }
    return pData;
}

struct SCacheWalk {
    uint64 lBytes;
    bool bDelete;
};

static SDL_EnumerationResult SDLCALL WalkFile(void *pUser, const char *pszDir, const char *pszName)
{
    SCacheWalk *pWalk = static_cast<SCacheWalk *>(pUser);
    char szPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szPath, sizeof(szPath), "%s%s", pszDir, pszName);
    const size_t lLength = SDL_strlen(pszName);
    const bool bOurs = (lLength > 7 && SDL_strcmp(pszName + lLength - 7, ".obmtex") == 0) ||
        (lLength > 12 && SDL_strcmp(pszName + lLength - 12, ".obmtex.part") == 0);
    if (!bOurs)
        return SDL_ENUM_CONTINUE;
    SDL_PathInfo Info;
    if (pWalk->bDelete) {
        // The scene being played keeps its open file.
        if (!(s_Cache.pFile && SDL_strcmp(szPath, s_Cache.szPath) == 0))
            SDL_RemovePath(szPath);
    } else if (SDL_GetPathInfo(szPath, &Info)) {
        pWalk->lBytes += Info.size;
    }
    return SDL_ENUM_CONTINUE;
}

void TextureCacheClear()
{
    char szFolder[USER_FILE_MAX_PATH];
    CacheFolder(szFolder);
    SCacheWalk Walk = { 0, true };
    SDL_EnumerateDirectory(szFolder, WalkFile, &Walk);
}

uint64 TextureCacheSize()
{
    char szFolder[USER_FILE_MAX_PATH];
    CacheFolder(szFolder);
    SCacheWalk Walk = { 0, false };
    SDL_EnumerateDirectory(szFolder, WalkFile, &Walk);
    return Walk.lBytes;
}
