#include "engine/system/_sdl/memorycardsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/_ps2/memorycard.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

enum {
    MC_MAX_FILES = 8,
    // sceMcGetInfo: a PS2 card, formatted, with the free space of an empty 8 MB
    // card in 1 KB clusters.
    MC_TYPE_PS2 = 2,
    MC_FORMATTED = 1,
    MC_FREE_CLUSTERS = 8000,
    // sceMcSync results.
    MC_RESULT_OK = 0,
    MC_RESULT_NO_ENTRY = -4
};

static SDL_IOStream *s_apFiles[MC_MAX_FILES];
static int s_iLastResult;

// <user>/mc<port>/, or <user>/mod_saves/<gamemode id>/mc<port>/ while a
// gamemode mod with "separate_save": true is active (ModManagerSaveFolder).
static void McPath(int iPort, const char *pszName, char *pszPath)
{
    char szName[USER_FILE_MAX_PATH];
    SDL_snprintf(szName, sizeof(szName), "%s%smc%d/%s", ModManagerSaveFolder(), PcDataSaveFolder(), iPort, pszName);
    UserSavePath(szName, pszPath);
}

int McOpen(int iPort, const char *pszName, bool bWrite)
{
    char szPath[USER_FILE_MAX_PATH];
    McPath(iPort, pszName, szPath);
    if (bWrite && !UserFileMakeParent(szPath))
        return -1;
    for (int i = 0; i < MC_MAX_FILES; i++) {
        if (s_apFiles[i])
            continue;
        s_apFiles[i] = SDL_IOFromFile(szPath, bWrite ? "wb" : "rb");
        return s_apFiles[i] ? i : -1;
    }
    return -1;
}

int McRead(int iFile, void *pBuffer, int iSize)
{
    if (iFile < 0 || iFile >= MC_MAX_FILES || !s_apFiles[iFile])
        return -1;
    return static_cast<int>(SDL_ReadIO(s_apFiles[iFile], pBuffer, iSize));
}

int McWrite(int iFile, const void *pBuffer, int iSize)
{
    if (iFile < 0 || iFile >= MC_MAX_FILES || !s_apFiles[iFile])
        return -1;
    return static_cast<int>(SDL_WriteIO(s_apFiles[iFile], pBuffer, iSize));
}

void McClose(int iFile)
{
    if (iFile < 0 || iFile >= MC_MAX_FILES || !s_apFiles[iFile])
        return;
    SDL_CloseIO(s_apFiles[iFile]);
    s_apFiles[iFile] = 0;
}

int McFileSize(int iPort, const char *pszName)
{
    char szPath[USER_FILE_MAX_PATH];
    McPath(iPort, pszName, szPath);
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(szPath, &Info) || Info.type != SDL_PATHTYPE_FILE)
        return -1;
    return static_cast<int>(Info.size);
}

bool McExists(int iPort, const char *pszName)
{
    char szPath[USER_FILE_MAX_PATH];
    McPath(iPort, pszName, szPath);
    size_t lLength = SDL_strlen(szPath);
    while (lLength > 1 && szPath[lLength - 1] == '/')
        szPath[--lLength] = 0;
    return SDL_GetPathInfo(szPath, 0);
}

bool McDelete(int iPort, const char *pszName)
{
    char szPath[USER_FILE_MAX_PATH];
    McPath(iPort, pszName, szPath);
    return SDL_RemovePath(szPath);
}

bool McMakeDir(int iPort, const char *pszName)
{
    char szPath[USER_FILE_MAX_PATH];
    McPath(iPort, pszName, szPath);
    return SDL_CreateDirectory(szPath);
}

extern "C" int sceMcSync(int, int *, int *pResult)
{
    if (pResult)
        *pResult = s_iLastResult;
    return 1;
}

extern "C" int sceMcGetDir(int iPort, int, const char *pszName, unsigned int, unsigned int iMaxEntries, sceMcTblGetDir *pTable)
{
    int iSize = McFileSize(iPort, pszName);
    s_iLastResult = 0;
    if (iSize < 0 || iMaxEntries == 0)
        return 0;
    memset(pTable, 0, sizeof(*pTable));
    pTable->FileSizeByte = iSize;
    SDL_strlcpy(pTable->Name, pszName, sizeof(pTable->Name));
    s_iLastResult = 1;
    return 0;
}

extern "C" int sceMcGetInfo(int, int, int *pType, int *pFree, int *pFormat)
{
    if (pType)
        *pType = MC_TYPE_PS2;
    if (pFree)
        *pFree = MC_FREE_CLUSTERS;
    if (pFormat)
        *pFormat = MC_FORMATTED;
    s_iLastResult = MC_RESULT_OK;
    return 0;
}

extern "C" int sceMcDelete(int iPort, int, const char *pszName)
{
    if (!McExists(iPort, pszName))
        s_iLastResult = MC_RESULT_NO_ENTRY;
    else
        s_iLastResult = McDelete(iPort, pszName) ? MC_RESULT_OK : MC_RESULT_NO_ENTRY;
    return 0;
}

// strtosjis and MakeIconSys from Sony's memory card sample, as the game's
// memorycard.cpp has them: the save's title in full-width Shift JIS, and the
// icon.sys record the PS2 browser reads.
static const uint16 s_aAsciiRanges[3][2] = {
    { 0x824f, 0x30 },
    { 0x8260, 0x41 },
    { 0x8281, 0x61 }
};

static const uint16 s_aAsciiSymbols[33] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,
    0x8169, 0x816a, 0x8196, 0x817b, 0x8143, 0x817c, 0x8144, 0x815e,
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816d,
    0x818f, 0x816e, 0x814f, 0x8151, 0x8165, 0x816f, 0x8162, 0x8170,
    0x8150
};

static void TitleToShiftJis(unsigned char *pDestination, size_t lSize, const char *pszTitle)
{
    memset(pDestination, 0, lSize);
    for (size_t lOffset = 0; *pszTitle && lOffset + 2 <= lSize; pszTitle++) {
        uint32 lAscii = static_cast<unsigned char>(*pszTitle);
        uint32 lCode;
        if (lAscii >= '0' && lAscii <= '9')
            lCode = s_aAsciiRanges[0][0] + lAscii - s_aAsciiRanges[0][1];
        else if (lAscii >= 'A' && lAscii <= 'Z')
            lCode = s_aAsciiRanges[1][0] + lAscii - s_aAsciiRanges[1][1];
        else if (lAscii >= 'a' && lAscii <= 'z')
            lCode = s_aAsciiRanges[2][0] + lAscii - s_aAsciiRanges[2][1];
        else if (lAscii >= 0x20 && lAscii < 0x30)
            lCode = s_aAsciiSymbols[lAscii - 0x20];
        else if (lAscii >= 0x3a && lAscii < 0x41)
            lCode = s_aAsciiSymbols[lAscii - 0x3a + 0x10];
        else if (lAscii >= 0x5b && lAscii < 0x61)
            lCode = s_aAsciiSymbols[lAscii - 0x5b + 0x17];
        else if (lAscii >= 0x7b && lAscii < 0x7f)
            lCode = s_aAsciiSymbols[lAscii - 0x7b + 0x1d];
        else
            lCode = s_aAsciiSymbols[0];
        pDestination[lOffset++] = static_cast<unsigned char>(lCode >> 8);
        pDestination[lOffset++] = static_cast<unsigned char>(lCode);
    }
}

void MakeIconSys(sceMcIconSys *pIconSys, const STitleInfoPS2 *pInfo)
{
    memset(pIconSys, 0, sizeof(*pIconSys));
    memcpy(pIconSys->Head, "PS2D", 4);
    pIconSys->OffsLF = static_cast<uint16>(pInfo->iLineBreak << 1);
    memcpy(pIconSys->BgColor, pInfo->vBgColor, sizeof(pIconSys->BgColor));
    memcpy(pIconSys->LightDir, pInfo->avLightDir, sizeof(pIconSys->LightDir));
    memcpy(pIconSys->LightColor, pInfo->avLightCol, sizeof(pIconSys->LightColor));
    memcpy(pIconSys->Ambient, pInfo->vAmbient, sizeof(pIconSys->Ambient));
    pIconSys->TransRate = pInfo->lTransparency;
    TitleToShiftJis(pIconSys->TitleName, sizeof(pIconSys->TitleName), pInfo->szTitleName);
    SDL_strlcpy(reinterpret_cast<char *>(pIconSys->FnameView), pInfo->szIconList, sizeof(pIconSys->FnameView));
    SDL_strlcpy(reinterpret_cast<char *>(pIconSys->FnameCopy), pInfo->szIconCopy ? pInfo->szIconCopy : pInfo->szIconList, sizeof(pIconSys->FnameCopy));
    SDL_strlcpy(reinterpret_cast<char *>(pIconSys->FnameDel), pInfo->szIconDele ? pInfo->szIconDele : pInfo->szIconList, sizeof(pIconSys->FnameDel));
}

// ZHM3SavePS2 reaches this through static_cast<ZSysFilePS2 *>(g_pSysFile),
// which is the port's ZSysFileSDL; the body uses only virtual ZSysFile
// members, as the original's does (sysfileps2.cpp, 0x002bb8fc).
bool ZSysFilePS2::CreateIconFiles(uint32 lPort, uint32 lSlot, const STitleInfoPS2 *pInfo, void **paIconData, int *paSize)
{
    sceMcIconSys IconSys;
    MakeIconSys(&IconSys, pInfo);
    char szName[64];
    SDL_snprintf(szName, sizeof(szName), "%s/icon.sys", pInfo->szDirName);
    CreateSaveGame(lPort, lSlot, szName, &IconSys, sizeof(IconSys), 0);
    const char *apszIcons[3] = { pInfo->szIconList, pInfo->szIconCopy, pInfo->szIconDele };
    for (int i = 0; i < 3; i++) {
        if (!apszIcons[i])
            continue;
        SDL_snprintf(szName, sizeof(szName), "%s/%s", pInfo->szDirName, apszIcons[i]);
        CreateSaveGame(lPort, lSlot, szName, paIconData[i], paSize[i], 0);
    }
    return true;
}
