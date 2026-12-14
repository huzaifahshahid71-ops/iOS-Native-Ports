#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_MEMORYCARDSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_MEMORYCARDSDL_H

int McOpen(int iPort, const char *pszName, bool bWrite);
int McRead(int iFile, void *pBuffer, int iSize);
int McWrite(int iFile, const void *pBuffer, int iSize);
void McClose(int iFile);
int McFileSize(int iPort, const char *pszName);
// A file or a directory: the save code tests a profile folder by its name with a trailing slash.
bool McExists(int iPort, const char *pszName);
bool McDelete(int iPort, const char *pszName);
bool McMakeDir(int iPort, const char *pszName);

#endif
