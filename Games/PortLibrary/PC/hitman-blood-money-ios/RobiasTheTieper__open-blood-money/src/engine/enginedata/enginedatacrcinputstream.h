#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ENGINEDATACRCINPUTSTREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ENGINEDATACRCINPUTSTREAM_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/crcstream.h"

class ZEngineDataCRCInputStream : public ZCRCInputStream {
public:
    ZEngineDataCRCInputStream(IInputStream &InputStream);
    virtual ~ZEngineDataCRCInputStream() {}
};

typedef char check_zenginedatacrcinputstream_size[(sizeof(void *) != 4 || (sizeof(ZEngineDataCRCInputStream) == 0x4018)) ? 1 : -1];

#endif
