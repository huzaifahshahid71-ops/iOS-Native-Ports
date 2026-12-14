#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZKEYSPACK_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZKEYSPACK_H

#include "openblood/engine_types.h"

struct SWFCKeys {
    int32 m_lNrFrames;
    int32 m_lStart;
    int32 m_lEnd;
    int32 m_lStep;
    uint32 m_lOffsetsQ4;
    uint32 m_lTimesQ4;
    uint32 m_lKeysQ4;
    uint32 m_lOffsetsV3;
    uint32 m_lTimesV3;
    uint32 m_lKeysV3;
};

typedef char check_swfckeys_size[sizeof(SWFCKeys) == 0x28 ? 1 : -1];

struct ZKeysDepack {
    void DepackV3(float *p0, float fTime, uint32 lNrFrames, const char *pOffsets, const char *pTimes, const float *pKeys) const;
    void DepackQ4(float *q0, float fTime, uint32 lNrFrames, const char *pOffsets, const char *pTimes, const int16 *pKeys) const;

protected:
    int32 ReadOffset(const char *pOffsets, int32 lOffsetNr) const;
    void DepackQuatKey(float *q0, const int16 *pQuatKey) const;
};

#endif
