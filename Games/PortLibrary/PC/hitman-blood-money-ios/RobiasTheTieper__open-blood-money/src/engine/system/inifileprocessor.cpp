#include "engine/system/inifileprocessor.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"

// 0x0012d838: IsSpace (52 bytes)
static bool IsSpace(const char c) {
    if (c == ' ') {
        return true;
    }
    if (c == '\t') {
        return true;
    }
    if (c == '\r') {
        return true;
    }
    return c == '\n';
}

// 0x0012d86c: CopyName (124 bytes)
static const char *CopyName(char *pszDst, const char *pszSrc) {
    while (IsSpace(*pszSrc)) {
        pszSrc++;
    }
    unsigned char raw;
    char c;
    while (raw = *pszSrc, c = raw, c != 0 && !IsSpace(c)) {
        *pszDst = raw;
        pszSrc++;
        pszDst++;
    }
    *pszDst = 0;
    return pszSrc;
}

// 0x0012d8e8: CopyArgs (136 bytes)
static const char *CopyArgs(char *pszDst, const char *pszSrc) {
    while (IsSpace(*pszSrc)) {
        pszSrc++;
    }
    while (*pszSrc != 0) {
        *pszDst++ = *pszSrc++;
    }
    *pszDst = 0;
    return pszSrc;
}

// 0x0012d970: RemoveTrailingSpaces (88 bytes)
void RemoveTrailingSpaces(char *pszSrc) {
    const int length = strlen(pszSrc);
    if (length > 0) {
        char *pszEnd = pszSrc + length - 1;
        while (pszEnd != pszSrc && IsSpace(*pszEnd)) {
            *pszEnd = 0;
            pszEnd--;
        }
    }
}

// 0x0012d9c8: ParseOptionLine (144 bytes)
static void ParseOptionLine(const char *pszLine, char *pszName, char *pszArgs) {
    char szLine[0x200];
    if (strlen(pszLine) < 0x1ff) {
        strcpy(szLine, pszLine);
        char *pszSeparator = strchr(szLine, '=');
        if (pszSeparator) {
            *pszSeparator = ' ';
        }
        const char *pszRest = CopyName(pszName, szLine);
        CopyArgs(pszArgs, pszRest);
        RemoveTrailingSpaces(pszArgs);
    }
}

// 0x0012da58: ZIniFileParserSimple::ZIniFileParserSimple (8 bytes)
ZIniFileParserSimple::ZIniFileParserSimple() {
}

// 0x0012da60: ZIniFileParserSimple::~ZIniFileParserSimple (8 bytes)
ZIniFileParserSimple::~ZIniFileParserSimple() {
}

// 0x0012da68: ZIniFileParserSimple::ProcessCmdLine (288 bytes)
MYSTR ZIniFileParserSimple::ProcessCmdLine(const char *szCmdLine) {
    MYSTR sCmdLine = szCmdLine;
    RemoveTrailingSpaces(sCmdLine);

    MYSTR sIniFile;
    if (*sCmdLine == '@') {
        sIniFile = static_cast<char *>(sCmdLine) + 1;
    } else {
        sIniFile = sCmdLine;
    }
    if (sIniFile == "") {
        sIniFile = "main.ini";
    }
    return sIniFile;
}

// 0x0012db88: ZIniFileParserSimple::ParseIniFile (272 bytes)
bool ZIniFileParserSimple::ParseIniFile(char *pszFileData) {
    char *pszOptions = pszFileData;
    char szLine[512];
    int n;
    char szName[512];
    char szArgs[512];

    while (*pszOptions) {
        while (*pszOptions != 0 && (*pszOptions == '\r' || *pszOptions == '\n')) {
            pszOptions++;
        }
        n = 0;
        while (*pszOptions != 0 && *pszOptions != '\r' && *pszOptions != '\n') {
            szLine[n] = *pszOptions;
            pszOptions++;
            n++;
        }
        szLine[n] = 0;
        RemoveTrailingSpaces(szLine);
        if (szLine[0] == '/' || szLine[1] == '/') {
            continue;
        }
        ParseOptionLine(szLine, szName, szArgs);
        g_pSysInterface->SetOption(szName, szArgs);
    }
    return true;
}
