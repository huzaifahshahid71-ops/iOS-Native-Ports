#include "common/zstl/zstlalgo.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"

template <> void std::allocator<char>::deallocate(char *, unsigned int);

bool ZHM3SaveBase::s_bKeepSave = false;
int ZHM3SaveBase::s_iNumOfSaves = 0;
SGameInfo ZHM3SaveBase::s_aGameInfo[ZHM3SaveBase::NUM_OF_SAVE_GAME_SLOTS];

// 0x003b8a78: ZHM3SaveBase::ZHM3SaveBase (280 bytes)
ZHM3SaveBase::ZHM3SaveBase() : m_iSaveGameSlot(0), m_bKeepSave(s_bKeepSave) {
    if (s_bKeepSave) {
        s_bKeepSave = false;
    } else {
        ClearEnumeratedGames();
        s_iNumOfSaves = 0;
    }
    if (g_pGameData->IsFrontEnd()) {
        return;
    }
    sProfileHeader *pProfile = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    SProfileInfo ProfileInfo;
    ProfileInfo.bCorrupt = false;
    ProfileInfo.sProfileName = pProfile->sProfileName;
    ProfileInfo.iProfileId = pProfile->lSaveID;
    AddProfile(ProfileInfo);
}

// 0x003b8b90: ZHM3SaveBase::IncNumOfSaves (48 bytes)
void ZHM3SaveBase::IncNumOfSaves() {
    s_iNumOfSaves++;
    GetHM3GameData()->GetLevelLinking()->IncNumOfSaves();
}

// 0x003b8bc0: ZHM3SaveBase::RemoveProfile (188 bytes)
void ZHM3SaveBase::RemoveProfile(const SProfileInfo &ProfileInfo) {
    ENUMERATED_PROFILES::iterator it = std::find(m_EnumeratedProfiles.begin(), m_EnumeratedProfiles.end(), ProfileInfo);
    if (it != m_EnumeratedProfiles.end()) {
        m_EnumeratedProfiles.erase(it);
    }
}

// 0x003b8c7c: ZHM3SaveBase::UpdateSaveInfo (52 bytes)
void ZHM3SaveBase::UpdateSaveInfo(const SGameInfo &GameInfo) {
    s_aGameInfo[GameInfo.iSaveSlot] = GameInfo;
}

// 0x003b8cb0: ZHM3SaveBase::ClearEnumeratedGames (60 bytes)
void ZHM3SaveBase::ClearEnumeratedGames() {
    for (int iSlot = 0; iSlot < NUM_OF_SAVE_GAME_SLOTS; iSlot++) {
        s_aGameInfo[iSlot].iSaveSlot = iSlot;
        s_aGameInfo[iSlot].bEmpty = true;
    }
}

// 0x003b8cec: ZHM3SaveBase::AddProfile (200 bytes)
void ZHM3SaveBase::AddProfile(const SProfileInfo &ProfileInfo) {
    ENUMERATED_PROFILES::iterator it = std::find(m_EnumeratedProfiles.begin(), m_EnumeratedProfiles.end(), ProfileInfo);
    if (it != m_EnumeratedProfiles.end()) {
        if (!ProfileInfo.bCorrupt || it->iProfileId == ProfileInfo.iProfileId) {
            return;
        }
    }
    m_EnumeratedProfiles.push_back(ProfileInfo);
}

// 0x003b8db4: ZHM3SaveBase::GetProfileInfo (200 bytes)
const SProfileInfo *ZHM3SaveBase::GetProfileInfo(const char *pszName) {
    SProfileInfo ProfileInfo;
    ProfileInfo.sProfileName = pszName;
    ENUMERATED_PROFILES::iterator it = std::find(m_EnumeratedProfiles.begin(), m_EnumeratedProfiles.end(), ProfileInfo);
    if (it != m_EnumeratedProfiles.end()) {
        return it;
    }
    return 0;
}

// 0x003b8e7c: __static_initialization_and_destruction_0 (96 bytes)

// 0x003b8edc: global constructors keyed to ZHM3SaveBase::s_bKeepSave (28 bytes)

// 0x0046ae3c: std::find<SProfileInfo*, SProfileInfo> (32 bytes)
template SProfileInfo *std::find<SProfileInfo *, SProfileInfo>(SProfileInfo *, SProfileInfo *, const SProfileInfo &);

// 0x0046b084: std::__find<SProfileInfo*, SProfileInfo> (328 bytes)
template SProfileInfo *std::__find<SProfileInfo *, SProfileInfo>(SProfileInfo *, SProfileInfo *, const SProfileInfo &, const std::random_access_iterator_tag &);

// 0x0046b1cc: ZHM3SaveBase::SetSaveGameSlot (8 bytes)
void ZHM3SaveBase::SetSaveGameSlot(int iSaveGameSlot) {
    m_iSaveGameSlot = iSaveGameSlot;
}

// 0x0046b1d4: ZHM3SaveBase::GetSaveGameSlot (8 bytes)
int ZHM3SaveBase::GetSaveGameSlot() const {
    return m_iSaveGameSlot;
}

// 0x0046b1dc: ZHM3SaveBase::GetEnumeratedProfiles (12 bytes)
const ENUMERATED_PROFILES *ZHM3SaveBase::GetEnumeratedProfiles() const {
    return &m_EnumeratedProfiles;
}

// 0x0046b1e8: ZHM3SaveBase::GetGameInfo (28 bytes)
const SGameInfo *ZHM3SaveBase::GetGameInfo(int iSlot) const {
    return &s_aGameInfo[iSlot];
}

// 0x0046b204: ZHM3SaveBase::GetNumOfGameInfo (8 bytes)
int ZHM3SaveBase::GetNumOfGameInfo() const {
    return NUM_OF_SAVE_GAME_SLOTS;
}

// 0x0046b20c: ZHM3SaveBase::GetNumOfSaves (12 bytes)
int ZHM3SaveBase::GetNumOfSaves() {
    return s_iNumOfSaves;
}

// 0x0046b218: ZHM3SaveBase::KeepSave (16 bytes)
void ZHM3SaveBase::KeepSave() {
    s_bKeepSave = true;
}

// 0x0046b228: ZHM3SaveBase::RenewKeepSave (16 bytes)
void ZHM3SaveBase::RenewKeepSave() {
    s_bKeepSave = m_bKeepSave;
}
