#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_DISC_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_DISC_H

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    DISC_SECTOR_SIZE = 2048
};

struct SDiscFile {
    uint32 lSector;
    uint32 lSize;
};

typedef void (*DiscDirectoryCallback)(void *pUserData, const char *pszName, bool bDirectory);

bool DiscOpen(const char *pszPath);
void DiscClose();
// True when DiscOpen opened a valid PC installation folder or ZIP
// (it has Scenes/HitmanBloodMoney.ZIP and no HITMAN3.ELF).
bool DiscIsPcInstall();
// The opened PC installation root directory.
const char *DiscDirectory();
// Serves pData under pszName (a virtual path such as "MAIN.INI") in directory
// mode, ahead of any host file of that name. The data is copied.
bool DiscAddMemoryFile(const char *pszName, const void *pData, uint32 lSize);
bool DiscFind(const char *pszName, SDiscFile *pFile);
bool DiscReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer);
const char *DiscRootName(const char *pszName);
// The mod file that stands in for a disc path: "raw/" and the path without its
// device, leading separators or ";1" version, with forward slashes.
bool DiscModRawPath(const char *pszName, char *pszOut, size_t lOutSize);
// Lists one directory of the opened PC installation. The callback sees every
// entry except "." and "..".
bool DiscListDirectory(const char *pszPath, DiscDirectoryCallback pCallback, void *pUserData);
// Reads the scene name out of a ZIP archive: the base name of its .SUP member.
bool DiscArchiveSceneName(const char *pszArchive, char *pszName, uint32 lNameSize);

#endif
