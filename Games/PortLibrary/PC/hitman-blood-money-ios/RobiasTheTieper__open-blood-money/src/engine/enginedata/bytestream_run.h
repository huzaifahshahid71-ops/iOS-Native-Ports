#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_BYTESTREAM_RUN_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_BYTESTREAM_RUN_H

#include "engine/enginedata/materialdescriptiondb.h"

namespace BS_Runtime {

struct ZStringData;

class ZStringDB {
public:
    ZArray<ZReference<ZStringData> > StringTable;
};

}

typedef char check_zstringdb_size[(sizeof(void *) != 4 || (sizeof(BS_Runtime::ZStringDB) == 4)) ? 1 : -1];

#endif
