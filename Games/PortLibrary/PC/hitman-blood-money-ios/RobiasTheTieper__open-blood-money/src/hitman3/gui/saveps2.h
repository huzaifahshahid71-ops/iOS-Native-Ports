#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVEPS2_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVEPS2_H

#include "openblood/engine_types.h"
#include "hitman3/gui/hm3savebase.h"
#include "engine/enginedata/load_game_info_base.h"
#include "engine/serializerlib/streambase.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "engine/system/_ps2/memorycard.h"

class ZSysFilePS2;
struct sProfileHeader;

class ZLoadGameInfoPS2 : public ZLoadGameInfoBase {
public:
    virtual ~ZLoadGameInfoPS2();

private:
    virtual IInputStream *CreateStream(const char *filename);
};

class ZHM3SavePS2 : public ZHM3SaveBase {
public:
    enum EProfile {
        EPROFILE_LEVELLINKING = 0,
        EPROFILE_GLOBALCOM = 1
    };

    ZHM3SavePS2();
    virtual bool SaveDeviceChangeSinceLastSave();
    virtual void ResetSaveDeviceChangeSinceLastSave();
    virtual bool ProfileOnSaveDevice();
    virtual void ResetProfileOnSaveDevice();
    virtual bool CheckSaveDevice();
    virtual void ForceCheckSaveDevice();
    virtual int DoSaveDeviceCheck();
    virtual int CreateNewProfile(bool bCheck);
    virtual int LoadProfile(bool bCheck);
    virtual int SaveProfile(bool bCheck);
    virtual int DeleteProfile(bool bCheck);
    virtual int EnumerateProfiles(bool bCheck);
    virtual int CreateNewSaveGame(bool bCheck);
    virtual int SaveGame(bool bCheck);
    virtual int LoadGame(bool bCheck);
    virtual int EnumerateGames(bool bCheck);
    virtual int Format(bool bCheck);
    virtual int MaxNumberOfSaveGames();
    virtual int BootCheck();
    virtual int GetSaveGameSize();
    virtual int GetStatus();
    virtual int GetMaxNumberOfProfiles();
    virtual int GetMissingSpace();

private:
    int DeleteProfile();
    int LoadProfile(sProfileHeader *pProfileHeader, bool validateSaveFolder);
    int CreateDirAndIcons();
    int CreateEmptySaveGames();
    int CountProfiles();
    int GetProfileId();
    int SaveProfile(EProfile eProfile);
    int ValidateSaveFolder(int iProfileSaveId);
    void MakeFileDir(int iProfileSaveId);
    // The PS2 startup unit reads the product code while parsing SYSTEM.CNF.
    friend void ReadPS2SystemFile();
    static void ReadProductCode(const char *pszSystem);
    void MakeTitleInfo(STitleInfoPS2 &sInfo);
    zstring CreateGameControlFileName(int iProfileSaveId, int iSlot);
    zstring CreateGameDataFileName(int iProfileSaveId, int iSlot);
    zstring CreateGameInfoFileName(int iProfileSaveId);

    STitleInfoPS2 m_sInfo; // 0x18
    char m_szFileDir[128]; // 0xe8
    ZSysFilePS2 *m_pSysfilePS2; // 0x168
    static bool m_bMemoryCardChangedSinceLastSaved;
    static bool m_bCheckSaveDevice;
    static bool m_bProfileOnMC;
    bool m_bSaveDeviceCheckFrontEnd; // 0x16c
    bool m_bProgressBarActive; // 0x16d
    int m_iFreeSpace; // 0x170
    int m_iMemoryCardState; // 0x174
    static uint32 m_iProfileCRC;
    static uint64 m_iProfileFileTime;
    static char m_szProductCode[32];
    char m_szSaveGameInfo[64]; // 0x178
};

typedef char check_stitleinfops2_size[(sizeof(void *) != 4 || (sizeof(STitleInfoPS2) == 0xd0)) ? 1 : -1];
typedef char check_zhm3saveps2_size[(sizeof(void *) != 4 || (sizeof(ZHM3SavePS2) == 0x1b8)) ? 1 : -1];

#endif
