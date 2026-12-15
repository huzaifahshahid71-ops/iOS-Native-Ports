#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTSTRING_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTSTRING_H

// Small string helpers the port's units share. C and SDL only, so any port
// unit may include it.

#include <SDL3/SDL_stdinc.h>

// The file name in a game path: what follows the last '/', '\' or ':' (a
// drive letter or a disc's "cdrom0:" prefix).
static inline const char *PortBaseName(const char *pszPath)
{
    const char *pszBase = pszPath;
    for (const char *p = pszPath; *p; p++) {
        if (*p == '/' || *p == '\\' || *p == ':')
            pszBase = p + 1;
    }
    return pszBase;
}

// The file name in a host path: what follows the last '/' or '\'. ':' is a
// legal file name character on macOS and Linux ("Hitman: Blood Money").
static inline const char *PortHostBaseName(const char *pszPath)
{
    const char *pszBase = pszPath;
    for (const char *p = pszPath; *p; p++) {
        if (*p == '/' || *p == '\\')
            pszBase = p + 1;
    }
    return pszBase;
}

// Whether pszText ends in pszSuffix, ignoring ASCII case.
static inline bool PortEndsWithNoCase(const char *pszText, const char *pszSuffix)
{
    const size_t lText = SDL_strlen(pszText);
    const size_t lSuffix = SDL_strlen(pszSuffix);
    return lText >= lSuffix && SDL_strcasecmp(pszText + (lText - lSuffix), pszSuffix) == 0;
}

#endif
