#include "engine/system/_sdl/userfiles.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

enum {
    SCE_OPEN_WRITE = 2,
    SCE_SEEK_SET = 0,
    SCE_SEEK_CUR = 1,
    SCE_SEEK_END = 2,
    HOST_MAX_FILES = 16
};

static SDL_IOStream *s_apHostFiles[HOST_MAX_FILES];
static int (*s_pVSyncCallback)(int);

static SDL_IOStream *HostFile(int iHandle)
{
    if (iHandle < 0 || iHandle >= HOST_MAX_FILES)
        return 0;
    return s_apHostFiles[iHandle];
}

extern "C" int sceOpen(const char *pszFile, int iMode)
{
    char szPath[USER_FILE_MAX_PATH];
    UserFilePath(pszFile, szPath);
    bool bWrite = (iMode & SCE_OPEN_WRITE) != 0;
    if (bWrite && !UserFileMakeParent(szPath))
        return -1;
    for (int i = 0; i < HOST_MAX_FILES; i++) {
        if (s_apHostFiles[i])
            continue;
        s_apHostFiles[i] = SDL_IOFromFile(szPath, bWrite ? "w+b" : "rb");
        return s_apHostFiles[i] ? i : -1;
    }
    return -1;
}

extern "C" int sceClose(int iHandle)
{
    SDL_IOStream *pFile = HostFile(iHandle);
    if (!pFile)
        return -1;
    SDL_CloseIO(pFile);
    s_apHostFiles[iHandle] = 0;
    return 0;
}

extern "C" int sceLseek(int iHandle, int iOffset, int iWhence)
{
    SDL_IOStream *pFile = HostFile(iHandle);
    if (!pFile)
        return -1;
    SDL_IOWhence Whence = SDL_IO_SEEK_SET;
    if (iWhence == SCE_SEEK_CUR)
        Whence = SDL_IO_SEEK_CUR;
    else if (iWhence == SCE_SEEK_END)
        Whence = SDL_IO_SEEK_END;
    return static_cast<int>(SDL_SeekIO(pFile, iOffset, Whence));
}

extern "C" int sceRead(int iHandle, void *pBuffer, int iSize)
{
    SDL_IOStream *pFile = HostFile(iHandle);
    if (!pFile)
        return -1;
    return static_cast<int>(SDL_ReadIO(pFile, pBuffer, iSize));
}

extern "C" int sceWrite(int iHandle, void *pBuffer, int iSize)
{
    SDL_IOStream *pFile = HostFile(iHandle);
    if (!pFile)
        return -1;
    return static_cast<int>(SDL_WriteIO(pFile, pBuffer, iSize));
}

extern "C" int sceCdSync(int)
{
    return 0;
}

extern "C" int FlushCache(int)
{
    return 0;
}

extern "C" int DIntr()
{
    return 0;
}

extern "C" int EIntr()
{
    return 0;
}

extern "C" int scePadEnd()
{
    return 1;
}

extern "C" void sceSifInitRpc(int) {}

extern "C" void sceSifExitCmd() {}

extern "C" void LoadExecPS2(const char *pszFileName, int, char **)
{
    SDL_Log("LoadExecPS2(%s) is not supported natively", pszFileName);
    exit(0);
}

extern "C" void *sceGsSyncVCallback(int (*pCallback)(int))
{
    int (*pPrevious)(int) = s_pVSyncCallback;
    s_pVSyncCallback = pCallback;
    return reinterpret_cast<void *>(pPrevious);
}
