#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSTRING_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSTRING_H

#include "openblood/engine_types.h"

struct MYSTR {
private:
#if !defined(OPENBLOOD_HOST_TEST)
    char *String;                            // 0x00
#else
    uint32 String;                           // 4-byte host layout placeholder
#endif
    char m_Buffer[124];                      // 0x04

    void SetString(const char *InStr);
    void DeleteString();
public:
    MYSTR();
    MYSTR(const char *InStr);
    MYSTR(const MYSTR &InStr);
    ~MYSTR();
    MYSTR &operator=(const MYSTR &InStr);
    MYSTR &operator=(float nr);
    MYSTR &operator=(int nr);
    MYSTR &operator+=(const MYSTR &InStr);
    MYSTR operator+(const MYSTR &InStr) const;
    bool operator==(const char *sz);
    void ToLower();
    void ToUpper();
    unsigned int Length() const;
    operator char *() const;
    char *AsChar() { return String; }
};

int striwcmp(const char *str, const char *wildcard);
int stricmpend(const char *str, const char *substr);
char *zdtoa(double nr, int buffersize, char *buf);
char *zltoa(int nr, int buffersize, char *buf);
bool AlphaiCompare(const char *pName1, const char *pName2);
int QSortAlphaCompare(const void *pData1, const void *pData2);
char *stristr(const char *pString, const char *pSubString);
int UTC4ToUTF8(unsigned char *szUTF8, UTC4CHAR utc4);
const unsigned char *FindPrevUTF8Char(const unsigned char *szUTF8, int lMaxScan);
UTC4CHAR GetNextUTC4Char(const char *&utf8);

#endif
