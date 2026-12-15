#include "hitman3/gui/saveps2.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/gui/savegamefilestreamsps2.h"
#include "openblood/crt.h"
#include "engine/system/sysfile.h"

uint32 ZHM3SavePS2::m_iProfileCRC = 0;
bool ZHM3SavePS2::m_bProfileOnMC = false;
char ZHM3SavePS2::m_szProductCode[32];
bool ZHM3SavePS2::m_bCheckSaveDevice = true;
uint64 ZHM3SavePS2::m_iProfileFileTime = 0;

bool ZHM3SavePS2::m_bMemoryCardChangedSinceLastSaved = false;

extern void SaveProgress_Init(int lTotalBytes, bool bLoad, float advanceSpeed);
extern void SaveProgress_End();

struct SPS2GameInfo {
    int32 iLevelNum;
    uint32 iProfileCRC;
    uint64 iProfileFileTime;
    uint64 iFileTime;
};

class ZLoadGameInfoPS2;

template <class T>
class ZLoadGameInfoFactory {
public:
    static T *Create() {
        void *place = m_InstanceMemory;
        T *instance = 0;
        if (place) {
            instance = new (place) T();
        }
        return instance;
    }

private:
    static char m_InstanceMemory[516];
};

template <class T>
char ZLoadGameInfoFactory<T>::m_InstanceMemory[516];

inline ZMCCheckFileCRC::~ZMCCheckFileCRC() {}

inline ZMCOutputStreamPadCRC::~ZMCOutputStreamPadCRC() {}

inline void ZHM3SaveBase::ClearEnumeratedProfiles() {
    m_EnumeratedProfiles.clear();
}

extern "C" unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);
extern "C" int uncompress(unsigned char *dest, unsigned long *destLen, const unsigned char *source, unsigned long sourceLen);
extern unsigned int size_hm_icn_gz;
extern unsigned char hm_icn_gz[6880];

// The PS2 icon title block stores four components per vector; the fourth is
// the homogeneous w term. Directions lie in the XZ plane and colours are RGB.
inline void SetLightDirection(float *v, float x) {
    v[0] = x;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
}

inline void SetLightDirection(float *v, float x, float z) {
    v[0] = x;
    v[1] = 0;
    v[2] = z;
    v[3] = 0;
}

inline void SetLightColor(float *v, float r, float g, float b) {
    v[0] = r;
    v[1] = g;
    v[2] = b;
    v[3] = 0;
}

// 0x003b9cc8: ZHM3SavePS2::ReadProductCode (316 bytes)
void ZHM3SavePS2::ReadProductCode(const char *pszSystem) {
    const char *p;
    char *q;
    char result[20];

    memset(m_szProductCode, 0, sizeof(m_szProductCode));
    strcpy(m_szProductCode, "BESLES-53028");
    if (!pszSystem) {
        return;
    }
    p = strstr(pszSystem, "BOOT2");
    if (!p) {
        return;
    }
    p = strchr(p, '\\');
    if (!p) {
        return;
    }
    memset(result, 0, sizeof(result));
    p++;
    if (strncmp(p, "SLES", 4) == 0) {
        strcpy(result, "BESLES-");
    } else if (strncmp(p, "SLUS", 4) == 0) {
        strcpy(result, "BASLUS-");
    } else {
        return;
    }
    p += 5;
    q = result + strlen(result);
    while (*p != ';') {
        if (*p != '.') {
            *q++ = *p;
        }
        p++;
    }
    strcpy(m_szProductCode, result);
}

// 0x003b9e04: ZHM3SavePS2::ZHM3SavePS2 (204 bytes)
ZHM3SavePS2::ZHM3SavePS2() {
    m_bProgressBarActive = false;
    m_iFreeSpace = -1;
    m_bSaveDeviceCheckFrontEnd = g_pGameData->IsFrontEnd();
    MakeTitleInfo(m_sInfo);
    m_pSysfilePS2 = static_cast<ZSysFilePS2 *>(g_pSysFile);
    m_szFileDir[0] = 0;
    if (!IsKeepSave()) {
        m_iProfileCRC = static_cast<uint32>(crc32(0, reinterpret_cast<const unsigned char *>(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()), sizeof(sProfileHeader)));
        m_iProfileFileTime = static_cast<ZSysFilePS2 *>(g_pSysFile)->GetCurrentFileTime();
    }
}

// 0x003b9ed0: ZHM3SavePS2::ResetSaveDeviceChangeSinceLastSave (12 bytes)
void ZHM3SavePS2::ResetSaveDeviceChangeSinceLastSave() {
    m_bMemoryCardChangedSinceLastSaved = false;
}

// 0x003b9edc: ZHM3SavePS2::SaveDeviceChangeSinceLastSave (12 bytes)
bool ZHM3SavePS2::SaveDeviceChangeSinceLastSave() {
    return m_bMemoryCardChangedSinceLastSaved;
}

// 0x003b9ee8: ZHM3SavePS2::CheckSaveDevice (116 bytes)
bool ZHM3SavePS2::CheckSaveDevice() {
    return m_bSaveDeviceCheckFrontEnd || m_bCheckSaveDevice || (!m_bProfileOnMC && !g_pGameData->IsFrontEnd());
}

// 0x003b9f5c: ZHM3SavePS2::ProfileOnSaveDevice (12 bytes)
bool ZHM3SavePS2::ProfileOnSaveDevice() {
    return m_bProfileOnMC;
}

// 0x003b9f68: ZHM3SavePS2::ResetProfileOnSaveDevice (12 bytes)
void ZHM3SavePS2::ResetProfileOnSaveDevice() {
    m_bProfileOnMC = false;
}

// 0x003b9f74: ZHM3SavePS2::ForceCheckSaveDevice (16 bytes)
void ZHM3SavePS2::ForceCheckSaveDevice() {
    m_bCheckSaveDevice = true;
}

// 0x003b9f84: ZHM3SavePS2::BootCheck (256 bytes)
int ZHM3SavePS2::BootCheck() {
    int iStatus = GetStatus();
    if (iStatus == MEMCARD_AVAILABLE) {
        for (int i = 0; i < 3; i++) {
            MakeFileDir(i);
            zstring sFileName;
            sFileName.format("%s/", m_sInfo.szDirName);
            if (m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
                return SUCCESS;
            }
        }
        if (m_iFreeSpace >= GetSaveGameSize()) {
            return SUCCESS;
        }
        return INSUFFICIENT_SPACE;
    }
    return (iStatus != MEMCARD_UNFORMATTED) ? iStatus : SUCCESS;
}

// 0x003ba084: ZHM3SavePS2::CreateNewProfile (432 bytes)
int ZHM3SavePS2::CreateNewProfile(bool bCheck) {
    if (bCheck) {
        sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
        if (m_iMemoryCardState == MEMCARD_AVAILABLE || m_iMemoryCardState == SUCCESS) {
            const ENUMERATED_PROFILES *pEnumeratedProfiles = GetEnumeratedProfiles();
            for (int i = 0; i < pEnumeratedProfiles->size(); i++) {
                const SProfileInfo &ProfileInfo = (*pEnumeratedProfiles)[i];
                if (strcmp(ProfileInfo.sProfileName.c_str(), pProfileHeader->sProfileName) == 0) {
                    pProfileHeader->lSaveID = ProfileInfo.iProfileId;
                    return PROFILE_EXIST;
                }
            }
        }
        int iProfileId = GetProfileId();
        if (iProfileId == -1) {
            return NO_AVAILABLE_PROFILES;
        }
        if (m_iFreeSpace < GetSaveGameSize()) {
            return INSUFFICIENT_SPACE;
        }
        pProfileHeader->lSaveID = iProfileId;
        return m_iMemoryCardState;
    }
    ClearEnumeratedGames();
    SaveProgress_Init(0x204800, false, 0.05f);
    m_bProgressBarActive = true;
    int iResult = SaveProfile(false);
    if (iResult != SUCCESS) {
        SaveProgress_End();
        m_bProgressBarActive = false;
        return iResult;
    }
    int lVal = CreateEmptySaveGames();
    m_bProgressBarActive = false;
    SaveProgress_End();
    return lVal;
}

// 0x003ba234: ZHM3SavePS2::LoadProfile (116 bytes)
int ZHM3SavePS2::LoadProfile(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    int iResult = LoadProfile(GetHM3GameData()->GetLevelLinking()->GetProfileHeader(), false);
    if (iResult == SUCCESS) {
        m_bProfileOnMC = true;
        m_bMemoryCardChangedSinceLastSaved = false;
    }
    if (iResult == LOAD_ERROR) {
        m_bCheckSaveDevice = true;
    }
    return iResult;
}

// 0x003ba2a8: ZHM3SavePS2::SaveProfile (164 bytes)
int ZHM3SavePS2::SaveProfile(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    if (!m_bProgressBarActive) {
        SaveProgress_Init(0x8800, false, 0.15f);
    }
    int iStatus = SaveProfile(EPROFILE_LEVELLINKING);
    if (iStatus == SAVE_ERROR) {
        m_bCheckSaveDevice = true;
    }
    if (!m_bProgressBarActive) {
        SaveProgress_End();
    }
    return iStatus;
}

// 0x003ba34c: ZHM3SavePS2::DeleteProfile (56 bytes)
int ZHM3SavePS2::DeleteProfile(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    return DeleteProfile();
}

// 0x003ba384: ZHM3SavePS2::DeleteProfile (976 bytes)
int ZHM3SavePS2::DeleteProfile() {
    int iNumOfFiles = 0;
    zstring asFilesToDelete[14];
    int i;
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    MakeFileDir(pProfileHeader->lSaveID);
    for (i = 0; i < 3; i++) {
        MakeFileDir(pProfileHeader->lSaveID);
        {
            zstring sFileName;
            sFileName.format("%s/%s%i", m_sInfo.szDirName, "SaveGame", i);
            asFilesToDelete[iNumOfFiles++] = sFileName;
        }
        asFilesToDelete[iNumOfFiles++] = CreateGameControlFileName(pProfileHeader->lSaveID, i);
        asFilesToDelete[iNumOfFiles++] = CreateGameDataFileName(pProfileHeader->lSaveID, i);
    }
    asFilesToDelete[iNumOfFiles++] = CreateGameInfoFileName(pProfileHeader->lSaveID);
    asFilesToDelete[iNumOfFiles++].format("%s/%s", m_sInfo.szDirName, m_sInfo.szDirName);
    asFilesToDelete[iNumOfFiles++].format("%s/%s", m_sInfo.szDirName, "icon.sys");
    asFilesToDelete[iNumOfFiles++].format("%s/%s", m_sInfo.szDirName, m_sInfo.szIconList);
    asFilesToDelete[iNumOfFiles++].format("%s/", m_sInfo.szDirName);
    SaveProgress_Init(iNumOfFiles, false, 0.2f);
    sceMcSync(0, 0, 0);
    bool bDeleteError = false;
    for (i = 0; i < iNumOfFiles; i++) {
        ZMCOutputStream::m_lTotalWritten++;
        int iResult = 0;
        sceMcDelete(0, 0, asFilesToDelete[i].c_str());
        sceMcSync(0, 0, &iResult);
        bDeleteError = bDeleteError || (iResult != 0 && iResult != -4);
    }
    if (bDeleteError) {
        m_bCheckSaveDevice = true;
        SaveProgress_End();
        return DELETE_ERROR;
    }
    SProfileInfo ProfileInfo;
    ProfileInfo.sProfileName = pProfileHeader->sProfileName;
    RemoveProfile(ProfileInfo);
    SaveProgress_End();
    return SUCCESS;
}

// 0x003ba754: ZHM3SavePS2::CountProfiles (180 bytes)
int ZHM3SavePS2::CountProfiles() {
    int count = 0;
    for (int i = 0; i < 3; i++) {
        MakeFileDir(i);
        zstring sFileName;
        sFileName.format("%s/", m_sInfo.szDirName);
        if (m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
            count++;
        }
    }
    return count;
}

// 0x003ba808: ZHM3SavePS2::EnumerateProfiles (676 bytes)
int ZHM3SavePS2::EnumerateProfiles(bool bCheck) {
    int iStatus;
    int profileCount;

    if (bCheck) {
        iStatus = GetStatus();
        if (iStatus != MEMCARD_AVAILABLE) {
            return iStatus;
        }
        ClearEnumeratedProfiles();
        profileCount = CountProfiles();
        SaveProgress_Init(profileCount * 0x20A610, true, 0.2f);
        for (int i = 0; i < 3; i++) {
            sProfileHeader ProfileHeader;
            ProfileHeader.lSaveID = i;
            int iResult = LoadProfile(&ProfileHeader, true);
            if (iResult == SUCCESS) {
                SProfileInfo sProfileInfo;
                sProfileInfo.iProfileId = i;
                sProfileInfo.sProfileName = ProfileHeader.sProfileName;
                sProfileInfo.bCorrupt = false;
                AddProfile(sProfileInfo);
            }
            if (iResult == CORRUPTED_DATA) {
                SProfileInfo sProfileInfo;
                sProfileInfo.iProfileId = i;
                sProfileInfo.sProfileName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/MemoryCard", "CorruptedSaveGame");
                sProfileInfo.bCorrupt = true;
                AddProfile(sProfileInfo);
            }
            if (iResult == LOAD_ERROR) {
                SaveProgress_End();
                return LOAD_ERROR;
            }
        }
        SaveProgress_End();
        if (GetEnumeratedProfiles()->size() == 0) {
            iStatus = NO_SAVE_DATA_PRESENT;
            return iStatus;
        }
    }
    iStatus = SUCCESS;
    return iStatus;
}

// 0x003baaac: ZHM3SavePS2::CreateNewSaveGame (56 bytes)
int ZHM3SavePS2::CreateNewSaveGame(bool bCheck) {
    int iResult = SaveGame(bCheck);
    if (iResult == SAVE_ERROR) {
        m_bCheckSaveDevice = true;
    }
    return iResult;
}

// 0x003baae4: ZHM3SavePS2::SaveGame (1112 bytes)
int ZHM3SavePS2::SaveGame(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    SaveProgress_Init(0x0b2000, false, 0.05f);
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    MakeFileDir(pProfileHeader->lSaveID);
    zstring sFileName;
    zstring sFileNameControl;
    zstring sFileNameData;
    sFileNameControl.format("%s/%s%i.control", m_sInfo.szDirName, "SaveGame", GetSaveGameSlot());
    sFileNameData.format("%s/%s%i.data", m_sInfo.szDirName, "SaveGame", GetSaveGameSlot());
    {
        ZMCOutputStreamPadCRC OutStreamControl(0, 0, sFileNameControl.c_str());
        ZMCOutputStreamPadCRC OutStreamData(0, 0, sFileNameData.c_str());
        if (OutStreamControl.ErrorsExist() || OutStreamData.ErrorsExist()) {
            SaveProgress_End();
            return SAVE_ERROR;
        }
        g_pEngineData->SaveGame(OutStreamControl, OutStreamData);
        OutStreamControl.Pad(0x6400);
        OutStreamData.Pad(0x0a3000);
        if (OutStreamControl.ErrorsExist() || OutStreamData.ErrorsExist()) {
            SaveProgress_End();
            return SAVE_ERROR;
        }
    }
    zstring sGameInfoFileName = CreateGameInfoFileName(pProfileHeader->lSaveID);
    int iGameSlot = GetSaveGameSlot();
    SPS2GameInfo aPS2GameInfo[3];
    {
        ZMCInputStream InputStream(0, 0, sGameInfoFileName.c_str());
        int iLoadedBytes = InputStream.Read(aPS2GameInfo, sizeof(aPS2GameInfo));
        if (iLoadedBytes != sizeof(aPS2GameInfo)) {
            SaveProgress_End();
            return SAVE_ERROR;
        }
    }
    aPS2GameInfo[iGameSlot].iLevelNum = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum();
    aPS2GameInfo[iGameSlot].iFileTime = g_pSysFile->GetCurrentFileTime();
    aPS2GameInfo[iGameSlot].iProfileCRC = m_iProfileCRC;
    aPS2GameInfo[iGameSlot].iProfileFileTime = m_iProfileFileTime;
    {
        ZMCOutputStreamPadCRC OutStreamData(0, 0, sGameInfoFileName.c_str());
        OutStreamData.Write(aPS2GameInfo, sizeof(aPS2GameInfo));
        OutStreamData.Pad(MEMORY_CARD_BLOCK_BYTES);
        if (OutStreamData.ErrorsExist()) {
            SaveProgress_End();
            return SAVE_ERROR;
        }
    }
    SGameInfo GameInfo;
    GameInfo.iLevelNum = aPS2GameInfo[iGameSlot].iLevelNum;
    GameInfo.iFileTime = aPS2GameInfo[iGameSlot].iFileTime;
    GameInfo.bEmpty = false;
    GameInfo.iSaveSlot = iGameSlot;
    UpdateSaveInfo(GameInfo);
    int lRet = SaveProfile(EPROFILE_GLOBALCOM);
    SaveProgress_End();
    return lRet;
}

// 0x003baf3c: ZLoadGameInfoPS2::CreateStream (76 bytes)
IInputStream *ZLoadGameInfoPS2::CreateStream(const char *filename) {
    return new ZMCInputStream(0, 0, filename);
}

// 0x003baf88: ZHM3SavePS2::LoadGame (372 bytes)
int ZHM3SavePS2::LoadGame(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    MakeFileDir(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->lSaveID);
    zstring sFileNameControl;
    zstring sFileNameData;
    sFileNameControl.format("%s/%s%i.control", m_sInfo.szDirName, "SaveGame", GetSaveGameSlot());
    sFileNameData.format("%s/%s%i.data", m_sInfo.szDirName, "SaveGame", GetSaveGameSlot());
    KeepSave();
    const char *control_stream_filename = sFileNameControl.c_str();
    const char *data_stream_filename = sFileNameData.c_str();
    ZLoadGameInfoPS2 *instance = ZLoadGameInfoFactory<ZLoadGameInfoPS2>::Create();
    instance->SetFilenames(control_stream_filename, data_stream_filename);
    g_pEngineData->LoadGame();
    return SUCCESS;
}

// 0x003bb0fc: ZHM3SavePS2::EnumerateGames (476 bytes)
// The original success path falls through without a return value.
int ZHM3SavePS2::EnumerateGames(bool bCheck) {
    if (bCheck) {
        return GetStatus();
    }
    ClearEnumeratedGames();
    zstring sFileName = CreateGameInfoFileName(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->lSaveID);
    SPS2GameInfo aPS2GameInfo[3];
    {
        ZMCInputStream InputStream(0, 0, sFileName.c_str());
        int iLoadedBytes = InputStream.Read(aPS2GameInfo, sizeof(aPS2GameInfo));
        if (iLoadedBytes != sizeof(aPS2GameInfo)) {
            return LOAD_ERROR;
        }
    }
    bool bDisableSaveGameFilter = g_pSysInterface->GetOption("DisableSaveGameFilter", 0);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    for (int i = 0; i < 3; i++) {
        if ((aPS2GameInfo[i].iLevelNum == pLevelLinking->GetCurrentLevelNum()
                && aPS2GameInfo[i].iProfileCRC == m_iProfileCRC
                && aPS2GameInfo[i].iProfileFileTime == m_iProfileFileTime)
            || bDisableSaveGameFilter) {
            SGameInfo GameInfo;
            GameInfo.iLevelNum = aPS2GameInfo[i].iLevelNum;
            GameInfo.iSaveSlot = i;
            GameInfo.iFileTime = aPS2GameInfo[i].iFileTime;
            GameInfo.bEmpty = false;
            UpdateSaveInfo(GameInfo);
        }
    }
}

// 0x003bb2d8: ZHM3SavePS2::Format (112 bytes)
int ZHM3SavePS2::Format(bool bCheck) {
    if (bCheck) {
        if (GetStatus() == MEMCARD_UNFORMATTED) {
            return SUCCESS;
        }
    }
    int iResult = m_pSysfilePS2->Format(0, 0) ? SUCCESS : FORMAT_ERROR;
    return iResult;
}

// 0x003bb348: ZHM3SavePS2::GetSaveGameSize (8 bytes)
int ZHM3SavePS2::GetSaveGameSize() {
    return 2200;
}

// 0x003bb350: ZHM3SavePS2::GetStatus (252 bytes)
int ZHM3SavePS2::GetStatus() {
    int lRet;
    int lType;
    int lFormat;
    int lRuns = 2;
    bool bCheckAgain = false;

    sceMcSync(0, 0, 0);
    do {
        m_iFreeSpace = -1;
        sceMcGetInfo(0, 0, &lType, &m_iFreeSpace, &lFormat);
        bCheckAgain = false;
        sceMcSync(0, 0, &lRet);
        switch (lType) {
        case MEMORY_CARD_NONE:
            return MEMCARD_NONE;
        case MEMORY_CARD_PS2:
            if (lRet != 0) {
                m_bMemoryCardChangedSinceLastSaved = true;
                m_bCheckSaveDevice = true;
                bCheckAgain = true;
            }
            break;
        case MEMORY_CARD_PS1:
        case MEMORY_CARD_POCKET:
            return MEMCARD_NONE;
        }
    } while (bCheckAgain || (--lRuns != 0 && lFormat == 0));
    return lFormat == 0 ? MEMCARD_UNFORMATTED : MEMCARD_AVAILABLE;
}

// 0x003bb44c: ZHM3SavePS2::CreateDirAndIcons (332 bytes)
int ZHM3SavePS2::CreateDirAndIcons() {
    MakeFileDir(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->lSaveID);
    zstring sFileDir;
    sFileDir.format("/%s", m_sInfo.szDirName);
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileDir.c_str())) {
        if (!m_pSysfilePS2->MakeDir(0, 0, sFileDir.c_str())) {
            return SAVE_ERROR;
        }
    }
    unsigned long destLen = 0x20000;
    unsigned char *pUncompressed = static_cast<unsigned char *>(__builtin_alloca(destLen));
    int32 retval = uncompress(pUncompressed, &destLen, hm_icn_gz, size_hm_icn_gz);
    if (static_cast<uint32>(retval) >= 2) {
        return SAVE_ERROR;
    }
    void *pIcons[3];
    pIcons[0] = pUncompressed;
    pIcons[1] = 0;
    pIcons[2] = 0;
    int alSize[3];
    alSize[0] = destLen;
    alSize[1] = 0;
    alSize[2] = 0;
    if (!m_pSysfilePS2->CreateIconFiles(0, 0, &m_sInfo, pIcons, alSize)) {
        return SAVE_ERROR;
    }
    return SUCCESS;
}

// 0x003bb598: ZHM3SavePS2::SaveProfile (844 bytes)
int ZHM3SavePS2::SaveProfile(EProfile eProfile) {
    uint64 lTime = g_pSysFile->GetCurrentFileTime();
    SSystemTime sSysTime;
    g_pSysFile->FileTimeToSysTime(lTime, &sSysTime);
    g_pSysInterface->BeforeFormat()->SPrintF(m_szSaveGameInfo, "%s%d/%d %02d:%02d:%02d", "Blood Money", sSysTime.wMonth, sSysTime.wDay, sSysTime.wHour, sSysTime.wMinute, sSysTime.wSecond);
    int iResult = CreateDirAndIcons();
    if (iResult != SUCCESS) {
        return iResult;
    }
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    pProfileHeader->SaveOptions();
    MakeFileDir(pProfileHeader->lSaveID);
    sProfileHeader ProfileHeader;
    if (eProfile == EPROFILE_GLOBALCOM) {
        char tmp[65535];
        pProfileHeader = &ProfileHeader;
        int32 lBlockSize = g_pEngineData->GetGlobalCom()->GetVal("dataProfile", tmp);
        if (lBlockSize != 0) {
            memcpy(pProfileHeader, tmp, lBlockSize);
        }
    }
    zstring sFileName;
    sFileName.format("%s/%s", m_sInfo.szDirName, m_sInfo.szDirName);
    ZMCOutputStreamPadCRC OutStream(0, 0, sFileName.c_str());
    OutStream.Write(pProfileHeader, sizeof(sProfileHeader));
    OutStream.Pad(0x8800);
    if (OutStream.ErrorsExist()) {
        return SAVE_ERROR;
    }
    SProfileInfo ProfileInfo;
    ProfileInfo.iProfileId = pProfileHeader->lSaveID;
    ProfileInfo.sProfileName = pProfileHeader->sProfileName;
    ProfileInfo.bCorrupt = false;
    m_bMemoryCardChangedSinceLastSaved = false;
    m_bProfileOnMC = true;
    AddProfile(ProfileInfo);
    return SUCCESS;
}

// 0x003bb8e4: ZHM3SavePS2::CreateEmptySaveGames (604 bytes)
int ZHM3SavePS2::CreateEmptySaveGames() {
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    for (int i = 0; i < 3; i++) {
        ZMCOutputStreamPadCRC OutStreamControl(0, 0, CreateGameControlFileName(pProfileHeader->lSaveID, i).c_str());
        ZMCOutputStreamPadCRC OutStreamData(0, 0, CreateGameDataFileName(pProfileHeader->lSaveID, i).c_str());
        OutStreamControl.Pad(0x6400);
        OutStreamData.Pad(0xA3000);
        if (OutStreamControl.ErrorsExist() || OutStreamData.ErrorsExist()) {
            return SAVE_ERROR;
        }
    }
    SPS2GameInfo PS2GameInfo;
    PS2GameInfo.iLevelNum = -1;
    zstring sFileName = CreateGameInfoFileName(pProfileHeader->lSaveID);
    ZMCOutputStreamPadCRC OutStream(0, 0, sFileName.c_str());
    for (int i = 0; i < 3; i++) {
        OutStream.Write(&PS2GameInfo, sizeof(PS2GameInfo));
    }
    OutStream.Pad(MEMORY_CARD_BLOCK_BYTES);
    if (OutStream.ErrorsExist()) {
        return SAVE_ERROR;
    }
    return SUCCESS;
}

// 0x003bbb40: ZHM3SavePS2::LoadProfile (384 bytes)
int ZHM3SavePS2::LoadProfile(sProfileHeader *pProfileHeader, bool validateSaveFolder) {
    int iProfileId = pProfileHeader->lSaveID;

    MakeFileDir(iProfileId);
    zstring sFileName;
    sFileName.format("%s/", m_sInfo.szDirName);
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
        return MISSING_FILE;
    }
    if (validateSaveFolder) {
        int iResult = ValidateSaveFolder(pProfileHeader->lSaveID);
        if (iResult != SUCCESS) {
            return iResult;
        }
    }
    sFileName.format("%s/%s", m_sInfo.szDirName, m_sInfo.szDirName);
    int32 iProfileSize = sizeof(sProfileHeader);
    ZMCInputStream InputStream(0, 0, sFileName.c_str());
    int iLoadedBytes = InputStream.Read(pProfileHeader, iProfileSize);
    pProfileHeader->lSaveID = iProfileId;
    if (iLoadedBytes != iProfileSize || InputStream.ErrorsExist()) {
        return LOAD_ERROR;
    }
    return SUCCESS;
}

// 0x003bbcc0: ZHM3SavePS2::GetProfileId (188 bytes)
int ZHM3SavePS2::GetProfileId() {
    for (int i = 0; i < 3; i++) {
        MakeFileDir(i);
        zstring sFileName;
        sFileName.format("%s/%s", m_sInfo.szDirName, m_sInfo.szDirName);
        if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
            return i;
        }
    }
    return -1;
}

// 0x003bbd7c: ZHM3SavePS2::MakeTitleInfo (308 bytes)
void ZHM3SavePS2::MakeTitleInfo(STitleInfoPS2 &sInfo) {
    sInfo.szTitleName = m_szSaveGameInfo;
    sInfo.szProductCode = m_szProductCode;
    sInfo.szDirName = m_szFileDir;
    sInfo.iLineBreak = 11;
    sInfo.szIconList = "HM_Icon1.ICN";
    sInfo.szIconCopy = 0;
    sInfo.szIconDele = 0;

    SetLightDirection(sInfo.avLightDir[0], 1.0f);
    SetLightDirection(sInfo.avLightDir[1], -1.0f);
    SetLightDirection(sInfo.avLightDir[2], 1.0f, 1.0f);
    SetLightColor(sInfo.avLightCol[0], 0.2f, 0.2f, 0.2f);
    SetLightColor(sInfo.avLightCol[1], 0.2f, 0.2f, 0.2f);
    SetLightColor(sInfo.avLightCol[2], 0.2f, 0.2f, 0.2f);

    SetLightColor(sInfo.vAmbient, 0.25f, 0.25f, 0.25f);
    sInfo.lTransparency = 0x60;

    for (int i = 0; i < 4; i++) {
        sInfo.vBgColor[i][0] = 0x9f;
        sInfo.vBgColor[i][1] = 0x0f;
        sInfo.vBgColor[i][2] = 0x0f;
        sInfo.vBgColor[i][3] = 0xff;
    }
}

// 0x003bbeb0: ZHM3SavePS2::MakeFileDir (112 bytes)
void ZHM3SavePS2::MakeFileDir(int iProfileSaveId) {
    g_pSysInterface->BeforeFormat()->SPrintF(m_szFileDir, "%s%s%i", m_sInfo.szProductCode, "Hitman", iProfileSaveId);
}

// 0x003bbf20: ZHM3SavePS2::CreateGameControlFileName (148 bytes)
zstring ZHM3SavePS2::CreateGameControlFileName(int iProfileSaveId, int iSlot) {
    MakeFileDir(iProfileSaveId);
    zstring sFileName;
    sFileName.format("%s/%s%i.control", m_sInfo.szDirName, "SaveGame", iSlot);
    return sFileName;
}

// 0x003bbfb4: ZHM3SavePS2::CreateGameDataFileName (148 bytes)
zstring ZHM3SavePS2::CreateGameDataFileName(int iProfileSaveId, int iSlot) {
    MakeFileDir(iProfileSaveId);
    zstring sFileName;
    sFileName.format("%s/%s%i.data", m_sInfo.szDirName, "SaveGame", iSlot);
    return sFileName;
}

// 0x003bc048: ZHM3SavePS2::ValidateSaveFolder (1024 bytes)
int ZHM3SavePS2::ValidateSaveFolder(int iProfileSaveId) {
    MakeFileDir(iProfileSaveId);
    zstring sFileName;
    sFileName.format("%s/%s", m_sInfo.szDirName, m_sInfo.szDirName);
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
        return CORRUPTED_DATA;
    }
    {
        ZMCCheckFileCRC MCCheckFileCRC(0, 0, sFileName.c_str());
        switch (MCCheckFileCRC.IsValid()) {
        case ECRC_MISSMATCH:
            return CORRUPTED_DATA;
        case ELOAD_ERROR:
            return LOAD_ERROR;
        }
    }
    for (int i = 0; i < 3; i++) {
        sFileName = CreateGameControlFileName(iProfileSaveId, i);
        if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
            return CORRUPTED_DATA;
        }
        ZMCCheckFileCRC MCCheckFileCRC(0, 0, sFileName.c_str());
        switch (MCCheckFileCRC.IsValid()) {
        case ECRC_MISSMATCH:
            return CORRUPTED_DATA;
        case ELOAD_ERROR:
            return LOAD_ERROR;
        }
    }
    for (int i = 0; i < 3; i++) {
        sFileName = CreateGameDataFileName(iProfileSaveId, i);
        if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
            return CORRUPTED_DATA;
        }
        ZMCCheckFileCRC MCCheckFileCRC(0, 0, sFileName.c_str());
        switch (MCCheckFileCRC.IsValid()) {
        case ECRC_MISSMATCH:
            return CORRUPTED_DATA;
        case ELOAD_ERROR:
            return LOAD_ERROR;
        }
    }
    sFileName = CreateGameInfoFileName(iProfileSaveId);
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
        return CORRUPTED_DATA;
    }
    {
        ZMCCheckFileCRC MCCheckFileCRC(0, 0, sFileName.c_str());
        switch (MCCheckFileCRC.IsValid()) {
        case ECRC_MISSMATCH:
            return CORRUPTED_DATA;
        case ELOAD_ERROR:
            return LOAD_ERROR;
        }
    }
    sFileName.format("%s/%s", m_sInfo.szDirName, "icon.sys");
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
        return CORRUPTED_DATA;
    }
    sFileName.format("%s/%s", m_sInfo.szDirName, m_sInfo.szIconList);
    if (!m_pSysfilePS2->McFileExists(0, 0, sFileName.c_str())) {
        return CORRUPTED_DATA;
    }
    return SUCCESS;
}

// 0x003bc448: ZHM3SavePS2::DoSaveDeviceCheck (192 bytes)
int ZHM3SavePS2::DoSaveDeviceCheck() {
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

// 0x003bc508: ZHM3SavePS2::CreateGameInfoFileName (132 bytes)
zstring ZHM3SavePS2::CreateGameInfoFileName(int iProfileSaveId) {
    MakeFileDir(iProfileSaveId);
    zstring sFileName;
    sFileName.format("%s/%s", m_sInfo.szDirName, "SaveGameInfo");
    return sFileName;
}

// 0x0046b4ac: ZLoadGameInfoPS2::~ZLoadGameInfoPS2 (36 bytes)
ZLoadGameInfoPS2::~ZLoadGameInfoPS2() {}

// 0x0046b4d0: ZLoadGameInfoPS2::~ZLoadGameInfoPS2 (52 bytes)

// 0x0046b504: ZHM3SavePS2::MaxNumberOfSaveGames (8 bytes)
int ZHM3SavePS2::MaxNumberOfSaveGames() { return 3; }

// 0x0046b50c: ZHM3SavePS2::GetMaxNumberOfProfiles (8 bytes)
int ZHM3SavePS2::GetMaxNumberOfProfiles() { return 3; }

// 0x0046b514: ZHM3SavePS2::GetMissingSpace (8 bytes)
int ZHM3SavePS2::GetMissingSpace() { return 0; }

