#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_MD5_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_MD5_H

#include "openblood/engine_types.h"

struct MD5_t {
    void reset();

    unsigned char md5[16];
};

typedef char check_md5_size[(sizeof(MD5_t) == 0x10) ? 1 : -1];

class MD5Engine_t {
public:
    void reset();
    void update(unsigned char *pData, uint32 dataLength);
    void final(MD5_t &digest);

private:
    void transform(unsigned char *block);
    void encode(unsigned char *pOut, uint32 *pData, uint32 dataLength);
    void decode(uint32 *pOut, unsigned char *pData, uint32 dataLength);

    uint32 state[4];            // 0x00
    uint32 count[2];            // 0x10, number of bits processed, low word first
    unsigned char buffer[64];   // 0x18
};

typedef char check_md5engine_size[(sizeof(MD5Engine_t) == 0x58) ? 1 : -1];

#endif
