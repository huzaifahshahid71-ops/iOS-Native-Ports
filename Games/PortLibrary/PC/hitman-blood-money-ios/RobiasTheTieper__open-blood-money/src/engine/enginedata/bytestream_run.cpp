#include "engine/enginedata/bytestream_run.h"

// 0x0014d2f0: BS_Runtime::ZString::GetCStr (28 bytes)
const char *BS_Runtime::ZString::GetCStr(const unsigned char *baseptr, const ZStringDB *strdb) const {
    return reinterpret_cast<const char *>(baseptr + strdb->StringTable[ID].Offset);
}
