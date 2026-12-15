#include "engine/system/_sdl/webfilesdl.h"

#if defined(SDL_PLATFORM_EMSCRIPTEN)

#include <emscripten.h>

extern "C" {
int obm_web_file_known(const char *pszPath);
double obm_web_file_size(const char *pszPath);
int obm_web_file_read(const char *pszPath, double dOffset, int lSize, void *pDest);
void obm_web_pick_game(void);
void obm_web_pick_file(const char *pszAccept);
int obm_web_restore_game(const char *pszPath);
SDL_IOStream *__real_SDL_IOFromFile(const char *pszFile, const char *pszMode);
}

namespace {

const Sint64 WEB_FILE_BUFFER = 1 << 20;

struct SWebFile {
    char *pszPath;
    Sint64 lSize;
    Sint64 lPosition;
    Sint64 lBufferStart;
    Sint64 lBufferLength;
    Uint8 aBuffer[WEB_FILE_BUFFER];
};

SDL_DialogFileCallback s_pPickDone;

Sint64 SDLCALL WebFileSize(void *pUser)
{
    return static_cast<SWebFile *>(pUser)->lSize;
}

Sint64 SDLCALL WebFileSeek(void *pUser, Sint64 lOffset, SDL_IOWhence eWhence)
{
    SWebFile *pFile = static_cast<SWebFile *>(pUser);
    Sint64 lBase = 0;
    if (eWhence == SDL_IO_SEEK_CUR)
        lBase = pFile->lPosition;
    else if (eWhence == SDL_IO_SEEK_END)
        lBase = pFile->lSize;
    const Sint64 lPosition = lBase + lOffset;
    if (lPosition < 0)
        return SDL_SetError("web file: seek before the start");
    pFile->lPosition = lPosition;
    return lPosition;
}

bool FillBuffer(SWebFile *pFile)
{
    const Sint64 lWanted = SDL_min(WEB_FILE_BUFFER, pFile->lSize - pFile->lPosition);
    const int lRead = obm_web_file_read(pFile->pszPath, static_cast<double>(pFile->lPosition), static_cast<int>(lWanted), pFile->aBuffer);
    if (lRead < 0)
        return false;
    pFile->lBufferStart = pFile->lPosition;
    pFile->lBufferLength = lRead;
    return lRead > 0;
}

size_t SDLCALL WebFileRead(void *pUser, void *pDest, size_t lSize, SDL_IOStatus *pStatus)
{
    SWebFile *pFile = static_cast<SWebFile *>(pUser);
    Uint8 *pOut = static_cast<Uint8 *>(pDest);
    size_t lDone = 0;
    while (lDone < lSize && pFile->lPosition < pFile->lSize) {
        const Sint64 lInBuffer = pFile->lPosition - pFile->lBufferStart;
        if (lInBuffer < 0 || lInBuffer >= pFile->lBufferLength) {
            if (!FillBuffer(pFile)) {
                *pStatus = SDL_IO_STATUS_ERROR;
                return lDone;
            }
            continue;
        }
        const size_t lCopy = static_cast<size_t>(SDL_min(static_cast<Sint64>(lSize - lDone), pFile->lBufferLength - lInBuffer));
        SDL_memcpy(pOut + lDone, pFile->aBuffer + lInBuffer, lCopy);
        lDone += lCopy;
        pFile->lPosition += static_cast<Sint64>(lCopy);
    }
    if (lDone < lSize)
        *pStatus = SDL_IO_STATUS_EOF;
    return lDone;
}

size_t SDLCALL WebFileWrite(void *, const void *, size_t, SDL_IOStatus *pStatus)
{
    *pStatus = SDL_IO_STATUS_READONLY;
    return 0;
}

bool SDLCALL WebFileClose(void *pUser)
{
    SWebFile *pFile = static_cast<SWebFile *>(pUser);
    SDL_free(pFile->pszPath);
    SDL_free(pFile);
    return true;
}

SDL_IOStream *OpenWebFile(const char *pszPath)
{
    SWebFile *pFile = static_cast<SWebFile *>(SDL_calloc(1, sizeof(SWebFile)));
    if (!pFile)
        return 0;
    pFile->pszPath = SDL_strdup(pszPath);
    pFile->lSize = static_cast<Sint64>(obm_web_file_size(pszPath));
    SDL_IOStreamInterface Interface;
    SDL_INIT_INTERFACE(&Interface);
    Interface.size = WebFileSize;
    Interface.seek = WebFileSeek;
    Interface.read = WebFileRead;
    Interface.write = WebFileWrite;
    Interface.close = WebFileClose;
    SDL_IOStream *pStream = SDL_OpenIO(&Interface, pFile);
    if (!pStream)
        WebFileClose(pFile);
    return pStream;
}

} // namespace

extern "C" SDL_IOStream *__wrap_SDL_IOFromFile(const char *pszFile, const char *pszMode)
{
    if (pszFile && pszMode && pszMode[0] == 'r' && !SDL_strchr(pszMode, '+') && obm_web_file_known(pszFile))
        return OpenWebFile(pszFile);
    return __real_SDL_IOFromFile(pszFile, pszMode);
}

extern "C" EMSCRIPTEN_KEEPALIVE void ObmWebPickDone(const char *pszPath)
{
    SDL_DialogFileCallback pDone = s_pPickDone;
    s_pPickDone = 0;
    if (!pDone)
        return;
    const char *apszFiles[2] = { pszPath, 0 };
    pDone(0, pszPath && pszPath[0] ? apszFiles : 0, -1);
}

void WebShowOpenGameDialog(SDL_DialogFileCallback pDone)
{
    s_pPickDone = pDone;
    obm_web_pick_game();
}

void WebShowOpenFileDialog(SDL_DialogFileCallback pDone, const char *pszAccept)
{
    s_pPickDone = pDone;
    obm_web_pick_file(pszAccept ? pszAccept : "");
}

bool WebRestoreGameFile(const char *pszPath)
{
    return pszPath && SDL_strncmp(pszPath, "/web/", 5) == 0 && obm_web_restore_game(pszPath) != 0;
}

bool WebFileKnown(const char *pszPath)
{
    return pszPath && obm_web_file_known(pszPath) != 0;
}

#endif
