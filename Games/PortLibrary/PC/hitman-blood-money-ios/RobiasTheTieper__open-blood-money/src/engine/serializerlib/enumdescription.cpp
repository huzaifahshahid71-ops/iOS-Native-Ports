#include "engine/serializerlib/serializerstream.h"
#include "openblood/crt.h"

static inline int CompareName(const char *s1, const char *s2, uint32 length) {
    while (length--) {
        const int d = *s1 - *s2;
        if (d) {
            return d;
        }
        s1++;
        s2++;
    }
    return *s1;
}

// 0x00166578: ZEnumInfo::FindItem (96 bytes)
uint32 ZEnumInfo::FindItem(const char *name, const uint32 not_found) const {
    for (ZEnumEntry *pEntry = m_Last; pEntry; pEntry = pEntry->m_Prev) {
        if (strcmp(pEntry->m_Name, name) == 0) {
            return pEntry->m_Value;
        }
    }
    return not_found;
}

// 0x001665d8: ZEnumInfo::FindItem (100 bytes)
uint32 ZEnumInfo::FindItem(const char *name, const uint32 length, const uint32 not_found) const {
    for (ZEnumEntry *pEntry = m_Last; pEntry; pEntry = pEntry->m_Prev) {
        if (CompareName(pEntry->m_Name, name, length) == 0) {
            return pEntry->m_Value;
        }
    }
    return not_found;
}

// 0x0016663c: ZEnumInfo::FindItem (44 bytes)
const char *ZEnumInfo::FindItem(const uint32 value) const {
    for (ZEnumEntry *pEntry = m_Last; pEntry; pEntry = pEntry->m_Prev) {
        if (pEntry->m_Value == value) {
            return pEntry->m_Name;
        }
    }
    return 0;
}

