#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTBYTES_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PORTBYTES_H

// Little- and big-endian reads and writes of unaligned bytes, for the port's
// file readers (PC data, zips, GLB, PSS, WAV). Bytes in, values out: no
// alignment or host byte order is assumed. C headers only, so any port unit (the
// SDL-free PC data converters and their tests included) may include it.

#include <stdint.h>
#include <string.h>

static inline uint16_t PortReadU16LE(const void *pData)
{
    const uint8_t *p = static_cast<const uint8_t *>(pData);
    return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

static inline uint32_t PortReadU32LE(const void *pData)
{
    const uint8_t *p = static_cast<const uint8_t *>(pData);
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) | (static_cast<uint32_t>(p[2]) << 16) |
        (static_cast<uint32_t>(p[3]) << 24);
}

static inline int32_t PortReadS32LE(const void *pData)
{
    return static_cast<int32_t>(PortReadU32LE(pData));
}

static inline float PortReadF32LE(const void *pData)
{
    const uint32_t lBits = PortReadU32LE(pData);
    float fValue;
    memcpy(&fValue, &lBits, sizeof(fValue));
    return fValue;
}

static inline uint32_t PortReadU32BE(const void *pData)
{
    const uint8_t *p = static_cast<const uint8_t *>(pData);
    return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) | (static_cast<uint32_t>(p[2]) << 8) |
        static_cast<uint32_t>(p[3]);
}

static inline void PortWriteU16LE(void *pData, uint32_t lValue)
{
    uint8_t *p = static_cast<uint8_t *>(pData);
    p[0] = static_cast<uint8_t>(lValue);
    p[1] = static_cast<uint8_t>(lValue >> 8);
}

static inline void PortWriteU32LE(void *pData, uint32_t lValue)
{
    uint8_t *p = static_cast<uint8_t *>(pData);
    p[0] = static_cast<uint8_t>(lValue);
    p[1] = static_cast<uint8_t>(lValue >> 8);
    p[2] = static_cast<uint8_t>(lValue >> 16);
    p[3] = static_cast<uint8_t>(lValue >> 24);
}

static inline void PortWriteF32LE(void *pData, float fValue)
{
    uint32_t lBits;
    memcpy(&lBits, &fValue, sizeof(lBits));
    PortWriteU32LE(pData, lBits);
}

static inline void PortWriteU32BE(void *pData, uint32_t lValue)
{
    uint8_t *p = static_cast<uint8_t *>(pData);
    p[0] = static_cast<uint8_t>(lValue >> 24);
    p[1] = static_cast<uint8_t>(lValue >> 16);
    p[2] = static_cast<uint8_t>(lValue >> 8);
    p[3] = static_cast<uint8_t>(lValue);
}

#endif
