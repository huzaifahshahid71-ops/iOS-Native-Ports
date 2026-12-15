#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/system/sysfile.h"
#include "engine/system/sysinterface.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/gui/_sdl/saveimportsdl.h"
#include "hitman3/gui/saveps2.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/rating.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <zlib.h>

ZEngineDataBase *g_pEngineData = 0;
ZGameData *g_pGameData = 0;
ZSysFile *g_pSysFile = 0;
ZSysInterface *g_pSysInterface = 0;

static int32 s_lStubLevelNum = 1;
static char s_szStubLevelName[64] = "M01";
static bool s_bStubSaveGameOk = true;
static int32 s_lStubLoadGameCalls = 0;
static int32 s_lStubSaveGameCalls = 0;
static char s_szStubSaveDir[USER_FILE_MAX_PATH] = "";
static size_t s_lStubExtraControlBytes = 0;
static CGlobalCom *s_pStubGlobalCom = 0;

static uint64 s_aStubEngineBuf[(sizeof(ZEngineDataBase) + 7) / 8];
static uint64 s_aStubGameBuf[(sizeof(ZHM3GameData) + 7) / 8];

static ZEngineDataBase *StubEngine() {
    return reinterpret_cast<ZEngineDataBase *>(s_aStubEngineBuf);
}

static ZHM3GameData *StubGame() {
    return reinterpret_cast<ZHM3GameData *>(s_aStubGameBuf);
}

const char *ZLevelLinking::s_asLevelname[13][8] = {
    { "M00", "", "", "", "", "", "", "" }, { "M01", "", "", "", "", "", "", "" }, { "M03", "", "", "", "", "", "", "" },
    { "M04", "", "", "", "", "", "", "" }, { "M05", "", "", "", "", "", "", "" }, { "M06", "", "", "", "", "", "", "" },
    { "M02", "", "", "", "", "", "", "" }, { "M08", "", "", "", "", "", "", "" }, { "M09", "", "", "", "", "", "", "" },
    { "M10", "", "", "", "", "", "", "" }, { "M11", "", "", "", "", "", "", "" }, { "M12", "", "", "", "", "", "", "" },
    { "M13", "", "", "", "", "", "", "" }
};

const char *ModManagerSaveFolder() {
    return s_szStubSaveDir;
}

void SaveProgress_Init(int, bool, float) {
}

void SaveProgress_End() {
}

static const char *s_pszStubModData = 0;
static char s_szStubModDataLoaded[64] = "";
static int32 s_lStubModDataLoadedSlot = -2;
static int32 s_lStubSavedSlot = -2;

char *PortModSaveDataText() {
    return s_pszStubModData ? SDL_strdup(s_pszStubModData) : 0;
}

void PortModOnGameLoading(int32 lSlot, const char *pText, size_t lSize) {
    s_lStubModDataLoadedSlot = lSlot;
    SDL_strlcpy(s_szStubModDataLoaded, "", sizeof(s_szStubModDataLoaded));
    if (pText && lSize < sizeof(s_szStubModDataLoaded))
        SDL_memcpy(s_szStubModDataLoaded, pText, lSize);
}

void PortModOnGameSaved(int32 lSlot) {
    s_lStubSavedSlot = lSlot;
}

static void SetZStringChars(char *&pStart, char *&pFinish, char *&pEnd, const char *psz) {
    if (pStart) {
        ::operator delete(pStart);
        pStart = 0;
        pFinish = 0;
        pEnd = 0;
    }
    const char *pszSrc = psz ? psz : "";
    const size_t lLen = SDL_strlen(pszSrc);
    pStart = static_cast<char *>(::operator new(lLen + 1));
    SDL_memcpy(pStart, pszSrc, lLen + 1);
    pFinish = pStart + lLen;
    pEnd = pStart + lLen + 1;
}

namespace std {
template <>
basic_string<char, string_char_traits<char>, allocator<char> >::basic_string() : _String_base<char, allocator<char> >() {
    SetZStringChars(m_pStart, m_pFinish, m_EndOfStorage.m_pData, "");
}

template <>
basic_string<char, string_char_traits<char>, allocator<char> >::basic_string(const basic_string &s)
    : _String_base<char, allocator<char> >() {
    SetZStringChars(m_pStart, m_pFinish, m_EndOfStorage.m_pData, s.m_pStart);
}

template <>
basic_string<char, string_char_traits<char>, allocator<char> >::basic_string(const char *s, const allocator<char> &)
    : _String_base<char, allocator<char> >() {
    SetZStringChars(m_pStart, m_pFinish, m_EndOfStorage.m_pData, s);
}
}

zstring::zstring() : zstring_Base() {
}

zstring::zstring(const zstring &rhs) : zstring_Base(rhs) {
}

zstring::zstring(const char *psz) : zstring_Base(psz) {
}

zstring &zstring::operator=(const zstring &Other) {
    if (this != &Other)
        SetZStringChars(m_pStart, m_pFinish, m_EndOfStorage.m_pData, Other.m_pStart);
    return *this;
}

void zstring::format(const char *pszFmt, ...) {
    char szBuf[256];
    va_list Args;
    va_start(Args, pszFmt);
    SDL_vsnprintf(szBuf, sizeof(szBuf), pszFmt, Args);
    va_end(Args);
    SetZStringChars(m_pStart, m_pFinish, m_EndOfStorage.m_pData, szBuf);
}

SProfileInfo::SProfileInfo() : sProfileName(""), iProfileId(0), bCorrupt(false) {
}

SGameInfo::SGameInfo() : iLevelNum(0), iSaveSlot(0), iFileTime(0), bEmpty(true) {
}

SGameInfo ZHM3SaveBase::s_aGameInfo[3];
int ZHM3SaveBase::s_iNumOfSaves = 0;
bool ZHM3SaveBase::s_bKeepSave = false;

ZHM3SaveBase::ZHM3SaveBase() : m_iSaveGameSlot(0), m_bKeepSave(false) {
}

void ZHM3SaveBase::SetSaveGameSlot(int iSlot) {
    m_iSaveGameSlot = iSlot;
}

int ZHM3SaveBase::GetSaveGameSlot() const {
    return m_iSaveGameSlot;
}

const ENUMERATED_PROFILES *ZHM3SaveBase::GetEnumeratedProfiles() const {
    return &m_EnumeratedProfiles;
}

const SGameInfo *ZHM3SaveBase::GetGameInfo(int iSlot) const {
    return (iSlot >= 0 && iSlot < 3) ? &s_aGameInfo[iSlot] : 0;
}

int ZHM3SaveBase::GetNumOfGameInfo() const {
    return 3;
}

const SProfileInfo *ZHM3SaveBase::GetProfileInfo(const char *pszName) {
    for (size_t i = 0; i < m_EnumeratedProfiles.size(); i++) {
        if (m_EnumeratedProfiles[i].sProfileName.c_str() && SDL_strcmp(m_EnumeratedProfiles[i].sProfileName.c_str(), pszName) == 0)
            return &m_EnumeratedProfiles[i];
    }
    return 0;
}

int ZHM3SaveBase::GetNumOfSaves() {
    return s_iNumOfSaves;
}

void ZHM3SaveBase::IncNumOfSaves() {
    s_iNumOfSaves++;
}

void ZHM3SaveBase::KeepSave() {
    s_bKeepSave = true;
    m_bKeepSave = true;
}

void ZHM3SaveBase::RenewKeepSave() {
    s_bKeepSave = false;
    m_bKeepSave = false;
}

void ZHM3SaveBase::ClearEnumeratedGames() {
    SDL_zero(s_aGameInfo);
}

void ZHM3SaveBase::AddProfile(const SProfileInfo &ProfileInfo) {
    m_EnumeratedProfiles.push_back(ProfileInfo);
}

void ZHM3SaveBase::RemoveProfile(const SProfileInfo &ProfileInfo) {
    for (size_t i = 0; i < m_EnumeratedProfiles.size(); i++) {
        if (m_EnumeratedProfiles[i].iProfileId == ProfileInfo.iProfileId) {
            m_EnumeratedProfiles.erase(m_EnumeratedProfiles.begin() + i);
            break;
        }
    }
}

void ZHM3SaveBase::UpdateSaveInfo(const SGameInfo &GameInfo) {
    if (GameInfo.iSaveSlot >= 0 && GameInfo.iSaveSlot < 3)
        s_aGameInfo[GameInfo.iSaveSlot] = GameInfo;
}

ZLoadGameInfoBase *ZLoadGameInfoBase::m_Instance = 0;

ZLoadGameInfoBase::ZLoadGameInfoBase() {
    m_Instance = this;
    m_ControlStreamFilename[0] = 0;
    m_DataStreamFilename[0] = 0;
}

ZLoadGameInfoBase::~ZLoadGameInfoBase() {
    if (m_Instance == this)
        m_Instance = 0;
}

void ZLoadGameInfoBase::SetFilenames(const char *pszControl, const char *pszData) {
    SDL_strlcpy(m_ControlStreamFilename, pszControl ? pszControl : "", sizeof(m_ControlStreamFilename));
    SDL_strlcpy(m_DataStreamFilename, pszData ? pszData : "", sizeof(m_DataStreamFilename));
}

ZMCInputStream::ZMCInputStream(int, int, const char *) : m_iFileDescriptor(-1), m_bErrors(true), m_iReadErrorCode(0) {
}

ZMCInputStream::~ZMCInputStream() {
}

size_t ZMCInputStream::Read(void *, const size_t) {
    return 0;
}

bool ZSysInterface::GetOption(const char *, char **) const {
    return false;
}

bool ModPackageNormalizePath(const char *pszIn, char *pszOut, size_t lOutSize) {
    if (!pszIn || !pszOut || lOutSize == 0)
        return false;
    SDL_strlcpy(pszOut, pszIn, lOutSize);
    return true;
}

void sProfileHeader::LoadOptions() {
}

void sProfileHeader::SaveOptions() {
}

void ZLevelLinking::Init(int, const char *, bool) {
}

void ZLevelLinking::WriteGlobals() {
}

int ZLevelLinking::GetCurrentLevelNum() {
    return s_lStubLevelNum;
}

const char *ZLevelLinking::GetCurrentLevelName() {
    return s_szStubLevelName;
}

CGlobalCom *ZEngineDataBase::GetGlobalCom() {
    return s_pStubGlobalCom;
}

bool ZEngineDataBase::LoadGame() {
    s_lStubLoadGameCalls++;
    return true;
}

bool ZEngineDataBase::SaveGame(IOutputStream &Control, IOutputStream &Data) {
    s_lStubSaveGameCalls++;
    static const char s_szCtrl[] = "CTRL_PAYLOAD_1234";
    static const char s_szData[] = "DATA_PAYLOAD_567890";
    Control.Write(s_szCtrl, static_cast<uint32>(SDL_strlen(s_szCtrl)));
    static const char s_aZeros[256] = { 0 };
    for (size_t lLeft = s_lStubExtraControlBytes; lLeft > 0;) {
        const size_t lChunk = lLeft < sizeof(s_aZeros) ? lLeft : sizeof(s_aZeros);
        Control.Write(s_aZeros, lChunk);
        lLeft -= lChunk;
    }
    Data.Write(s_szData, static_cast<uint32>(SDL_strlen(s_szData)));
    return s_bStubSaveGameOk;
}

static int32 s_lChecks = 0;
static int32 s_lFailures = 0;

#define CHECK(expr) \
    do { \
        s_lChecks++; \
        if (!(expr)) { \
            s_lFailures++; \
            SDL_Log("FAIL %s:%d: %s", __FILE__, __LINE__, #expr); \
        } \
    } while (0)

static char s_szScratch[USER_FILE_MAX_PATH];

static SDL_EnumerationResult SDLCALL RemoveChildFile(void *, const char *pszDir, const char *pszName) {
    char szFull[USER_FILE_MAX_PATH];
    SDL_snprintf(szFull, sizeof(szFull), "%s%s", pszDir, pszName);
    SDL_RemovePath(szFull);
    return SDL_ENUM_CONTINUE;
}

static void SubDir(const char *pszName, char *pszOut, size_t lSize) {
    SDL_snprintf(pszOut, lSize, "%s/%s", s_szScratch, pszName);
    SDL_EnumerateDirectory(pszOut, RemoveChildFile, 0);
    SDL_RemovePath(pszOut);
    SDL_CreateDirectory(pszOut);
}

static char *ReadTextFile(const char *pszPath) {
    size_t lSize = 0;
    void *pData = SDL_LoadFile(pszPath, &lSize);
    if (!pData)
        return 0;
    char *pszText = static_cast<char *>(SDL_malloc(lSize + 1));
    if (pszText) {
        SDL_memcpy(pszText, pData, lSize);
        pszText[lSize] = 0;
    }
    SDL_free(pData);
    return pszText;
}

static void TestTruncatedProfileAndBackup() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("profile_backup", szDir, sizeof(szDir));
    UserSetRoot(szDir);

    sProfileHeader H1;
    H1 = sProfileHeader();
    SDL_strlcpy(H1.sProfileName, "Agent47", sizeof(H1.sProfileName));
    H1.lDifficulty = 1;
    H1.aHeaders[1].lMoney = 12345;
    H1.aHeaders[1].lCurrentLevel = 3;
    CHECK(SaveProfileWriteHeader(&H1));

    sProfileHeader H2 = H1;
    H2.aHeaders[1].lMoney = 67890;
    H2.aHeaders[1].lCurrentLevel = 5;
    CHECK(SaveProfileWriteHeader(&H2));

    char szProfPath[USER_FILE_MAX_PATH];
    char szBakPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szProfPath, sizeof(szProfPath), "%s/Agent47.obmprofile.json", szDir);
    SDL_snprintf(szBakPath, sizeof(szBakPath), "%s/Agent47.obmprofile.json.bak", szDir);
    CHECK(SDL_GetPathInfo(szProfPath, 0));
    CHECK(SDL_GetPathInfo(szBakPath, 0));

    char *pszBakBefore = ReadTextFile(szBakPath);
    CHECK(pszBakBefore && SDL_strstr(pszBakBefore, "12345") != 0);

    const char *pszTruncated = "{ \"profile_name\": \"Agent47\", \"diff";
    CHECK(SDL_SaveFile(szProfPath, pszTruncated, SDL_strlen(pszTruncated)));

    sProfileHeader Loaded;
    Loaded = sProfileHeader();
    CHECK(SaveProfileLoadByName("Agent47", &Loaded));
    CHECK(Loaded.aHeaders[1].lMoney == 12345);
    CHECK(Loaded.aHeaders[1].lCurrentLevel == 3);

    sProfileHeader H3 = Loaded;
    H3.aHeaders[1].lMoney = 99999;
    CHECK(SaveProfileWriteHeader(&H3));

    char *pszBakAfter = ReadTextFile(szBakPath);
    CHECK(pszBakAfter && SDL_strstr(pszBakAfter, "12345") != 0);
    SDL_free(pszBakBefore);
    SDL_free(pszBakAfter);

    Loaded = sProfileHeader();
    CHECK(SaveProfileLoadByName("Agent47", &Loaded));
    CHECK(Loaded.aHeaders[1].lMoney == 99999);

    SDL_RemovePath(szBakPath);
    const char *pszBroken1 = "{ broken profile 1";
    CHECK(SDL_SaveFile(szProfPath, pszBroken1, SDL_strlen(pszBroken1)));

    sProfileHeader H4 = H1;
    H4.aHeaders[1].lMoney = 555;
    CHECK(SaveProfileWriteHeader(&H4));

    char szDamaged0[USER_FILE_MAX_PATH];
    SDL_snprintf(szDamaged0, sizeof(szDamaged0), "%s/Agent47.obmprofile.json.damaged", szDir);
    char *pszDam0 = ReadTextFile(szDamaged0);
    CHECK(pszDam0 && SDL_strcmp(pszDam0, pszBroken1) == 0);
    SDL_free(pszDam0);

    SDL_RemovePath(szBakPath);
    const char *pszBroken2 = "{ broken profile 2";
    CHECK(SDL_SaveFile(szProfPath, pszBroken2, SDL_strlen(pszBroken2)));
    CHECK(SaveProfileWriteHeader(&H4));

    char szDamaged1[USER_FILE_MAX_PATH];
    SDL_snprintf(szDamaged1, sizeof(szDamaged1), "%s/Agent47.obmprofile.json.damaged.1", szDir);
    char *pszDam0Again = ReadTextFile(szDamaged0);
    char *pszDam1 = ReadTextFile(szDamaged1);
    CHECK(pszDam0Again && SDL_strcmp(pszDam0Again, pszBroken1) == 0);
    CHECK(pszDam1 && SDL_strcmp(pszDam1, pszBroken2) == 0);
    SDL_free(pszDam0Again);
    SDL_free(pszDam1);
}

static void TestProfileClamping() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("profile_clamp", szDir, sizeof(szDir));
    UserSetRoot(szDir);

    const char *pszJson =
        "{\n"
        "  \"schema_version\": 1,\n"
        "  \"profile_name\": \"Clamped47\",\n"
        "  \"difficulty\": 99,\n"
        "  \"difficulties\": [\n"
        "    {\n"
        "      \"last_completed_level\": 50,\n"
        "      \"current_level\": 50,\n"
        "      \"num_stats\": 99,\n"
        "      \"num_suitcase_items\": 200,\n"
        "      \"num_available_items\": 500,\n"
        "      \"next_scene_name_type\": 99,\n"
        "      \"bought_intels\": [500, -500],\n"
        "      \"stats\": [\n"
        "        {\n"
        "          \"noise_rating\": 999,\n"
        "          \"violence_rating\": -5,\n"
        "          \"special_rating\": 999,\n"
        "          \"current_level\": 50,\n"
        "          \"preferred_weapon\": 9999,\n"
        "          \"target_killed_with\": [9999, -7]\n"
        "        }\n"
        "      ],\n"
        "      \"available_items\": [\n"
        "        { \"item_type\": 9999, \"in_suitcase\": true }\n"
        "      ]\n"
        "    },\n"
        "    {\n"
        "      \"last_completed_level\": -99,\n"
        "      \"current_level\": -10,\n"
        "      \"num_stats\": -5,\n"
        "      \"num_suitcase_items\": -1,\n"
        "      \"num_available_items\": -50\n"
        "    }\n"
        "  ]\n"
        "}\n";

    char szPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szPath, sizeof(szPath), "%s/Clamped47.obmprofile.json", szDir);
    CHECK(SDL_SaveFile(szPath, pszJson, SDL_strlen(pszJson)));

    sProfileHeader H;
    H = sProfileHeader();
    CHECK(SaveProfileLoadByName("Clamped47", &H));
    CHECK(H.lDifficulty == 3);
    CHECK(H.aHeaders[0].lLastCompletedLevel == 12);
    CHECK(H.aHeaders[0].lCurrentLevel == 12);
    CHECK(H.aHeaders[0].lNumStats == 13);
    CHECK(H.aHeaders[0].lNumSuitcaseItems == 64);
    CHECK(H.aHeaders[0].lNumAvailableItems == 64);
    CHECK(H.aHeaders[0].nextSceneNameType == 10);
    CHECK(H.aHeaders[0].lBoughtIntels[0] == 127);
    CHECK(H.aHeaders[0].lBoughtIntels[1] == -128);
    CHECK(H.aHeaders[0].aStats[0].eNoise == static_cast<uint32>(NUM_NOISE_RATINGS - 1));
    CHECK(H.aHeaders[0].aStats[0].eViolence == 0);
    CHECK(H.aHeaders[0].aStats[0].eSpecial == static_cast<uint32>(NUM_SPECIAL_RATINGS - 1));
    CHECK(H.aHeaders[0].aStats[0].lCurrentLevel == 12);
    CHECK(H.aHeaders[0].aStats[0].ePreferredWeapon == static_cast<EHM3ItemType>(eHM3NumItems - 1));
    CHECK(H.aHeaders[0].aStats[0].alTargetKilledWith[0] == static_cast<EHM3ItemType>(eHM3NumItems - 1));
    CHECK(H.aHeaders[0].aStats[0].alTargetKilledWith[1] == static_cast<EHM3ItemType>(0));
    CHECK(H.aHeaders[0].aAvailableItems[0].ItemType == static_cast<EHM3ItemType>(eHM3NumItems - 1));
    CHECK(H.aHeaders[1].lLastCompletedLevel == -1);
    CHECK(H.aHeaders[1].lCurrentLevel == 0);
    CHECK(H.aHeaders[1].lNumStats == 0);
    CHECK(H.aHeaders[1].lNumSuitcaseItems == 0);
    CHECK(H.aHeaders[1].lNumAvailableItems == 0);
    // Missing button_config must default every slot to {-1, -1}, not {0, 0}.
    for (int32 i = 0; i < 32; i++) {
        CHECK(H.aButtonConfigInfo[i].iDevice == -1);
        CHECK(H.aButtonConfigInfo[i].iControlid == -1);
    }

    // All-zero button_config from earlier buggy saves self-heals to {-1, -1}.
    char szAllZeroJson[4096];
    size_t lOff = static_cast<size_t>(SDL_snprintf(szAllZeroJson, sizeof(szAllZeroJson),
        "{\"schema_version\":1,\"profile_name\":\"AllZero47\",\"button_config\":["));
    for (int32 i = 0; i < 32; i++)
        lOff += static_cast<size_t>(SDL_snprintf(szAllZeroJson + lOff, sizeof(szAllZeroJson) - lOff,
            "%s{\"device\":0,\"control_id\":0}", i ? "," : ""));
    SDL_snprintf(szAllZeroJson + lOff, sizeof(szAllZeroJson) - lOff, "]}");
    char szZeroPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szZeroPath, sizeof(szZeroPath), "%s/AllZero47.obmprofile.json", szDir);
    CHECK(SDL_SaveFile(szZeroPath, szAllZeroJson, SDL_strlen(szAllZeroJson)));
    CHECK(SaveProfileLoadByName("AllZero47", &H));
    for (int32 i = 0; i < 32; i++) {
        CHECK(H.aButtonConfigInfo[i].iDevice == -1);
        CHECK(H.aButtonConfigInfo[i].iControlid == -1);
    }

    // Real custom button bindings are preserved while untouched slots stay {-1, -1}.
    const char *pszCustomBtn =
        "{\"schema_version\":1,\"profile_name\":\"CustomBtn47\",\"button_config\":["
        "{\"device\":-1,\"control_id\":-1},{\"device\":2,\"control_id\":20}]}";
    char szCustomPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szCustomPath, sizeof(szCustomPath), "%s/CustomBtn47.obmprofile.json", szDir);
    CHECK(SDL_SaveFile(szCustomPath, pszCustomBtn, SDL_strlen(pszCustomBtn)));
    CHECK(SaveProfileLoadByName("CustomBtn47", &H));
    CHECK(H.aButtonConfigInfo[0].iDevice == -1 && H.aButtonConfigInfo[0].iControlid == -1);
    CHECK(H.aButtonConfigInfo[1].iDevice == 2 && H.aButtonConfigInfo[1].iControlid == 20);
    CHECK(H.aButtonConfigInfo[2].iDevice == -1 && H.aButtonConfigInfo[2].iControlid == -1);
}

static bool StubVirtualFalse() {
    return false;
}

static void TestQuickLoadChecksAndCollisions() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("quickload_and_collision", szDir, sizeof(szDir));
    UserSetRoot(szDir);

    static void *s_apFakeVtable[64];
    for (size_t i = 0; i < SDL_arraysize(s_apFakeVtable); i++)
        s_apFakeVtable[i] = reinterpret_cast<void *>(&StubVirtualFalse);

    SDL_zeroa(s_aStubEngineBuf);
    SDL_zeroa(s_aStubGameBuf);
    s_aStubGameBuf[0] = reinterpret_cast<uintptr_t>(s_apFakeVtable);
    g_pEngineData = StubEngine();
    g_pGameData = StubGame();
    g_pSysFile = 0;

    sProfileHeader *pHeader = StubGame()->GetLevelLinking()->GetProfileHeader();
    *pHeader = sProfileHeader();
    SDL_strlcpy(pHeader->sProfileName, "A/B", sizeof(pHeader->sProfileName));
    pHeader->lDifficulty = 1;
    CHECK(SaveProfileWriteHeader(pHeader));

    ZHM3SavePS2 SaveObj;
    CHECK(SaveObj.EnumerateProfiles(true) == ZHM3SavePS2::SUCCESS);
    SDL_strlcpy(pHeader->sProfileName, "A:B", sizeof(pHeader->sProfileName));
    CHECK(SaveObj.CreateNewProfile(true) == ZHM3SavePS2::PROFILE_EXIST);
    SDL_strlcpy(pHeader->sProfileName, "A_B", sizeof(pHeader->sProfileName));
    CHECK(SaveObj.CreateNewProfile(true) == ZHM3SavePS2::PROFILE_EXIST);
    SDL_strlcpy(pHeader->sProfileName, "Other47", sizeof(pHeader->sProfileName));
    CHECK(SaveObj.CreateNewProfile(true) == ZHM3SavePS2::MEMCARD_AVAILABLE);

    SDL_strlcpy(pHeader->sProfileName, "Quick47", sizeof(pHeader->sProfileName));
    pHeader->aHeaders[1].lMoney = 100;
    CHECK(SaveProfileWriteHeader(pHeader));

    s_lStubLevelNum = 1;
    SDL_strlcpy(s_szStubLevelName, "M01", sizeof(s_szStubLevelName));
    ZHM3SavePS2 SaveSession;
    s_pszStubModData = "{\"mod.a\":\"[1,2]\"}";
    CHECK(SaveQuickSaveWrite("CTRL", 4, "DATA", 4, 1, "M01"));
    s_pszStubModData = 0;
    CHECK(s_lStubSavedSlot == -1);

    char szCtrlUri[128];
    char szDataUri[128];
    CHECK(SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));
    CHECK(SDL_strstr(szCtrlUri, "quicksave:control") != 0);
    CHECK(SDL_strstr(szDataUri, "quicksave:data") != 0);

    // Enumerating a different directory order and changing a binding must
    // leave the save accessible when the same profile is reopened.
    CHECK(SaveProfileLoadByName("Quick47", pHeader));
    pHeader->lSaveID = 3;
    pHeader->m_aiOptions[0]++;
    ZHM3SavePS2 Restarted;
    CHECK(Restarted.DoSaveDeviceCheck() == ZHM3SavePS2::SUCCESS);
    CHECK(SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));

    ZLoadGameInfoPS2 LoadInfo;
    LoadInfo.SetFilenames(szCtrlUri, szDataUri);
    IInputStream *pCtrlStream = ZLoadGameInfoBase::CreateControlStream();
    char szCtrlRead[8];
    SDL_zeroa(szCtrlRead);
    CHECK(pCtrlStream && pCtrlStream->Read(szCtrlRead, 4) == 4);
    CHECK(SDL_memcmp(szCtrlRead, "CTRL", 4) == 0);
    delete pCtrlStream;
    CHECK(s_lStubModDataLoadedSlot == -1);
    CHECK(SDL_strcmp(s_szStubModDataLoaded, "{\"mod.a\":\"[1,2]\"}") == 0);

    // Simulate a file from before campaign_key was recorded. Its original
    // campaign must survive both a restart and a later profile-header write.
    char path[USER_FILE_MAX_PATH];
    SDL_snprintf(path, sizeof(path), "%s/Quick47.obmprofile.json", szDir);
    size_t size = 0;
    char *doc = static_cast<char *>(SDL_LoadFile(path, &size));
    char *key = doc ? SDL_strstr(doc, "\"campaign_key\"") : 0;
    CHECK(key != 0);
    if (key) {
        SDL_memcpy(key + 1, "unused_field", 12);
        CHECK(SDL_SaveFile(path, doc, size));
    }
    SDL_free(doc);
    CHECK(SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));

    s_lStubLevelNum = 2;
    SDL_strlcpy(s_szStubLevelName, "M02", sizeof(s_szStubLevelName));
    CHECK(!SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));

    s_lStubLevelNum = 1;
    SDL_strlcpy(s_szStubLevelName, "M01", sizeof(s_szStubLevelName));
    pHeader->aHeaders[1].lMoney = 999;
    CHECK(SaveProfileWriteHeader(pHeader));
    ZHM3SavePS2 OtherSession;
    CHECK(!SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));

    g_pEngineData = 0;
    g_pGameData = 0;
    g_pSysFile = 0;
}

static int32 StubVirtualZero() {
    return 0;
}

// Points the engine globals at zeroed stand-ins whose virtual calls return 0,
// so ZHM3SavePS2::SaveGame finds no "dataProfile" snapshot in the global com.
static sProfileHeader *StartStubGame(const char *pszProfileName) {
    static void *s_apZeroVtable[64];
    static void *s_apGlobalCom[4];
    for (size_t i = 0; i < SDL_arraysize(s_apZeroVtable); i++)
        s_apZeroVtable[i] = reinterpret_cast<void *>(&StubVirtualZero);
    SDL_zeroa(s_aStubEngineBuf);
    SDL_zeroa(s_aStubGameBuf);
    s_aStubGameBuf[0] = reinterpret_cast<uintptr_t>(s_apZeroVtable);
    s_apGlobalCom[0] = s_apZeroVtable;
    s_pStubGlobalCom = reinterpret_cast<CGlobalCom *>(s_apGlobalCom);
    g_pEngineData = StubEngine();
    g_pGameData = StubGame();
    g_pSysFile = 0;
    s_lStubLevelNum = 1;
    SDL_strlcpy(s_szStubLevelName, "M01", sizeof(s_szStubLevelName));

    sProfileHeader *pHeader = StubGame()->GetLevelLinking()->GetProfileHeader();
    *pHeader = sProfileHeader();
    SDL_strlcpy(pHeader->sProfileName, pszProfileName, sizeof(pHeader->sProfileName));
    pHeader->lDifficulty = 1;
    pHeader->aHeaders[1].lMoney = 100;
    return pHeader;
}

static void StopStubGame() {
    g_pEngineData = 0;
    g_pGameData = 0;
    s_pStubGlobalCom = 0;
    s_lStubExtraControlBytes = 0;
}

// A save the reader would refuse must never replace the file: not one larger
// than the engine's load buffers, not an empty or over-long stream, and not a
// profile file over the 16 MB the reader accepts.
static void TestSaveSizeLimits() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("save_limits", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    sProfileHeader *pHeader = StartStubGame("Big47");
    CHECK(SaveProfileWriteHeader(pHeader));
    char szPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szPath, sizeof(szPath), "%s/Big47.obmprofile.json", szDir);

    ZHM3SavePS2 Session;
    CHECK(SaveQuickSaveWrite("CTRL", 4, "DATA", 4, 1, "M01"));
    // A control stream exactly as large as the load buffer still saves.
    s_lStubExtraControlBytes = 0x6400 - SDL_strlen("CTRL_PAYLOAD_1234");
    Session.SetSaveGameSlot(0);
    CHECK(Session.SaveGame(false) == ZHM3SavePS2::SUCCESS);
    char *pszBefore = ReadTextFile(szPath);
    CHECK(pszBefore && SDL_strstr(pszBefore, "control_zlib_b64") != 0);

    s_lStubExtraControlBytes++;
    Session.SetSaveGameSlot(1);
    CHECK(Session.SaveGame(false) == ZHM3SavePS2::SAVE_ERROR);
    s_lStubExtraControlBytes = 0;

    const size_t lMaxStream = 8 << 20;
    uint8 *pBig = static_cast<uint8 *>(SDL_calloc(2, lMaxStream));
    CHECK(pBig != 0);
    if (pBig) {
        CHECK(!SaveQuickSaveWrite("CTRL", 0, "DATA", 4, 1, "M01"));
        CHECK(!SaveQuickSaveWrite("CTRL", 4, pBig, 0, 1, "M01"));
        CHECK(!SaveQuickSaveWrite(pBig, lMaxStream + 1, "DATA", 4, 1, "M01"));
        CHECK(!SaveQuickSaveWrite("CTRL", 4, pBig, lMaxStream + 1, 1, "M01"));
        // Two incompressible 7 MB streams are each readable, but base64 makes
        // the profile file about 19 MB.
        uint32 lSeed = 47;
        for (size_t i = 0; i < 2 * lMaxStream; i++) {
            lSeed = lSeed * 1664525u + 1013904223u;
            pBig[i] = static_cast<uint8>(lSeed >> 24);
        }
        const size_t lStream = 7 << 20;
        CHECK(!SaveQuickSaveWrite(pBig, lStream, pBig + lMaxStream, lStream, 1, "M01"));
        SDL_free(pBig);
    }

    char *pszAfter = ReadTextFile(szPath);
    CHECK(pszBefore && pszAfter && SDL_strcmp(pszBefore, pszAfter) == 0);
    SDL_free(pszBefore);
    SDL_free(pszAfter);
    char szDamaged[USER_FILE_MAX_PATH];
    SDL_snprintf(szDamaged, sizeof(szDamaged), "%s.damaged", szPath);
    CHECK(!SDL_GetPathInfo(szDamaged, 0));

    char szCtrlUri[128];
    char szDataUri[128];
    CHECK(SaveQuickSaveLoad(szCtrlUri, sizeof(szCtrlUri), szDataUri, sizeof(szDataUri)));
    StopStubGame();
}

// Bar's profile renamed by hand to Foo.obmprofile.json: the saves go on being
// read from and written to Foo, not split into a new Bar.obmprofile.json.
static void TestRenamedProfileFile() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("renamed_profile", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    sProfileHeader *pHeader = StartStubGame("Bar");
    CHECK(SaveProfileWriteHeader(pHeader));
    char szBar[USER_FILE_MAX_PATH];
    char szFoo[USER_FILE_MAX_PATH];
    char szBaz[USER_FILE_MAX_PATH];
    SDL_snprintf(szBar, sizeof(szBar), "%s/Bar.obmprofile.json", szDir);
    SDL_snprintf(szFoo, sizeof(szFoo), "%s/Foo.obmprofile.json", szDir);
    SDL_snprintf(szBaz, sizeof(szBaz), "%s/Baz.obmprofile.json", szDir);
    CHECK(SDL_RenamePath(szBar, szFoo));

    // The front end lists the profiles and loads Bar from Foo.
    ZHM3SavePS2 Menu;
    CHECK(Menu.EnumerateProfiles(true) == ZHM3SavePS2::SUCCESS);
    *pHeader = sProfileHeader();
    pHeader->lSaveID = 0;
    CHECK(Menu.LoadProfile(false) == ZHM3SavePS2::SUCCESS);
    CHECK(SDL_strcmp(pHeader->sProfileName, "Bar") == 0);
    CHECK(pHeader->aHeaders[1].lMoney == 100);
    Menu.SetSaveGameSlot(0);
    CHECK(Menu.SaveGame(false) == ZHM3SavePS2::SUCCESS);
    CHECK(!SDL_GetPathInfo(szBar, 0));

    // The mission's save interface registers the active profile again.
    ZHM3SavePS2 Mission;
    Mission.SetSaveGameSlot(1);
    CHECK(Mission.SaveGame(false) == ZHM3SavePS2::SUCCESS);
    CHECK(!SDL_GetPathInfo(szBar, 0));
    SObmProfileSummary aProfiles[4];
    CHECK(SaveProfileList(aProfiles, 4) == 1);
    CHECK(SDL_strcmp(aProfiles[0].szName, "Bar") == 0 && aProfiles[0].lSaveSlotsUsed == 2);

    // Loading the slot reads the file it was written to.
    CHECK(Mission.LoadGame(false) == ZHM3SavePS2::SUCCESS);
    IInputStream *pCtrlStream = ZLoadGameInfoBase::CreateControlStream();
    char szCtrlRead[8];
    SDL_zeroa(szCtrlRead);
    CHECK(pCtrlStream && pCtrlStream->Read(szCtrlRead, 4) == 4);
    CHECK(SDL_memcmp(szCtrlRead, "CTRL", 4) == 0);
    delete pCtrlStream;
    ZLoadGameInfoBase::Destroy();

    // A new profile still gets a file of its own name.
    SDL_strlcpy(pHeader->sProfileName, "Baz", sizeof(pHeader->sProfileName));
    CHECK(Menu.CreateNewProfile(true) == ZHM3SavePS2::MEMCARD_AVAILABLE);
    CHECK(Menu.CreateNewProfile(false) == ZHM3SavePS2::SUCCESS);
    CHECK(SDL_GetPathInfo(szBaz, 0));
    CHECK(SaveProfileList(aProfiles, 4) == 2);
    StopStubGame();
}

static void TestAutoLoadProfile() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("auto_load_profile", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    sProfileHeader *pHeader = StartStubGame("Player");
    ZLevelLinking *pLevel = StubGame()->GetLevelLinking();
    CHECK(SaveProfileWriteHeader(pHeader));
    char szOriginal[USER_FILE_MAX_PATH], szCopy[USER_FILE_MAX_PATH], szBad[USER_FILE_MAX_PATH];
    SDL_snprintf(szOriginal, sizeof(szOriginal), "%s/Player.obmprofile.json", szDir);
    SDL_snprintf(szCopy, sizeof(szCopy), "%s/Second.obmprofile.json", szDir);
    SDL_snprintf(szBad, sizeof(szBad), "%s/Bad.obmprofile.json", szDir);
    CHECK(SDL_RenamePath(szOriginal, szCopy));
    // Same display name, different progress. The two new files change the slot order.
    pHeader->aHeaders[1].lMoney = 200;
    CHECK(SaveProfileWriteHeader(pHeader));
    CHECK(SDL_SaveFile(szBad, "{", 1));
    *pHeader = sProfileHeader();
    CHECK(!SaveProfileAutoLoad(pLevel, ""));
    CHECK(!SaveProfileAutoLoad(pLevel, "Bad.obmprofile.json"));
    CHECK(!SaveProfileAutoLoad(pLevel, "Missing.obmprofile.json"));
    CHECK(!SaveProfileAutoLoad(pLevel, szOriginal));
    CHECK(!pHeader->sProfileName[0]);
    CHECK(SaveProfileAutoLoad(pLevel, "Second.obmprofile.json"));
    CHECK(SDL_strcmp(pHeader->sProfileName, "Player") == 0);
    CHECK(pHeader->lSaveID == 2 && pHeader->GetHeader()->lMoney == 100);
    ZHM3SavePS2 Session;
    CHECK(SaveQuickSaveWrite("CTRL", 4, "DATA", 4, 1, "M01"));
    SObmProfileSummary aProfiles[4];
    CHECK(SaveProfileList(aProfiles, 4) == 3);
    CHECK(aProfiles[0].bCorrupt && !aProfiles[1].bHasQuickSave && aProfiles[2].bHasQuickSave);
    CHECK(SDL_RemovePath(szCopy));
    CHECK(!SaveProfileAutoLoad(pLevel, "Second.obmprofile.json"));
    // A standalone Quick Play save cannot supply a campaign profile.
    *pHeader = sProfileHeader();
    CHECK(SaveQuickSaveWrite("CTRL", 4, "DATA", 4, 1, "M01"));
    CHECK(SaveProfileList(aProfiles, 4) == 3 && aProfiles[2].bQuickSaveOnly);
    CHECK(!SaveProfileAutoLoad(pLevel, "quicksave.obmprofile.json"));
    CHECK(!pHeader->sProfileName[0]);
    StopStubGame();
}

static void TestDamagedConfigAndSchemaVersion() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("config_safety", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    UserSetConfigPath(0);

    char szCfg[USER_FILE_MAX_PATH];
    UserConfigPath(szCfg);
    const char *pszSyntaxErr = "{ \"schema_version\": 1, broken ";
    CHECK(SDL_SaveFile(szCfg, pszSyntaxErr, SDL_strlen(pszSyntaxErr)));

    CHECK(!SettingsLoad());
    CHECK(!SDL_GetPathInfo(szCfg, 0));

    char szDamaged[USER_FILE_MAX_PATH];
    SDL_snprintf(szDamaged, sizeof(szDamaged), "%s.damaged", szCfg);
    char *pszDam = ReadTextFile(szDamaged);
    CHECK(pszDam && SDL_strcmp(pszDam, pszSyntaxErr) == 0);
    SDL_free(pszDam);

    SSettingsSDL Defaults;
    SettingsDefaults(&Defaults);
    CHECK(Defaults.lLastMission == 1);
    CHECK(Defaults.fStickLookSensitivity == 2.0f);
    CHECK(Defaults.lRagdollLimit == RAGDOLL_LIMIT_ORIGINAL);
    CHECK(Settings().lWindowWidth == Defaults.lWindowWidth);
    CHECK(Settings().lBrightness == Defaults.lBrightness);

    const char *pszFutureCfg =
        "{\n"
        "  \"schema_version\": 99,\n"
        "  \"display\": { \"brightness\": 77, \"vsync\": false },\n"
        "  \"future_key\": \"keep_me\"\n"
        "}\n";
    CHECK(SDL_SaveFile(szCfg, pszFutureCfg, SDL_strlen(pszFutureCfg)));
    CHECK(SettingsLoad());
    CHECK(Settings().lBrightness == 77);
    CHECK(!Settings().bVSync);
    CHECK(!SettingsSave());
    char *pszAfterSave = ReadTextFile(szCfg);
    CHECK(pszAfterSave && SDL_strcmp(pszAfterSave, pszFutureCfg) == 0);
    SDL_free(pszAfterSave);

    const char *pszFutureProfile =
        "{\n"
        "  \"schema_version\": 99,\n"
        "  \"profile_name\": \"Future47\",\n"
        "  \"difficulty\": 2,\n"
        "  \"future_field\": true\n"
        "}\n";
    char szProf[USER_FILE_MAX_PATH];
    SDL_snprintf(szProf, sizeof(szProf), "%s/Future47.obmprofile.json", szDir);
    CHECK(SDL_SaveFile(szProf, pszFutureProfile, SDL_strlen(pszFutureProfile)));

    sProfileHeader H;
    H = sProfileHeader();
    CHECK(SaveProfileLoadByName("Future47", &H));
    CHECK(H.lDifficulty == 2);
    H.lDifficulty = 0;
    CHECK(!SaveProfileWriteHeader(&H));
    char *pszProfAfter = ReadTextFile(szProf);
    CHECK(pszProfAfter && SDL_strcmp(pszProfAfter, pszFutureProfile) == 0);
    SDL_free(pszProfAfter);
}

static void TestAllKeysRoundTripAndOneOffOverrides() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("config_roundtrip", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    UserSetConfigPath(0);

    const char *pszFull =
        "{\n"
        "  \"schema_version\": 1,\n"
        "  \"game\": {\n"
        "    \"version\": \"ps2\",\n"
        "    \"disc\": \"build/legacy.iso\",\n"
        "    \"pc_install\": \"build/pc\",\n"
        "    \"save_directory\": \"custom_saves\",\n"
        "    \"texture_pack\": \"build/tex\",\n"
        "    \"fast_loads\": false,\n"
        "    \"skip_intros\": true,\n"
        "    \"skip_level_intros\": true,\n"
        "    \"reverb\": \"room\",\n"
        "    \"allow_mod_networking\": true\n"
        "  },\n"
        "  \"audio\": {\n"
        "    \"effects_volume\": 85,\n"
        "    \"speech_volume\": 0,\n"
        "    \"music_volume\": 40,\n"
        "    \"ambience_volume\": 250,\n"
        "    \"movie_volume\": 55,\n"
        "    \"subtitles\": true\n"
        "  },\n"
        "  \"display\": {\n"
        "    \"window_mode\": \"borderless\",\n"
        "    \"window_width\": 1600,\n"
        "    \"window_height\": 900,\n"
        "    \"fullscreen_width\": 1920,\n"
        "    \"fullscreen_height\": 1080,\n"
        "    \"fullscreen_refresh\": 120,\n"
        "    \"vsync\": false,\n"
        "    \"aspect\": \"original\",\n"
        "    \"frame_rate\": 144,\n"
        "    \"brightness\": 115,\n"
        "    \"field_of_view\": 95,\n"
        "    \"hud_to_edges\": true,\n"
        "    \"ui_scale\": 175\n"
        "  },\n"
        "  \"graphics\": {\n"
        "    \"resolution_scale\": 3,\n"
        "    \"mipmaps\": false,\n"
        "    \"anti_aliasing\": \"fxaa\",\n"
        "    \"ambient_occlusion\": 65,\n"
        "    \"anisotropy\": 8,\n"
        "    \"draw_distance\": 3,\n"
        "    \"ragdoll_limit\": 40,\n"
        "    \"character_detail\": 2,\n"
        "    \"pixel_lighting\": true,\n"
        "    \"character_shadows\": false,\n"
        "    \"shadow_detail\": 2,\n"
        "    \"soft_shadows\": true,\n"
        "    \"hdr_bloom\": true\n"
        "  },\n"
        "  \"launcher\": {\n"
        "    \"mission\": 4,\n"
        "    \"difficulty\": 2,\n"
        "    \"loadout_slot\": 2\n"
        "  },\n"
        "  \"controls\": {\n"
        "    \"button_icons\": \"xbox\",\n"
        "    \"dead_zone\": 0.35,\n"
        "    \"invert_look_y\": true,\n"
        "    \"stick_look_sensitivity\": 3.5,\n"
        "    \"mouse_sensitivity\": 2.25,\n"
        "    \"invert_mouse_y\": true,\n"
        "    \"touch_controls\": \"on\",\n"
        "    \"touch_opacity\": 0.55,\n"
        "    \"touch_scale\": 1.2,\n"
        "    \"touch_look_sensitivity\": 1.75,\n"
        "    \"invert_touch_look_y\": true,\n"
        "    \"touch_floating_stick\": false,\n"
        "    \"touch_haptics\": false,\n"
        "    \"touch_left_handed\": true,\n"
        "    \"touch_stick_look\": true,\n"
        "    \"touch_layout\": [[0.25, -0.5, true], [9, -3], false],\n"
        "    \"touch_left_fire\": true\n"
        "  },\n"
        "  \"overrides\": {\n"
        "    \"pc_physics\": false,\n"
        "    \"menu_mouse\": false,\n"
        "    \"pc_mouse\": false,\n"
        "    \"weapon_hotkeys\": false,\n"
        "    \"pc_fixes\": false,\n"
        "    \"pc_shading\": false,\n"
        "    \"pc_layout\": \"0\",\n"
        "    \"pc_hud_size\": false,\n"
        "    \"pc_tuning\": false,\n"
        "    \"pc_scripts\": false,\n"
        "    \"pc_lighting\": \"off\",\n"
        "    \"self_shadows\": false,\n"
        "    \"pc_audio\": false,\n"
        "    \"pc_sound_effects\": false,\n"
        "    \"pc_loading_screens\": false,\n"
        "    \"pc_models\": false,\n"
        "    \"pc_text\": false,\n"
        "    \"pc_animations\": false\n"
        "  }\n"
        "}\n";

    char szCfg[USER_FILE_MAX_PATH];
    UserConfigPath(szCfg);
    CHECK(SDL_SaveFile(szCfg, pszFull, SDL_strlen(pszFull)));
    CHECK(SettingsLoad());
    const SSettingsSDL Loaded1 = Settings();
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    const SSettingsSDL Loaded2 = Settings();

    // Legacy "version": "ps2" and "disc" fields are ignored; the port always uses PC.
    CHECK(Loaded2.lVersion == GAME_VERSION_PC && Loaded2.lVersion == Loaded1.lVersion);
    CHECK(SDL_strcmp(Loaded2.szPcInstallPath, "build/pc") == 0);
    CHECK(SDL_strcmp(Loaded2.szSaveDirectory, "custom_saves") == 0);
    CHECK(SDL_strcmp(Loaded2.szTexturePackPath, "build/tex") == 0);
    CHECK(!Loaded2.bFastLoads);
    CHECK(Loaded2.bSkipIntros);
    CHECK(Loaded2.bSkipLevelIntros);
    CHECK(Loaded2.aKeys[INPUT_ACTION_QUICK_SAVE][0] == SDL_SCANCODE_UNKNOWN);
    CHECK(Loaded2.aKeys[INPUT_ACTION_QUICK_SAVE][1] == SDL_SCANCODE_UNKNOWN);
    CHECK(Loaded2.aGamepad[INPUT_ACTION_QUICK_SAVE] == GAMEPAD_BIND_NONE);
    CHECK(Loaded2.aKeys[INPUT_ACTION_QUICK_LOAD][0] == SDL_SCANCODE_UNKNOWN);
    CHECK(Loaded2.aKeys[INPUT_ACTION_QUICK_LOAD][1] == SDL_SCANCODE_UNKNOWN);
    CHECK(Loaded2.aGamepad[INPUT_ACTION_QUICK_LOAD] == GAMEPAD_BIND_NONE);
    // game.reverb from before the Audio tab still loads; it saves as audio.reverb.
    CHECK(Loaded2.lReverb == REVERB_ROOM);
    CHECK(Loaded2.lEffectsVolume == 85);
    CHECK(Loaded2.lSpeechVolume == 0);
    CHECK(Loaded2.lMusicVolume == 40);
    CHECK(Loaded2.lAmbienceVolume == AUDIO_VOLUME_MAX);
    CHECK(Loaded2.lMoviesVolume == 55);
    CHECK(Loaded2.bSubtitles);
    CHECK(Loaded2.bAllowModNetworking);
    CHECK(Loaded2.lWindowMode == WINDOW_MODE_BORDERLESS);
    CHECK(Loaded2.lWindowWidth == 1600);
    CHECK(Loaded2.lWindowHeight == 900);
    CHECK(Loaded2.lFullscreenWidth == 1920);
    CHECK(Loaded2.lFullscreenHeight == 1080);
    CHECK(SDL_fabsf(Loaded2.fFullscreenRefresh - 120.0f) < 0.01f);
    CHECK(!Loaded2.bVSync);
    CHECK(Loaded2.lAspect == ASPECT_ORIGINAL);
    CHECK(Loaded2.lFrameRate == 144);
    CHECK(Loaded2.lBrightness == 115);
    CHECK(Loaded2.lFieldOfView == 95);
    CHECK(Loaded2.bHudToEdges);
    CHECK(Loaded2.lUiScale == 175);
    CHECK(Loaded2.lRenderScale == 300);
    CHECK(SettingsParseRenderScale("1") == RENDER_SCALE_NATIVE);
    CHECK(SettingsParseRenderScale("0.75") == 75);
    CHECK(SettingsParseRenderScale("0.67") == 67);
    CHECK(SettingsParseRenderScale("75%") == 75);
    CHECK(SettingsParseRenderScale("0.1") == RENDER_SCALE_MIN);
    CHECK(SettingsParseRenderScale("9") == RENDER_SCALE_MAX);
    CHECK(SettingsParseRenderScale("") == RENDER_SCALE_NATIVE);
    CHECK(!Loaded2.bMipmaps);
    CHECK(Loaded2.lAntiAliasing == ANTI_ALIASING_FXAA);
    CHECK(Loaded2.lAmbientOcclusion == 65);
    CHECK(Loaded2.lAnisotropy == 8);
    CHECK(Loaded2.lDrawDistance == 3);
    CHECK(Loaded2.lRagdollLimit == RAGDOLL_LIMIT_MAX);
    CHECK(Loaded2.lCharacterDetail == 2);
    CHECK(Loaded2.bPixelLighting);
    CHECK(!Loaded2.bCharacterShadows);
    CHECK(Loaded2.lShadowDetail == 2);
    CHECK(Loaded2.bSoftShadows);
    CHECK(Loaded2.bHdrBloom);
    CHECK(Loaded2.lLastMission == 4);
    CHECK(Loaded2.lLastDifficulty == 2);
    CHECK(Loaded2.lLoadoutSlot == 1);
    CHECK(Loaded2.lButtonIcons == BUTTON_ICONS_XBOX);
    CHECK(SDL_fabsf(Loaded2.fDeadZone - 0.35f) < 0.01f);
    CHECK(Loaded2.bInvertLookY);
    CHECK(SDL_fabsf(Loaded2.fStickLookSensitivity - 3.5f) < 0.01f);
    CHECK(SDL_fabsf(Loaded2.fMouseSensitivity - 2.25f) < 0.01f);
    CHECK(Loaded2.bInvertMouseY);
    CHECK(Loaded2.lTouchControls == TOUCH_CONTROLS_ON);
    CHECK(SDL_fabsf(Loaded2.fTouchOpacity - 0.55f) < 0.01f);
    CHECK(SDL_fabsf(Loaded2.fTouchScale - 1.2f) < 0.01f);
    CHECK(SDL_fabsf(Loaded2.fTouchLookSensitivity - 1.75f) < 0.01f);
    CHECK(Loaded2.bInvertTouchLookY);
    CHECK(!Loaded2.bTouchFloatingStick);
    CHECK(!Loaded2.bTouchHaptics);
    CHECK(Loaded2.bTouchLeftFire);
    CHECK(Loaded2.bTouchLeftHanded && Loaded2.bTouchStickLook);
    CHECK(Loaded2.touchHidden[0] && !Loaded2.touchHidden[1] && !Loaded2.touchHidden[2]);
    CHECK(Loaded2.touchOffset[0][0] == 0.25f && Loaded2.touchOffset[0][1] == -0.5f);
    CHECK(Loaded2.touchOffset[1][0] == 1 && Loaded2.touchOffset[1][1] == -1);
    CHECK(Loaded2.touchOffset[2][0] == 0 && Loaded2.touchOffset[2][1] == 0);
    // A config with only touch_layout loads it as the Default preset.
    CHECK(Loaded1.lTouchPresetCount == 1 && Loaded1.lTouchPreset == 0);
    CHECK(SDL_strcmp(Loaded1.touchPresets[0].szName, "Default") == 0);
    CHECK(Loaded1.touchHidden[0] && Loaded1.touchOffset[0][0] == 0.25f && Loaded1.touchOffset[1][1] == -1);
    CHECK(Loaded1.touchButtonScale[0] == 1 && Loaded1.touchButtonOpacity[TOUCH_BTN_PAUSE] == 1);
    CHECK(Loaded2.lTouchPresetCount == 1 && Loaded2.lTouchPreset == 0);
    CHECK(SDL_memcmp(Loaded1.touchButtonScale, Loaded2.touchButtonScale, sizeof(Loaded1.touchButtonScale)) == 0);
    CHECK(SDL_memcmp(Loaded1.touchButtonOpacity, Loaded2.touchButtonOpacity, sizeof(Loaded1.touchButtonOpacity)) == 0);
    CHECK(!Loaded2.bPcPhysics);
    CHECK(!Loaded2.bMenuMouse);
    CHECK(!Loaded2.bPcMouse);
    CHECK(!Loaded2.bWeaponHotkeys);
    CHECK(!Loaded2.bPcFixes);
    CHECK(!Loaded2.bPcShading);
    CHECK(Loaded2.lPcLayout == PC_LAYOUT_OFF);
    CHECK(!Loaded2.bPcHudSize);
    CHECK(!Loaded2.bPcTuning);
    CHECK(!Loaded2.bPcScripts);
    CHECK(Loaded2.lPcLighting == PC_LIGHTING_OFF);
    CHECK(!Loaded2.bSelfShadows);
    CHECK(!Loaded2.bPcAudio);
    CHECK(!Loaded2.bPcSoundEffects);
    CHECK(!Loaded2.bPcLoadingScreens);
    CHECK(!Loaded2.bPcModels);
    CHECK(!Loaded2.bPcText);
    CHECK(!Loaded2.bPcAnimations);
    // A config from before the launcher's first-run choice counts as answered;
    // a new one has not answered it, and an unanswered one stays so when saved.
    CHECK(Loaded1.bDefaultsChosen && Loaded2.bDefaultsChosen);
    SSettingsSDL Fresh;
    SettingsDefaults(&Fresh);
    CHECK(!Fresh.bDefaultsChosen);
    CHECK(!Fresh.szAutoLoadProfile[0] && !Loaded2.szAutoLoadProfile[0]);
    CHECK(SettingsSetByPath("launcher.auto_load_profile", "My Profile.obmprofile.json", false));
    Settings().bDefaultsChosen = false;
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(!Settings().bDefaultsChosen);
    CHECK(SDL_strcmp(Settings().szAutoLoadProfile, "My Profile.obmprofile.json") == 0);
    CHECK(SettingsSetByPath("launcher.auto_load_profile", "", true));
    CHECK(!Settings().szAutoLoadProfile[0]);
    Settings().bDefaultsChosen = true;
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(SDL_strcmp(Settings().szAutoLoadProfile, "My Profile.obmprofile.json") == 0);
    // The launcher's theme: Automatic by default, kept when saved.
    CHECK(Fresh.lLauncherTheme == LAUNCHER_THEME_AUTO);
    Settings().lLauncherTheme = LAUNCHER_THEME_DARK;
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(Settings().lLauncherTheme == LAUNCHER_THEME_DARK);
    CHECK(SettingsSetByPath("launcher.theme", "light", true));
    CHECK(Settings().lLauncherTheme == LAUNCHER_THEME_LIGHT);
    Settings().lLauncherTheme = LAUNCHER_THEME_AUTO;
    CHECK(SettingsSave());
    CHECK(SettingsLoad());

    CHECK(SettingsSetByPath("display.brightness", "60", true));
    CHECK(SettingsSetByPath("display.vsync", "true", true));
    CHECK(Settings().lBrightness == 60);
    CHECK(Settings().bVSync);
    CHECK(SettingsSave());

    CHECK(SettingsLoad());
    CHECK(Settings().lBrightness == 115);
    CHECK(!Settings().bVSync);

    CHECK(SettingsSetByPath("display.brightness", "72", false));
    CHECK(!SettingsSetByPath("show_rating", "true", false));
    CHECK(!SettingsSetByPath("nonexistent_key", "1", false));
    CHECK(!SettingsSetByPath("key.cross", "F", false));
    CHECK(!SettingsSetByPath("key2.cross", "G", false));
    CHECK(!SettingsSetByPath("pad.cross", "south", false));
    CHECK(!SettingsSetByPath("loadout1", "1,0", false));
    CHECK(SettingsSetByPath("controls.keys.cross.0", "F", false));
    CHECK(SettingsSetByPath("controls.pad.cross", "b", false));
    // The modern keyboard and mouse layout: a pair, one slot, mouse and wheel names.
    CHECK(Settings().aKbmBinds[KBM_FIRE][0] == KBM_BIND_MOUSE_LEFT);
    CHECK(Settings().aKbmBinds[KBM_INVENTORY][1] == KBM_BIND_WHEEL_DOWN);
    CHECK(SettingsSetByPath("controls.modern_keys.fire", "Mouse X1, K", false));
    CHECK(SettingsSetByPath("controls.modern_keys.inventory.1", "Wheel Up", false));
    CHECK(SettingsSetByPath("controls.modern_keys.crouch", "none", false));
    CHECK(!SettingsSetByPath("controls.modern_keys.bogus", "E", false));
    CHECK(!SettingsSetByPath("controls.modern_keys.fire.2", "E", false));
    CHECK(SettingsSetByPath("launcher.loadouts.1", "1,0", false));
    CHECK(SettingsSetByPath("launcher.mission", "0", false));
    CHECK(SettingsSetByPath("game.skip_level_intros", "true", false));
    CHECK(SettingsSetByPath("audio.music_volume", "65", false));
    CHECK(SettingsSetByPath("audio.subtitles", "false", false));
    CHECK(SettingsSetByPath("game.reverb", "room", false));
    CHECK(SettingsSetByPath("mods.configs.openblood.rating.show", "true", false));
    CHECK(SettingsSetByPath("mods.configs.openblood.instinct._bindings.instinct.key", "F", false));
    CHECK(!SettingsSetByPath("mods.configs.openblood.instinct._bindings.instinct.bogus", "F", false));
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(Settings().lBrightness == 72);
    CHECK(Settings().lMusicVolume == 65);
    CHECK(!Settings().bSubtitles);
    CHECK(Settings().lReverb == REVERB_ROOM);
    CHECK(Settings().aKeys[6][0] == SDL_SCANCODE_F);
    CHECK(Settings().aGamepad[6] == SDL_GAMEPAD_BUTTON_EAST);
    CHECK(Settings().aKbmBinds[KBM_FIRE][0] == KBM_BIND_MOUSE_X1);
    CHECK(Settings().aKbmBinds[KBM_FIRE][1] == SDL_SCANCODE_K);
    CHECK(Settings().aKbmBinds[KBM_INVENTORY][0] == KBM_BIND_WHEEL_UP);
    CHECK(Settings().aKbmBinds[KBM_INVENTORY][1] == KBM_BIND_WHEEL_UP);
    CHECK(Settings().aKbmBinds[KBM_CROUCH][0] == KBM_BIND_NONE && Settings().aKbmBinds[KBM_CROUCH][1] == KBM_BIND_NONE);
    CHECK(Settings().aKbmBinds[KBM_INTERACT][0] == SDL_SCANCODE_E);
    SettingsDefaultBindings(&Settings());
    CHECK(Settings().aKbmBinds[KBM_CROUCH][0] == SDL_SCANCODE_LCTRL && Settings().aKbmBinds[KBM_FIRE][1] == KBM_BIND_NONE);
    CHECK(SDL_strcmp(Settings().aszLoadouts[0], "1,0") == 0);
    CHECK(Settings().lLastMission == 1);
    CHECK(Settings().bSkipLevelIntros);
    const SModJson *pMods = SettingsModsJson();
    const SModJson *pConfigs = pMods ? ModJsonGet(pMods, "configs") : 0;
    const SModJson *pRating = pConfigs ? ModJsonGet(pConfigs, "openblood.rating") : 0;
    CHECK(pRating && ModJsonBool(pRating, "show", false));
}

// Named touch layouts: add, switch, delete, and the obm.config.json round trip.
static void TestTouchPresets() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("touch_presets", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    UserSetConfigPath(0);
    SettingsResetAll();
    SSettingsSDL &S = Settings();
    CHECK(S.lTouchPresetCount == 1 && S.lTouchPreset == 0 && SDL_strcmp(S.touchPresets[0].szName, "Default") == 0);
    CHECK(S.touchButtonScale[TOUCH_BTN_FIRE] == 1 && S.touchButtonOpacity[TOUCH_BTN_FIRE] == 1);

    // Default: a bigger, fainter fire button.
    S.touchButtonScale[TOUCH_BTN_FIRE] = 1.5f;
    S.touchButtonOpacity[TOUCH_BTN_FIRE] = 0.4f;
    S.touchOffset[TOUCH_BTN_FIRE][0] = 0.125f;
    // Custom 1 starts as a copy, then hides drop and shrinks reload.
    CHECK(SettingsAddTouchPreset(&S));
    CHECK(S.lTouchPresetCount == 2 && S.lTouchPreset == 1 && SDL_strcmp(S.touchPresets[1].szName, "Custom 1") == 0);
    CHECK(S.touchButtonScale[TOUCH_BTN_FIRE] == 1.5f && S.touchOffset[TOUCH_BTN_FIRE][0] == 0.125f);
    S.touchHidden[TOUCH_BTN_DROP] = true;
    S.touchButtonScale[TOUCH_BTN_RELOAD] = 0.7f;
    S.touchOffset[TOUCH_BTN_RELOAD][1] = -0.005f;
    // Custom 2 is added and deleted again: Custom 1 is selected.
    CHECK(SettingsAddTouchPreset(&S));
    CHECK(S.lTouchPresetCount == 3 && SDL_strcmp(S.touchPresets[2].szName, "Custom 2") == 0);
    S.touchButtonOpacity[TOUCH_BTN_SNEAK] = 0.2f;
    SettingsDeleteTouchPreset(&S);
    CHECK(S.lTouchPresetCount == 2 && S.lTouchPreset == 1);
    CHECK(S.touchHidden[TOUCH_BTN_DROP] && S.touchButtonScale[TOUCH_BTN_RELOAD] == 0.7f && S.touchButtonOpacity[TOUCH_BTN_SNEAK] == 1);

    CHECK(SettingsSave());
    char *pszJson = SettingsSerializeJson(true);
    CHECK(pszJson && SDL_strstr(pszJson, "\"touch_presets\"") && SDL_strstr(pszJson, "\"touch_preset\": 1") && SDL_strstr(pszJson, "\"Custom 1\""));
    SDL_free(pszJson);
    CHECK(SettingsLoad());
    {
        const SSettingsSDL &L = Settings();
        CHECK(L.lTouchPresetCount == 2 && L.lTouchPreset == 1);
        CHECK(SDL_strcmp(L.touchPresets[0].szName, "Default") == 0 && SDL_strcmp(L.touchPresets[1].szName, "Custom 1") == 0);
        CHECK(L.touchHidden[TOUCH_BTN_DROP] && !L.touchHidden[TOUCH_BTN_RELOAD]);
        CHECK(L.touchButtonScale[TOUCH_BTN_RELOAD] == 0.7f && L.touchButtonScale[TOUCH_BTN_FIRE] == 1.5f);
        CHECK(L.touchButtonOpacity[TOUCH_BTN_FIRE] == 0.4f && L.touchButtonOpacity[TOUCH_BTN_SNEAK] == 1);
        CHECK(L.touchOffset[TOUCH_BTN_RELOAD][1] == -0.005f && L.touchOffset[TOUCH_BTN_FIRE][0] == 0.125f);
    }

    // Switching to Default brings back its layout; deleting Default resets it
    // instead and keeps the other presets.
    SettingsSelectTouchPreset(&S, 0);
    CHECK(S.lTouchPreset == 0 && !S.touchHidden[TOUCH_BTN_DROP] && S.touchButtonScale[TOUCH_BTN_RELOAD] == 1);
    CHECK(S.touchButtonScale[TOUCH_BTN_FIRE] == 1.5f);
    SettingsDeleteTouchPreset(&S);
    CHECK(S.lTouchPresetCount == 2 && S.lTouchPreset == 0 && S.touchButtonScale[TOUCH_BTN_FIRE] == 1);
    CHECK(S.touchOffset[TOUCH_BTN_FIRE][0] == 0 && SDL_strcmp(S.touchPresets[0].szName, "Default") == 0);
    SettingsSelectTouchPreset(&S, 5);
    CHECK(S.lTouchPreset == 1 && S.touchHidden[TOUCH_BTN_DROP]);

    // The reset on the controls page resets the active layout only.
    SettingsDefaultControls(&S);
    CHECK(S.lTouchPresetCount == 2 && S.lTouchPreset == 1 && !S.touchHidden[TOUCH_BTN_DROP]);

    // At most TOUCH_PRESET_MAX presets, named after the lowest free number.
    while (S.lTouchPresetCount < TOUCH_PRESET_MAX)
        CHECK(SettingsAddTouchPreset(&S));
    CHECK(!SettingsAddTouchPreset(&S));
    CHECK(SDL_strcmp(S.touchPresets[TOUCH_PRESET_MAX - 1].szName, "Custom 7") == 0);

    // Hand-written presets: bad entries are skipped, values clamped, the
    // index clamped, and the active preset wins over touch_layout.
    char szCfg[USER_FILE_MAX_PATH];
    UserConfigPath(szCfg);
    const char *pszConfig =
        "{\n"
        "  \"schema_version\": 1,\n"
        "  \"controls\": {\n"
        "    \"touch_layout\": [[0.5, 0.5, true]],\n"
        "    \"touch_presets\": [\n"
        "      { \"name\": \"Renamed\", \"layout\": [[0.1, 0.2, false, 3, 0.01]] },\n"
        "      7,\n"
        "      { \"layout\": [[0, 0], [0.25, 0, true, 0.5, 0.5, 9], [-0.3, 0.4, true, 1.2, 0.6]] },\n"
        "      { \"name\": \"Thumbs\", \"layout\": [[0, 0, true, 0.6, 0.3]] }\n"
        "    ],\n"
        "    \"touch_preset\": 9\n"
        "  }\n"
        "}\n";
    CHECK(SDL_SaveFile(szCfg, pszConfig, SDL_strlen(pszConfig)));
    CHECK(SettingsLoad());
    {
        const SSettingsSDL &L = Settings();
        CHECK(L.lTouchPresetCount == 3 && L.lTouchPreset == 2);
        CHECK(SDL_strcmp(L.touchPresets[0].szName, "Default") == 0);
        CHECK(SDL_strcmp(L.touchPresets[1].szName, "Custom 1") == 0 && SDL_strcmp(L.touchPresets[2].szName, "Thumbs") == 0);
        CHECK(L.touchPresets[0].scale[0] == TOUCH_BUTTON_SCALE_MAX && L.touchPresets[0].opacity[0] == TOUCH_BUTTON_OPACITY_MIN);
        CHECK(L.touchPresets[0].offset[0][0] == 0.1f && !L.touchPresets[0].hidden[0]);
        CHECK(L.touchPresets[1].offset[1][0] == 0 && !L.touchPresets[1].hidden[1] && L.touchPresets[1].scale[1] == 1);
        CHECK(L.touchPresets[1].hidden[2] && L.touchPresets[1].scale[2] == 1.2f && L.touchPresets[1].opacity[2] == 0.6f);
        CHECK(L.touchHidden[0] && L.touchButtonScale[0] == 0.6f && L.touchButtonOpacity[0] == 0.3f);
        CHECK(L.touchOffset[0][0] == 0 && L.touchOffset[0][1] == 0);
    }
}

// --set on the touch sticks and the touch preset lasts one run: a save keeps
// the config's own values, and a later launcher change is still saved.
static void TestTouchOneOffOverrides() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("touch_one_off", szDir, sizeof(szDir));
    UserSetRoot(szDir);
    UserSetConfigPath(0);
    SettingsResetAll();
    SSettingsSDL &S = Settings();
    S.touchButtonScale[TOUCH_BTN_FIRE] = 1.5f;
    CHECK(SettingsAddTouchPreset(&S));
    S.touchHidden[TOUCH_BTN_DROP] = true;
    SettingsSelectTouchPreset(&S, 0);
    CHECK(SettingsSave());
    CHECK(SettingsLoad());

    CHECK(SettingsSetByPath("controls.touch_look_stick", "0 0 10 1 1", true));
    CHECK(SettingsSetByPath("controls.touch_preset", "1", true));
    CHECK(Settings().touchSticks[TOUCH_STICK_LOOK].lSensitivity == 10 && Settings().touchSticks[TOUCH_STICK_LOOK].bInvertX);
    CHECK(Settings().lTouchPreset == 1 && Settings().touchHidden[TOUCH_BTN_DROP]);
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    {
        const SSettingsSDL &L = Settings();
        CHECK(L.touchSticks[TOUCH_STICK_LOOK].lInnerDeadzone == 10 && L.touchSticks[TOUCH_STICK_LOOK].lSensitivity == 5);
        CHECK(!L.touchSticks[TOUCH_STICK_LOOK].bInvertX && !L.touchSticks[TOUCH_STICK_LOOK].bInvertY);
        CHECK(L.lTouchPreset == 0 && !L.touchHidden[TOUCH_BTN_DROP] && L.touchButtonScale[TOUCH_BTN_FIRE] == 1.5f);
        CHECK(L.lTouchPresetCount == 2 && L.touchPresets[1].hidden[TOUCH_BTN_DROP]);
    }

    // Changed again after the override (the launcher), the stick is saved.
    CHECK(SettingsSetByPath("controls.touch_move_stick", "5 0 3 0 1", true));
    Settings().touchSticks[TOUCH_STICK_MOVE].lSensitivity = 7;
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(Settings().touchSticks[TOUCH_STICK_MOVE].lSensitivity == 7 && Settings().touchSticks[TOUCH_STICK_MOVE].bInvertY);
    CHECK(SettingsSetByPath("controls.touch_move_stick", "5 0 4 0 0", false));
    CHECK(SettingsSave());
    CHECK(SettingsLoad());
    CHECK(Settings().touchSticks[TOUCH_STICK_MOVE].lSensitivity == 4 && !Settings().touchSticks[TOUCH_STICK_MOVE].bInvertY);
}

// --- Importing the original game's saves (saveimportsdl.cpp) ---

enum {
    TEST_PS2_PROFILE_SIZE = 0x8800,
    TEST_PC_PROFILE_SIZE = 0x5e90,
    TEST_HEADER_SIZE = 0x16f0,
    TEST_MC_PAGE = 512,
    TEST_MC_RAW_PAGE = 528,
    TEST_MC_CLUSTER = 1024,
    TEST_MC_CLUSTERS = 64,
    TEST_MC_ALLOC = 8
};

static void PutLE32(uint8 *p, uint32 lValue) {
    p[0] = static_cast<uint8>(lValue);
    p[1] = static_cast<uint8>(lValue >> 8);
    p[2] = static_cast<uint8>(lValue >> 16);
    p[3] = static_cast<uint8>(lValue >> 24);
}

// A profile as the original game writes it: the name, difficulty 2 with its
// money, missions and one weapon at the game's offsets, and options the import
// leaves behind.
static void FillVanillaProfile(uint8 *p, const char *pszName, uint32 lMoney) {
    SDL_strlcpy(reinterpret_cast<char *>(p), pszName, 64);
    sHeader H;
    H = sHeader();
    H.lCompletedLevelsFlags = 0x7;
    H.lUnlockedLevelsFlags = 0xf;
    H.lCurrentLevel = 3;
    H.lMoney = lMoney;
    H.lNotoriety = 55;
    H.bIngameSave = true;
    H.lNumAvailableItems = 1;
    H.aAvailableItems[0].ItemType = static_cast<EHM3ItemType>(5);
    H.aAvailableItems[0].lNumAmmo = 30;
    H.aAvailableItems[0].lUpgradeMask = 3;
    H.aAvailableItems[0].bInSuitcase = true;
    SDL_memcpy(p + 0x40 + 2 * TEST_HEADER_SIZE, &H, sizeof(H));
    PutLE32(p + 0x5c04, 2);
    p[0x5c08] = 1;
    SDL_memset(p + 0x5d8c, 0x55, 0x80);
}

static uint8 *NewPs2ProfileFile(const char *pszName, uint32 lMoney) {
    uint8 *p = static_cast<uint8 *>(SDL_calloc(1, TEST_PS2_PROFILE_SIZE));
    FillVanillaProfile(p, pszName, lMoney);
    PutLE32(p + TEST_PS2_PROFILE_SIZE - 4, crc32(0, p, TEST_PS2_PROFILE_SIZE - 4));
    return p;
}

static void PutDirent(uint8 *p, uint32 lMode, uint32 lLength, uint32 lCluster, const char *pszName) {
    SDL_memset(p, 0, 512);
    p[0] = static_cast<uint8>(lMode);
    p[1] = static_cast<uint8>(lMode >> 8);
    PutLE32(p + 0x04, lLength);
    PutLE32(p + 0x10, lCluster);
    SDL_strlcpy(reinterpret_cast<char *>(p + 0x40), pszName, 32);
}

enum {
    TEST_DIR_MODE = 0x8427,
    TEST_FILE_MODE = 0x8417
};

static bool WriteBytes(const char *pszPath, const void *p, size_t lSize) {
    return SDL_SaveFile(pszPath, p, lSize);
}

static void ExpectImportedProfile(const char *pszName, uint32 lMoney) {
    sProfileHeader H;
    H = sProfileHeader();
    CHECK(SaveProfileLoadByName(pszName, &H));
    CHECK(SDL_strcmp(H.sProfileName, pszName) == 0);
    CHECK(H.lDifficulty == 2 && H.bTrainingCompleted);
    const sHeader &D = H.aHeaders[2];
    CHECK(D.lMoney == lMoney && D.lNotoriety == 55 && D.lCompletedLevelsFlags == 0x7 && D.lCurrentLevel == 3);
    CHECK(!D.bIngameSave);
    CHECK(D.lNumAvailableItems == 1 && D.aAvailableItems[0].ItemType == static_cast<EHM3ItemType>(5));
    CHECK(D.aAvailableItems[0].lNumAmmo == 30 && D.aAvailableItems[0].lUpgradeMask == 3 && D.aAvailableItems[0].bInSuitcase);
    CHECK(H.aButtonConfigInfo[0].iDevice == -1 && H.m_aiOptions[0] == 0);
}

static void TestImportVanillaSaves() {
    char szDir[USER_FILE_MAX_PATH];
    SubDir("import_saves", szDir, sizeof(szDir));
    char szSaves[USER_FILE_MAX_PATH];
    SubDir("import_saves/profiles", szSaves, sizeof(szSaves));
    UserSetRoot(szSaves);
    char szPath[USER_FILE_MAX_PATH];
    SSaveImportReport Report;

    // A PS2 profile file on its own.
    uint8 *pPs2 = NewPs2ProfileFile("Tester", 123456);
    SDL_snprintf(szPath, sizeof(szPath), "%s/BESLES-53028Hitman0", szDir);
    CHECK(WriteBytes(szPath, pPs2, TEST_PS2_PROFILE_SIZE));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lFound == 1 && Report.lImported == 1);
    ExpectImportedProfile("Tester", 123456);
    char szJson[USER_FILE_MAX_PATH];
    SDL_snprintf(szJson, sizeof(szJson), "%s/Tester.obmprofile.json", szSaves);
    char *pszText = ReadTextFile(szJson);
    CHECK(pszText && !SDL_strstr(pszText, "\"options\"") && !SDL_strstr(pszText, "\"button_config\""));
    SDL_free(pszText);

    // Again: a second profile beside the first.
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lImported == 1 && SDL_strstr(Report.szMessage, "Tester (2)") != 0);
    ExpectImportedProfile("Tester (2)", 123456);

    // A damaged one (its CRC) is no profile.
    char szDamaged[USER_FILE_MAX_PATH];
    SubDir("import_damaged", szDamaged, sizeof(szDamaged));
    SDL_snprintf(szPath, sizeof(szPath), "%s/BESLES-53028Hitman0", szDamaged);
    pPs2[0x100] ^= 1;
    CHECK(WriteBytes(szPath, pPs2, TEST_PS2_PROFILE_SIZE));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lFound == 0 && Report.lImported == 0);
    SDL_free(pPs2);

    // Any file in a PS2 save folder finds the profile beside it.
    char szFolder[USER_FILE_MAX_PATH];
    SubDir("import_saves/BESLES-53028Hitman1", szFolder, sizeof(szFolder));
    pPs2 = NewPs2ProfileFile("Folder", 2000);
    SDL_snprintf(szPath, sizeof(szPath), "%s/BESLES-53028Hitman1", szFolder);
    CHECK(WriteBytes(szPath, pPs2, TEST_PS2_PROFILE_SIZE));
    SDL_snprintf(szPath, sizeof(szPath), "%s/icon.sys", szFolder);
    CHECK(WriteBytes(szPath, "PS2D", 4));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lImported == 1);
    ExpectImportedProfile("Folder", 2000);

    // A .psu: the folder, "." and "..", icon.sys and the profile.
    const size_t lPsuSize = 5 * 512 + 1024 + TEST_PS2_PROFILE_SIZE;
    uint8 *pPsu = static_cast<uint8 *>(SDL_calloc(1, lPsuSize));
    PutDirent(pPsu, TEST_DIR_MODE, 4, 0, "BESLES-53028Hitman2");
    PutDirent(pPsu + 512, TEST_DIR_MODE, 0, 0, ".");
    PutDirent(pPsu + 1024, TEST_DIR_MODE, 0, 0, "..");
    PutDirent(pPsu + 1536, TEST_FILE_MODE, 4, 0, "icon.sys");
    SDL_memcpy(pPsu + 2048, "PS2D", 4);
    PutDirent(pPsu + 2048 + 1024, TEST_FILE_MODE, TEST_PS2_PROFILE_SIZE, 0, "BESLES-53028Hitman2");
    SDL_free(pPs2);
    pPs2 = NewPs2ProfileFile("Psu", 3000);
    SDL_memcpy(pPsu + 2048 + 1024 + 512, pPs2, TEST_PS2_PROFILE_SIZE);
    SDL_snprintf(szPath, sizeof(szPath), "%s/save.psu", szDir);
    CHECK(WriteBytes(szPath, pPsu, lPsuSize));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lImported == 1);
    ExpectImportedProfile("Psu", 3000);
    SDL_free(pPsu);

    // A PCSX2 memory card (pages with their ECC bytes): the root holds the save
    // folder, which holds icon.sys and the profile file.
    const size_t lCardSize = static_cast<size_t>(TEST_MC_CLUSTERS) * 2 * TEST_MC_RAW_PAGE;
    uint8 *pCard = static_cast<uint8 *>(SDL_calloc(1, lCardSize));
    uint8 aCluster[TEST_MC_CLUSTER];
    uint32 aFat[TEST_MC_CLUSTER / 4];
    SDL_zeroa(aFat);
    struct SPut {
        static void Cluster(uint8 *pImage, uint32 lAbsolute, const uint8 *pData) {
            for (uint32 k = 0; k < 2; k++)
                SDL_memcpy(pImage + (lAbsolute * 2 + k) * TEST_MC_RAW_PAGE, pData + k * TEST_MC_PAGE, TEST_MC_PAGE);
        }
    };
    // Chains (relative clusters): root 0-1, save folder 2-3, icon.sys 4, profile 5-38.
    const uint32 aFirst[] = { 0, 2, 4, 5 };
    const uint32 aCount[] = { 2, 2, 1, TEST_PS2_PROFILE_SIZE / TEST_MC_CLUSTER };
    for (uint32 c = 0; c < SDL_arraysize(aFirst); c++) {
        for (uint32 i = 0; i < aCount[c]; i++)
            aFat[aFirst[c] + i] = i + 1 < aCount[c] ? 0x80000000u | (aFirst[c] + i + 1) : 0xffffffffu;
    }
    SDL_zeroa(aCluster);
    SDL_memcpy(aCluster, "Sony PS2 Memory Card Format 1.2.0.0", 35);
    aCluster[0x28] = 0x00, aCluster[0x29] = 0x02;
    aCluster[0x2a] = 2;
    PutLE32(aCluster + 0x30, TEST_MC_CLUSTERS);
    PutLE32(aCluster + 0x34, TEST_MC_ALLOC);
    PutLE32(aCluster + 0x3c, 0);
    PutLE32(aCluster + 0x50, 1);
    SPut::Cluster(pCard, 0, aCluster);
    SDL_zeroa(aCluster);
    PutLE32(aCluster, 2);
    SPut::Cluster(pCard, 1, aCluster);
    for (uint32 i = 0; i < SDL_arraysize(aFat); i++)
        PutLE32(aCluster + 4 * i, aFat[i]);
    SPut::Cluster(pCard, 2, aCluster);
    uint8 aDir[2 * TEST_MC_CLUSTER];
    SDL_zeroa(aDir);
    PutDirent(aDir, TEST_DIR_MODE, 3, 0, ".");
    PutDirent(aDir + 512, TEST_DIR_MODE, 0, 0, "..");
    PutDirent(aDir + 1024, TEST_DIR_MODE, 4, 2, "BASLUS-21173Hitman0");
    SPut::Cluster(pCard, TEST_MC_ALLOC + 0, aDir);
    SPut::Cluster(pCard, TEST_MC_ALLOC + 1, aDir + TEST_MC_CLUSTER);
    SDL_zeroa(aDir);
    PutDirent(aDir, TEST_DIR_MODE, 4, 2, ".");
    PutDirent(aDir + 512, TEST_DIR_MODE, 0, 0, "..");
    PutDirent(aDir + 1024, TEST_FILE_MODE, 4, 4, "icon.sys");
    PutDirent(aDir + 1536, TEST_FILE_MODE, TEST_PS2_PROFILE_SIZE, 5, "BASLUS-21173Hitman0");
    SPut::Cluster(pCard, TEST_MC_ALLOC + 2, aDir);
    SPut::Cluster(pCard, TEST_MC_ALLOC + 3, aDir + TEST_MC_CLUSTER);
    SDL_free(pPs2);
    pPs2 = NewPs2ProfileFile("Card", 4000);
    for (uint32 i = 0; i < aCount[3]; i++)
        SPut::Cluster(pCard, TEST_MC_ALLOC + 5 + i, pPs2 + i * TEST_MC_CLUSTER);
    SDL_snprintf(szPath, sizeof(szPath), "%s/Mcd001.ps2", szDir);
    CHECK(WriteBytes(szPath, pCard, lCardSize));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lFound == 1 && Report.lImported == 1);
    ExpectImportedProfile("Card", 4000);
    SDL_free(pCard);
    SDL_free(pPs2);

    // The PC version's Profile.pro.
    uint8 *pPc = static_cast<uint8 *>(SDL_calloc(1, TEST_PC_PROFILE_SIZE));
    FillVanillaProfile(pPc, "PcAgent", 5000);
    SDL_snprintf(szPath, sizeof(szPath), "%s/Profile.pro", szDir);
    CHECK(WriteBytes(szPath, pPc, TEST_PC_PROFILE_SIZE));
    SDL_free(pPc);
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lImported == 1);
    ExpectImportedProfile("PcAgent", 5000);

    // Anything else.
    SDL_snprintf(szPath, sizeof(szPath), "%s/notes.txt", szDir);
    CHECK(WriteBytes(szPath, "not a save", 10));
    char szOther[USER_FILE_MAX_PATH];
    SubDir("import_other", szOther, sizeof(szOther));
    SDL_snprintf(szPath, sizeof(szPath), "%s/notes.txt", szOther);
    CHECK(WriteBytes(szPath, "not a save", 10));
    SaveImportVanilla(szPath, &Report);
    CHECK(Report.lFound == 0 && Report.lImported == 0 && SDL_strstr(Report.szMessage, "No Blood Money profile") != 0);
    SObmProfileSummary aProfiles[8];
    CHECK(SaveProfileList(aProfiles, 8) == 6);
}

int main(int argc, char **argv) {
    if (argc > 1 && argv[1][0])
        SDL_strlcpy(s_szScratch, argv[1], sizeof(s_szScratch));
    else
        SDL_strlcpy(s_szScratch, "build/save_settings_test", sizeof(s_szScratch));
    SDL_CreateDirectory(s_szScratch);

    TestTruncatedProfileAndBackup();
    TestProfileClamping();
    TestQuickLoadChecksAndCollisions();
    TestSaveSizeLimits();
    TestRenamedProfileFile();
    TestAutoLoadProfile();
    TestDamagedConfigAndSchemaVersion();
    TestAllKeysRoundTripAndOneOffOverrides();
    TestTouchPresets();
    TestTouchOneOffOverrides();
    TestImportVanillaSaves();

    SDL_Log("save_settings_test: %d checks, %d failures", s_lChecks, s_lFailures);
    return s_lFailures ? 1 : 0;
}
