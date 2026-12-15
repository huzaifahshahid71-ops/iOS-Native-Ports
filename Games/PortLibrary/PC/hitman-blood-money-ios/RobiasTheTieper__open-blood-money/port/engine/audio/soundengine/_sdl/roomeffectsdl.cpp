// Reads the RoomEffect objects of the PC scene that matches the PS2 scene.
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/settingssdl.h"
#include <SDL3/SDL.h>

namespace {

enum {
    ROOM_EFFECT_MAX = 512,
    ROOM_NAME_MAX = 96,
    SCENE_PATH_MAX = 260,
    // The packed sound file: word 0 is the offset of its info block, which
    // has a type count at +0x0c and a type table offset at +0x70 for each of
    // the 25 object types; RoomEffect is type 7.
    SND_INFO_COUNTS = 0x0c,
    SND_INFO_OFFSETS = 0x70,
    SND_TYPE_COUNT = 25,
    SND_TYPE_ROOM_EFFECT = 7,
    // A RoomEffect's EAX properties start at +0x18: 22 words.
    SND_ROOM_EFFECT_PROPERTIES = 0x18,
    SND_ROOM_EFFECT_WORDS = 22
};

// One entry of the RoomEffect table, in table order. Several entries can
// share an object, and with it its name.
struct SNamedRoomEffect {
    char szRoom[ROOM_NAME_MAX];
    SRoomEffectSDL Effect;
    bool bValid;
};

char s_szScene[SCENE_PATH_MAX];
bool s_bLoaded;
SNamedRoomEffect *s_pEffects;
uint32 s_lEffectCount;

// The PC zip of the PS2 scene "SCENES/<folder>/<name>.whd" (PcSceneZipPath).
bool FindPcSceneZip(const char *pszScene, char *pszZip, size_t lZipSize)
{
    char szRelative[SCENE_PATH_MAX];
    const char *pszPath = SDL_strrchr(pszScene, ':');
    SDL_strlcpy(szRelative, pszPath ? pszPath + 1 : pszScene, sizeof(szRelative));
    for (char *p = szRelative; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    const char *pszScenes = szRelative;
    while (*pszScenes == '/')
        pszScenes++;
    if (SDL_strncasecmp(pszScenes, "scenes/", 7) != 0)
        return false;
    pszScenes += 7;
    char szFolder[SCENE_PATH_MAX] = "";
    const char *pszName = SDL_strrchr(pszScenes, '/');
    if (pszName) {
        SDL_strlcpy(szFolder, pszScenes, static_cast<size_t>(pszName - pszScenes) + 1);
        pszName++;
    } else {
        pszName = pszScenes;
    }
    char szStem[SCENE_PATH_MAX];
    SDL_strlcpy(szStem, pszName, sizeof(szStem));
    char *pszDot = SDL_strrchr(szStem, '.');
    if (pszDot)
        *pszDot = 0;
    // SDL_GlobDirectory treats these as wildcards; no scene name has them.
    if (!szStem[0] || SDL_strpbrk(szStem, "*?") || SDL_strpbrk(szFolder, "*?/"))
        return false;

    char szPcFolder[SETTINGS_PATH_MAX + SCENE_PATH_MAX];
    if (!PcInstallFind(SettingsPcInstall(), "Scenes", szPcFolder, sizeof(szPcFolder)))
        return false;
    if (szFolder[0]) {
        char szSubFolder[sizeof(szPcFolder)];
        if (!PcInstallFind(szPcFolder, szFolder, szSubFolder, sizeof(szSubFolder)))
            return false;
        SDL_strlcpy(szPcFolder, szSubFolder, sizeof(szPcFolder));
    }
    char szPattern[SCENE_PATH_MAX + 8];
    SDL_snprintf(szPattern, sizeof(szPattern), "%s.zip", szStem);
    if (PcInstallFind(szPcFolder, szPattern, pszZip, lZipSize))
        return true;
    if (SDL_strlen(szStem) != 8)
        return false;
    SDL_snprintf(szPattern, sizeof(szPattern), "%s*.zip", szStem);
    return PcInstallFind(szPcFolder, szPattern, pszZip, lZipSize);
}

// The resource name stored just before the object, NUL padded, when it names
// a room effect: its last path part, without "#roomeffect".
bool RoomNameBefore(const uint8 *pData, uint32 lObject, char *pszRoom)
{
    uint32 lEnd = lObject;
    while (lEnd && pData[lEnd - 1] == 0)
        lEnd--;
    uint32 lStart = lEnd;
    while (lStart && pData[lStart - 1] >= 0x20 && pData[lStart - 1] < 0x7f && lEnd - lStart < 512)
        lStart--;
    const char *pszName = reinterpret_cast<const char *>(pData + lStart);
    const uint32 lLength = lEnd - lStart;
    static const char s_szSuffix[] = "#roomeffect";
    const uint32 lSuffix = sizeof(s_szSuffix) - 1;
    if (lLength <= lSuffix || SDL_strncasecmp(pszName + lLength - lSuffix, s_szSuffix, lSuffix) != 0)
        return false;
    uint32 lLeaf = lLength - lSuffix;
    while (lLeaf && pszName[lLeaf - 1] != '/' && pszName[lLeaf - 1] != ':')
        lLeaf--;
    const uint32 lLeafLength = lLength - lSuffix - lLeaf;
    if (!lLeafLength || lLeafLength >= ROOM_NAME_MAX)
        return false;
    SDL_memcpy(pszRoom, pszName + lLeaf, lLeafLength);
    pszRoom[lLeafLength] = 0;
    return true;
}

void ParseRoomEffects(const uint8 *pData, uint32 lSize)
{
    if (lSize < 4)
        return;
    const uint32 lInfo = PortReadU32LE(pData);
    if (static_cast<uint64>(lInfo) + SND_INFO_OFFSETS + SND_TYPE_COUNT * 4 > lSize)
        return;
    const uint32 lCount = PortReadU32LE(pData + lInfo + SND_INFO_COUNTS + SND_TYPE_ROOM_EFFECT * 4);
    const uint32 lTable = PortReadU32LE(pData + lInfo + SND_INFO_OFFSETS + SND_TYPE_ROOM_EFFECT * 4);
    if (!lCount || lCount > ROOM_EFFECT_MAX || static_cast<uint64>(lTable) + lCount * 4 > lSize)
        return;
    s_pEffects = static_cast<SNamedRoomEffect *>(SDL_calloc(lCount, sizeof(SNamedRoomEffect)));
    if (!s_pEffects)
        return;
    s_lEffectCount = lCount;
    for (uint32 i = 0; i != lCount; i++) {
        const uint32 lObject = PortReadU32LE(pData + lTable + i * 4);
        if (static_cast<uint64>(lObject) + SND_ROOM_EFFECT_PROPERTIES + SND_ROOM_EFFECT_WORDS * 4 > lSize)
            continue;
        SNamedRoomEffect &Named = s_pEffects[i];
        if (!RoomNameBefore(pData, lObject, Named.szRoom))
            Named.szRoom[0] = 0;
        Named.bValid = true;
        const uint8 *p = pData + lObject + SND_ROOM_EFFECT_PROPERTIES;
        SRoomEffectSDL &E = Named.Effect;
        E.lEnvironment = PortReadS32LE(p + 0x00);
        E.fEnvironmentSize = PortReadF32LE(p + 0x04);
        E.fEnvironmentDiffusion = PortReadF32LE(p + 0x08);
        E.lRoom = PortReadS32LE(p + 0x0c);
        E.lRoomHF = PortReadS32LE(p + 0x10);
        E.lRoomLF = PortReadS32LE(p + 0x14);
        E.fDecayTime = PortReadF32LE(p + 0x18);
        E.fDecayHFRatio = PortReadF32LE(p + 0x1c);
        E.fDecayLFRatio = PortReadF32LE(p + 0x20);
        E.lReflections = PortReadS32LE(p + 0x24);
        E.fReflectionsDelay = PortReadF32LE(p + 0x28);
        E.lReverb = PortReadS32LE(p + 0x2c);
        E.fReverbDelay = PortReadF32LE(p + 0x30);
        E.fEchoTime = PortReadF32LE(p + 0x34);
        E.fEchoDepth = PortReadF32LE(p + 0x38);
        E.fModulationTime = PortReadF32LE(p + 0x3c);
        E.fModulationDepth = PortReadF32LE(p + 0x40);
        E.fAirAbsorptionHF = PortReadF32LE(p + 0x44);
        E.fHFReference = PortReadF32LE(p + 0x48);
        E.fLFReference = PortReadF32LE(p + 0x4c);
        E.fRoomRolloffFactor = PortReadF32LE(p + 0x50);
        E.lFlags = PortReadU32LE(p + 0x54);
    }
}

void Load()
{
    s_bLoaded = true;
    if (!s_szScene[0] || !SettingsPcInstall()[0])
        return;
    char szZip[SETTINGS_PATH_MAX + SCENE_PATH_MAX];
    if (!FindPcSceneZip(s_szScene, szZip, sizeof(szZip))) {
        SDL_Log("reverb: no PC scene for %s, default rooms", s_szScene);
        return;
    }
    const uint64 lStart = SDL_GetTicksNS();
    uint32 lSize = 0;
    uint8 *pData = ZipReadMember(szZip, ".snd", &lSize);
    if (pData)
        ParseRoomEffects(pData, lSize);
    SDL_free(pData);
    SDL_Log("reverb: %u room effects from %s (%.0f ms)", s_lEffectCount, szZip,
        static_cast<double>(SDL_GetTicksNS() - lStart) / 1e6);
}

} // namespace

bool PcSceneZipPath(const char *pszWaveHeaderFile, char *pszZip, size_t lZipSize)
{
    return pszWaveHeaderFile && SettingsPcInstall()[0] && FindPcSceneZip(pszWaveHeaderFile, pszZip, lZipSize);
}

bool PcSceneSiblingPath(const char *pszZip, const char *pszExtension, char *pszPath, size_t lPathSize)
{
    char szFolder[SETTINGS_PATH_MAX + SCENE_PATH_MAX];
    SDL_strlcpy(szFolder, pszZip, sizeof(szFolder));
    char *pszSlash = SDL_strrchr(szFolder, '/');
    char *pszBackslash = SDL_strrchr(szFolder, '\\');
    if (pszBackslash > pszSlash)
        pszSlash = pszBackslash;
    if (!pszSlash)
        return false;
    *pszSlash = 0;
    char szPattern[SCENE_PATH_MAX + 8];
    SDL_strlcpy(szPattern, pszSlash + 1, sizeof(szPattern));
    char *pszDot = SDL_strrchr(szPattern, '.');
    if (!pszDot || SDL_strpbrk(szPattern, "*?"))
        return false;
    SDL_strlcpy(pszDot, pszExtension, sizeof(szPattern) - static_cast<size_t>(pszDot - szPattern));
    return PcInstallFind(szFolder, szPattern, pszPath, lPathSize);
}

uint8 *PcSceneZipMember(const char *pszZip, const char *pszSuffix, uint32 *plSize)
{
    return ZipReadMember(pszZip, pszSuffix, plSize);
}

void RoomEffectsSetScene(const char *pszWaveHeaderFile)
{
    RoomEffectsShutdown();
    if (pszWaveHeaderFile)
        SDL_strlcpy(s_szScene, pszWaveHeaderFile, sizeof(s_szScene));
}

int32 RoomEffectsIndexOf(const char *pszRoomName)
{
    if (!s_bLoaded)
        Load();
    if (!pszRoomName)
        return -1;
    for (uint32 i = 0; i != s_lEffectCount; i++) {
        if (s_pEffects[i].bValid && s_pEffects[i].szRoom[0] && SDL_strcasecmp(s_pEffects[i].szRoom, pszRoomName) == 0)
            return static_cast<int32>(i);
    }
    return -1;
}

const SRoomEffectSDL *RoomEffectsFind(const char *pszRoomName)
{
    const int32 lIndex = RoomEffectsIndexOf(pszRoomName);
    return lIndex >= 0 ? &s_pEffects[lIndex].Effect : 0;
}

uint32 RoomEffectsCount()
{
    if (!s_bLoaded)
        Load();
    return s_lEffectCount;
}

const SRoomEffectSDL *RoomEffectsAt(uint32 lIndex, const char **ppszRoom)
{
    if (!s_bLoaded)
        Load();
    if (lIndex >= s_lEffectCount || !s_pEffects[lIndex].bValid)
        return 0;
    *ppszRoom = s_pEffects[lIndex].szRoom;
    return &s_pEffects[lIndex].Effect;
}

void RoomEffectsShutdown()
{
    SDL_free(s_pEffects);
    s_pEffects = 0;
    s_lEffectCount = 0;
    s_bLoaded = false;
    s_szScene[0] = 0;
}
