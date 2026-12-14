#include "engine/zstdlib/zhash.h"
#include "openblood/crt.h"

extern "C" float logf(float value);

// 0x001201f0: ZHashBase::ZHashBase (196 bytes)
ZHashBase::ZHashBase(uint32 lMinSize) {
    m_aTaken = 0;
    if (lMinSize < 32) {
        lMinSize = 32;
    }
    m_lSize = 0;
    m_lCount = 0;
    m_lLongestSequence = 0;
    m_lMinSize = 1;
    m_lMinSize = 1 << static_cast<int32>(logf(static_cast<float>(lMinSize + 1)) * 1.4426950216293335f);
    if (m_lMinSize < lMinSize) {
        m_lMinSize <<= 1;
    }
}

// 0x001202b4: ZHashBase::~ZHashBase (44 bytes)
ZHashBase::~ZHashBase() {
    operator delete(m_aTaken);
}

// 0x001202e0: ZHashBase::~ZHashBase (44 bytes)

// 0x0012030c: ZHashBase::~ZHashBase (56 bytes)

// 0x00120344: ZHashBase::Grow (40 bytes)
void ZHashBase::Grow() {
    SetSize(m_lSize << 1);
}

// 0x0012036c: ZHashBase::hf1 (64 bytes)
uint32 ZHashBase::hf1(uint32 iSeed) const {
    uint64 mixedSeed = static_cast<uint64>(iSeed) * 0x9e3779b9U;
    mixedSeed &= 0xffffffffULL;
    return (mixedSeed * m_lSize) >> 32;
}

// 0x001203ac: ZHashBase::hf2 (12 bytes)
uint32 ZHashBase::hf2(uint32 iSeed) const {
    return iSeed | 1;
}

// 0x001203b8: StrToI64 (144 bytes)
void StrToI64(const char *const &Key, uint32 &lHigh, uint32 &lLow) {
    const char *text = Key;
    uint32 remaining = strlen(text);
    lLow = 0;
    lHigh = 0;
    while (remaining) {
        --remaining;
        lHigh ^= *text;
        lHigh = (lHigh << 8) | (lHigh >> 24);
        lLow ^= *text++;
        lLow = (lLow << 9) | (lLow >> 23);
    }
}

