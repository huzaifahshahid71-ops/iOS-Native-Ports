// JSON profile and save-game storage (<profilename>.obmprofile.json).
// Replaces PS2 memory-card folders (src/hitman3/gui/saveps2.cpp) with one
// human-readable JSON file per profile sitting alongside the executable
// (or in UserRoot / mod_saves/<gamemode>/).

#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/gui/_sdl/savestreamsdl.h"
#if defined(__APPLE__)
#include "mobile/filepicker.h"
#include "engine/system/_sdl/settingssdl.h"
#endif
#include "hitman3/gui/saveps2.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/rating.h"
#include "engine/globals/globals.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysfile.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <zlib.h>

uint32 ZHM3SavePS2::m_iProfileCRC = 0;
bool ZHM3SavePS2::m_bProfileOnMC = false;
char ZHM3SavePS2::m_szProductCode[32] = "BESLES-53028";
bool ZHM3SavePS2::m_bCheckSaveDevice = true;
uint64 ZHM3SavePS2::m_iProfileFileTime = 0;
bool ZHM3SavePS2::m_bMemoryCardChangedSinceLastSaved = false;

extern void SaveProgress_Init(int lTotalBytes, bool bLoad, float advanceSpeed);
extern void SaveProgress_End();

inline void ZHM3SaveBase::ClearEnumeratedProfiles()
{
    m_EnumeratedProfiles.clear();
}

enum {
    OBM_PROFILE_SCHEMA_VERSION = 1,
    OBM_PROFILE_MAX_FILE_SIZE = 16 << 20, // 16 MB max for profile + compressed saves
    OBM_SAVE_MAX_STREAM_SIZE = 8 << 20,
    OBM_SAVE_SLOTS = 3,
    OBM_DIFFICULTY_COUNT = 4,
    OBM_AVAILABLE_ITEMS_MAX = 64,
    OBM_BUTTON_CONFIG_COUNT = 32,
    OBM_OPTIONS_COUNT = 32
};

static const char PROFILE_SUFFIX[] = ".obmprofile.json";
static const char URI_PREFIX[] = "obmprofile:";
static const char *const s_apszDifficultyNames[OBM_DIFFICULTY_COUNT] = {
    "rookie", "normal", "expert", "professional"
};

// Placement pool matching src/hitman3/gui/saveps2.cpp for ZLoadGameInfoPS2.
static TPlacementStorage<ZLoadGameInfoPS2> s_LoadGameInfoMem;

struct SProfileSlotEntry {
    char szFilePath[USER_FILE_MAX_PATH];
    char szProfileName[OBM_PROFILE_NAME_MAX];
    bool bInUse;
};

static SProfileSlotEntry s_aProfileSlots[OBM_MAX_PROFILES];
static char s_szPendingLoadPath[USER_FILE_MAX_PATH];
static bool s_bPendingLoadOptions;
// Whether the profile header last read from a file had its own options: an
// imported profile has none, and keeps the settings in effect instead.
static bool s_bLoadedHeaderHasOptions = true;
static uint32 s_lSessionProfileCRC;
static uint64 s_lSessionProfileFileTime;
static char s_szCampaignKey[160];

// --- In-memory input stream for ZEngineDataBase::LoadGame ---

class ZMemInputStream : public IInputStream {
public:
    ZMemInputStream(uint8 *pOwnedData, size_t lSize)
        : m_pData(pOwnedData), m_lSize(lSize), m_lPos(0)
    {
    }
    virtual ~ZMemInputStream()
    {
        SDL_free(m_pData);
    }
    virtual size_t Read(void *pDst, const size_t lSize)
    {
        if (!m_pData || m_lPos >= m_lSize || !lSize)
            return 0;
        const size_t lAvail = m_lSize - m_lPos;
        const size_t lCopy = lSize < lAvail ? lSize : lAvail;
        SDL_memcpy(pDst, m_pData + m_lPos, lCopy);
        m_lPos += lCopy;
        return lCopy;
    }

private:
    uint8 *m_pData;
    size_t m_lSize;
    size_t m_lPos;
};

// --- Base64 + zlib helpers for mid-mission save streams ---

static const char s_szBase64Table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static char *Base64Encode(const uint8 *pSrc, size_t lLen)
{
    const size_t lOutLen = ((lLen + 2) / 3) * 4;
    char *pOut = static_cast<char *>(SDL_malloc(lOutLen + 1));
    if (!pOut)
        return 0;
    size_t o = 0;
    for (size_t i = 0; i < lLen; i += 3) {
        const uint32 lA = pSrc[i];
        const uint32 lB = (i + 1 < lLen) ? pSrc[i + 1] : 0;
        const uint32 lC = (i + 2 < lLen) ? pSrc[i + 2] : 0;
        const uint32 lTriple = (lA << 16) | (lB << 8) | lC;
        pOut[o++] = s_szBase64Table[(lTriple >> 18) & 0x3f];
        pOut[o++] = s_szBase64Table[(lTriple >> 12) & 0x3f];
        pOut[o++] = (i + 1 < lLen) ? s_szBase64Table[(lTriple >> 6) & 0x3f] : '=';
        pOut[o++] = (i + 2 < lLen) ? s_szBase64Table[lTriple & 0x3f] : '=';
    }
    pOut[o] = 0;
    return pOut;
}

static int32 Base64Digit(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A';
    if (c >= 'a' && c <= 'z')
        return 26 + (c - 'a');
    if (c >= '0' && c <= '9')
        return 52 + (c - '0');
    if (c == '+')
        return 62;
    if (c == '/')
        return 63;
    return -1;
}

static uint8 *Base64Decode(const char *pszSrc, size_t *plOutLen)
{
    *plOutLen = 0;
    if (!pszSrc)
        return 0;
    const size_t lInLen = SDL_strlen(pszSrc);
    if (lInLen > static_cast<size_t>(OBM_PROFILE_MAX_FILE_SIZE))
        return 0;
    if (lInLen == 0)
        return static_cast<uint8 *>(SDL_malloc(1));
    const size_t lOutCap = (lInLen / 4) * 3 + 4;
    uint8 *pOut = static_cast<uint8 *>(SDL_malloc(lOutCap));
    if (!pOut)
        return 0;
    size_t o = 0;
    uint32 lBuf = 0;
    int32 lBits = 0;
    for (size_t i = 0; i < lInLen; i++) {
        const unsigned char c = static_cast<unsigned char>(pszSrc[i]);
        if (c == '=' || c == ' ' || c == '\r' || c == '\n' || c == '\t')
            continue;
        const int32 lVal = Base64Digit(c);
        if (lVal < 0) {
            SDL_free(pOut);
            return 0;
        }
        lBuf = (lBuf << 6) | static_cast<uint32>(lVal);
        lBits += 6;
        if (lBits >= 8) {
            lBits -= 8;
            if (o >= lOutCap) {
                SDL_free(pOut);
                return 0;
            }
            pOut[o++] = static_cast<uint8>((lBuf >> lBits) & 0xff);
        }
    }
    *plOutLen = o;
    return pOut;
}

static char *CompressToBase64(const void *pSrc, size_t lSrcSize)
{
    uLongf lBound = compressBound(static_cast<uLong>(lSrcSize));
    uint8 *pComp = static_cast<uint8 *>(SDL_malloc(lBound));
    if (!pComp)
        return 0;
    uLongf lCompLen = lBound;
    int lRes = compress2(pComp, &lCompLen, static_cast<const Bytef *>(pSrc), static_cast<uLong>(lSrcSize), Z_DEFAULT_COMPRESSION);
    if (lRes != Z_OK) {
        SDL_free(pComp);
        return 0;
    }
    char *pszB64 = Base64Encode(pComp, static_cast<size_t>(lCompLen));
    SDL_free(pComp);
    return pszB64;
}

// Whether DecompressFromBase64 will accept streams of these sizes: a save the
// reader would refuse must not be written in place of a good one.
static bool SaveStreamSizesReadable(const char *pszWhat, size_t lControlSize, size_t lDataSize)
{
    if (lControlSize > 0 && lControlSize <= static_cast<size_t>(OBM_SAVE_MAX_STREAM_SIZE) && lDataSize > 0 &&
        lDataSize <= static_cast<size_t>(OBM_SAVE_MAX_STREAM_SIZE))
        return true;
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s: refusing to write %llu control and %llu data bytes (each stream holds 1 to %d bytes)",
        pszWhat, static_cast<unsigned long long>(lControlSize), static_cast<unsigned long long>(lDataSize), OBM_SAVE_MAX_STREAM_SIZE);
    return false;
}

static uint8 *DecompressFromBase64(const char *pszB64, size_t lExpectedSize, size_t *plActualSize)
{
    *plActualSize = 0;
    if (!pszB64 || lExpectedSize == 0 || lExpectedSize > static_cast<size_t>(OBM_SAVE_MAX_STREAM_SIZE))
        return 0;
    size_t lCompLen = 0;
    uint8 *pComp = Base64Decode(pszB64, &lCompLen);
    if (!pComp || lCompLen == 0 || lCompLen > static_cast<size_t>(OBM_PROFILE_MAX_FILE_SIZE)) {
        SDL_free(pComp);
        return 0;
    }
    uint8 *pOut = static_cast<uint8 *>(SDL_malloc(lExpectedSize));
    if (!pOut) {
        SDL_free(pComp);
        return 0;
    }
    uLongf lOutLen = static_cast<uLongf>(lExpectedSize);
    int lRes = uncompress(pOut, &lOutLen, pComp, static_cast<uLong>(lCompLen));
    SDL_free(pComp);
    if (lRes != Z_OK || static_cast<size_t>(lOutLen) != lExpectedSize) {
        SDL_free(pOut);
        return 0;
    }
    *plActualSize = static_cast<size_t>(lOutLen);
    return pOut;
}

// --- 64-bit integer JSON helpers (lossless across double's 53-bit limit) ---

static SModJson *JsonNewU64Hex(uint64 lVal)
{
    char szBuf[32];
    SDL_snprintf(szBuf, sizeof(szBuf), "0x%llx", static_cast<unsigned long long>(lVal));
    return ModJsonNewString(szBuf);
}

static SModJson *JsonNewU64Dec(uint64 lVal)
{
    char szBuf[32];
    SDL_snprintf(szBuf, sizeof(szBuf), "%llu", static_cast<unsigned long long>(lVal));
    return ModJsonNewString(szBuf);
}

static SModJson *JsonNewI64Dec(int64 lVal)
{
    char szBuf[32];
    SDL_snprintf(szBuf, sizeof(szBuf), "%lld", static_cast<long long>(lVal));
    return ModJsonNewString(szBuf);
}

static int32 JsonNumberToI32(const SModJson *pVal, int32 lDefault)
{
    if (!pVal || pVal->eType != MOD_JSON_NUMBER)
        return lDefault;
    const double f = pVal->fValue;
    if (SDL_isnan(f) || SDL_isinf(f))
        return lDefault;
    if (f < -2147483648.0)
        return -2147483647 - 1;
    if (f > 2147483647.0)
        return 2147483647;
    return static_cast<int32>(f);
}

static uint64 JsonReadU64(const SModJson *pObj, const char *pszKey, uint64 lDefault)
{
    const SModJson *pVal = ModJsonGet(pObj, pszKey);
    if (!pVal)
        return lDefault;
    if (pVal->eType == MOD_JSON_STRING && pVal->pszValue)
        return static_cast<uint64>(SDL_strtoull(pVal->pszValue, 0, 0));
    if (pVal->eType == MOD_JSON_NUMBER) {
        const double f = pVal->fValue;
        if (SDL_isnan(f) || SDL_isinf(f) || f < 0.0)
            return lDefault;
        if (f >= 18446744073709551616.0)
            return ~static_cast<uint64>(0);
        return static_cast<uint64>(f);
    }
    return lDefault;
}

static int64 JsonReadI64(const SModJson *pObj, const char *pszKey, int64 lDefault)
{
    const SModJson *pVal = ModJsonGet(pObj, pszKey);
    if (!pVal)
        return lDefault;
    if (pVal->eType == MOD_JSON_STRING && pVal->pszValue)
        return static_cast<int64>(SDL_strtoll(pVal->pszValue, 0, 0));
    if (pVal->eType == MOD_JSON_NUMBER) {
        const double f = pVal->fValue;
        if (SDL_isnan(f) || SDL_isinf(f))
            return lDefault;
        if (f < -9223372036854775808.0)
            return static_cast<int64>(static_cast<uint64>(1) << 63);
        if (f >= 9223372036854775808.0)
            return static_cast<int64>((~static_cast<uint64>(0)) >> 1);
        return static_cast<int64>(f);
    }
    return lDefault;
}

static uint32 JsonReadU32(const SModJson *pObj, const char *pszKey, uint32 lDefault)
{
    const SModJson *pVal = ModJsonGet(pObj, pszKey);
    if (!pVal)
        return lDefault;
    if (pVal->eType == MOD_JSON_NUMBER) {
        const double f = pVal->fValue;
        if (SDL_isnan(f) || SDL_isinf(f))
            return lDefault;
        if (f < 0.0)
            return 0;
        if (f > 4294967295.0)
            return 0xffffffffu;
        return static_cast<uint32>(f);
    }
    if (pVal->eType == MOD_JSON_STRING && pVal->pszValue)
        return static_cast<uint32>(SDL_strtoul(pVal->pszValue, 0, 0));
    return lDefault;
}

static int32 JsonReadI32(const SModJson *pObj, const char *pszKey, int32 lDefault)
{
    const SModJson *pVal = ModJsonGet(pObj, pszKey);
    if (!pVal)
        return lDefault;
    if (pVal->eType == MOD_JSON_NUMBER)
        return JsonNumberToI32(pVal, lDefault);
    if (pVal->eType == MOD_JSON_STRING && pVal->pszValue)
        return static_cast<int32>(SDL_strtol(pVal->pszValue, 0, 0));
    return lDefault;
}

// --- Path helpers ---

static void SaveRootDir(char *pszDir, size_t lDirSize)
{
    char szRoot[USER_FILE_MAX_PATH];
#if defined(SDL_PLATFORM_IOS)
    if (IosSharedPath(Settings().szSaveDirectory))
        SDL_snprintf(szRoot, sizeof(szRoot), "%s/", Settings().szSaveDirectory);
    else
#endif
        UserSaveRootDir(szRoot);
    const char *pszModSave = ModManagerSaveFolder();
    if (pszModSave && pszModSave[0]) {
        SDL_snprintf(pszDir, lDirSize, "%s%s", szRoot, pszModSave);
    } else {
        SDL_strlcpy(pszDir, szRoot, lDirSize);
    }
    const size_t lLen = SDL_strlen(pszDir);
    if (lLen > 0 && pszDir[lLen - 1] != '/' && lLen + 1 < lDirSize) {
        pszDir[lLen] = '/';
        pszDir[lLen + 1] = 0;
    }
}

static void SanitizeProfileName(const char *pszName, char *pszOut, size_t lOutSize)
{
    if (!pszName)
        pszName = "";
    while (*pszName == ' ' || *pszName == '\t')
        pszName++;
    size_t lOut = 0;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(pszName); *p && lOut + 1 < lOutSize; p++) {
        unsigned char c = *p;
        if (c < 0x20 || c == '<' || c == '>' || c == ':' || c == '"' || c == '/' || c == '\\' || c == '|' || c == '?' || c == '*')
            c = '_';
        pszOut[lOut++] = static_cast<char>(c);
    }
    while (lOut > 0 && (pszOut[lOut - 1] == ' ' || pszOut[lOut - 1] == '.' || pszOut[lOut - 1] == '\t'))
        lOut--;
    pszOut[lOut] = 0;
    if (lOut == 0)
        SDL_strlcpy(pszOut, "profile", lOutSize);
}

static bool ProfileNamesCollide(const char *pszA, const char *pszB)
{
    char szSafeA[OBM_PROFILE_NAME_MAX];
    char szSafeB[OBM_PROFILE_NAME_MAX];
    SanitizeProfileName(pszA, szSafeA, sizeof(szSafeA));
    SanitizeProfileName(pszB, szSafeB, sizeof(szSafeB));
    return SDL_strcasecmp(szSafeA, szSafeB) == 0;
}

static void SaveProfilePath(const char *pszProfileName, char *pszPath, size_t lPathSize)
{
    char szDir[USER_FILE_MAX_PATH];
    SaveRootDir(szDir, sizeof(szDir));
    char szSafe[OBM_PROFILE_NAME_MAX];
    SanitizeProfileName(pszProfileName, szSafe, sizeof(szSafe));
    SDL_snprintf(pszPath, lPathSize, "%s%s%s", szDir, szSafe, PROFILE_SUFFIX);
}

static bool EndsWithProfileSuffix(const char *pszName)
{
    const size_t lLen = SDL_strlen(pszName);
    const size_t lSuffix = sizeof(PROFILE_SUFFIX) - 1;
    return lLen > lSuffix && SDL_strcasecmp(pszName + lLen - lSuffix, PROFILE_SUFFIX) == 0;
}

// --- sStatStruct / sSuitcaseItem / sHeader / sProfileHeader JSON codecs ---

static bool IsStatStructZero(const sStatStruct &S)
{
    const uint8 *p = reinterpret_cast<const uint8 *>(&S);
    for (size_t i = 0; i < sizeof(S); i++) {
        if (p[i] != 0)
            return false;
    }
    return true;
}

static SModJson *StatToJson(const sStatStruct &S)
{
    SModJson *pObj = ModJsonNewObject();
    if (IsStatStructZero(S))
        return pObj;
    ModJsonObjectSet(pObj, "rating_score", ModJsonNewNumber(S.lRatingScore));
    ModJsonObjectSet(pObj, "noise_rating", ModJsonNewNumber(S.eNoise));
    ModJsonObjectSet(pObj, "violence_rating", ModJsonNewNumber(S.eViolence));
    ModJsonObjectSet(pObj, "special_rating", ModJsonNewNumber(S.eSpecial));
    ModJsonObjectSet(pObj, "noise", ModJsonNewNumber(S.lNoise));
    ModJsonObjectSet(pObj, "violence", ModJsonNewNumber(S.lViolence));
    ModJsonObjectSet(pObj, "current_level", ModJsonNewNumber(S.lCurrentLevel));
    ModJsonObjectSet(pObj, "shots_fired", ModJsonNewNumber(S.lShotsFired));
    ModJsonObjectSet(pObj, "shots_hit", ModJsonNewNumber(S.lShotsHit));
    ModJsonObjectSet(pObj, "shots_missed", ModJsonNewNumber(S.lShotsMissed));
    ModJsonObjectSet(pObj, "head_shots", ModJsonNewNumber(S.lHeadShots));
    ModJsonObjectSet(pObj, "clean_kills", ModJsonNewNumber(S.lCleanKills));
    ModJsonObjectSet(pObj, "target_clean_kills", ModJsonNewNumber(S.lTargetCleanKills));
    ModJsonObjectSet(pObj, "accident_kills", ModJsonNewNumber(S.lAccidentKills));
    ModJsonObjectSet(pObj, "alarms", ModJsonNewNumber(S.lAlarms));
    ModJsonObjectSet(pObj, "witnesses", ModJsonNewNumber(S.lWitnesses));
    ModJsonObjectSet(pObj, "enemies_killed", ModJsonNewNumber(S.lEnemiesKilled));
    ModJsonObjectSet(pObj, "enemies_sedated", ModJsonNewNumber(S.lEnemiesSedated));
    ModJsonObjectSet(pObj, "enemies_wounded", ModJsonNewNumber(S.lEnemiesWounded));
    ModJsonObjectSet(pObj, "enemies_pushed_to_death", ModJsonNewNumber(S.lEnemiesPushedToDeath));
    ModJsonObjectSet(pObj, "policemen_killed", ModJsonNewNumber(S.lPoliceMenKilled));
    ModJsonObjectSet(pObj, "policemen_wounded", ModJsonNewNumber(S.lPoliceMenWounded));
    ModJsonObjectSet(pObj, "innocents_killed", ModJsonNewNumber(S.lInnocentsKilled));
    ModJsonObjectSet(pObj, "innocents_wounded", ModJsonNewNumber(S.lInnocentsWounded));
    ModJsonObjectSet(pObj, "vips_killed", ModJsonNewNumber(S.lVIPsKilled));
    ModJsonObjectSet(pObj, "vips_wounded", ModJsonNewNumber(S.lVIPsWounded));
    ModJsonObjectSet(pObj, "targets_sniped", ModJsonNewNumber(S.lTargetsSniped));
    ModJsonObjectSet(pObj, "targets_killed", ModJsonNewNumber(S.lTargetsKilled));
    ModJsonObjectSet(pObj, "targets_wounded", ModJsonNewNumber(S.lTargetsWounded));
    ModJsonObjectSet(pObj, "fiberwire_kills", ModJsonNewNumber(S.lFiberwireKills));
    ModJsonObjectSet(pObj, "close_combat_kills", ModJsonNewNumber(S.lCloseCombatKills));
    ModJsonObjectSet(pObj, "preferred_weapon", ModJsonNewNumber(static_cast<int32>(S.ePreferredWeapon)));
    ModJsonObjectSet(pObj, "preferred_weapon_kills", ModJsonNewNumber(S.lPreferredWeaponKills));
    ModJsonObjectSet(pObj, "noisy_shots", ModJsonNewNumber(S.lNoisyShots));
    ModJsonObjectSet(pObj, "num_saves", ModJsonNewNumber(S.lNumSaves));
    ModJsonObjectSet(pObj, "bodies_hidden", ModJsonNewNumber(S.lBodiesHidden));
    ModJsonObjectSet(pObj, "disguises_used", ModJsonNewNumber(S.lDisguisesUsed));
    ModJsonObjectSet(pObj, "impersonations", ModJsonNewNumber(S.lImpersonations));
    ModJsonObjectSet(pObj, "agency_pickups", ModJsonNewNumber(S.lAgencyPickups));
    ModJsonObjectSet(pObj, "time", ModJsonNewNumber(S.lTime));
    ModJsonObjectSet(pObj, "money", ModJsonNewNumber(S.lMoney));
    ModJsonObjectSet(pObj, "suit_left_on_level", ModJsonNewNumber(S.lSuitLeftOnLevel));
    SModJson *pKilledWith = ModJsonNewArray();
    for (int32 i = 0; i < 6; i++)
        ModJsonArrayPush(pKilledWith, ModJsonNewNumber(static_cast<int32>(S.alTargetKilledWith[i])));
    ModJsonObjectSet(pObj, "target_killed_with", pKilledWith);
    ModJsonObjectSet(pObj, "main_target_number", ModJsonNewNumber(S.lMainTargetNumber));
    ModJsonObjectSet(pObj, "targets_poisoned", ModJsonNewNumber(S.lTargetsPoisoned));
    ModJsonObjectSet(pObj, "frisk_failed", ModJsonNewNumber(S.lFriskFailed));
    ModJsonObjectSet(pObj, "ghost_failed", ModJsonNewNumber(S.bGhostFailed));
    ModJsonObjectSet(pObj, "bodies_found", ModJsonNewNumber(S.lBodiesFound));
    ModJsonObjectSet(pObj, "target_bodies_found", ModJsonNewNumber(S.lTargetBodiesFound));
    ModJsonObjectSet(pObj, "sedated_bodies_found", ModJsonNewNumber(S.lSedatedBodiesFound));
    ModJsonObjectSet(pObj, "cover_blown", ModJsonNewNumber(S.lCoverBlown));
    ModJsonObjectSet(pObj, "blood_trails_found", ModJsonNewNumber(S.lBloodTrailsFound));
    ModJsonObjectSet(pObj, "notoriety", ModJsonNewNumber(S.lNotoriety));
    ModJsonObjectSet(pObj, "total_notoriety", ModJsonNewNumber(S.lTotalNotoriety));
    ModJsonObjectSet(pObj, "caught_on_tape", ModJsonNewNumber(S.lCaughtOnTape));
    ModJsonObjectSet(pObj, "bribes_bought", ModJsonNewNumber(S.lBribesBought));
    ModJsonObjectSet(pObj, "custom_weapons_left_on_level", ModJsonNewNumber(S.lCustomWeaponsLeftOnLevel));
    ModJsonObjectSet(pObj, "custom_sniper_silenced", ModJsonNewNumber(S.lCustomSniperSilenced));
    ModJsonObjectSet(pObj, "custom_hardballer_silenced", ModJsonNewNumber(S.lCustomHardballerSilenced));
    ModJsonObjectSet(pObj, "custom_sg_silenced", ModJsonNewNumber(S.lCustomSGSilenced));
    ModJsonObjectSet(pObj, "custom_mg_silenced", ModJsonNewNumber(S.lCustomMGSilenced));
    ModJsonObjectSet(pObj, "custom_smg_silenced", ModJsonNewNumber(S.lCustomSMGSilenced));
    return pObj;
}

static void StatFromJson(const SModJson *pObj, sStatStruct &S)
{
    S = sStatStruct();
    if (!pObj || pObj->eType != MOD_JSON_OBJECT || pObj->lCount == 0)
        return;
    S.lRatingScore = JsonReadU32(pObj, "rating_score", 0);
    S.eNoise = static_cast<uint32>(SDL_clamp(JsonReadI32(pObj, "noise_rating", 0), 0, static_cast<int32>(NUM_NOISE_RATINGS) - 1));
    S.eViolence = static_cast<uint32>(SDL_clamp(JsonReadI32(pObj, "violence_rating", 0), 0, static_cast<int32>(NUM_VIOLENCE_RATINGS) - 1));
    S.eSpecial = static_cast<uint32>(SDL_clamp(JsonReadI32(pObj, "special_rating", 0), 0, static_cast<int32>(NUM_SPECIAL_RATINGS) - 1));
    S.lNoise = JsonReadU32(pObj, "noise", 0);
    S.lViolence = JsonReadU32(pObj, "violence", 0);
    S.lCurrentLevel = static_cast<uint32>(SDL_clamp(JsonReadI32(pObj, "current_level", 0), 0, static_cast<int32>(CAMPAIGN_LEVEL_COUNT) - 1));
    S.lShotsFired = JsonReadU32(pObj, "shots_fired", 0);
    S.lShotsHit = JsonReadU32(pObj, "shots_hit", 0);
    S.lShotsMissed = JsonReadU32(pObj, "shots_missed", 0);
    S.lHeadShots = JsonReadU32(pObj, "head_shots", 0);
    S.lCleanKills = JsonReadU32(pObj, "clean_kills", 0);
    S.lTargetCleanKills = JsonReadU32(pObj, "target_clean_kills", 0);
    S.lAccidentKills = JsonReadU32(pObj, "accident_kills", 0);
    S.lAlarms = JsonReadU32(pObj, "alarms", 0);
    S.lWitnesses = JsonReadU32(pObj, "witnesses", 0);
    S.lEnemiesKilled = JsonReadU32(pObj, "enemies_killed", 0);
    S.lEnemiesSedated = JsonReadU32(pObj, "enemies_sedated", 0);
    S.lEnemiesWounded = JsonReadU32(pObj, "enemies_wounded", 0);
    S.lEnemiesPushedToDeath = JsonReadU32(pObj, "enemies_pushed_to_death", 0);
    S.lPoliceMenKilled = JsonReadU32(pObj, "policemen_killed", 0);
    S.lPoliceMenWounded = JsonReadU32(pObj, "policemen_wounded", 0);
    S.lInnocentsKilled = JsonReadU32(pObj, "innocents_killed", 0);
    S.lInnocentsWounded = JsonReadU32(pObj, "innocents_wounded", 0);
    S.lVIPsKilled = JsonReadU32(pObj, "vips_killed", 0);
    S.lVIPsWounded = JsonReadU32(pObj, "vips_wounded", 0);
    S.lTargetsSniped = JsonReadU32(pObj, "targets_sniped", 0);
    S.lTargetsKilled = JsonReadU32(pObj, "targets_killed", 0);
    S.lTargetsWounded = JsonReadU32(pObj, "targets_wounded", 0);
    S.lFiberwireKills = JsonReadU32(pObj, "fiberwire_kills", 0);
    S.lCloseCombatKills = JsonReadU32(pObj, "close_combat_kills", 0);
    S.ePreferredWeapon = static_cast<EHM3ItemType>(SDL_clamp(JsonReadI32(pObj, "preferred_weapon", 0), 0, static_cast<int32>(eHM3NumItems) - 1));
    S.lPreferredWeaponKills = JsonReadU32(pObj, "preferred_weapon_kills", 0);
    S.lNoisyShots = JsonReadU32(pObj, "noisy_shots", 0);
    S.lNumSaves = JsonReadU32(pObj, "num_saves", 0);
    S.lBodiesHidden = JsonReadU32(pObj, "bodies_hidden", 0);
    S.lDisguisesUsed = JsonReadU32(pObj, "disguises_used", 0);
    S.lImpersonations = JsonReadU32(pObj, "impersonations", 0);
    S.lAgencyPickups = JsonReadU32(pObj, "agency_pickups", 0);
    S.lTime = JsonReadU32(pObj, "time", 0);
    S.lMoney = JsonReadU32(pObj, "money", 0);
    S.lSuitLeftOnLevel = JsonReadU32(pObj, "suit_left_on_level", 0);
    const SModJson *pKilledWith = ModJsonGet(pObj, "target_killed_with");
    if (pKilledWith && pKilledWith->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pKilledWith->lCount && i < 6; i++) {
            if (pKilledWith->ppItems[i] && pKilledWith->ppItems[i]->eType == MOD_JSON_NUMBER)
                S.alTargetKilledWith[i] = static_cast<EHM3ItemType>(
                    SDL_clamp(JsonNumberToI32(pKilledWith->ppItems[i], 0), 0, static_cast<int32>(eHM3NumItems) - 1));
        }
    }
    S.lMainTargetNumber = JsonReadU32(pObj, "main_target_number", 0);
    S.lTargetsPoisoned = JsonReadU32(pObj, "targets_poisoned", 0);
    S.lFriskFailed = JsonReadU32(pObj, "frisk_failed", 0);
    S.bGhostFailed = JsonReadU32(pObj, "ghost_failed", 0);
    S.lBodiesFound = JsonReadU32(pObj, "bodies_found", 0);
    S.lTargetBodiesFound = JsonReadU32(pObj, "target_bodies_found", 0);
    S.lSedatedBodiesFound = JsonReadU32(pObj, "sedated_bodies_found", 0);
    S.lCoverBlown = JsonReadU32(pObj, "cover_blown", 0);
    S.lBloodTrailsFound = JsonReadU32(pObj, "blood_trails_found", 0);
    S.lNotoriety = JsonReadU32(pObj, "notoriety", 0);
    S.lTotalNotoriety = JsonReadU32(pObj, "total_notoriety", 0);
    S.lCaughtOnTape = JsonReadU32(pObj, "caught_on_tape", 0);
    S.lBribesBought = JsonReadU32(pObj, "bribes_bought", 0);
    S.lCustomWeaponsLeftOnLevel = JsonReadU32(pObj, "custom_weapons_left_on_level", 0);
    S.lCustomSniperSilenced = JsonReadU32(pObj, "custom_sniper_silenced", 0);
    S.lCustomHardballerSilenced = JsonReadU32(pObj, "custom_hardballer_silenced", 0);
    S.lCustomSGSilenced = JsonReadU32(pObj, "custom_sg_silenced", 0);
    S.lCustomMGSilenced = JsonReadU32(pObj, "custom_mg_silenced", 0);
    S.lCustomSMGSilenced = JsonReadU32(pObj, "custom_smg_silenced", 0);
}

static SModJson *DifficultyHeaderToJson(const sHeader &H, int32 lDiffIndex)
{
    SModJson *pObj = ModJsonNewObject();
    ModJsonObjectSet(pObj, "difficulty", ModJsonNewString(s_apszDifficultyNames[SDL_clamp(lDiffIndex, 0, OBM_DIFFICULTY_COUNT - 1)]));
    ModJsonObjectSet(pObj, "time", JsonNewI64Dec(H.lTime));
    ModJsonObjectSet(pObj, "completed_levels_flags", ModJsonNewNumber(H.lCompletedLevelsFlags));
    ModJsonObjectSet(pObj, "unlocked_levels_flags", ModJsonNewNumber(H.lUnlockedLevelsFlags));
    SModJson *pIntels = ModJsonNewArray();
    for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; i++)
        ModJsonArrayPush(pIntels, ModJsonNewNumber(H.lBoughtIntels[i]));
    ModJsonObjectSet(pObj, "bought_intels", pIntels);
    ModJsonObjectSet(pObj, "ingame_save", ModJsonNewBool(H.bIngameSave));
    ModJsonObjectSet(pObj, "enable_level_menu", ModJsonNewBool(H.bEnableLevelMenu));
    ModJsonObjectSet(pObj, "last_completed_level", ModJsonNewNumber(H.lLastCompletedLevel));
    ModJsonObjectSet(pObj, "current_level", ModJsonNewNumber(H.lCurrentLevel));
    ModJsonObjectSet(pObj, "num_stats", ModJsonNewNumber(H.lNumStats));
    ModJsonObjectSet(pObj, "num_suitcase_items", ModJsonNewNumber(H.lNumSuitcaseItems));
    ModJsonObjectSet(pObj, "num_available_items", ModJsonNewNumber(H.lNumAvailableItems));
    ModJsonObjectSet(pObj, "money", ModJsonNewNumber(H.lMoney));
    ModJsonObjectSet(pObj, "notoriety", ModJsonNewNumber(H.lNotoriety));
    ModJsonObjectSet(pObj, "next_scene_name_type", ModJsonNewNumber(static_cast<int32>(H.nextSceneNameType)));
    ModJsonObjectSet(pObj, "current_level_completed_before", ModJsonNewBool(H.m_bCurrentLevelCompletedBefore));

    SModJson *pStats = ModJsonNewArray();
    for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; i++)
        ModJsonArrayPush(pStats, StatToJson(H.aStats[i]));
    ModJsonObjectSet(pObj, "stats", pStats);
    ModJsonObjectSet(pObj, "last_completed_level_stats", StatToJson(H.m_lastCompletedLevelStats));

    SModJson *pItems = ModJsonNewArray();
    const int32 lItemCount = SDL_clamp(H.lNumAvailableItems, 0, static_cast<int32>(OBM_AVAILABLE_ITEMS_MAX));
    for (int32 i = 0; i < lItemCount; i++) {
        const sSuitcaseItem &It = H.aAvailableItems[i];
        SModJson *pItem = ModJsonNewObject();
        ModJsonObjectSet(pItem, "item_type", ModJsonNewNumber(static_cast<int32>(It.ItemType)));
        ModJsonObjectSet(pItem, "num_ammo", ModJsonNewNumber(It.lNumAmmo));
        ModJsonObjectSet(pItem, "upgrade_mask", JsonNewU64Hex(It.lUpgradeMask));
        ModJsonObjectSet(pItem, "upgrades_available", JsonNewU64Hex(It.lUpgradesAvailable));
        ModJsonObjectSet(pItem, "in_suitcase", ModJsonNewBool(It.bInSuitcase));
        ModJsonArrayPush(pItems, pItem);
    }
    ModJsonObjectSet(pObj, "available_items", pItems);
    return pObj;
}

static void DifficultyHeaderFromJson(const SModJson *pObj, sHeader &H)
{
    H = sHeader();
    if (!pObj || pObj->eType != MOD_JSON_OBJECT)
        return;
    H.lTime = JsonReadI64(pObj, "time", 0);
    H.lCompletedLevelsFlags = JsonReadI32(pObj, "completed_levels_flags", 0);
    H.lUnlockedLevelsFlags = JsonReadI32(pObj, "unlocked_levels_flags", 0);
    const SModJson *pIntels = ModJsonGet(pObj, "bought_intels");
    if (pIntels && pIntels->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pIntels->lCount && i < static_cast<uint32>(CAMPAIGN_LEVEL_COUNT); i++) {
            if (pIntels->ppItems[i] && pIntels->ppItems[i]->eType == MOD_JSON_NUMBER)
                H.lBoughtIntels[i] = static_cast<int8>(SDL_clamp(JsonNumberToI32(pIntels->ppItems[i], 0), -128, 127));
        }
    }
    H.bIngameSave = ModJsonBool(pObj, "ingame_save", false);
    H.bEnableLevelMenu = ModJsonBool(pObj, "enable_level_menu", false);
    H.lLastCompletedLevel = SDL_clamp(JsonReadI32(pObj, "last_completed_level", 0), -1, static_cast<int32>(CAMPAIGN_LEVEL_COUNT) - 1);
    H.lCurrentLevel = SDL_clamp(JsonReadI32(pObj, "current_level", 0), 0, static_cast<int32>(CAMPAIGN_LEVEL_COUNT) - 1);
    H.lNumStats = SDL_clamp(JsonReadI32(pObj, "num_stats", 0), 0, static_cast<int32>(CAMPAIGN_LEVEL_COUNT));
    H.lNumSuitcaseItems = SDL_clamp(JsonReadI32(pObj, "num_suitcase_items", 0), 0, static_cast<int32>(OBM_AVAILABLE_ITEMS_MAX));
    H.lNumAvailableItems = SDL_clamp(JsonReadI32(pObj, "num_available_items", 0), 0, static_cast<int32>(OBM_AVAILABLE_ITEMS_MAX));
    H.lMoney = JsonReadU32(pObj, "money", 0);
    H.lNotoriety = JsonReadU32(pObj, "notoriety", 0);
    H.nextSceneNameType = static_cast<ELevelNameType>(
        SDL_clamp(JsonReadI32(pObj, "next_scene_name_type", 0), static_cast<int32>(NAME), static_cast<int32>(M00_SAVE_AND_CONTINUE)));
    H.m_bCurrentLevelCompletedBefore = ModJsonBool(pObj, "current_level_completed_before", false);

    const SModJson *pStats = ModJsonGet(pObj, "stats");
    if (pStats && pStats->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pStats->lCount && i < static_cast<uint32>(CAMPAIGN_LEVEL_COUNT); i++)
            StatFromJson(pStats->ppItems[i], H.aStats[i]);
    }
    StatFromJson(ModJsonGet(pObj, "last_completed_level_stats"), H.m_lastCompletedLevelStats);

    const SModJson *pItems = ModJsonGet(pObj, "available_items");
    if (pItems && pItems->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pItems->lCount && i < static_cast<uint32>(OBM_AVAILABLE_ITEMS_MAX); i++) {
            const SModJson *pItem = pItems->ppItems[i];
            if (!pItem || pItem->eType != MOD_JSON_OBJECT)
                continue;
            sSuitcaseItem &It = H.aAvailableItems[i];
            It.ItemType = static_cast<EHM3ItemType>(SDL_clamp(JsonReadI32(pItem, "item_type", 0), 0, static_cast<int32>(eHM3NumItems) - 1));
            It.lNumAmmo = JsonReadI32(pItem, "num_ammo", 0);
            It.lUpgradeMask = JsonReadU64(pItem, "upgrade_mask", 0);
            It.lUpgradesAvailable = JsonReadU64(pItem, "upgrades_available", 0);
            It.bInSuitcase = ModJsonBool(pItem, "in_suitcase", false);
        }
    }
}

// bSettings: the button configuration and the options too. A profile written
// without them (an imported one) keeps the settings in effect when it is
// loaded (KeepOrLoadOptions).
static void WriteProfileHeaderFields(SModJson *pRoot, const sProfileHeader &P, bool bSettings = true)
{
    ModJsonObjectSet(pRoot, "schema_version", ModJsonNewNumber(OBM_PROFILE_SCHEMA_VERSION));
    ModJsonObjectSet(pRoot, "profile_name", ModJsonNewString(P.sProfileName));
    ModJsonObjectSet(pRoot, "difficulty", ModJsonNewNumber(P.lDifficulty));
    ModJsonObjectSet(pRoot, "difficulty_name", ModJsonNewString(s_apszDifficultyNames[SDL_clamp(P.lDifficulty, 0, OBM_DIFFICULTY_COUNT - 1)]));
    ModJsonObjectSet(pRoot, "training_completed", ModJsonNewBool(P.bTrainingCompleted));
    ModJsonObjectSet(pRoot, "next_scene_hideout", ModJsonNewBool(P.bNextSceneHideout));
    ModJsonObjectSet(pRoot, "latest_savegame", ModJsonNewString(P.sLatestSavegame));

    SModJson *pDiffs = ModJsonNewArray();
    for (int32 i = 0; i < OBM_DIFFICULTY_COUNT; i++)
        ModJsonArrayPush(pDiffs, DifficultyHeaderToJson(P.aHeaders[i], i));
    ModJsonObjectSet(pRoot, "difficulties", pDiffs);
    if (!bSettings)
        return;

    SModJson *pButtons = ModJsonNewArray();
    for (int32 i = 0; i < OBM_BUTTON_CONFIG_COUNT; i++) {
        SModJson *pBtn = ModJsonNewObject();
        ModJsonObjectSet(pBtn, "device", ModJsonNewNumber(P.aButtonConfigInfo[i].iDevice));
        ModJsonObjectSet(pBtn, "control_id", ModJsonNewNumber(P.aButtonConfigInfo[i].iControlid));
        ModJsonArrayPush(pButtons, pBtn);
    }
    ModJsonObjectSet(pRoot, "button_config", pButtons);

    SModJson *pOptions = ModJsonNewArray();
    for (int32 i = 0; i < OBM_OPTIONS_COUNT; i++)
        ModJsonArrayPush(pOptions, ModJsonNewNumber(P.m_aiOptions[i]));
    ModJsonObjectSet(pRoot, "options", pOptions);
}

static bool IsProfileSchemaTooNew(const SModJson *pRoot, int32 *plVersion)
{
    const SModJson *pVersion = ModJsonGet(pRoot, "schema_version");
    if (!pVersion || pVersion->eType != MOD_JSON_NUMBER || SDL_isnan(pVersion->fValue) || SDL_isinf(pVersion->fValue))
        return false;
    if (pVersion->fValue > static_cast<double>(OBM_PROFILE_SCHEMA_VERSION)) {
        if (plVersion)
            *plVersion = pVersion->fValue > 2147483647.0 ? 2147483647 : static_cast<int32>(pVersion->fValue);
        return true;
    }
    if (plVersion)
        *plVersion = static_cast<int32>(pVersion->fValue);
    return false;
}

static bool ReadProfileHeaderFields(const SModJson *pRoot, sProfileHeader &P)
{
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT)
        return false;
    const char *pszName = ModJsonString(pRoot, "profile_name", "");
    if (!pszName[0])
        return false;
    int32 lSchemaVersion = 0;
    if (IsProfileSchemaTooNew(pRoot, &lSchemaVersion)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "save: profile \"%s\" schema_version %d is newer than supported version %d; loading known fields read-only",
            pszName, lSchemaVersion, OBM_PROFILE_SCHEMA_VERSION);
    }
    P = sProfileHeader();
    for (int32 i = 0; i < OBM_BUTTON_CONFIG_COUNT; i++) {
        P.aButtonConfigInfo[i].iDevice = -1;
        P.aButtonConfigInfo[i].iControlid = -1;
    }
    SDL_strlcpy(P.sProfileName, pszName, sizeof(P.sProfileName));
    P.lDifficulty = SDL_clamp(JsonReadI32(pRoot, "difficulty", 0), 0, OBM_DIFFICULTY_COUNT - 1);
    P.bTrainingCompleted = ModJsonBool(pRoot, "training_completed", false);
    P.bNextSceneHideout = ModJsonBool(pRoot, "next_scene_hideout", false);
    SDL_strlcpy(P.sLatestSavegame, ModJsonString(pRoot, "latest_savegame", ""), sizeof(P.sLatestSavegame));

    const SModJson *pDiffs = ModJsonGet(pRoot, "difficulties");
    if (pDiffs && pDiffs->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pDiffs->lCount && i < static_cast<uint32>(OBM_DIFFICULTY_COUNT); i++)
            DifficultyHeaderFromJson(pDiffs->ppItems[i], P.aHeaders[i]);
    }

    const SModJson *pButtons = ModJsonGet(pRoot, "button_config");
    if (pButtons && pButtons->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pButtons->lCount && i < static_cast<uint32>(OBM_BUTTON_CONFIG_COUNT); i++) {
            const SModJson *pBtn = pButtons->ppItems[i];
            if (pBtn && pBtn->eType == MOD_JSON_OBJECT) {
                P.aButtonConfigInfo[i].iDevice = JsonReadI32(pBtn, "device", -1);
                P.aButtonConfigInfo[i].iControlid = JsonReadI32(pBtn, "control_id", -1);
            }
        }
        // Self-heal profiles written when missing button_config defaulted to
        // {0, 0} instead of {-1, -1}, which mapped every action to device 0
        // control 0 (L2 / M).
        bool bAllZero = pButtons->lCount >= static_cast<uint32>(OBM_BUTTON_CONFIG_COUNT);
        for (int32 i = 0; bAllZero && i < OBM_BUTTON_CONFIG_COUNT; i++) {
            if (P.aButtonConfigInfo[i].iDevice != 0 || P.aButtonConfigInfo[i].iControlid != 0)
                bAllZero = false;
        }
        if (bAllZero) {
            for (int32 i = 0; i < OBM_BUTTON_CONFIG_COUNT; i++) {
                P.aButtonConfigInfo[i].iDevice = -1;
                P.aButtonConfigInfo[i].iControlid = -1;
            }
        }
    }

    const SModJson *pOptions = ModJsonGet(pRoot, "options");
    if (pOptions && pOptions->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pOptions->lCount && i < static_cast<uint32>(OBM_OPTIONS_COUNT); i++) {
            if (pOptions->ppItems[i] && pOptions->ppItems[i]->eType == MOD_JSON_NUMBER)
                P.m_aiOptions[i] = JsonNumberToI32(pOptions->ppItems[i], 0);
        }
    }
    return true;
}

static bool ProfileBackupPath(const char *pszPath, char *pszOut, size_t lOutSize)
{
    const int lLen = SDL_snprintf(pszOut, lOutSize, "%s.bak", pszPath);
    return lLen > 0 && static_cast<size_t>(lLen) < lOutSize;
}

// Gives a profile document empty "saves" slots and "quicksave" where it has none.
static void AddMissingSaveEntries(SModJson *pRoot)
{
    if (!ModJsonGet(pRoot, "saves")) {
        SModJson *pSaves = ModJsonNewArray();
        for (int32 i = 0; i < OBM_SAVE_SLOTS; i++)
            ModJsonArrayPush(pSaves, ModJsonNewNull());
        ModJsonObjectSet(pRoot, "saves", pSaves);
    }
    if (!ModJsonGet(pRoot, "quicksave"))
        ModJsonObjectSet(pRoot, "quicksave", ModJsonNewNull());
}

static SModJson *NewEmptyProfileDoc()
{
    SModJson *pRoot = ModJsonNewObject();
    if (!pRoot)
        return 0;
    AddMissingSaveEntries(pRoot);
    return pRoot;
}

// A slot belongs to a profile, difficulty and campaign starting point. Only
// stable progression fields belong in its key: save counts, options and the
// index assigned while listing profiles can all change during a mission.
static void CampaignKey(const sProfileHeader &profile, char (&key)[160])
{
    const int32 difficulty = SDL_clamp(profile.lDifficulty, 0, OBM_DIFFICULTY_COUNT - 1);
    const sHeader &h = profile.aHeaders[difficulty];
    SDL_snprintf(key, sizeof(key), "%d/%d/%d/%d/%u/%u", difficulty, h.lCompletedLevelsFlags,
        h.lUnlockedLevelsFlags, h.lLastCompletedLevel, h.lMoney, h.lNotoriety);
}

// Legacy slots stored only a checksum of the in-memory profile. The newest
// save's profile is embedded alongside the slots. Remember that association
// before a later write replaces the embedded profile with newer progress.
static void IdentifyLegacyCampaign(SModJson *doc)
{
    if (ModJsonGet(doc, "legacy_campaign_key"))
        return;
    const SModJson *latest = ModJsonGet(doc, "quicksave");
    const SModJson *slots = ModJsonGet(doc, "saves");
    if (slots && slots->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < slots->lCount; ++i) {
            const SModJson *slot = slots->ppItems[i];
            if (slot->eType == MOD_JSON_OBJECT && (!latest || latest->eType != MOD_JSON_OBJECT || JsonReadU64(slot, "file_time", 0) > JsonReadU64(latest, "file_time", 0)))
                latest = slot;
        }
    }
    if (!latest || !ModJsonGet(latest, "profile_crc") || ModJsonGet(latest, "campaign_key"))
        return;
    sProfileHeader stored;
    if (!ReadProfileHeaderFields(doc, stored))
        return;
    char key[160];
    CampaignKey(stored, key);
    ModJsonObjectSet(doc, "legacy_campaign_key", ModJsonNewString(key));
    ModJsonObjectSet(doc, "legacy_profile_crc", ModJsonNewNumber(JsonReadU32(latest, "profile_crc", 0)));
}

static SModJson *LoadProfileDocFromFile(const char *pszPath, bool *missing = 0, bool forUpdate = false)
{
    SModJson *pRoot;
#if defined(SDL_PLATFORM_IOS)
    if (IosSharedPath(pszPath)) {
        size_t size = 0;
        char *bytes = IosReadProfile(pszPath, OBM_PROFILE_MAX_FILE_SIZE, &size, missing, forUpdate);
        pRoot = bytes ? ModJsonParse(bytes, size) : 0;
        SDL_free(bytes);
    } else
#endif
    {
        if (missing)
            *missing = !SDL_GetPathInfo(pszPath, 0);
        pRoot = ModJsonLoadFile(pszPath, OBM_PROFILE_MAX_FILE_SIZE);
    }
    if (pRoot && pRoot->eType == MOD_JSON_OBJECT) {
        IdentifyLegacyCampaign(pRoot);
        return pRoot;
    }
    ModJsonFree(pRoot);
    return 0;
}

static SModJson *LoadProfileDocWithBackup(const char *pszPath, bool *pbUsedBackup)
{
    if (pbUsedBackup)
        *pbUsedBackup = false;
    SModJson *pRoot = LoadProfileDocFromFile(pszPath);
    if (pRoot)
        return pRoot;
    char szBackup[USER_FILE_MAX_PATH];
    if (ProfileBackupPath(pszPath, szBackup, sizeof(szBackup))) {
        pRoot = LoadProfileDocFromFile(szBackup);
        if (pRoot) {
            if (pbUsedBackup)
                *pbUsedBackup = true;
            return pRoot;
        }
    }
    return 0;
}

static SModJson *LoadProfileHeaderWithBackup(const char *pszPath, sProfileHeader *pHeader, bool *missing = 0)
{
    bool mainMissing = false;
    SModJson *pRoot = LoadProfileDocFromFile(pszPath, missing ? &mainMissing : 0);
    if (pRoot && ReadProfileHeaderFields(pRoot, *pHeader)) {
        s_bLoadedHeaderHasOptions = ModJsonGet(pRoot, "options") != 0;
        return pRoot;
    }
    ModJsonFree(pRoot);
    char szBackup[USER_FILE_MAX_PATH];
    if (ProfileBackupPath(pszPath, szBackup, sizeof(szBackup))) {
        bool backupMissing = false;
        pRoot = LoadProfileDocFromFile(szBackup, missing ? &backupMissing : 0);
        if (missing)
            *missing = mainMissing && backupMissing;
        if (pRoot && ReadProfileHeaderFields(pRoot, *pHeader)) {
            s_bLoadedHeaderHasOptions = ModJsonGet(pRoot, "options") != 0;
            return pRoot;
        }
        ModJsonFree(pRoot);
    }
    return 0;
}

static SModJson *LoadOrCreateProfileDoc(const char *pszPath, bool *pbRecoveredFromBackup)
{
    if (pbRecoveredFromBackup)
        *pbRecoveredFromBackup = false;
    bool missing = false;
    SModJson *pRoot = LoadProfileDocFromFile(pszPath, &missing, true);
    if (missing)
        return NewEmptyProfileDoc();
    if (pRoot) {
        int32 lSchemaVersion = 0;
        if (IsProfileSchemaTooNew(pRoot, &lSchemaVersion)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "save: refusing to overwrite %s (schema_version %d is newer than supported version %d)", pszPath,
                lSchemaVersion, OBM_PROFILE_SCHEMA_VERSION);
            ModJsonFree(pRoot);
            return 0;
        }
        return pRoot;
    }
    char szBackup[USER_FILE_MAX_PATH];
    if (ProfileBackupPath(pszPath, szBackup, sizeof(szBackup))) {
        pRoot = LoadProfileDocFromFile(szBackup);
        if (pRoot) {
            int32 lSchemaVersion = 0;
            if (IsProfileSchemaTooNew(pRoot, &lSchemaVersion)) {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                    "save: refusing to overwrite %s from %s (schema_version %d is newer than supported version %d)",
                    pszPath, szBackup, lSchemaVersion, OBM_PROFILE_SCHEMA_VERSION);
                ModJsonFree(pRoot);
                return 0;
            }
            SDL_Log("save: %s is damaged; recovered from %s", pszPath, szBackup);
            if (pbRecoveredFromBackup)
                *pbRecoveredFromBackup = true;
            return pRoot;
        }
    }
#if defined(SDL_PLATFORM_IOS)
    if (IosSharedPath(pszPath))
        return 0; // An unavailable provider or damaged shared profile must never be replaced.
#endif
    char szDamaged[USER_FILE_MAX_PATH];
    if (!UserRenameDamagedFile(pszPath, szDamaged, sizeof(szDamaged))) {
        SDL_Log("save: %s is damaged and could not be moved aside: %s", pszPath, SDL_GetError());
        return 0;
    }
    SDL_Log("save: %s is damaged; moved to %s and starting a new profile", pszPath, szDamaged);
    return NewEmptyProfileDoc();
}

static bool WriteJsonAtomic(const char *pszPath, const SModJson *pRoot, bool bBackupExisting)
{
    char *pszJson = ModJsonSerialize(pRoot, true);
    if (!pszJson)
        return false;
    const size_t lLen = SDL_strlen(pszJson);
    // The reader refuses a larger file and would set it aside as damaged, so
    // keep the file as it is instead.
    if (lLen > static_cast<size_t>(OBM_PROFILE_MAX_FILE_SIZE)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "save: refusing to write %s: %llu bytes is over the %d-byte profile limit", pszPath,
            static_cast<unsigned long long>(lLen), OBM_PROFILE_MAX_FILE_SIZE);
        SDL_free(pszJson);
        return false;
    }
    const bool bOk =
#if defined(SDL_PLATFORM_IOS)
        IosSharedPath(pszPath) ? IosWriteProfile(pszPath, pszJson, lLen, bBackupExisting) :
#endif
        bBackupExisting ? UserWriteFileBackup(pszPath, pszJson, lLen)
                        : UserWriteFile(pszPath, pszJson, lLen);
    SDL_free(pszJson);
    if (!bOk)
        SDL_Log("save: cannot write %s: %s", pszPath, SDL_GetError());
    return bOk;
}

// Writes the profile header into pszPath, keeping the save slots and quicksave
// already stored there.
static bool WriteProfileFile(const char *pszPath, const sProfileHeader &P)
{
    bool bRecoveredFromBackup = false;
    SModJson *pDoc = LoadOrCreateProfileDoc(pszPath, &bRecoveredFromBackup);
    if (!pDoc)
        return false;
    WriteProfileHeaderFields(pDoc, P);
    AddMissingSaveEntries(pDoc);
    const bool bOk = WriteJsonAtomic(pszPath, pDoc, !bRecoveredFromBackup);
    ModJsonFree(pDoc);
    return bOk;
}

// --- Profile scanning ---

struct SScanProfiles {
    char *apszNames[OBM_MAX_PROFILES];
    int32 lCount;
};

static SDL_EnumerationResult SDLCALL CollectProfileFile(void *pUser, const char *, const char *pszName)
{
    SScanProfiles *pList = static_cast<SScanProfiles *>(pUser);
    if (!pszName || !EndsWithProfileSuffix(pszName))
        return SDL_ENUM_CONTINUE;
    if (pList->lCount >= OBM_MAX_PROFILES)
        return SDL_ENUM_SUCCESS;
    char *pszCopy = SDL_strdup(pszName);
    if (pszCopy)
        pList->apszNames[pList->lCount++] = pszCopy;
    return SDL_ENUM_CONTINUE;
}

static int SDLCALL CompareProfileNames(const void *pA, const void *pB)
{
    const char *pszA = *static_cast<char *const *>(pA);
    const char *pszB = *static_cast<char *const *>(pB);
    const int lFold = SDL_strcasecmp(pszA, pszB);
    return lFold ? lFold : SDL_strcmp(pszA, pszB);
}

static void ScanProfileFiles(const char *szDir, SScanProfiles &Scan)
{
    SDL_zero(Scan);
#if defined(SDL_PLATFORM_IOS)
    if (IosSharedPath(szDir))
        IosListProfiles(szDir, CollectProfileFile, &Scan);
    else
#endif
        // A directory that cannot be listed would otherwise read as "no
        // profiles" with nothing in the log to say why.
        if (!SDL_EnumerateDirectory(szDir, CollectProfileFile, &Scan) && SDL_GetPathInfo(szDir, 0))
            SDL_Log("save: cannot list profiles in %s: %s", szDir, SDL_GetError());
    if (Scan.lCount > 1)
        SDL_qsort(Scan.apszNames, static_cast<size_t>(Scan.lCount), sizeof(Scan.apszNames[0]), CompareProfileNames);
}

// A quicksave made without a profile has no campaign header to start Play with.
static bool QuickSaveOnly(const SModJson *pDoc)
{
    const SModJson *pQuick = ModJsonGet(pDoc, "quicksave");
    return pQuick && pQuick->eType == MOD_JSON_OBJECT && !ModJsonGet(pDoc, "difficulties");
}

int32 SaveProfileList(SObmProfileSummary *pOut, int32 lMaxCount)
{
    char szDir[USER_FILE_MAX_PATH];
    SaveRootDir(szDir, sizeof(szDir));
    SScanProfiles Scan;
    ScanProfileFiles(szDir, Scan);
    int32 lWritten = 0;
    for (int32 i = 0; i < Scan.lCount; i++) {
        if (pOut && lWritten < lMaxCount) {
            SObmProfileSummary &S = pOut[lWritten];
            SDL_zero(S);
            SDL_snprintf(S.szFilePath, sizeof(S.szFilePath), "%s%s", szDir, Scan.apszNames[i]);
            sProfileHeader Header;
            SModJson *pDoc = LoadProfileHeaderWithBackup(S.szFilePath, &Header);
            if (pDoc) {
                SDL_strlcpy(S.szName, Header.sProfileName, sizeof(S.szName));
                S.lDifficulty = Header.lDifficulty;
                const sHeader &H = Header.aHeaders[SDL_clamp(Header.lDifficulty, 0, OBM_DIFFICULTY_COUNT - 1)];
                S.lCurrentLevel = H.lCurrentLevel;
                S.lMoney = H.lMoney;
                const SModJson *pSaves = ModJsonGet(pDoc, "saves");
                if (pSaves && pSaves->eType == MOD_JSON_ARRAY) {
                    for (uint32 k = 0; k < pSaves->lCount && k < static_cast<uint32>(OBM_SAVE_SLOTS); k++) {
                        if (pSaves->ppItems[k] && pSaves->ppItems[k]->eType == MOD_JSON_OBJECT)
                            S.lSaveSlotsUsed++;
                    }
                }
                const SModJson *pQuick = ModJsonGet(pDoc, "quicksave");
                S.bHasQuickSave = pQuick && pQuick->eType == MOD_JSON_OBJECT;
                S.bQuickSaveOnly = QuickSaveOnly(pDoc);
                S.bCorrupt = false;
            } else {
                // Strip suffix for display of corrupt entry.
                size_t lBase = SDL_strlen(Scan.apszNames[i]) - (sizeof(PROFILE_SUFFIX) - 1);
                if (lBase >= sizeof(S.szName))
                    lBase = sizeof(S.szName) - 1;
                SDL_memcpy(S.szName, Scan.apszNames[i], lBase);
                S.szName[lBase] = 0;
                S.bCorrupt = true;
            }
            ModJsonFree(pDoc);
            lWritten++;
        }
        SDL_free(Scan.apszNames[i]);
    }
    return lWritten;
}

bool SaveProfileLoadByName(const char *pszProfileName, sProfileHeader *pHeader)
{
    if (!pszProfileName || !pszProfileName[0] || !pHeader)
        return false;
    char szPath[USER_FILE_MAX_PATH];
    SaveProfilePath(pszProfileName, szPath, sizeof(szPath));
    SModJson *pDoc = LoadProfileHeaderWithBackup(szPath, pHeader);
    const bool bOk = pDoc != 0;
    ModJsonFree(pDoc);
    return bOk;
}

bool SaveProfileWriteHeader(const sProfileHeader *pHeader)
{
    if (!pHeader || !pHeader->sProfileName[0])
        return false;
    char szPath[USER_FILE_MAX_PATH];
    SaveProfilePath(pHeader->sProfileName, szPath, sizeof(szPath));
    return WriteProfileFile(szPath, *pHeader);
}

static void ActivateLoadedProfile(ZLevelLinking *pLevel, int32 lSaveID)
{
    sProfileHeader *pHeader = pLevel->GetProfileHeader();
    pHeader->lSaveID = lSaveID;
    // Defer LoadOptions() until ZHM3MenuElements::Init() has initialized ZHM3Options.
    s_bPendingLoadOptions = true;
    pLevel->WriteGlobals();
    SDL_Log("save: loaded profile \"%s\" (difficulty %d, level %d)", pHeader->sProfileName, pHeader->lDifficulty,
        pHeader->GetHeader()->lCurrentLevel);
}

bool SaveProfileActivate(ZLevelLinking *pLevel, const char *pszProfileName, bool bCreateIfMissing, int32 lDefaultDifficulty)
{
    if (!pLevel || !pszProfileName || !pszProfileName[0])
        return false;
    sProfileHeader *pHeader = pLevel->GetProfileHeader();
    if (SaveProfileLoadByName(pszProfileName, pHeader)) {
        ActivateLoadedProfile(pLevel, 0);
        return true;
    }
    if (!bCreateIfMissing) {
        SDL_Log("save: profile \"%s\" not found (pass --create-profile to create it)", pszProfileName);
        return false;
    }
    const int32 lDiff = SDL_clamp(lDefaultDifficulty, 0, OBM_DIFFICULTY_COUNT - 1);
    pLevel->Init(lDiff, pszProfileName, true);
    pHeader = pLevel->GetProfileHeader();
    pHeader->lSaveID = 0;
    if (!SaveProfileWriteHeader(pHeader))
        return false;
    pLevel->WriteGlobals();
    SDL_Log("save: created profile \"%s\" (difficulty %d)", pHeader->sProfileName, lDiff);
    return true;
}

void SaveProfileFrame()
{
    if (!s_bPendingLoadOptions)
        return;
    if (!g_pSysInterface || !g_pSysInterface->m_pSoundDll || !g_pGameData || !g_pGameData->GetMenuElements())
        return;
    s_bPendingLoadOptions = false;
    sProfileHeader *pHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    if (s_bLoadedHeaderHasOptions)
        pHeader->LoadOptions();
    else
        pHeader->SaveOptions();
}

// A profile without options of its own (imported from the original game) takes
// the settings in effect, so that the menu's LoadOptions after it keeps them.
static void KeepCurrentOptions(sProfileHeader *pHeader)
{
    if (s_bLoadedHeaderHasOptions || !g_pSysInterface || !g_pSysInterface->m_pSoundDll || !g_pGameData || !g_pGameData->GetMenuElements())
        return;
    pHeader->SaveOptions();
}

bool SaveProfileImport(const sProfileHeader *pHeader, char *pszName, size_t lNameSize, const char **ppszError)
{
    const char *pszDummy = 0;
    const char **ppszWhy = ppszError ? ppszError : &pszDummy;
    *ppszWhy = 0;
    if (!pHeader || !pHeader->sProfileName[0]) {
        *ppszWhy = "The save has no profile name.";
        return false;
    }
    SObmProfileSummary aList[OBM_MAX_PROFILES];
    const int32 lCount = SaveProfileList(aList, OBM_MAX_PROFILES);
    if (lCount >= OBM_MAX_PROFILES) {
        *ppszWhy = "There are already 32 profiles.";
        return false;
    }
    sProfileHeader P = *pHeader;
    char szBase[OBM_PROFILE_NAME_MAX];
    SDL_strlcpy(szBase, pHeader->sProfileName, sizeof(szBase));
    // The profile's own name, or "<name> (2)", "(3)" ... when a profile has it.
    for (int32 n = 1; n < 100; n++) {
        if (n == 1)
            SDL_strlcpy(P.sProfileName, szBase, sizeof(P.sProfileName));
        else
            SDL_snprintf(P.sProfileName, sizeof(P.sProfileName), "%.*s (%d)", static_cast<int>(sizeof(P.sProfileName) - 8), szBase,
                static_cast<int>(n));
        bool bTaken = false;
        for (int32 i = 0; i < lCount && !bTaken; i++)
            bTaken = ProfileNamesCollide(aList[i].szName, P.sProfileName);
        char szPath[USER_FILE_MAX_PATH];
        SaveProfilePath(P.sProfileName, szPath, sizeof(szPath));
        bool bMissing = false;
        SModJson *pExisting = LoadProfileDocFromFile(szPath, &bMissing);
        ModJsonFree(pExisting);
        if (bTaken || !bMissing)
            continue;
        SModJson *pDoc = NewEmptyProfileDoc();
        if (!pDoc) {
            *ppszWhy = "Out of memory.";
            return false;
        }
        WriteProfileHeaderFields(pDoc, P, false);
        const bool bOk = WriteJsonAtomic(szPath, pDoc, false);
        ModJsonFree(pDoc);
        if (!bOk) {
            *ppszWhy = "Unable to write the profile.";
            return false;
        }
        if (pszName && lNameSize)
            SDL_strlcpy(pszName, P.sProfileName, lNameSize);
        SDL_Log("save: imported profile \"%s\" to %s", P.sProfileName, szPath);
        return true;
    }
    *ppszWhy = "Too many profiles have that name.";
    return false;
}

// --- Active profile path resolution ---

// A profile listed or loaded from a file keeps that file while its name still
// matches, even when the file has been renamed away from <name>.obmprofile.json.
// Reads and writes must agree on the file, or a save written to one is looked
// for in the other.
static bool RegisteredProfilePath(int32 lSaveID, const char *pszName, char *pszPath, size_t lPathSize)
{
    if (lSaveID < 0 || lSaveID >= OBM_MAX_PROFILES || !s_aProfileSlots[lSaveID].bInUse)
        return false;
    if (pszName[0] && !ProfileNamesCollide(s_aProfileSlots[lSaveID].szProfileName, pszName))
        return false;
    SDL_strlcpy(pszPath, s_aProfileSlots[lSaveID].szFilePath, lPathSize);
    return true;
}

// The file a profile named pszName in slot lSaveID is written to: its
// registered file, or <name>.obmprofile.json for a new or renamed profile.
static void ProfileFilePath(int32 lSaveID, const char *pszName, char *pszPath, size_t lPathSize)
{
    if (!RegisteredProfilePath(lSaveID, pszName, pszPath, lPathSize))
        SaveProfilePath(pszName, pszPath, lPathSize);
}

static void ResolveProfilePathForHeader(const sProfileHeader *pHeader, char *pszPath, size_t lPathSize)
{
    if (pHeader && RegisteredProfilePath(pHeader->lSaveID, pHeader->sProfileName, pszPath, lPathSize))
        return;
    SaveProfilePath(pHeader && pHeader->sProfileName[0] ? pHeader->sProfileName : "quicksave", pszPath, lPathSize);
}

static void RegisterSlot(int32 lId, const char *pszName, const char *pszPath)
{
    if (lId < 0 || lId >= OBM_MAX_PROFILES)
        return;
    s_aProfileSlots[lId].bInUse = true;
    SDL_strlcpy(s_aProfileSlots[lId].szProfileName, pszName, sizeof(s_aProfileSlots[lId].szProfileName));
    SDL_strlcpy(s_aProfileSlots[lId].szFilePath, pszPath, sizeof(s_aProfileSlots[lId].szFilePath));
}

bool SaveProfileAutoLoad(ZLevelLinking *pLevel, const char *pszFileName)
{
    if (!pLevel || !pszFileName || !pszFileName[0])
        return false;
    // Resolve the selection again on Play. The order can change, and two
    // files can have the same display name. Only parse the selected file.
    char szDir[USER_FILE_MAX_PATH];
    SaveRootDir(szDir, sizeof(szDir));
    SScanProfiles Scan;
    ScanProfileFiles(szDir, Scan);
    int32 lSlot = -1;
    for (int32 i = 0; i < Scan.lCount; i++) {
        if (SDL_strcmp(Scan.apszNames[i], pszFileName) == 0)
            lSlot = i;
        SDL_free(Scan.apszNames[i]);
    }
    char szPath[USER_FILE_MAX_PATH];
    if (lSlot < 0 || SDL_snprintf(szPath, sizeof(szPath), "%s%s", szDir, pszFileName) >= USER_FILE_MAX_PATH)
        return false;
    sProfileHeader Header;
    SModJson *pDoc = LoadProfileHeaderWithBackup(szPath, &Header);
    const bool bLoaded = pDoc && !QuickSaveOnly(pDoc);
    ModJsonFree(pDoc);
    if (!bLoaded)
        return false;
    *pLevel->GetProfileHeader() = Header;
    SDL_zeroa(s_aProfileSlots);
    RegisterSlot(lSlot, Header.sProfileName, szPath);
    ActivateLoadedProfile(pLevel, lSlot);
    return true;
}

static char s_szNextSlotName[OBM_SAVE_SLOT_NAME_MAX];

static void WriteModData(SModJson *pEntry)
{
    char *pszText = PortModSaveDataText();
    char *pszB64 = pszText ? CompressToBase64(pszText, SDL_strlen(pszText)) : 0;
    if (pszB64) {
        ModJsonObjectSet(pEntry, "mod_data_size", ModJsonNewNumber(static_cast<double>(SDL_strlen(pszText))));
        ModJsonObjectSet(pEntry, "mod_data_zlib_b64", ModJsonNewString(pszB64));
    }
    SDL_free(pszB64);
    SDL_free(pszText);
}

static void ReadModData(const SModJson *pEntry, int32 lSlot)
{
    size_t lSize = 0;
    uint8 *pText = DecompressFromBase64(ModJsonString(pEntry, "mod_data_zlib_b64", ""), JsonReadU32(pEntry, "mod_data_size", 0), &lSize);
    PortModOnGameLoading(lSlot, reinterpret_cast<const char *>(pText), lSize);
    SDL_free(pText);
}

static bool SlotEntryValid(const SModJson *pSlot)
{
    if (!pSlot || pSlot->eType != MOD_JSON_OBJECT)
        return false;
    const int32 lLevel = JsonReadI32(pSlot, "level", -1);
    const uint32 lControlSize = JsonReadU32(pSlot, "control_size", 0);
    const uint32 lDataSize = JsonReadU32(pSlot, "data_size", 0);
    return lLevel >= 0 && lLevel < CAMPAIGN_LEVEL_COUNT && lControlSize > 0 && lControlSize <= static_cast<uint32>(OBM_SAVE_MAX_STREAM_SIZE) &&
        lDataSize > 0 && lDataSize <= static_cast<uint32>(OBM_SAVE_MAX_STREAM_SIZE) && ModJsonString(pSlot, "control_zlib_b64", "")[0] &&
        ModJsonString(pSlot, "data_zlib_b64", "")[0];
}

// --- Quick-save (F5/F9) inside the active .obmprofile.json ---

static bool SlotMatchesCampaign(const SModJson *slot, const SModJson *profileDoc)
{
    const char *key = ModJsonString(slot, "campaign_key", "");
    if (*key)
        return SDL_strcmp(key, s_szCampaignKey) == 0;
    // Old slots only have a checksum over the raw in-memory profile header.
    if (!ModJsonGet(slot, "profile_crc") || !ModJsonGet(slot, "profile_file_time"))
        return false;
    if (JsonReadU32(slot, "profile_crc", 0) == s_lSessionProfileCRC)
        return true;
    return JsonReadU32(slot, "profile_crc", 0) == JsonReadU32(profileDoc, "legacy_profile_crc", 0) &&
        SDL_strcmp(ModJsonString(profileDoc, "legacy_campaign_key", ""), s_szCampaignKey) == 0;
}

bool SaveQuickSaveWrite(const void *pControl, size_t lControlSize, const void *pData, size_t lDataSize, int32 lLevelNum, const char *pszLevelName)
{
    if (!SaveStreamSizesReadable("quick save", lControlSize, lDataSize))
        return false;
    const sProfileHeader *pHeader = (g_pGameData && GetHM3GameData()->GetLevelLinking())
        ? GetHM3GameData()->GetLevelLinking()->GetProfileHeader()
        : 0;
    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pHeader, szPath, sizeof(szPath));
    bool bRecoveredFromBackup = false;
    SModJson *pDoc = LoadOrCreateProfileDoc(szPath, &bRecoveredFromBackup);
    if (!pDoc)
        return false;
    if (pHeader && pHeader->sProfileName[0])
        WriteProfileHeaderFields(pDoc, *pHeader);
    else if (!ModJsonGet(pDoc, "profile_name"))
        ModJsonObjectSet(pDoc, "profile_name", ModJsonNewString("quicksave"));

    char *pszCtrlB64 = CompressToBase64(pControl, lControlSize);
    char *pszDataB64 = CompressToBase64(pData, lDataSize);
    if (!pszCtrlB64 || !pszDataB64) {
        SDL_free(pszCtrlB64);
        SDL_free(pszDataB64);
        ModJsonFree(pDoc);
        return false;
    }
    SModJson *pQuick = ModJsonNewObject();
    ModJsonObjectSet(pQuick, "level", ModJsonNewNumber(lLevelNum));
    ModJsonObjectSet(pQuick, "level_name", ModJsonNewString(pszLevelName ? pszLevelName : ""));
    ModJsonObjectSet(pQuick, "file_time", JsonNewU64Dec(g_pSysFile ? g_pSysFile->GetCurrentFileTime() : 0));
    ModJsonObjectSet(pQuick, "campaign_key", ModJsonNewString(s_szCampaignKey));
    ModJsonObjectSet(pQuick, "profile_crc", ModJsonNewNumber(static_cast<double>(s_lSessionProfileCRC)));
    ModJsonObjectSet(pQuick, "profile_file_time", JsonNewU64Dec(s_lSessionProfileFileTime));
    ModJsonObjectSet(pQuick, "control_size", ModJsonNewNumber(static_cast<double>(lControlSize)));
    ModJsonObjectSet(pQuick, "data_size", ModJsonNewNumber(static_cast<double>(lDataSize)));
    ModJsonObjectSet(pQuick, "control_zlib_b64", ModJsonNewString(pszCtrlB64));
    ModJsonObjectSet(pQuick, "data_zlib_b64", ModJsonNewString(pszDataB64));
    SDL_free(pszCtrlB64);
    SDL_free(pszDataB64);

    WriteModData(pQuick);
    ModJsonObjectSet(pDoc, "quicksave", pQuick);
    const bool bOk = WriteJsonAtomic(szPath, pDoc, !bRecoveredFromBackup);
    ModJsonFree(pDoc);
    if (bOk)
        PortModOnGameSaved(-1);
    return bOk;
}

const char *SaveCampaignKey()
{
    return s_szCampaignKey;
}

int32 SaveSlotCount()
{
    return OBM_SAVE_SLOTS;
}

void SaveSetNextSlotName(const char *pszName)
{
    SDL_strlcpy(s_szNextSlotName, pszName ? pszName : "", sizeof(s_szNextSlotName));
}

int32 SaveSlotList(SObmSaveSlotInfo *pOut, int32 lMaxCount)
{
    ZLevelLinking *pLevelLinking = (g_pGameData && GetHM3GameData()->GetLevelLinking()) ? GetHM3GameData()->GetLevelLinking() : 0;
    if (!pLevelLinking)
        return 0;
    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pLevelLinking->GetProfileHeader(), szPath, sizeof(szPath));
    SModJson *pDoc = LoadProfileDocWithBackup(szPath, 0);
    const SModJson *pSaves = pDoc ? ModJsonGet(pDoc, "saves") : 0;
    const bool bDisableFilter = g_pSysInterface && g_pSysInterface->GetOption("DisableSaveGameFilter", 0);
    const int32 lCount = SDL_min(lMaxCount, static_cast<int32>(OBM_SAVE_SLOTS));
    for (int32 i = 0; i < lCount; i++) {
        SObmSaveSlotInfo &Info = pOut[i];
        SDL_zero(Info);
        Info.bEmpty = true;
        Info.lLevel = -1;
        const SModJson *pSlot =
            (pSaves && pSaves->eType == MOD_JSON_ARRAY && static_cast<uint32>(i) < pSaves->lCount) ? pSaves->ppItems[i] : 0;
        if (!SlotEntryValid(pSlot))
            continue;
        Info.bEmpty = false;
        Info.lLevel = JsonReadI32(pSlot, "level", -1);
        Info.lFileTime = JsonReadU64(pSlot, "file_time", 0);
        SDL_strlcpy(Info.szLevelName, ModJsonString(pSlot, "level_name", ""), sizeof(Info.szLevelName));
        SDL_strlcpy(Info.szName, ModJsonString(pSlot, "name", ""), sizeof(Info.szName));
        Info.bLoadable = bDisableFilter || (Info.lLevel == pLevelLinking->GetCurrentLevelNum() && SlotMatchesCampaign(pSlot, pDoc));
    }
    ModJsonFree(pDoc);
    return lCount;
}

bool SaveQuickSaveLoad(char *pszControlUri, size_t lControlSize, char *pszDataUri, size_t lDataSize)
{
    ZLevelLinking *pLevelLinking = (g_pGameData && GetHM3GameData()->GetLevelLinking())
        ? GetHM3GameData()->GetLevelLinking()
        : 0;
    const sProfileHeader *pHeader = pLevelLinking ? pLevelLinking->GetProfileHeader() : 0;
    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pHeader, szPath, sizeof(szPath));
    SModJson *pDoc = LoadProfileDocWithBackup(szPath, 0);
    const SModJson *pQuick = pDoc ? ModJsonGet(pDoc, "quicksave") : 0;
    const uint32 lQuickControlSize = pQuick ? JsonReadU32(pQuick, "control_size", 0) : 0;
    const uint32 lQuickDataSize = pQuick ? JsonReadU32(pQuick, "data_size", 0) : 0;
    const bool bHas = pQuick && pQuick->eType == MOD_JSON_OBJECT && ModJsonString(pQuick, "control_zlib_b64", "")[0] &&
        ModJsonString(pQuick, "data_zlib_b64", "")[0] && lQuickControlSize > 0 &&
        lQuickControlSize <= static_cast<uint32>(OBM_SAVE_MAX_STREAM_SIZE) && lQuickDataSize > 0 &&
        lQuickDataSize <= static_cast<uint32>(OBM_SAVE_MAX_STREAM_SIZE);
    if (!bHas) {
        SDL_Log("quick load: no valid quick save found");
        ModJsonFree(pDoc);
        return false;
    }
    if (pLevelLinking) {
        const int32 lSavedLevel = JsonReadI32(pQuick, "level", -1);
        const char *pszSavedLevelName = ModJsonString(pQuick, "level_name", "");
        const int32 lCurLevel = pLevelLinking->GetCurrentLevelNum();
        const char *pszCurLevelName = pLevelLinking->GetCurrentLevelName();
        const bool bLevelNumMatch = lSavedLevel == lCurLevel;
        const bool bLevelNameMatch = !pszSavedLevelName[0] || !pszCurLevelName || !pszCurLevelName[0] ||
            SDL_strcasecmp(pszSavedLevelName, pszCurLevelName) == 0;
        if (!bLevelNumMatch || !bLevelNameMatch) {
            SDL_Log("quick load: refused quick save for level %d (%s); current level is %d (%s)", lSavedLevel,
                pszSavedLevelName[0] ? pszSavedLevelName : "unknown", lCurLevel,
                (pszCurLevelName && pszCurLevelName[0]) ? pszCurLevelName : "unknown");
            ModJsonFree(pDoc);
            return false;
        }
    }
    const bool bDisableFilter = g_pSysInterface && g_pSysInterface->GetOption("DisableSaveGameFilter", 0);
    if (!bDisableFilter && !SlotMatchesCampaign(pQuick, pDoc)) {
        SDL_Log("quick load: refused quick save from another campaign");
        ModJsonFree(pDoc);
        return false;
    }
    ModJsonFree(pDoc);
    SDL_strlcpy(s_szPendingLoadPath, szPath, sizeof(s_szPendingLoadPath));
    SDL_snprintf(pszControlUri, lControlSize, "%squicksave:control", URI_PREFIX);
    SDL_snprintf(pszDataUri, lDataSize, "%squicksave:data", URI_PREFIX);
    return true;
}

// --- ZLoadGameInfoPS2 ---

ZLoadGameInfoPS2::~ZLoadGameInfoPS2() {}

IInputStream *ZLoadGameInfoPS2::CreateStream(const char *filename)
{
    if (!filename || SDL_strncmp(filename, URI_PREFIX, sizeof(URI_PREFIX) - 1) != 0)
        return new ZMCInputStream(0, 0, filename);

    const char *pSpec = filename + (sizeof(URI_PREFIX) - 1);
    SModJson *pDoc = LoadProfileDocWithBackup(s_szPendingLoadPath, 0);
    if (!pDoc) {
        return new ZMemInputStream(0, 0);
    }

    const SModJson *pEntry = 0;
    bool bData = false;
    int32 lEntrySlot = -1;
    if (SDL_strncmp(pSpec, "quicksave:", 10) == 0) {
        pEntry = ModJsonGet(pDoc, "quicksave");
        bData = SDL_strcmp(pSpec + 10, "data") == 0;
    } else if (SDL_strncmp(pSpec, "slot:", 5) == 0) {
        const int32 lSlot = SDL_atoi(pSpec + 5);
        const char *pColon = SDL_strchr(pSpec + 5, ':');
        bData = pColon && SDL_strcmp(pColon + 1, "data") == 0;
        const SModJson *pSaves = ModJsonGet(pDoc, "saves");
        if (pSaves && pSaves->eType == MOD_JSON_ARRAY && lSlot >= 0 && lSlot < OBM_SAVE_SLOTS && static_cast<uint32>(lSlot) < pSaves->lCount)
            pEntry = pSaves->ppItems[lSlot];
        lEntrySlot = lSlot;
    }
    uint8 *pBytes = 0;
    size_t lSize = 0;
    if (pEntry && pEntry->eType == MOD_JSON_OBJECT) {
        const char *pszB64 = ModJsonString(pEntry, bData ? "data_zlib_b64" : "control_zlib_b64", "");
        const size_t lExpected = static_cast<size_t>(JsonReadU32(pEntry, bData ? "data_size" : "control_size", 0));
        pBytes = DecompressFromBase64(pszB64, lExpected, &lSize);
    }
    if (!bData && pBytes)
        ReadModData(pEntry, lEntrySlot);
    ModJsonFree(pDoc);
    return new ZMemInputStream(pBytes, lSize);
}

// --- ZHM3SavePS2 ---

void ZHM3SavePS2::ReadProductCode(const char *pszSystem)
{
    memset(m_szProductCode, 0, sizeof(m_szProductCode));
    strcpy(m_szProductCode, "BESLES-53028");
    if (!pszSystem)
        return;
    const char *p = strstr(pszSystem, "BOOT2");
    if (!p)
        return;
    p = strchr(p, '\\');
    if (!p)
        return;
    char result[20];
    memset(result, 0, sizeof(result));
    p++;
    if (strncmp(p, "SLES", 4) == 0)
        strcpy(result, "BESLES-");
    else if (strncmp(p, "SLUS", 4) == 0)
        strcpy(result, "BASLUS-");
    else
        return;
    p += 5;
    char *q = result + strlen(result);
    while (*p && *p != ';' && static_cast<size_t>(q - result) + 1 < sizeof(result)) {
        if (*p != '.')
            *q++ = *p;
        p++;
    }
    strcpy(m_szProductCode, result);
}

ZHM3SavePS2::ZHM3SavePS2()
{
    m_bProgressBarActive = false;
    m_iFreeSpace = 1000000;
    m_bSaveDeviceCheckFrontEnd = true; // This instance has yet to enumerate its directory.
    MakeTitleInfo(m_sInfo);
    m_pSysfilePS2 = 0;
    m_szFileDir[0] = 0;
    m_iMemoryCardState = MEMCARD_AVAILABLE;
    if (!IsKeepSave()) {
        sProfileHeader *pHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
        m_iProfileCRC = static_cast<uint32>(crc32(0, reinterpret_cast<const unsigned char *>(pHeader), sizeof(sProfileHeader)));
        m_iProfileFileTime = g_pSysFile ? g_pSysFile->GetCurrentFileTime() : 0;
        CampaignKey(*pHeader, s_szCampaignKey);
        s_lSessionProfileCRC = m_iProfileCRC;
        s_lSessionProfileFileTime = m_iProfileFileTime;
        if (pHeader->sProfileName[0]) {
            m_bProfileOnMC = true;
            if (pHeader->lSaveID < 0 || pHeader->lSaveID >= OBM_MAX_PROFILES)
                pHeader->lSaveID = 0;
            char szPath[USER_FILE_MAX_PATH];
            ProfileFilePath(pHeader->lSaveID, pHeader->sProfileName, szPath, sizeof(szPath));
            RegisterSlot(pHeader->lSaveID, pHeader->sProfileName, szPath);
        }
    }
}

void ZHM3SavePS2::ResetSaveDeviceChangeSinceLastSave()
{
    m_bMemoryCardChangedSinceLastSaved = false;
}

bool ZHM3SavePS2::SaveDeviceChangeSinceLastSave()
{
    return m_bMemoryCardChangedSinceLastSaved;
}

bool ZHM3SavePS2::CheckSaveDevice()
{
    return m_bSaveDeviceCheckFrontEnd || m_bCheckSaveDevice || (!m_bProfileOnMC && !g_pGameData->IsFrontEnd());
}

bool ZHM3SavePS2::ProfileOnSaveDevice()
{
    return m_bProfileOnMC;
}

void ZHM3SavePS2::ResetProfileOnSaveDevice()
{
    m_bProfileOnMC = false;
}

void ZHM3SavePS2::ForceCheckSaveDevice()
{
    m_bCheckSaveDevice = true;
}

int ZHM3SavePS2::BootCheck()
{
    return SUCCESS;
}

int ZHM3SavePS2::GetStatus()
{
    m_iFreeSpace = 1000000;
    return MEMCARD_AVAILABLE;
}

int ZHM3SavePS2::GetSaveGameSize()
{
    return 1;
}

int ZHM3SavePS2::MaxNumberOfSaveGames()
{
    return OBM_SAVE_SLOTS;
}

int ZHM3SavePS2::GetMaxNumberOfProfiles()
{
    return OBM_MAX_PROFILES;
}

int ZHM3SavePS2::GetMissingSpace()
{
    return 0;
}

int ZHM3SavePS2::Format(bool)
{
    return SUCCESS;
}

int ZHM3SavePS2::DoSaveDeviceCheck()
{
    m_iMemoryCardState = GetStatus();
    if (m_iMemoryCardState == MEMCARD_AVAILABLE) {
        if (CheckSaveDevice()) {
            m_bSaveDeviceCheckFrontEnd = false;
            m_bCheckSaveDevice = false;
            m_iMemoryCardState = EnumerateProfiles(true);
        } else if (GetEnumeratedProfiles()->size() != 0) {
            m_iMemoryCardState = SUCCESS;
        } else {
            m_iMemoryCardState = NO_SAVE_DATA_PRESENT;
        }
    }
    return m_iMemoryCardState;
}

int ZHM3SavePS2::CountProfiles()
{
    SObmProfileSummary aProfiles[OBM_MAX_PROFILES];
    return SaveProfileList(aProfiles, OBM_MAX_PROFILES);
}

int ZHM3SavePS2::GetProfileId()
{
    for (int i = 0; i < OBM_MAX_PROFILES; i++) {
        if (!s_aProfileSlots[i].bInUse)
            return i;
    }
    return -1;
}

int ZHM3SavePS2::EnumerateProfiles(bool bCheck)
{
    if (bCheck) {
        ClearEnumeratedProfiles();
        SDL_zeroa(s_aProfileSlots);
        SObmProfileSummary aProfiles[OBM_MAX_PROFILES];
        const int32 lCount = SaveProfileList(aProfiles, OBM_MAX_PROFILES);
        for (int32 i = 0; i < lCount; i++) {
            RegisterSlot(i, aProfiles[i].szName, aProfiles[i].szFilePath);
            SProfileInfo Info;
            Info.iProfileId = i;
            if (aProfiles[i].bCorrupt) {
                Info.sProfileName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/MemoryCard", "CorruptedSaveGame");
                Info.bCorrupt = true;
            } else {
                Info.sProfileName = aProfiles[i].szName;
                Info.bCorrupt = false;
            }
            AddProfile(Info);
        }
        if (GetEnumeratedProfiles()->size() == 0)
            return NO_SAVE_DATA_PRESENT;
    }
    return SUCCESS;
}

int ZHM3SavePS2::CreateNewProfile(bool bCheck)
{
    if (bCheck) {
        sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
        if (m_iMemoryCardState == MEMCARD_AVAILABLE || m_iMemoryCardState == SUCCESS) {
            const ENUMERATED_PROFILES *pEnumerated = GetEnumeratedProfiles();
            for (int i = 0; i < static_cast<int>(pEnumerated->size()); i++) {
                const SProfileInfo &ProfileInfo = (*pEnumerated)[i];
                const char *pszExisting = (ProfileInfo.iProfileId >= 0 && ProfileInfo.iProfileId < OBM_MAX_PROFILES &&
                                              s_aProfileSlots[ProfileInfo.iProfileId].bInUse)
                    ? s_aProfileSlots[ProfileInfo.iProfileId].szProfileName
                    : ProfileInfo.sProfileName.c_str();
                if (ProfileNamesCollide(pszExisting, pProfileHeader->sProfileName)) {
                    pProfileHeader->lSaveID = ProfileInfo.iProfileId;
                    return PROFILE_EXIST;
                }
            }
        }
        int iProfileId = GetProfileId();
        if (iProfileId == -1)
            return NO_AVAILABLE_PROFILES;
        pProfileHeader->lSaveID = iProfileId;
        return MEMCARD_AVAILABLE;
    }
    ClearEnumeratedGames();
    SaveProgress_Init(1, false, 1.0f);
    m_bProgressBarActive = true;
    int iResult = SaveProfile(EPROFILE_LEVELLINKING);
    m_bProgressBarActive = false;
    SaveProgress_End();
    return iResult;
}

int ZHM3SavePS2::LoadProfile(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    int iResult = LoadProfile(GetHM3GameData()->GetLevelLinking()->GetProfileHeader(), false);
    if (iResult == SUCCESS) {
        m_bProfileOnMC = true;
        m_bMemoryCardChangedSinceLastSaved = false;
    }
    if (iResult == LOAD_ERROR)
        m_bCheckSaveDevice = true;
    return iResult;
}

int ZHM3SavePS2::LoadProfile(sProfileHeader *pProfileHeader, bool)
{
    const int iProfileId = pProfileHeader->lSaveID;
    char szPath[USER_FILE_MAX_PATH];
    if (iProfileId >= 0 && iProfileId < OBM_MAX_PROFILES && s_aProfileSlots[iProfileId].bInUse)
        SDL_strlcpy(szPath, s_aProfileSlots[iProfileId].szFilePath, sizeof(szPath));
    else if (pProfileHeader->sProfileName[0])
        SaveProfilePath(pProfileHeader->sProfileName, szPath, sizeof(szPath));
    else
        return MISSING_FILE;

    bool missing = false;
    SModJson *pDoc = LoadProfileHeaderWithBackup(szPath, pProfileHeader, &missing);
    if (!pDoc)
        return missing ? MISSING_FILE : CORRUPTED_DATA;
    ModJsonFree(pDoc);
    pProfileHeader->lSaveID = iProfileId;
    KeepCurrentOptions(pProfileHeader);
    RegisterSlot(iProfileId, pProfileHeader->sProfileName, szPath);
    return SUCCESS;
}

int ZHM3SavePS2::SaveProfile(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    if (!m_bProgressBarActive)
        SaveProgress_Init(1, false, 1.0f);
    int iStatus = SaveProfile(EPROFILE_LEVELLINKING);
    if (iStatus == SAVE_ERROR)
        m_bCheckSaveDevice = true;
    if (!m_bProgressBarActive)
        SaveProgress_End();
    return iStatus;
}

static const sProfileHeader *ResolveProfileToWrite(sProfileHeader *pProfileHeader, ZHM3SavePS2::EProfile eProfile, sProfileHeader *pSnapshot)
{
    pProfileHeader->SaveOptions();
    if (eProfile == ZHM3SavePS2::EPROFILE_GLOBALCOM) {
        char tmp[65535];
        const int32 lBlockSize = g_pEngineData->GetGlobalCom()->GetVal("dataProfile", tmp);
        if (lBlockSize > 0 && static_cast<size_t>(lBlockSize) <= sizeof(*pSnapshot)) {
            *pSnapshot = sProfileHeader();
            memcpy(pSnapshot, tmp, static_cast<size_t>(lBlockSize));
            return pSnapshot;
        }
    }
    return pProfileHeader;
}

int ZHM3SavePS2::SaveProfile(EProfile eProfile)
{
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    sProfileHeader Snapshot;
    const sProfileHeader *pToWrite = ResolveProfileToWrite(pProfileHeader, eProfile, &Snapshot);

    char szPath[USER_FILE_MAX_PATH];
    ProfileFilePath(pProfileHeader->lSaveID, pToWrite->sProfileName, szPath, sizeof(szPath));
    if (!WriteProfileFile(szPath, *pToWrite))
        return SAVE_ERROR;

    if (pProfileHeader->lSaveID < 0 || pProfileHeader->lSaveID >= OBM_MAX_PROFILES)
        pProfileHeader->lSaveID = GetProfileId();
    RegisterSlot(pProfileHeader->lSaveID, pToWrite->sProfileName, szPath);

    SProfileInfo ProfileInfo;
    ProfileInfo.iProfileId = pProfileHeader->lSaveID;
    ProfileInfo.sProfileName = pToWrite->sProfileName;
    ProfileInfo.bCorrupt = false;
    m_bMemoryCardChangedSinceLastSaved = false;
    m_bProfileOnMC = true;
    AddProfile(ProfileInfo);
    return SUCCESS;
}

int ZHM3SavePS2::DeleteProfile(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    return DeleteProfile();
}

int ZHM3SavePS2::DeleteProfile()
{
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pProfileHeader, szPath, sizeof(szPath));
    SaveProgress_Init(1, false, 1.0f);
    bool bRemoved;
#if defined(SDL_PLATFORM_IOS)
    if (IosSharedPath(szPath)) {
        bRemoved = IosDeleteProfile(szPath);
    } else
#endif
    {
        bRemoved = !SDL_GetPathInfo(szPath, 0) || SDL_RemovePath(szPath);
        char szBackup[USER_FILE_MAX_PATH];
        if (bRemoved && ProfileBackupPath(szPath, szBackup, sizeof(szBackup)) && SDL_GetPathInfo(szBackup, 0))
            SDL_RemovePath(szBackup);
    }
    if (!bRemoved) {
        m_bCheckSaveDevice = true;
        SaveProgress_End();
        return DELETE_ERROR;
    }
    if (pProfileHeader->lSaveID >= 0 && pProfileHeader->lSaveID < OBM_MAX_PROFILES)
        SDL_zero(s_aProfileSlots[pProfileHeader->lSaveID]);
    SProfileInfo ProfileInfo;
    ProfileInfo.sProfileName = pProfileHeader->sProfileName;
    RemoveProfile(ProfileInfo);
    SaveProgress_End();
    return SUCCESS;
}

int ZHM3SavePS2::CreateNewSaveGame(bool bCheck)
{
    int iResult = SaveGame(bCheck);
    if (iResult == SAVE_ERROR)
        m_bCheckSaveDevice = true;
    return iResult;
}

int ZHM3SavePS2::SaveGame(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    char szSlotName[OBM_SAVE_SLOT_NAME_MAX];
    SDL_strlcpy(szSlotName, s_szNextSlotName, sizeof(szSlotName));
    s_szNextSlotName[0] = 0;
    SaveProgress_Init(1, false, 1.0f);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    sProfileHeader *pProfileHeader = pLevelLinking->GetProfileHeader();
    const int iGameSlot = GetSaveGameSlot();
    if (iGameSlot < 0 || iGameSlot >= OBM_SAVE_SLOTS) {
        SaveProgress_End();
        return SAVE_ERROR;
    }

    ZMemOutputStream ControlStream;
    ZMemOutputStream DataStream;
    g_pEngineData->SaveGame(ControlStream, DataStream);
    if (ControlStream.Error() || DataStream.Error()) {
        SaveProgress_End();
        return SAVE_ERROR;
    }
    if (!SaveStreamsFitLoadBuffers(ControlStream.Size(), DataStream.Size())) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "save: refusing a save of %llu control and %llu data bytes; the game loads at most %d and %d",
            static_cast<unsigned long long>(ControlStream.Size()), static_cast<unsigned long long>(DataStream.Size()), SAVE_STREAM_CONTROL_SIZE,
            SAVE_STREAM_DATA_SIZE);
        SaveProgress_End();
        return SAVE_ERROR;
    }
    if (!SaveStreamSizesReadable("save", ControlStream.Size(), DataStream.Size())) {
        SaveProgress_End();
        return SAVE_ERROR;
    }

    char *pszCtrlB64 = CompressToBase64(ControlStream.Data(), ControlStream.Size());
    char *pszDataB64 = CompressToBase64(DataStream.Data(), DataStream.Size());
    if (!pszCtrlB64 || !pszDataB64) {
        SDL_free(pszCtrlB64);
        SDL_free(pszDataB64);
        SaveProgress_End();
        return SAVE_ERROR;
    }

    sProfileHeader Snapshot;
    const sProfileHeader *pToWrite = ResolveProfileToWrite(pProfileHeader, EPROFILE_GLOBALCOM, &Snapshot);

    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pProfileHeader, szPath, sizeof(szPath));
    char szProfilePath[USER_FILE_MAX_PATH];
    ProfileFilePath(pProfileHeader->lSaveID, pToWrite->sProfileName, szProfilePath, sizeof(szProfilePath));
    const bool bSamePath = SDL_strcmp(szPath, szProfilePath) == 0;

    bool bRecoveredFromBackup = false;
    SModJson *pDoc = LoadOrCreateProfileDoc(szPath, &bRecoveredFromBackup);
    if (!pDoc) {
        SDL_free(pszCtrlB64);
        SDL_free(pszDataB64);
        SaveProgress_End();
        return SAVE_ERROR;
    }

    const int32 lLevelNum = pLevelLinking->GetCurrentLevelNum();
    const uint64 lFileTime = g_pSysFile ? g_pSysFile->GetCurrentFileTime() : 0;
    const char *pszLevelName = pLevelLinking->GetCurrentLevelName();

    SModJson *pSlot = ModJsonNewObject();
    ModJsonObjectSet(pSlot, "slot", ModJsonNewNumber(iGameSlot));
    ModJsonObjectSet(pSlot, "level", ModJsonNewNumber(lLevelNum));
    ModJsonObjectSet(pSlot, "level_name", ModJsonNewString(pszLevelName ? pszLevelName : ""));
    ModJsonObjectSet(pSlot, "file_time", JsonNewU64Dec(lFileTime));
    ModJsonObjectSet(pSlot, "campaign_key", ModJsonNewString(s_szCampaignKey));
    ModJsonObjectSet(pSlot, "profile_crc", ModJsonNewNumber(static_cast<double>(m_iProfileCRC)));
    ModJsonObjectSet(pSlot, "profile_file_time", JsonNewU64Dec(m_iProfileFileTime));
    ModJsonObjectSet(pSlot, "control_size", ModJsonNewNumber(static_cast<double>(ControlStream.Size())));
    ModJsonObjectSet(pSlot, "data_size", ModJsonNewNumber(static_cast<double>(DataStream.Size())));
    ModJsonObjectSet(pSlot, "control_zlib_b64", ModJsonNewString(pszCtrlB64));
    ModJsonObjectSet(pSlot, "data_zlib_b64", ModJsonNewString(pszDataB64));
    if (szSlotName[0])
        ModJsonObjectSet(pSlot, "name", ModJsonNewString(szSlotName));
    WriteModData(pSlot);
    SDL_free(pszCtrlB64);
    SDL_free(pszDataB64);

    if (bSamePath) {
        WriteProfileHeaderFields(pDoc, *pToWrite);
        if (!ModJsonGet(pDoc, "quicksave"))
            ModJsonObjectSet(pDoc, "quicksave", ModJsonNewNull());
    }

    SModJson *pSaves = ModJsonGetMut(pDoc, "saves");
    if (!pSaves || pSaves->eType != MOD_JSON_ARRAY) {
        pSaves = ModJsonNewArray();
        ModJsonObjectSet(pDoc, "saves", pSaves);
    }
    while (pSaves->lCount < static_cast<uint32>(OBM_SAVE_SLOTS))
        ModJsonArrayPush(pSaves, ModJsonNewNull());
    ModJsonFree(pSaves->ppItems[iGameSlot]);
    pSaves->ppItems[iGameSlot] = pSlot;

    const bool bWritten = WriteJsonAtomic(szPath, pDoc, !bRecoveredFromBackup);
    ModJsonFree(pDoc);
    if (!bWritten) {
        SaveProgress_End();
        return SAVE_ERROR;
    }
    PortModOnGameSaved(iGameSlot);

    SGameInfo GameInfo;
    GameInfo.iLevelNum = lLevelNum;
    GameInfo.iFileTime = lFileTime;
    GameInfo.bEmpty = false;
    GameInfo.iSaveSlot = iGameSlot;
    UpdateSaveInfo(GameInfo);

    if (bSamePath) {
        if (pProfileHeader->lSaveID < 0 || pProfileHeader->lSaveID >= OBM_MAX_PROFILES)
            pProfileHeader->lSaveID = GetProfileId();
        RegisterSlot(pProfileHeader->lSaveID, pToWrite->sProfileName, szPath);
        SProfileInfo ProfileInfo;
        ProfileInfo.iProfileId = pProfileHeader->lSaveID;
        ProfileInfo.sProfileName = pToWrite->sProfileName;
        ProfileInfo.bCorrupt = false;
        m_bMemoryCardChangedSinceLastSaved = false;
        m_bProfileOnMC = true;
        AddProfile(ProfileInfo);
        SaveProgress_End();
        return SUCCESS;
    }

    int lRet = SaveProfile(EPROFILE_GLOBALCOM);
    SaveProgress_End();
    return lRet;
}

int ZHM3SavePS2::LoadGame(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    const int iSlot = GetSaveGameSlot();
    if (iSlot < 0 || iSlot >= OBM_SAVE_SLOTS)
        return LOAD_ERROR;
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    ResolveProfilePathForHeader(pProfileHeader, s_szPendingLoadPath, sizeof(s_szPendingLoadPath));
    char szControlUri[64];
    char szDataUri[64];
    SDL_snprintf(szControlUri, sizeof(szControlUri), "%sslot:%d:control", URI_PREFIX, iSlot);
    SDL_snprintf(szDataUri, sizeof(szDataUri), "%sslot:%d:data", URI_PREFIX, iSlot);
    KeepSave();
    ZLoadGameInfoPS2 *pInfo = new (s_LoadGameInfoMem.Address()) ZLoadGameInfoPS2();
    pInfo->SetFilenames(szControlUri, szDataUri);
    g_pEngineData->LoadGame();
    return SUCCESS;
}

int ZHM3SavePS2::EnumerateGames(bool bCheck)
{
    if (bCheck)
        return GetStatus();
    ClearEnumeratedGames();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    sProfileHeader *pProfileHeader = pLevelLinking->GetProfileHeader();
    char szPath[USER_FILE_MAX_PATH];
    ResolveProfilePathForHeader(pProfileHeader, szPath, sizeof(szPath));
    SModJson *pDoc = LoadProfileDocWithBackup(szPath, 0);
    if (!pDoc)
        return SUCCESS;
    const SModJson *pSaves = ModJsonGet(pDoc, "saves");
    const bool bDisableFilter = g_pSysInterface->GetOption("DisableSaveGameFilter", 0);
    if (pSaves && pSaves->eType == MOD_JSON_ARRAY) {
        for (int32 i = 0; i < OBM_SAVE_SLOTS && static_cast<uint32>(i) < pSaves->lCount; i++) {
            const SModJson *pSlot = pSaves->ppItems[i];
            if (!SlotEntryValid(pSlot))
                continue;
            const int32 lLevel = JsonReadI32(pSlot, "level", -1);
            const uint64 lFileTime = JsonReadU64(pSlot, "file_time", 0);
            if ((lLevel == pLevelLinking->GetCurrentLevelNum() && SlotMatchesCampaign(pSlot, pDoc)) ||
                bDisableFilter) {
                SGameInfo GameInfo;
                GameInfo.iLevelNum = lLevel;
                GameInfo.iSaveSlot = i;
                GameInfo.iFileTime = lFileTime;
                GameInfo.bEmpty = false;
                UpdateSaveInfo(GameInfo);
            }
        }
    }
    ModJsonFree(pDoc);
    return SUCCESS;
}

// Private legacy helpers still declared in src/hitman3/gui/saveps2.h.
int ZHM3SavePS2::CreateDirAndIcons() { return SUCCESS; }
int ZHM3SavePS2::CreateEmptySaveGames() { return SUCCESS; }
int ZHM3SavePS2::ValidateSaveFolder(int) { return SUCCESS; }
void ZHM3SavePS2::MakeFileDir(int iProfileSaveId)
{
    SDL_snprintf(m_szFileDir, sizeof(m_szFileDir), "profile_%d", iProfileSaveId);
}
void ZHM3SavePS2::MakeTitleInfo(STitleInfoPS2 &sInfo)
{
    memset(&sInfo, 0, sizeof(sInfo));
    sInfo.szTitleName = m_szSaveGameInfo;
    sInfo.szProductCode = m_szProductCode;
    sInfo.szDirName = m_szFileDir;
}
zstring ZHM3SavePS2::CreateGameControlFileName(int, int iSlot)
{
    zstring s;
    s.format("%sslot:%d:control", URI_PREFIX, iSlot);
    return s;
}
zstring ZHM3SavePS2::CreateGameDataFileName(int, int iSlot)
{
    zstring s;
    s.format("%sslot:%d:data", URI_PREFIX, iSlot);
    return s;
}
zstring ZHM3SavePS2::CreateGameInfoFileName(int)
{
    zstring s;
    return s;
}
