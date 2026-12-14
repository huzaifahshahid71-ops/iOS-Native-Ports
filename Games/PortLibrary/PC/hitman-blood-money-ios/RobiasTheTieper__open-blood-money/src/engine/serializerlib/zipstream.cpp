#include "engine/serializerlib/zipstream.h"

// 0x0016af10: ZIOInputStream::~ZIOInputStream (84 bytes)
ZIOInputStream::~ZIOInputStream() {
    if (m_Filesystem) {
        m_Filesystem->close(m_Handle);
    }
}

// 0x0016afbc: ZIOInputStream::Read (56 bytes)
size_t ZIOInputStream::Read(void *address, const size_t size) {
    return m_Filesystem->read(m_Handle, address, size);
}

