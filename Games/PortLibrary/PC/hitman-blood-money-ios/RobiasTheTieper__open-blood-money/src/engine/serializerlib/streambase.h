#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_STREAMBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_STREAMBASE_H

#include "openblood/engine_types.h"
#include "openblood/crt.h"

class IOutputStream {
public:
    virtual ~IOutputStream() {}
    virtual void Write(const void *pData, const size_t lSize) = 0;
};

class IInputStream {
public:
    virtual ~IInputStream() {}
    virtual size_t Read(void *pData, const size_t lSize) = 0;
};

#endif
