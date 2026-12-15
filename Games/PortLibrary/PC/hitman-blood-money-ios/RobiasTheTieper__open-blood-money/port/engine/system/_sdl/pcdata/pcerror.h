#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCERROR_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCERROR_H

// The PC data parsers' error text: copied into the caller's buffer (which may
// be absent), truncated and NUL-terminated.

#include <stddef.h>
#include <string.h>

static inline void PcCopyError(char *pszError, size_t lErrorSize, const char *pszText)
{
    if (pszError && lErrorSize) {
        strncpy(pszError, pszText, lErrorSize - 1);
        pszError[lErrorSize - 1] = 0;
    }
}

// "<pszPrefix>: <pszDetail>", for a step's error passed up with the step's
// name in front: truncated like PcCopyError when it does not fit.
static inline void PcPrefixError(char *pszError, size_t lErrorSize, const char *pszPrefix, const char *pszDetail)
{
    if (!pszError || !lErrorSize)
        return;
    const char *apszParts[3] = { pszPrefix, ": ", pszDetail };
    size_t lUsed = 0;
    for (size_t i = 0; i != 3; i++) {
        for (const char *p = apszParts[i]; *p && lUsed + 1 < lErrorSize; p++)
            pszError[lUsed++] = *p;
    }
    pszError[lUsed] = 0;
}

#endif
