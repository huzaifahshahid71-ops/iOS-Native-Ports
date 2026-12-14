#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVESDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVESDL_H

#include "openblood/engine_types.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/userfiles.h"

class ZLevelLinking;
struct sProfileHeader;

enum {
    OBM_MAX_PROFILES = 32,
    OBM_PROFILE_NAME_MAX = 64,
    OBM_SAVE_SLOT_NAME_MAX = 64
};

struct SObmSaveSlotInfo {
    bool bEmpty;
    bool bLoadable;
    int32 lLevel;
    uint64 lFileTime;
    char szLevelName[32];
    char szName[OBM_SAVE_SLOT_NAME_MAX];
};

struct SObmProfileSummary {
    char szName[OBM_PROFILE_NAME_MAX];
    char szFilePath[USER_FILE_MAX_PATH];
    int32 lDifficulty;
    int32 lCurrentLevel;
    uint32 lMoney;
    int32 lSaveSlotsUsed;
    bool bHasQuickSave;
    bool bQuickSaveOnly;
    bool bCorrupt;
};

// Lists all *.obmprofile.json files in the active save directory (UserRoot, or
// UserRoot/mod_saves/<gamemode>/ when a separate-save gamemode is active).
int32 SaveProfileList(SObmProfileSummary *pOut, int32 lMaxCount);

// Loads a profile by name into pHeader. Returns true on success.
bool SaveProfileLoadByName(const char *pszProfileName, sProfileHeader *pHeader);

// Writes pHeader into <profilename>.obmprofile.json, preserving any existing
// mid-mission save slots and quicksave stored in that file.
bool SaveProfileWriteHeader(const sProfileHeader *pHeader);

// Adds pHeader (campaign progress from the original game, saveimportsdl.h) as
// a new profile: under its own name, or "<name> (2)" and so on when a profile
// has that name. Written without options or button configuration, so the
// settings in effect stay when it is loaded. pszName receives the name used;
// on failure *ppszError says why.
bool SaveProfileImport(const sProfileHeader *pHeader, char *pszName, size_t lNameSize, const char **ppszError);

// Loads an existing profile by name into pLevel (or creates a new default
// profile if bCreateIfMissing is true). Used by CLI --profile / --create-profile.
bool SaveProfileActivate(ZLevelLinking *pLevel, const char *pszProfileName, bool bCreateIfMissing, int32 lDefaultDifficulty);
// Play loads only a file still listed in the active save directory.
bool SaveProfileAutoLoad(ZLevelLinking *pLevel, const char *pszFileName);
// Applies deferred profile options once the sound/menu subsystems are up.
void SaveProfileFrame();

// Quick-save (F5/F9) stored inside the active profile's .obmprofile.json
// (or quicksave.obmprofile.json if playing without an active profile).
bool SaveQuickSaveWrite(const void *pControl, size_t lControlSize, const void *pData, size_t lDataSize, int32 lLevelNum, const char *pszLevelName);
bool SaveQuickSaveLoad(char *pszControlUri, size_t lControlSize, char *pszDataUri, size_t lDataSize);

int32 SaveSlotCount();
const char *SaveCampaignKey();
int32 SaveSlotList(SObmSaveSlotInfo *pOut, int32 lMaxCount);
void SaveSetNextSlotName(const char *pszName);

#endif
