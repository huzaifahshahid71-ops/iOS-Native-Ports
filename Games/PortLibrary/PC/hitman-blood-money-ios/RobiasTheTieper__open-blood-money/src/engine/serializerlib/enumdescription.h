#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_ENUMDESCRIPTION_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_ENUMDESCRIPTION_H

#include "openblood/engine_types.h"

struct ZEnumEntry {
    ZEnumEntry *m_Prev;                          // 0x0
    long m_Value;                                // 0x8
    const char *m_Name;                          // 0x10
};

struct ZEnumInfo {
    uint32 GetSize() const { return m_Size; }
    uint32 FindItem(const char *name, const uint32 not_found) const;
    uint32 FindItem(const char *name, const uint32 length, const uint32 not_found) const;
    const char *FindItem(const uint32 value) const;

    ZEnumEntry *m_Last; // 0x0
    const char *m_Name; // 0x4
    uint32 m_Size; // 0x8
};

typedef char check_zenuminfo_size[(sizeof(void *) != 4 || (sizeof(ZEnumInfo) == 0xc)) ? 1 : -1];

#endif
