#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_HM3SAVEBASE_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_HM3SAVEBASE_H

#include "openblood/engine_types.h"
#include "hitman3/gui/savestructs.h"
#include "common/zstl/zstlvector.h"

typedef std::vector<SProfileInfo, std::allocator<SProfileInfo> > ENUMERATED_PROFILES;

class IHM3SaveInterface {
public:
    enum EResult {
        SUCCESS = 0,
        LOAD_ERROR = 1,
        SAVE_ERROR = 2,
        PROFILE_EXIST = 3,
        NO_AVAILABLE_PROFILES = 4,
        NO_SAVE_DATA_PRESENT = 5,
        MEMCARD_AVAILABLE = 6,
        MEMCARD_UNFORMATTED = 7,
        MEMCARD_NONE = 8,
        MEMCARD_WRONG_TYPE = 9,
        CORRUPTED_DATA = 10,
        FORMAT_ERROR = 11,
        DELETE_ERROR = 12,
        MISSING_FILE = 13,
        INSUFFICIENT_SPACE = 14
    };

    virtual bool SaveDeviceChangeSinceLastSave() = 0;
    virtual bool ProfileOnSaveDevice() = 0;
    virtual void ResetProfileOnSaveDevice() = 0;
    virtual void ResetSaveDeviceChangeSinceLastSave() = 0;
    virtual bool CheckSaveDevice() = 0;
    virtual void ForceCheckSaveDevice() = 0;
    virtual int DoSaveDeviceCheck() = 0;
    virtual int GetNumOfSaves() = 0;
    virtual void IncNumOfSaves() = 0;
    virtual void KeepSave() = 0;
    virtual void RenewKeepSave() = 0;
    virtual int CreateNewProfile(bool) = 0;
    virtual int LoadProfile(bool) = 0;
    virtual int SaveProfile(bool) = 0;
    virtual int DeleteProfile(bool) = 0;
    virtual int EnumerateProfiles(bool) = 0;
    virtual int CreateNewSaveGame(bool) = 0;
    virtual int SaveGame(bool) = 0;
    virtual int LoadGame(bool) = 0;
    virtual int EnumerateGames(bool) = 0;
    virtual int Format(bool) = 0;
    virtual int MaxNumberOfSaveGames() = 0;
    virtual int BootCheck() = 0;
    virtual int GetSaveGameSize() = 0;
    virtual int GetMaxNumberOfProfiles() = 0;
    virtual int GetMissingSpace() = 0;
    virtual int GetStatus() = 0;
    virtual void SetSaveGameSlot(int iSaveGameSlot) = 0;
    virtual int GetSaveGameSlot() const = 0;
    virtual const ENUMERATED_PROFILES *GetEnumeratedProfiles() const = 0;
    virtual const SGameInfo *GetGameInfo(int iSlot) const = 0;
    virtual int GetNumOfGameInfo() const = 0;
    virtual const SProfileInfo *GetProfileInfo(const char *pszName) = 0;
};

class ZHM3SaveBase : public IHM3SaveInterface {
public:
    static const int NUM_OF_SAVE_GAME_SLOTS = 3;

    ZHM3SaveBase();
    virtual void SetSaveGameSlot(int iSaveGameSlot);
    virtual int GetSaveGameSlot() const;
    virtual const ENUMERATED_PROFILES *GetEnumeratedProfiles() const;
    virtual const SGameInfo *GetGameInfo(int iSlot) const;
    virtual int GetNumOfGameInfo() const;
    virtual const SProfileInfo *GetProfileInfo(const char *pszName);
    virtual int GetNumOfSaves();
    virtual void IncNumOfSaves();
    virtual void KeepSave();
    virtual void RenewKeepSave();

    bool IsKeepSave() const { return m_bKeepSave; }

protected:
    void ClearEnumeratedGames();
    inline void ClearEnumeratedProfiles();
    void AddProfile(const SProfileInfo &ProfileInfo);
    void RemoveProfile(const SProfileInfo &ProfileInfo);
    void UpdateSaveInfo(const SGameInfo &GameInfo);

private:
    int m_iSaveGameSlot; // 0x4
    ENUMERATED_PROFILES m_EnumeratedProfiles; // 0x8
    static SGameInfo s_aGameInfo[3];
    static int s_iNumOfSaves;
    static bool s_bKeepSave;
    bool m_bKeepSave; // 0x14
};

typedef char check_zhm3savebase_size[(sizeof(void *) != 4 || (sizeof(ZHM3SaveBase) == 0x18)) ? 1 : -1];

#endif
