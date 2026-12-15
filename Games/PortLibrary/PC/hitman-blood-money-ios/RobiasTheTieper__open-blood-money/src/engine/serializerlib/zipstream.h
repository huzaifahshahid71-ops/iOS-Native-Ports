#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_ZIPSTREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_ZIPSTREAM_H

#include "engine/serializerlib/streambase.h"
#include "engine/zstdlib/filesystem.h"
#include "openblood/crt.h"

class ZIOInputStream : public IInputStream {
public:
    ZIOInputStream(IOFilesystem_t *pFilesystem, IOFSHandle_t *pHandle)
        : m_Filesystem(pFilesystem), m_Handle(pHandle) {}
    virtual ~ZIOInputStream();
    virtual size_t Read(void *address, const size_t size);

protected:
    // ZBigFile declares the read() virtual at vtable slot 17 (0x44).
    IOFilesystem_t *m_Filesystem;      // 0x4
    IOFSHandle_t *m_Handle;            // 0x8
};

#endif
