#include "engine/zstdlib/zrtstring.h"
#include "openblood/crt.h"

// 0x00126bb8: ZRTString::Compare (60 bytes)
int ZRTString::Compare(const char *string) const {
    int result = string ? -1 : 0;
    if (m_StringObject) {
        result = 1;
        if (string) {
            return strcmp(GetString(), string);
        }
    }
    return result;
}
