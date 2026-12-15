#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZRAWDATA_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZRAWDATA_H

#include "openblood/engine_types.h"

// Owning byte buffer exchanged with the property system. The inline
// constructor in ZROOM clears only the data pointer and the inline destructor
// frees it with operator delete, so no out-of-line copies exist in the ELF.
struct ZRawData {
    void *m_Data;
    uint32 m_Size;

    ZRawData() : m_Data(0) {}
    ~ZRawData() { delete m_Data; }
};

typedef char check_zrawdata_size[(sizeof(void *) != 4 || (sizeof(ZRawData) == 8)) ? 1 : -1];

#endif
