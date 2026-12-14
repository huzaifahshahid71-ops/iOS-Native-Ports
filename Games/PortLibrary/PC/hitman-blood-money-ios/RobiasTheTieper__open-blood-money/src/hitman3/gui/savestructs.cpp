#include "hitman3/gui/savestructs.h"

// 0x003b8ef8: SProfileInfo::SProfileInfo (44 bytes)
SProfileInfo::SProfileInfo() {
    iProfileId = 0;
    bCorrupt = false;
}

// 0x003b8f24: SProfileInfo::operator== (32 bytes)
bool SProfileInfo::operator==(const SProfileInfo &ProfileInfo) {
    return sProfileName.compare(ProfileInfo.sProfileName) == 0;
}

// 0x003b8f44: SGameInfo::SGameInfo (28 bytes)
SGameInfo::SGameInfo() {
    iLevelNum = -1;
    iSaveSlot = 0;
    iFileTime = 0;
    bEmpty = true;
}

