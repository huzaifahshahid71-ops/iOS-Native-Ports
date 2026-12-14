// zstring's port behaviour for the PC version's fixes (Settings().bPcFixes, pc_fixes;
// docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "common/zstl/zstlstring.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"

// U+00E0 to U+00FE except U+00F7 (the division sign) are the small Latin-1
// letters; each capital is 0x20 lower. U+00DF (sharp s) and U+00FF have no
// Latin-1 capital and stay as they are.
static bool IsSmallLatin1Letter(UTC4CHAR c)
{
    return c >= 0xe0 && c <= 0xfe && c != 0xf7;
}

// Port copy of 0x0010ae08: zstring::to_upper (68 bytes) (src/common/zstl/zstlstring.cpp)
//
// The briefing screens are its only callers (ZHM3InfoList::Setup,
// ZHM3BriefingDetail::Setup and AppendDetail; ZHM3TrainingInfo::Invalidate uses
// ZStringToUpper below). The game's text is UTF-8 and the
// PS2 table upper-cases ASCII only, so accented letters stay small in the
// capitals there ("GRößE", "âGE"). The PC version upper-cases those texts with
// setlocale(LC_ALL, "danish") and ZGameData::ZStringToUpper (PC 0x00685370,
// 0x00686c30, 0x00686a40), which decodes the UTF-8 and upper-cases each Latin-1
// letter, as the PS2's own action menus already do (ZActionMenu::CheckSetRemainingActions).
void zstring::to_upper()
{
    if (!Settings().bPcFixes) {
        for (char *pChar = m_pStart; pChar != m_pFinish; pChar++) {
            *pChar = m_aToUpper[static_cast<unsigned char>(*pChar)];
        }
        return;
    }
    // Port: the small Latin-1 letters are 0xC3 0xA0 to 0xC3 0xBE in UTF-8; each
    // capital has the same length, so the string is changed in place.
    for (char *pChar = m_pStart; pChar != m_pFinish; pChar++) {
        const unsigned char c = static_cast<unsigned char>(*pChar);
        if (c < 0x80) {
            *pChar = m_aToUpper[c];
        } else if (c == 0xc3 && pChar + 1 != m_pFinish) {
            const unsigned char next = static_cast<unsigned char>(pChar[1]);
            if (IsSmallLatin1Letter(0x40 + next))
                pChar[1] = static_cast<char>(next - 0x20);
            pChar++;
        }
    }
}

// Port copy of 0x0014ace0: ZGameData::ZStringToUpper (128 bytes) (src/engine/enginedata/gamedata.cpp)
//
// The action and pickup menus call it inside setlocale(0, "danish"), which
// upper-cases the Latin-1 letters where the C library has that locale (the
// PS2's and Windows'). ZHM3TrainingInfo::Invalidate (0x3d1758) calls it for the
// training hints' header without the locale, so its accented letters stayed
// small; the PC version sets the locale there too (PC 0x685e10). With the PC
// fixes the Latin-1 letters are upper-cased whatever the locale.
void ZGameData::ZStringToUpper(zstring &sDestination, const char *pszSource)
{
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pszSource)) != 0) {
        unsigned char tmp[5];
        // Port: the PC version's capitals without depending on the locale.
        UTC4CHAR uUpper = Settings().bPcFixes && IsSmallLatin1Letter(uCurrentChar) ? uCurrentChar - 0x20 : toupper(uCurrentChar);
        // Port: the length as an int, not int8, to index the buffer.
        int iLength = UTC4ToUTF8(tmp, uUpper);
        tmp[iLength] = 0;
        sDestination += reinterpret_cast<const char *>(tmp);
    }
}
