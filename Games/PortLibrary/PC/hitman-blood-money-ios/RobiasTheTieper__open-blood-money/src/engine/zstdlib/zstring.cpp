#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"

// 0x001250d4: striwcmp (404 bytes)
int striwcmp(const char *str, const char *wildcard) {
    char *pString = const_cast<char *>(str);
    char *pWild = const_cast<char *>(wildcard);
    while (*pWild) {
        if (*pWild == '*') {
            pWild++;
            char *pNext = strchr(pWild, '*');
            if (pNext == 0) {
                return stricmpend(pString, pWild);
            }
            unsigned int lLen = pNext - pWild;
            if (lLen == 0) {
                return 0;
            }
            int lCount = strlen(pString) - lLen;
            if (lCount < 0) {
                return -1;
            }
            int bUse = 0;
            for (int a = 0; a != lCount + 1; a++) {
                if (memicmp(pWild, pString, lLen) == 0) {
                    bUse = 1;
                    break;
                }
                pString++;
            }
            if (!bUse) {
                return -1;
            }
            pWild = pNext;
        } else {
            char *pNext = strchr(pWild, '*');
            if (pNext == 0) {
                return strcasecmp(pWild, pString);
            }
            int lLen = pNext - pWild;
            if (memicmp(pWild, pString, lLen) != 0) {
                return -1;
            }
            pString += lLen;
            pWild = pNext;
        }
    }
    return 0;
}

// 0x00125268: stricmpend (120 bytes)
int stricmpend(const char *str, const char *substr) {
    unsigned int strLength = strlen(str);
    unsigned int substrLength = strlen(substr);
    if (strLength < substrLength) {
        return 1;
    }
    return strcasecmp(str + strLength - substrLength, substr);
}

// 0x001252e0: zdtoa (184 bytes)
char *zdtoa(double nr, int buffersize, char *buf) {
    static char buffer[128];
    if (isnan(nr)) {
        strcpy(buf, "NAN");
        return buf;
    }
    g_pSysInterface->BeforeFormat()->SPrintF(buffer, "%f", nr);
    strncpy(buf, buffer, buffersize);
    return buf;
}

// 0x00125398: zltoa (144 bytes)
char *zltoa(int nr, int buffersize, char *buf) {
    static char buffer[128];
    g_pSysInterface->BeforeFormat()->SPrintF(buffer, "%d", nr);
    strncpy(buf, buffer, buffersize);
    return buf;
}

// 0x00125428: AlphaiCompare (216 bytes)
bool AlphaiCompare(const char *pName1, const char *pName2) {
    if (strcasecmp(pName1, pName2) == 0) {
        return false;
    }
    int length1 = strlen(pName1);
    int length2 = strlen(pName2);
    int commonLength = length2 < length1 ? length2 : length1;
    int i;
    for (i = 0; i != commonLength; i++) {
        char char1 = pName1[i];
        char char2 = pName2[i];
        if (char1 >= 'A' && char1 <= 'Z') {
            char1 += 'a' - 'A';
        }
        if (char2 >= 'A' && char2 <= 'Z') {
            char2 += 'a' - 'A';
        }
        if (char2 < char1) {
            return true;
        }
        if (char1 != char2) {
            break;
        }
    }
    return pName2[i] == 0;
}

// 0x00125500: QSortAlphaCompare (48 bytes)
int QSortAlphaCompare(const void *pData1, const void *pData2) {
    const char *pName1 = *static_cast<const char *const *>(pData1);
    const char *pName2 = *static_cast<const char *const *>(pData2);
    return AlphaiCompare(pName1, pName2) ? 1 : -1;
}

// 0x00125530: stristr (148 bytes)
char *stristr(const char *pString, const char *pSubString) {
    int subLength = strlen(pSubString);
    int length = strlen(pString);
    if (length < subLength) {
        return 0;
    }
    const char *pLast = pString + length - subLength;
    while (pLast >= pString) {
        if (memicmp(pString, pSubString, subLength) == 0) {
            return const_cast<char *>(pString);
        }
        pString++;
    }
    return 0;
}

// 0x001255c4: UTC4ToUTF8 (224 bytes)
int UTC4ToUTF8(unsigned char *szUTF8, UTC4CHAR utc4) {
    if (utc4 < 0x80) {
        szUTF8[0] = utc4;
        szUTF8[1] = 0;
        return 1;
    }
    if (utc4 < 0x800) {
        szUTF8[0] = (utc4 >> 6) | 0xFFFFFFC0;
        szUTF8[1] = (utc4 & 0x3F) | 0xFFFFFF80;
        szUTF8[2] = 0;
        return 2;
    }
    if (utc4 <= 0xFFFF) {
        szUTF8[0] = (utc4 >> 12) | 0xFFFFFFE0;
        szUTF8[1] = ((utc4 >> 6) & 0x3F) | 0xFFFFFF80;
        szUTF8[2] = (utc4 & 0x3F) | 0xFFFFFF80;
        szUTF8[3] = 0;
        return 3;
    }
    szUTF8[0] = (utc4 >> 18) | 0xFFFFFFF0;
    szUTF8[1] = ((utc4 >> 12) & 0x3F) | 0xFFFFFF80;
    szUTF8[2] = ((utc4 >> 6) & 0x3F) | 0xFFFFFF80;
    szUTF8[3] = (utc4 & 0x3F) | 0xFFFFFF80;
    szUTF8[4] = 0;
    return 4;
}

// 0x001256a4: FindPrevUTF8Char (108 bytes)
const unsigned char *FindPrevUTF8Char(const unsigned char *szUTF8, int lMaxScan) {
    const unsigned char *pChar = szUTF8;
    const unsigned char *pLimit = lMaxScan > 0 ? szUTF8 - lMaxScan : 0;
    while (static_cast<char>(*pChar) < 0 && (*pChar & 0x40) == 0 && pLimit < pChar) {
        pChar--;
    }
    return pChar;
}

// 0x00125710: GetNextUTC4Char (192 bytes)
UTC4CHAR GetNextUTC4Char(const char *&utf8) {
    int utc;
    unsigned char firstoctet = utf8[0];
    if (firstoctet == 0) {
        return 0;
    }
    int mask = 0x80;
    int bitwidth = 1;
    while (firstoctet & mask) {
        mask >>= 1;
        bitwidth++;
    }
    int charwidth = bitwidth;
    if (bitwidth > 1) {
        charwidth = bitwidth - 1;
    }
    int b;
    int i;
    mask = 0xfe;
    b = bitwidth + 1;
    if (bitwidth < 7) {
        do {
            mask <<= 1;
        } while (b++ < 7);
    }
    utc = firstoctet & ~mask;
    for (i = 1; i < charwidth; i++) {
        b = static_cast<unsigned char>(utf8[i]) & 0x3f;
        utc <<= 6;
        utc |= b;
    }
    utf8 += charwidth;
    return utc;
}

// 0x001257d0: MYSTR::operator== (32 bytes)
bool MYSTR::operator==(const char *sz) {
    return strcmp(String, sz) == 0;
}

// 0x001257f0: MYSTR::operator= (100 bytes)
MYSTR &MYSTR::operator=(float nr) {
    char text[1152];
    *this = MYSTR(zdtoa(nr, 127, text));
    return *this;
}

// 0x00125854: MYSTR::operator= (96 bytes)
MYSTR &MYSTR::operator=(int nr) {
    char text[256];
    *this = MYSTR(zltoa(nr, 127, text));
    return *this;
}

// 0x001258b4: MYSTR::~MYSTR (20 bytes)
MYSTR::~MYSTR() {
    DeleteString();
}

// 0x001258c8: MYSTR::MYSTR (16 bytes)
MYSTR::MYSTR() {
    m_Buffer[0] = 0;
    String = m_Buffer;
}

// 0x001258d8: MYSTR::SetString (108 bytes)
void MYSTR::SetString(const char *InStr) {
    if (static_cast<unsigned int>(strlen(InStr) + 1) > sizeof(m_Buffer)) {
        String = new char[strlen(InStr) + 1];
    } else {
        String = m_Buffer;
    }
    strcpy(String, InStr);
}

// 0x00125944: MYSTR::DeleteString (48 bytes)
void MYSTR::DeleteString() {
    if (String != m_Buffer) {
        delete String;
    }
}

// 0x00125974: MYSTR::MYSTR (32 bytes)
MYSTR::MYSTR(const char *InStr) {
    if (InStr == 0) {
        SetString("");
    } else {
        SetString(InStr);
    }
}

// 0x00125994: MYSTR::MYSTR (68 bytes)
MYSTR::MYSTR(const MYSTR &InStr) {
    if (InStr.String != 0) {
        SetString(InStr);
    } else {
        SetString("");
    }
}

// 0x001259d8: MYSTR::Length (24 bytes)
unsigned int MYSTR::Length() const {
    return strlen(String);
}

// 0x001259f0: MYSTR::operator= (100 bytes)
MYSTR &MYSTR::operator=(const MYSTR &InStr) {
    if (this != &InStr) {
        DeleteString();
        if (&InStr) {
            SetString(InStr);
        } else {
            SetString("");
        }
    }
    return *this;
}

// 0x00125a54: MYSTR::operator+= (212 bytes)
MYSTR &MYSTR::operator+=(const MYSTR &InStr) {
    if (this != &InStr && &InStr) {
        if (String == m_Buffer && strlen(String) + strlen(InStr.String) + 1 < sizeof(m_Buffer)) {
            strcat(String, InStr.String);
        } else {
            char *joined = new char[strlen(String) + strlen(InStr.String) + 1];
            strcpy(joined, String);
            strcat(joined, InStr.String);
            DeleteString();
            String = joined;
        }
    }
    return *this;
}

// 0x00125b28: MYSTR::operator+ (148 bytes)
MYSTR MYSTR::operator+(const MYSTR &InStr) const {
    if (this != &InStr && &InStr != 0) {
        MYSTR sResult = MYSTR(String);
        sResult += InStr;
        return sResult;
    }
    return *this;
}

// 0x00125bbc: MYSTR::operator char* (8 bytes)
MYSTR::operator char *() const {
    return String;
}

// 0x00125bc4: MYSTR::ToLower (100 bytes)
void MYSTR::ToLower() {
    for (unsigned int i = 0; i < strlen(String); i++) {
        signed char letter = String[i];
        if (letter >= 'A' && letter <= 'Z') {
            String[i] = letter + ('a' - 'A');
        }
    }
}

// 0x00125c28: MYSTR::ToUpper (100 bytes)
void MYSTR::ToUpper() {
    for (unsigned int i = 0; i < strlen(String); i++) {
        signed char letter = String[i];
        if (letter >= 'a' && letter <= 'z') {
            String[i] = letter - ('a' - 'A');
        }
    }
}

