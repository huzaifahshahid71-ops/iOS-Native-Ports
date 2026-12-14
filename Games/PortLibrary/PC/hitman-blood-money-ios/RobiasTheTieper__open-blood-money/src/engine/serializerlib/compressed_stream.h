#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_COMPRESSED_STREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_COMPRESSED_STREAM_H

#include "engine/serializerlib/streambase.h"

struct internal_state;

struct z_stream_s {
    unsigned char *next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char *next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char *msg;
    internal_state *state;
    void *(*zalloc)(void *, unsigned int, unsigned int);
    void (*zfree)(void *, void *);
    void *opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

typedef z_stream_s z_stream;

enum {
    Z_NO_FLUSH = 0,
    Z_STREAM_END = 1,
    Z_FINISH = 4,
    Z_DEFLATED = 8,
    Z_DEFAULT_STRATEGY = 0,
    Z_BEST_COMPRESSION = 9,
    MAX_WBITS = 15,
    MAX_MEM_LEVEL = 9
};

enum { COMPRESSED_STREAM_BUFFER_SIZE = 4096 };

class ZCompressedOutputStream : public IOutputStream {
public:
    ZCompressedOutputStream(IOutputStream &stream);
    virtual ~ZCompressedOutputStream();
    virtual void Write(const void *address, const size_t size);
private:
    IOutputStream &m_Stream;
    z_stream m_Parameters;
};

class ZCompressedInputStream : public IInputStream {
public:
    ZCompressedInputStream(IInputStream &stream);
    virtual ~ZCompressedInputStream();
    virtual size_t Read(void *address, const size_t size);
private:
    void FillBuffer();
    IInputStream &m_Stream;
    unsigned char m_Buffer[COMPRESSED_STREAM_BUFFER_SIZE];
    z_stream m_Parameters;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char z_stream_size_check[sizeof(z_stream) == 0x48 ? 1 : -1];
typedef char ZCompressedOutputStream_size_check[sizeof(ZCompressedOutputStream) == 0x50 ? 1 : -1];
typedef char ZCompressedInputStream_size_check[sizeof(ZCompressedInputStream) == 0x1050 ? 1 : -1];
#endif

#endif
