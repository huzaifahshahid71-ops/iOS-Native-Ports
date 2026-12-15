#include "engine/mods/_sdl/modjson.h"

struct SJsonParser {
    const char *pCur;
    const char *pEnd;
    int32 lDepth;
    uint32 lNodes;
};

enum {
    UNICODE_REPLACEMENT = 0xfffd,
    UTF16_HIGH_FIRST = 0xd800,
    UTF16_HIGH_LAST = 0xdbff,
    UTF16_LOW_FIRST = 0xdc00,
    UTF16_LOW_LAST = 0xdfff
};

static char *DupString(const char *pszText, size_t lLength)
{
    char *pszCopy = static_cast<char *>(SDL_malloc(lLength + 1));
    if (!pszCopy)
        return 0;
    if (lLength)
        SDL_memcpy(pszCopy, pszText, lLength);
    pszCopy[lLength] = 0;
    return pszCopy;
}

static SModJson *AllocNode(EModJsonType eType)
{
    SModJson *pNode = static_cast<SModJson *>(SDL_calloc(1, sizeof(SModJson)));
    if (pNode)
        pNode->eType = eType;
    return pNode;
}

SModJson *ModJsonNewNull()
{
    return AllocNode(MOD_JSON_NULL);
}

SModJson *ModJsonNewBool(bool bValue)
{
    SModJson *pNode = AllocNode(MOD_JSON_BOOL);
    if (pNode)
        pNode->bValue = bValue;
    return pNode;
}

SModJson *ModJsonNewNumber(double fValue)
{
    SModJson *pNode = AllocNode(MOD_JSON_NUMBER);
    if (pNode)
        pNode->fValue = fValue;
    return pNode;
}

SModJson *ModJsonNewString(const char *pszValue)
{
    SModJson *pNode = AllocNode(MOD_JSON_STRING);
    if (!pNode)
        return 0;
    const char *pszSafe = pszValue ? pszValue : "";
    pNode->pszValue = DupString(pszSafe, SDL_strlen(pszSafe));
    if (!pNode->pszValue) {
        SDL_free(pNode);
        return 0;
    }
    return pNode;
}

SModJson *ModJsonNewArray()
{
    return AllocNode(MOD_JSON_ARRAY);
}

SModJson *ModJsonNewObject()
{
    return AllocNode(MOD_JSON_OBJECT);
}

SModJson *ModJsonClone(const SModJson *pValue)
{
    if (!pValue)
        return 0;
    switch (pValue->eType) {
    case MOD_JSON_NULL:
        return ModJsonNewNull();
    case MOD_JSON_BOOL:
        return ModJsonNewBool(pValue->bValue);
    case MOD_JSON_NUMBER:
        return ModJsonNewNumber(pValue->fValue);
    case MOD_JSON_STRING:
        return ModJsonNewString(pValue->pszValue);
    case MOD_JSON_ARRAY: {
        SModJson *pCopy = ModJsonNewArray();
        if (!pCopy)
            return 0;
        for (uint32 i = 0; i < pValue->lCount; i++) {
            SModJson *pItem = ModJsonClone(pValue->ppItems[i]);
            if (!pItem || !ModJsonArrayPush(pCopy, pItem)) {
                ModJsonFree(pItem);
                ModJsonFree(pCopy);
                return 0;
            }
        }
        return pCopy;
    }
    case MOD_JSON_OBJECT: {
        SModJson *pCopy = ModJsonNewObject();
        if (!pCopy)
            return 0;
        for (uint32 i = 0; i < pValue->lCount; i++) {
            SModJson *pChild = ModJsonClone(pValue->pMembers[i].pValue);
            if (!pChild || !ModJsonObjectSet(pCopy, pValue->pMembers[i].pszKey, pChild)) {
                ModJsonFree(pChild);
                ModJsonFree(pCopy);
                return 0;
            }
        }
        return pCopy;
    }
    default:
        return ModJsonNewNull();
    }
}

bool ModJsonArrayPush(SModJson *pArray, SModJson *pItem)
{
    if (!pArray || pArray->eType != MOD_JSON_ARRAY || !pItem)
        return false;
    if (pArray->lCount == pArray->lCapacity) {
        uint32 lNext = pArray->lCapacity ? pArray->lCapacity * 2 : 8;
        SModJson **ppNew = static_cast<SModJson **>(SDL_realloc(pArray->ppItems, lNext * sizeof(SModJson *)));
        if (!ppNew)
            return false;
        pArray->ppItems = ppNew;
        pArray->lCapacity = lNext;
    }
    pArray->ppItems[pArray->lCount++] = pItem;
    return true;
}

bool ModJsonObjectSet(SModJson *pObject, const char *pszKey, SModJson *pValue)
{
    if (!pObject || pObject->eType != MOD_JSON_OBJECT || !pszKey || !pValue)
        return false;
    for (uint32 i = 0; i < pObject->lCount; i++) {
        if (SDL_strcmp(pObject->pMembers[i].pszKey, pszKey) == 0) {
            ModJsonFree(pObject->pMembers[i].pValue);
            pObject->pMembers[i].pValue = pValue;
            return true;
        }
    }
    if (pObject->lCount == pObject->lCapacity) {
        uint32 lNext = pObject->lCapacity ? pObject->lCapacity * 2 : 8;
        SModJsonMember *pNew = static_cast<SModJsonMember *>(SDL_realloc(pObject->pMembers, lNext * sizeof(SModJsonMember)));
        if (!pNew)
            return false;
        pObject->pMembers = pNew;
        pObject->lCapacity = lNext;
    }
    char *pszCopy = DupString(pszKey, SDL_strlen(pszKey));
    if (!pszCopy)
        return false;
    pObject->pMembers[pObject->lCount].pszKey = pszCopy;
    pObject->pMembers[pObject->lCount].pValue = pValue;
    pObject->lCount++;
    return true;
}

void ModJsonFree(SModJson *pValue)
{
    if (!pValue)
        return;
    if (pValue->eType == MOD_JSON_STRING) {
        SDL_free(pValue->pszValue);
    } else if (pValue->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pValue->lCount; i++)
            ModJsonFree(pValue->ppItems[i]);
        SDL_free(pValue->ppItems);
    } else if (pValue->eType == MOD_JSON_OBJECT) {
        for (uint32 i = 0; i < pValue->lCount; i++) {
            SDL_free(pValue->pMembers[i].pszKey);
            ModJsonFree(pValue->pMembers[i].pValue);
        }
        SDL_free(pValue->pMembers);
    }
    SDL_free(pValue);
}

static void SkipSpace(SJsonParser *p)
{
    while (p->pCur < p->pEnd) {
        unsigned char c = static_cast<unsigned char>(*p->pCur);
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            p->pCur++;
            continue;
        }
        // A UTF-8 BOM (meant for the start of a file) is skipped like
        // whitespace, wherever whitespace may appear.
        if (p->pCur + 2 < p->pEnd && static_cast<uint8>(p->pCur[0]) == 0xef &&
            static_cast<uint8>(p->pCur[1]) == 0xbb && static_cast<uint8>(p->pCur[2]) == 0xbf) {
            p->pCur += 3;
            continue;
        }
        break;
    }
}

static int32 HexDigit(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F')
        return 10 + (c - 'A');
    return -1;
}

static bool ReadHex4(const char *pCur, const char *pEnd, uint32 *plCode)
{
    if (pCur + 4 > pEnd)
        return false;
    uint32 lCode = 0;
    for (int i = 0; i < 4; i++) {
        int32 d = HexDigit(pCur[i]);
        if (d < 0)
            return false;
        lCode = (lCode << 4) | static_cast<uint32>(d);
    }
    *plCode = lCode;
    return true;
}

static bool AppendUtf8(char **ppBuf, size_t *plLen, size_t *plCap, uint32 lCode)
{
    char aBytes[4];
    size_t lCount = 0;
    if (lCode <= 0x7f) {
        aBytes[0] = static_cast<char>(lCode);
        lCount = 1;
    } else if (lCode <= 0x7ff) {
        aBytes[0] = static_cast<char>(0xc0 | (lCode >> 6));
        aBytes[1] = static_cast<char>(0x80 | (lCode & 0x3f));
        lCount = 2;
    } else if (lCode <= 0xffff) {
        aBytes[0] = static_cast<char>(0xe0 | (lCode >> 12));
        aBytes[1] = static_cast<char>(0x80 | ((lCode >> 6) & 0x3f));
        aBytes[2] = static_cast<char>(0x80 | (lCode & 0x3f));
        lCount = 3;
    } else {
        aBytes[0] = static_cast<char>(0xf0 | (lCode >> 18));
        aBytes[1] = static_cast<char>(0x80 | ((lCode >> 12) & 0x3f));
        aBytes[2] = static_cast<char>(0x80 | ((lCode >> 6) & 0x3f));
        aBytes[3] = static_cast<char>(0x80 | (lCode & 0x3f));
        lCount = 4;
    }
    if (*plLen + lCount + 1 > *plCap) {
        size_t lNext = *plCap ? *plCap * 2 : 32;
        while (lNext < *plLen + lCount + 1)
            lNext *= 2;
        char *pNew = static_cast<char *>(SDL_realloc(*ppBuf, lNext));
        if (!pNew)
            return false;
        *ppBuf = pNew;
        *plCap = lNext;
    }
    SDL_memcpy(*ppBuf + *plLen, aBytes, lCount);
    *plLen += lCount;
    (*ppBuf)[*plLen] = 0;
    return true;
}

static char *ParseRawString(SJsonParser *p)
{
    if (p->pCur >= p->pEnd || *p->pCur != '"')
        return 0;
    p->pCur++;
    size_t lCap = 32;
    size_t lLen = 0;
    char *pBuf = static_cast<char *>(SDL_malloc(lCap));
    if (!pBuf)
        return 0;
    pBuf[0] = 0;
    while (p->pCur < p->pEnd) {
        char c = *p->pCur++;
        if (c == '"')
            return pBuf;
        if (c == '\\') {
            if (p->pCur >= p->pEnd)
                break;
            char e = *p->pCur++;
            switch (e) {
            case '"':
                c = '"';
                break;
            case '\\':
                c = '\\';
                break;
            case '/':
                c = '/';
                break;
            case 'b':
                c = '\b';
                break;
            case 'f':
                c = '\f';
                break;
            case 'n':
                c = '\n';
                break;
            case 'r':
                c = '\r';
                break;
            case 't':
                c = '\t';
                break;
            case 'u': {
                uint32 lCode = 0;
                if (!ReadHex4(p->pCur, p->pEnd, &lCode) || lCode == 0) {
                    SDL_free(pBuf);
                    return 0;
                }
                p->pCur += 4;
                if (lCode >= UTF16_HIGH_FIRST && lCode <= UTF16_HIGH_LAST) {
                    // A high surrogate takes the low one of an immediately
                    // following \uXXXX; on its own it is U+FFFD.
                    uint32 lLow = 0;
                    if (p->pCur + 6 <= p->pEnd && p->pCur[0] == '\\' && p->pCur[1] == 'u' &&
                        ReadHex4(p->pCur + 2, p->pEnd, &lLow) && lLow >= UTF16_LOW_FIRST && lLow <= UTF16_LOW_LAST) {
                        p->pCur += 6;
                        lCode = 0x10000 + ((lCode - UTF16_HIGH_FIRST) << 10) + (lLow - UTF16_LOW_FIRST);
                    } else {
                        lCode = UNICODE_REPLACEMENT;
                    }
                } else if (lCode >= UTF16_LOW_FIRST && lCode <= UTF16_LOW_LAST) {
                    lCode = UNICODE_REPLACEMENT;
                }
                if (!AppendUtf8(&pBuf, &lLen, &lCap, lCode)) {
                    SDL_free(pBuf);
                    return 0;
                }
                continue;
            }
            default:
                SDL_free(pBuf);
                return 0;
            }
        } else if (static_cast<unsigned char>(c) < 0x20) {
            // RFC 8259: control characters must be escaped.
            SDL_free(pBuf);
            return 0;
        }
        if (lLen + 2 > lCap) {
            lCap *= 2;
            char *pNew = static_cast<char *>(SDL_realloc(pBuf, lCap));
            if (!pNew) {
                SDL_free(pBuf);
                return 0;
            }
            pBuf = pNew;
        }
        pBuf[lLen++] = c;
        pBuf[lLen] = 0;
    }
    SDL_free(pBuf);
    return 0;
}

static SModJson *ParseValue(SJsonParser *p);

static SModJson *ParseArray(SJsonParser *p)
{
    p->pCur++; // '['
    SModJson *pArray = ModJsonNewArray();
    if (!pArray)
        return 0;
    SkipSpace(p);
    if (p->pCur < p->pEnd && *p->pCur == ']') {
        p->pCur++;
        return pArray;
    }
    for (;;) {
        SkipSpace(p);
        SModJson *pItem = ParseValue(p);
        if (!pItem || !ModJsonArrayPush(pArray, pItem)) {
            ModJsonFree(pItem);
            ModJsonFree(pArray);
            return 0;
        }
        SkipSpace(p);
        if (p->pCur >= p->pEnd) {
            ModJsonFree(pArray);
            return 0;
        }
        if (*p->pCur == ']') {
            p->pCur++;
            return pArray;
        }
        if (*p->pCur != ',') {
            ModJsonFree(pArray);
            return 0;
        }
        p->pCur++;
    }
}

static SModJson *ParseObject(SJsonParser *p)
{
    p->pCur++; // '{'
    SModJson *pObject = ModJsonNewObject();
    if (!pObject)
        return 0;
    SkipSpace(p);
    if (p->pCur < p->pEnd && *p->pCur == '}') {
        p->pCur++;
        return pObject;
    }
    uint32 lMembers = 0;
    for (;;) {
        if (++lMembers > MOD_JSON_MAX_MEMBERS) {
            ModJsonFree(pObject);
            return 0;
        }
        SkipSpace(p);
        char *pszKey = ParseRawString(p);
        if (!pszKey) {
            ModJsonFree(pObject);
            return 0;
        }
        SkipSpace(p);
        if (p->pCur >= p->pEnd || *p->pCur != ':') {
            SDL_free(pszKey);
            ModJsonFree(pObject);
            return 0;
        }
        p->pCur++;
        SkipSpace(p);
        SModJson *pVal = ParseValue(p);
        if (!pVal || !ModJsonObjectSet(pObject, pszKey, pVal)) {
            SDL_free(pszKey);
            ModJsonFree(pVal);
            ModJsonFree(pObject);
            return 0;
        }
        SDL_free(pszKey);
        SkipSpace(p);
        if (p->pCur >= p->pEnd) {
            ModJsonFree(pObject);
            return 0;
        }
        if (*p->pCur == '}') {
            p->pCur++;
            return pObject;
        }
        if (*p->pCur != ',') {
            ModJsonFree(pObject);
            return 0;
        }
        p->pCur++;
    }
}

static SModJson *ParseNumber(SJsonParser *p)
{
    const char *pStart = p->pCur;
    if (*p->pCur == '-')
        p->pCur++;
    if (p->pCur >= p->pEnd || !SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
        return 0;
    while (p->pCur < p->pEnd && SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
        p->pCur++;
    if (p->pCur < p->pEnd && *p->pCur == '.') {
        p->pCur++;
        if (p->pCur >= p->pEnd || !SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
            return 0;
        while (p->pCur < p->pEnd && SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
            p->pCur++;
    }
    if (p->pCur < p->pEnd && (*p->pCur == 'e' || *p->pCur == 'E')) {
        p->pCur++;
        if (p->pCur < p->pEnd && (*p->pCur == '+' || *p->pCur == '-'))
            p->pCur++;
        if (p->pCur >= p->pEnd || !SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
            return 0;
        while (p->pCur < p->pEnd && SDL_isdigit(static_cast<unsigned char>(*p->pCur)))
            p->pCur++;
    }
    char szNum[64];
    size_t lLen = static_cast<size_t>(p->pCur - pStart);
    if (lLen >= sizeof(szNum))
        lLen = sizeof(szNum) - 1;
    SDL_memcpy(szNum, pStart, lLen);
    szNum[lLen] = 0;
    return ModJsonNewNumber(SDL_strtod(szNum, 0));
}

static SModJson *ParseValue(SJsonParser *p)
{
    if (p->lDepth >= MOD_JSON_MAX_DEPTH || ++p->lNodes > MOD_JSON_MAX_NODES)
        return 0;
    SkipSpace(p);
    if (p->pCur >= p->pEnd)
        return 0;
    p->lDepth++;
    SModJson *pResult = 0;
    char c = *p->pCur;
    if (c == '{') {
        pResult = ParseObject(p);
    } else if (c == '[') {
        pResult = ParseArray(p);
    } else if (c == '"') {
        char *psz = ParseRawString(p);
        if (psz) {
            pResult = AllocNode(MOD_JSON_STRING);
            if (pResult)
                pResult->pszValue = psz;
            else
                SDL_free(psz);
        }
    } else if (c == 't' && p->pCur + 4 <= p->pEnd && SDL_memcmp(p->pCur, "true", 4) == 0) {
        p->pCur += 4;
        pResult = ModJsonNewBool(true);
    } else if (c == 'f' && p->pCur + 5 <= p->pEnd && SDL_memcmp(p->pCur, "false", 5) == 0) {
        p->pCur += 5;
        pResult = ModJsonNewBool(false);
    } else if (c == 'n' && p->pCur + 4 <= p->pEnd && SDL_memcmp(p->pCur, "null", 4) == 0) {
        p->pCur += 4;
        pResult = ModJsonNewNull();
    } else if (c == '-' || SDL_isdigit(static_cast<unsigned char>(c))) {
        pResult = ParseNumber(p);
    }
    p->lDepth--;
    return pResult;
}

SModJson *ModJsonParse(const char *pszText, size_t lLength)
{
    if (!pszText)
        return 0;
    SJsonParser Parser = { pszText, pszText + lLength, 0, 0 };
    SModJson *pRoot = ParseValue(&Parser);
    if (!pRoot)
        return 0;
    SkipSpace(&Parser);
    if (Parser.pCur != Parser.pEnd) {
        ModJsonFree(pRoot);
        return 0;
    }
    return pRoot;
}

SModJson *ModJsonLoadFile(const char *pszPath, size_t lMaxSize)
{
    if (!pszPath || !pszPath[0])
        return 0;
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszPath, &Info) || Info.type != SDL_PATHTYPE_FILE ||
        static_cast<Uint64>(Info.size) > static_cast<Uint64>(lMaxSize)) {
        return 0;
    }
    size_t lSize = 0;
    void *pData = SDL_LoadFile(pszPath, &lSize);
    if (!pData)
        return 0;
    SModJson *pRoot = lSize <= lMaxSize ? ModJsonParse(static_cast<const char *>(pData), lSize) : 0;
    SDL_free(pData);
    return pRoot;
}

const SModJson *ModJsonGet(const SModJson *pObject, const char *pszKey)
{
    if (!pObject || pObject->eType != MOD_JSON_OBJECT || !pszKey)
        return 0;
    for (uint32 i = 0; i < pObject->lCount; i++) {
        if (SDL_strcmp(pObject->pMembers[i].pszKey, pszKey) == 0)
            return pObject->pMembers[i].pValue;
    }
    return 0;
}

SModJson *ModJsonGetMut(SModJson *pObject, const char *pszKey)
{
    return const_cast<SModJson *>(ModJsonGet(pObject, pszKey));
}

const char *ModJsonString(const SModJson *pObject, const char *pszKey, const char *pszDefault)
{
    const SModJson *pVal = ModJsonGet(pObject, pszKey);
    if (pVal && pVal->eType == MOD_JSON_STRING && pVal->pszValue)
        return pVal->pszValue;
    return pszDefault;
}

double ModJsonNumber(const SModJson *pObject, const char *pszKey, double fDefault)
{
    const SModJson *pVal = ModJsonGet(pObject, pszKey);
    if (pVal && pVal->eType == MOD_JSON_NUMBER)
        return pVal->fValue;
    return fDefault;
}

bool ModJsonBool(const SModJson *pObject, const char *pszKey, bool bDefault)
{
    const SModJson *pVal = ModJsonGet(pObject, pszKey);
    if (pVal && pVal->eType == MOD_JSON_BOOL)
        return pVal->bValue;
    return bDefault;
}

struct SJsonWriter {
    char *pBuf;
    size_t lLen;
    size_t lCap;
    bool bPretty;
    bool bFailed;
};

static void WriteBytes(SJsonWriter *w, const char *pText, size_t lCount)
{
    if (w->bFailed || !lCount)
        return;
    if (w->lLen + lCount + 1 > w->lCap) {
        size_t lNext = w->lCap ? w->lCap * 2 : 256;
        while (lNext < w->lLen + lCount + 1)
            lNext *= 2;
        char *pNew = static_cast<char *>(SDL_realloc(w->pBuf, lNext));
        if (!pNew) {
            w->bFailed = true;
            return;
        }
        w->pBuf = pNew;
        w->lCap = lNext;
    }
    SDL_memcpy(w->pBuf + w->lLen, pText, lCount);
    w->lLen += lCount;
    w->pBuf[w->lLen] = 0;
}

static void WriteStr(SJsonWriter *w, const char *psz)
{
    WriteBytes(w, psz, SDL_strlen(psz));
}

static void WriteIndent(SJsonWriter *w, int32 lIndent)
{
    if (!w->bPretty)
        return;
    for (int32 i = 0; i < lIndent; i++)
        WriteBytes(w, "  ", 2);
}

static void WriteQuoted(SJsonWriter *w, const char *psz)
{
    WriteBytes(w, "\"", 1);
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(psz ? psz : ""); *p; p++) {
        switch (*p) {
        case '"':
            WriteBytes(w, "\\\"", 2);
            break;
        case '\\':
            WriteBytes(w, "\\\\", 2);
            break;
        case '\b':
            WriteBytes(w, "\\b", 2);
            break;
        case '\f':
            WriteBytes(w, "\\f", 2);
            break;
        case '\n':
            WriteBytes(w, "\\n", 2);
            break;
        case '\r':
            WriteBytes(w, "\\r", 2);
            break;
        case '\t':
            WriteBytes(w, "\\t", 2);
            break;
        default:
            if (*p < 0x20) {
                char szEsc[8];
                SDL_snprintf(szEsc, sizeof(szEsc), "\\u%04x", *p);
                WriteStr(w, szEsc);
            } else {
                WriteBytes(w, reinterpret_cast<const char *>(p), 1);
            }
            break;
        }
    }
    WriteBytes(w, "\"", 1);
}

static void WriteNode(SJsonWriter *w, const SModJson *pNode, int32 lIndent)
{
    if (!pNode || pNode->eType == MOD_JSON_NULL) {
        WriteStr(w, "null");
        return;
    }
    switch (pNode->eType) {
    case MOD_JSON_BOOL:
        WriteStr(w, pNode->bValue ? "true" : "false");
        break;
    case MOD_JSON_NUMBER: {
        char szNum[64];
        double f = pNode->fValue;
        if (SDL_isnan(f) || SDL_isinf(f)) {
            WriteStr(w, "null");
        } else {
            // The range test comes first: converting a double outside the
            // int64 range (1e300) is undefined behaviour.
            if (f >= -9007199254740992.0 && f <= 9007199254740992.0 && static_cast<double>(static_cast<int64>(f)) == f)
                SDL_snprintf(szNum, sizeof(szNum), "%lld", static_cast<long long>(static_cast<int64>(f)));
            else
                SDL_snprintf(szNum, sizeof(szNum), "%.15g", f);
            WriteStr(w, szNum);
        }
        break;
    }
    case MOD_JSON_STRING:
        WriteQuoted(w, pNode->pszValue);
        break;
    case MOD_JSON_ARRAY:
        if (pNode->lCount == 0) {
            WriteStr(w, "[]");
            break;
        }
        WriteBytes(w, "[", 1);
        if (w->bPretty)
            WriteBytes(w, "\n", 1);
        for (uint32 i = 0; i < pNode->lCount; i++) {
            WriteIndent(w, lIndent + 1);
            WriteNode(w, pNode->ppItems[i], lIndent + 1);
            if (i + 1 < pNode->lCount)
                WriteBytes(w, ",", 1);
            if (w->bPretty)
                WriteBytes(w, "\n", 1);
        }
        WriteIndent(w, lIndent);
        WriteBytes(w, "]", 1);
        break;
    case MOD_JSON_OBJECT:
        if (pNode->lCount == 0) {
            WriteStr(w, "{}");
            break;
        }
        WriteBytes(w, "{", 1);
        if (w->bPretty)
            WriteBytes(w, "\n", 1);
        for (uint32 i = 0; i < pNode->lCount; i++) {
            WriteIndent(w, lIndent + 1);
            WriteQuoted(w, pNode->pMembers[i].pszKey);
            WriteStr(w, w->bPretty ? ": " : ":");
            WriteNode(w, pNode->pMembers[i].pValue, lIndent + 1);
            if (i + 1 < pNode->lCount)
                WriteBytes(w, ",", 1);
            if (w->bPretty)
                WriteBytes(w, "\n", 1);
        }
        WriteIndent(w, lIndent);
        WriteBytes(w, "}", 1);
        break;
    default:
        WriteStr(w, "null");
        break;
    }
}

char *ModJsonSerialize(const SModJson *pValue, bool bPretty)
{
    SJsonWriter w = { 0, 0, 0, bPretty, false };
    WriteNode(&w, pValue, 0);
    if (bPretty)
        WriteBytes(&w, "\n", 1);
    if (w.bFailed) {
        SDL_free(w.pBuf);
        return 0;
    }
    if (!w.pBuf)
        return DupString("null", 4);
    return w.pBuf;
}
