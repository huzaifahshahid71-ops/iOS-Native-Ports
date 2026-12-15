// Checks the PC text merge of the pc_text setting
// (port/engine/system/_sdl/pcdata/pcloc.cpp, docs/development/port/pc-assets.md#text-and-languages).
//
//   pc_loc_test DISC.LOC PC.LOC [-v]
//       Merges the PC's table into the disc's with PCLOC_CORRECTIONS and
//       PCLOC_INTERFACE_KEYS and checks, reading both through the engine's
//       lookup (PcLocText):
//       - every corrected key reads the PC text;
//       - every other string of the disc reads the disc text;
//       - every PC string under the three interface folders reads the PC text.
//       It prints each changed key with both texts (with -v in full). It
//       then merges again with PCLOC_TEMPLATE_LOGIC and checks that the
//       murder template is the PC's with the disc's layout values put back,
//       and with PCLOC_TEMPLATE_DISC that it is the disc's.
//       Exit status 0 when every check passes.
//
// The keys of every string come from a walk of the disc table that mirrors
// tools/port/scene/loc.py. Build (from the repository root), with zig:
//   zig c++ -std=gnu++98 -O2 -fno-exceptions -fno-rtti -DNON_MATCHING -Isrc -Iport
//       tools/port/tests/pc_loc_test.cpp port/engine/system/_sdl/pcdata/pcloc.cpp -o build/text/pc_loc_test.exe

#include "engine/system/_sdl/pcdata/pcloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8 *ReadFile(const char *pszPath, size_t *plSize) {
    FILE *pFile = fopen(pszPath, "rb");
    if (!pFile)
        return 0;
    fseek(pFile, 0, SEEK_END);
    const long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    uint8 *pData = static_cast<uint8 *>(malloc(lSize > 0 ? lSize : 1));
    if (pData && fread(pData, 1, lSize, pFile) != static_cast<size_t>(lSize)) {
        free(pData);
        pData = 0;
    }
    fclose(pFile);
    *plSize = static_cast<size_t>(lSize);
    return pData;
}

static uint32 ReadU32(const uint8 *p) {
    return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32>(p[3]) << 24;
}

typedef void (*KeyFn)(const char *pszKey, void *pUser);

// Every string's path in the table, folders first-to-last as stored; a key
// listed twice is visited once.
static void Walk(const uint8 *pData, size_t lPos, size_t lLimit, char *pszPrefix, size_t lPrefix, KeyFn pFn, void *pUser) {
    const uint32 lCount = pData[lPos];
    if (!lCount)
        return;
    const size_t lBase = lPos + 1 + 4 * (lCount - 1);
    for (uint32 i = 0; i < lCount; i++) {
        const uint32 lOffset = i ? ReadU32(pData + lPos + 1 + 4 * (i - 1)) : 0;
        bool bRepeat = false;
        for (uint32 j = 0; j < i && !bRepeat; j++)
            bRepeat = (j ? ReadU32(pData + lPos + 1 + 4 * (j - 1)) : 0) == lOffset;
        if (bRepeat)
            continue;
        size_t lEnd = lLimit;
        for (uint32 j = i + 1; j < lCount; j++) {
            const uint32 lNext = ReadU32(pData + lPos + 1 + 4 * (j - 1));
            if (lNext != lOffset) {
                lEnd = lBase + lNext;
                break;
            }
        }
        const char *pszName = reinterpret_cast<const char *>(pData + lBase + lOffset);
        const size_t lName = strlen(pszName);
        const uint8 lMask = pData[lBase + lOffset + lName + 1];
        size_t lLength = lPrefix;
        if (lPrefix)
            pszPrefix[lLength++] = '/';
        memcpy(pszPrefix + lLength, pszName, lName);
        lLength += lName;
        pszPrefix[lLength] = 0;
        if (lMask & 0x10)
            Walk(pData, lBase + lOffset + lName + 2, lEnd, pszPrefix, lLength, pFn, pUser);
        else
            pFn(pszPrefix, pUser);
        pszPrefix[lPrefix] = 0;
    }
}

struct SCheck {
    const uint8 *pDisc;
    size_t lDisc;
    const uint8 *pPc;
    size_t lPc;
    const uint8 *pOut;
    size_t lOut;
    uint32 lCorrections;
    bool bVerbose;
    uint32 lStrings;
    uint32 lChanged;
    uint32 lAdded;
    uint32 lFailures;
};

static bool IsCorrection(const char *pszKey, uint32 lMask, uint32 *plIndex) {
    for (uint32 i = 0; PcLocCorrectionKey(i); i++) {
        if (strcmp(PcLocCorrectionKey(i), pszKey) == 0) {
            *plIndex = i;
            return (lMask >> i) & 1;
        }
    }
    return false;
}

static void Show(const char *pszLabel, const char *pszText, bool bVerbose) {
    char szLine[121];
    size_t i = 0;
    for (; pszText[i] && (bVerbose || i < 120); i++)
        ;
    if (bVerbose) {
        printf("    %s %s\n", pszLabel, pszText);
        return;
    }
    size_t lCopy = i < 120 ? i : 120;
    memcpy(szLine, pszText, lCopy);
    szLine[lCopy] = 0;
    for (char *p = szLine; *p; p++) {
        if (*p == '\n' || *p == '\t')
            *p = ' ';
    }
    printf("    %s \"%s%s\"\n", pszLabel, szLine, pszText[lCopy] ? "..." : "");
}

static void CheckDiscKey(const char *pszKey, void *pUser) {
    SCheck &Check = *static_cast<SCheck *>(pUser);
    Check.lStrings++;
    const char *pszDisc = PcLocText(Check.pDisc, Check.lDisc, pszKey);
    const char *pszOut = PcLocText(Check.pOut, Check.lOut, pszKey);
    uint32 lIndex = 0;
    if (!pszOut) {
        printf("FAIL %s: missing from the merged table\n", pszKey);
        Check.lFailures++;
        return;
    }
    if (IsCorrection(pszKey, Check.lCorrections, &lIndex)) {
        const char *pszPc = PcLocText(Check.pPc, Check.lPc, pszKey);
        if (!pszPc || strcmp(pszPc, pszOut) != 0) {
            printf("FAIL %s: not the PC text\n", pszKey);
            Check.lFailures++;
        }
        Check.lChanged++;
        printf("changed %s\n", pszKey);
        Show("disc:", pszDisc, Check.bVerbose);
        Show("now: ", pszOut, Check.bVerbose);
        return;
    }
    if (!pszDisc || strcmp(pszDisc, pszOut) != 0) {
        printf("FAIL %s: the disc text changed\n", pszKey);
        Check.lFailures++;
    }
}

static void CheckPcKey(const char *pszKey, void *pUser) {
    SCheck &Check = *static_cast<SCheck *>(pUser);
    if (strncmp(pszKey, "AllLevels/Interface/Mouse/", 26) != 0 && strncmp(pszKey, "AllLevels/Interface/KeyConfiguration/", 37) != 0 && strncmp(pszKey, "AllLevels/Interface/Options/", 28) != 0)
        return;
    if (PcLocText(Check.pDisc, Check.lDisc, pszKey))
        return;
    const char *pszPc = PcLocText(Check.pPc, Check.lPc, pszKey);
    const char *pszOut = PcLocText(Check.pOut, Check.lOut, pszKey);
    Check.lAdded++;
    if (!pszOut || !pszPc || strcmp(pszPc, pszOut) != 0) {
        printf("FAIL %s: PC-only key not added\n", pszKey);
        Check.lFailures++;
        return;
    }
    printf("added %s \"%s\"\n", pszKey, pszOut);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: pc_loc_test DISC.LOC PC.LOC [-v]\n");
        return 2;
    }
    size_t lDisc = 0;
    size_t lPc = 0;
    uint8 *pDisc = ReadFile(argv[1], &lDisc);
    uint8 *pPc = ReadFile(argv[2], &lPc);
    if (!pDisc || !pPc) {
        fprintf(stderr, "cannot read %s\n", pDisc ? argv[2] : argv[1]);
        return 2;
    }
    uint8 *pOut = 0;
    size_t lOut = 0;
    SPcLocReport Report;
    if (!PcLocMerge(pDisc, lDisc, pPc, lPc, PCLOC_CORRECTIONS | PCLOC_INTERFACE_KEYS, PCLOC_TEMPLATE_PC, &pOut, &lOut, &Report)) {
        printf("FAIL merge: %s\n", Report.szError);
        return 1;
    }
    SCheck Check;
    memset(&Check, 0, sizeof(Check));
    Check.pDisc = pDisc;
    Check.lDisc = lDisc;
    Check.pPc = pPc;
    Check.lPc = lPc;
    Check.pOut = pOut;
    Check.lOut = lOut;
    Check.lCorrections = Report.lCorrections;
    Check.bVerbose = argc > 3 && strcmp(argv[3], "-v") == 0;
    char szKey[1024] = "";
    Walk(pDisc, 0, lDisc, szKey, 0, CheckDiscKey, &Check);
    Walk(pPc, 0, lPc, szKey, 0, CheckPcKey, &Check);
    // The merged table again, with nothing to merge: the same bytes.
    uint8 *pAgain = 0;
    size_t lAgain = 0;
    if (!PcLocMerge(pOut, lOut, pOut, lOut, PCLOC_CORRECTIONS | PCLOC_INTERFACE_KEYS, PCLOC_TEMPLATE_PC, &pAgain, &lAgain, 0) || lAgain != lOut || memcmp(pAgain, pOut, lOut) != 0) {
        printf("FAIL the merged table does not round-trip\n");
        Check.lFailures++;
    }
    // The other two forms of the murder template, where the table has it.
    static const char s_szMurder[] = "NewsPaper/Texts/NewsPaperTextStats_Murder";
    const char *pszPcMurder = PcLocText(pPc, lPc, s_szMurder);
    const char *pszDiscMurder = PcLocText(pDisc, lDisc, s_szMurder);
    if (pszPcMurder && pszDiscMurder && strcmp(pszPcMurder, pszDiscMurder) != 0) {
        for (int iTemplate = PCLOC_TEMPLATE_LOGIC; iTemplate <= PCLOC_TEMPLATE_DISC; iTemplate++) {
            uint8 *pForm = 0;
            size_t lForm = 0;
            const char *pszForm = 0;
            if (PcLocMerge(pDisc, lDisc, pPc, lPc, PCLOC_CORRECTIONS, static_cast<EPcLocTemplate>(iTemplate), &pForm, &lForm, 0))
                pszForm = PcLocText(pForm, lForm, s_szMurder);
            const bool bOk = iTemplate == PCLOC_TEMPLATE_DISC
                ? pszForm && strcmp(pszForm, pszDiscMurder) == 0
                : pszForm && strstr(pszForm, "{set LinesInArticle\t= 85}") && !strstr(pszForm, "<kerning -40>") && strstr(pszForm, "\t\tThe victim was\n") && strlen(pszForm) + 25 == strlen(pszPcMurder);
            if (!bOk) {
                printf("FAIL %s: the %s form\n", s_szMurder, iTemplate == PCLOC_TEMPLATE_DISC ? "disc" : "logic");
                Check.lFailures++;
            }
            free(pForm);
        }
    }
    if (Check.lChanged != Report.lReplaced || Check.lAdded != Report.lAdded) {
        printf("FAIL report: %u replaced, %u added; the walk found %u and %u\n", Report.lReplaced, Report.lAdded, Check.lChanged, Check.lAdded);
        Check.lFailures++;
    }
    printf("%s: %u strings, %u take the PC text, %u PC-only added, %u to %u bytes, %u failures\n", argv[1], Check.lStrings, Check.lChanged,
        Check.lAdded, static_cast<unsigned>(lDisc), static_cast<unsigned>(lOut), Check.lFailures);
    free(pAgain);
    free(pOut);
    free(pDisc);
    free(pPc);
    return Check.lFailures ? 1 : 0;
}
