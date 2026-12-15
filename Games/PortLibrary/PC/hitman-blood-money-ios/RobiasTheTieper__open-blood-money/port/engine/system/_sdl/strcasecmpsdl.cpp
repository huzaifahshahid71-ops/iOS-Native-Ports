// strcasecmp and strncasecmp for the Windows build.
//
// MinGW resolves both to the UCRT's _stricmp and _strnicmp. Those compare
// through the locale (towlower_l per character) as soon as any setlocale call
// has been made, and the game makes several: the menus wrap their text in
// setlocale(0, "danish") ... setlocale(0, "C") (ingamemenus.cpp) and the
// difficulty settings set LC_MONETARY. From then on every case-insensitive
// lookup (the configuration's STRREFTAB, CGlobalCom, resource names) took the
// slow path: ZHapticsBase::HapticsEnabled alone, a single configuration
// lookup a frame, cost about 0.09 ms a frame in M06.
//
// The names the game compares are ASCII and the PS2's C library compares them
// in the C locale, so these fold ASCII letters only, as the UCRT does in the C
// locale. The executable's definitions take the place of the import library's.
#if defined(_WIN32)

#include <stddef.h>

static inline int AsciiLower(unsigned char c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

extern "C" int strcasecmp(const char *pszA, const char *pszB)
{
    const unsigned char *pA = reinterpret_cast<const unsigned char *>(pszA);
    const unsigned char *pB = reinterpret_cast<const unsigned char *>(pszB);
    for (;; pA++, pB++) {
        const int a = AsciiLower(*pA);
        const int b = AsciiLower(*pB);
        if (a != b || !a)
            return a - b;
    }
}

extern "C" int strncasecmp(const char *pszA, const char *pszB, size_t lCount)
{
    const unsigned char *pA = reinterpret_cast<const unsigned char *>(pszA);
    const unsigned char *pB = reinterpret_cast<const unsigned char *>(pszB);
    for (; lCount; lCount--, pA++, pB++) {
        const int a = AsciiLower(*pA);
        const int b = AsciiLower(*pB);
        if (a != b || !a)
            return a - b;
    }
    return 0;
}

#endif
