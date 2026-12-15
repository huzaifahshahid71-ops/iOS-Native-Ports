#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZFILEPATH_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZFILEPATH_H

#include "openblood/engine_types.h"

class ZFilePath {
public:
    ZFilePath();
    ZFilePath(const char *path);
    bool IsEmpty() const;
    void Append(const ZFilePath &path);
    ZFilePath WithoutExtension() const;
    ZFilePath FileNamePart(bool bNeedExtension) const;
    void Clear();
    void SetValue(const char *path);
    const char *AsChar() { return m_Value; }

protected:
    char m_Value[260];                  // 0x000
    unsigned int m_CharCount;           // 0x104
};

typedef char check_zfilepath_size[(sizeof(ZFilePath) == 0x108) ? 1 : -1];

#endif
