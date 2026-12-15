#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVESTRUCTS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVESTRUCTS_H

#include "common/zstl/zstlstring.h"
#include "openblood/engine_types.h"

struct SProfileInfo {
    zstring sProfileName; // 0x0
    int iProfileId; // 0xc
    bool bCorrupt; // 0x10

    SProfileInfo();
    bool operator==(const SProfileInfo &ProfileInfo);
};

struct SGameInfo {
    int iLevelNum; // 0x0
    int iSaveSlot; // 0x4
    uint64 iFileTime; // 0x8
    bool bEmpty; // 0x10

    SGameInfo();
};

typedef char check_sprofileinfo_size[(sizeof(void *) != 4 || (sizeof(SProfileInfo) == 0x14)) ? 1 : -1];
typedef char check_sgameinfo_size[(sizeof(void *) != 4 || (sizeof(SGameInfo) == 0x18)) ? 1 : -1];

#endif
