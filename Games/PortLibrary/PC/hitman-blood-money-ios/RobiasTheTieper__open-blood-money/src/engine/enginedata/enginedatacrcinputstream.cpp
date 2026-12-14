#include "engine/enginedata/enginedatacrcinputstream.h"

// 0x0014f550: ZEngineDataCRCInputStream::ZEngineDataCRCInputStream (48 bytes)
ZEngineDataCRCInputStream::ZEngineDataCRCInputStream(IInputStream &InputStream) : ZCRCInputStream(InputStream) {
}

// 0x0043d1cc: ZEngineDataCRCInputStream::~ZEngineDataCRCInputStream (16 bytes)
// 0x0043d1dc: ZEngineDataCRCInputStream::~ZEngineDataCRCInputStream (32 bytes)
// Both are emitted by the compiler from the inline destructor in the unit header.
