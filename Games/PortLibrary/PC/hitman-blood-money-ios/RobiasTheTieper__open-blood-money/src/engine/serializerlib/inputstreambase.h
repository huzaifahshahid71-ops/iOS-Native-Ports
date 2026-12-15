#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_INPUTSTREAMBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_INPUTSTREAMBASE_H

#include "openblood/engine_types.h"

class ZInputStreamBase {
public:
    ZInputStreamBase() : m_ChangeEndianness(false) {}
    virtual ~ZInputStreamBase() {}

    uint32 Read(char *address, uint32 count) {
        return ReadRaw(address, count);
    }

    uint32 Read(uint8 *address, uint32 count) {
        return ReadRaw(reinterpret_cast<char *>(address), count);
    }

    uint32 Read(int16 *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(int16));
    }

    uint32 Read(uint16 *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(uint16));
    }

    uint32 Read(int32 *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(int32));
    }

    uint32 Read(uint32 *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(uint32));
    }

    uint32 Read(float *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(float));
    }

    uint32 Read(double *address, uint32 count) {
        return ReadElements(reinterpret_cast<char *>(address), count, sizeof(double));
    }

    template <class T> T Read() {
        T data;
        *this >> data;
        return data;
    }

    void SetBigEndian(bool big_endian) { m_ChangeEndianness = big_endian != false; }

    virtual uint32 ReadRaw(char *address, uint32 size) = 0;
    virtual uint32 ReadChangeEndianness(char *address, uint32 size, uint32 elementMask) = 0;

private:
    uint32 ReadElements(char *address, uint32 count, uint32 elementSize) {
        if (m_ChangeEndianness)
            return ReadChangeEndianness(address, count * elementSize, elementSize - 1);
        return ReadRaw(address, count * elementSize);
    }

    bool m_ChangeEndianness; // 0x4
};

inline ZInputStreamBase &operator>>(ZInputStreamBase &in, uint32 &v) {
    in.Read(&v, 1);
    return in;
}

typedef char check_zinputstreambase_size[(sizeof(void *) != 4 || (sizeof(ZInputStreamBase) == 0x8)) ? 1 : -1];

#endif
