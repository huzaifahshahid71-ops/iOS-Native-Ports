#include "engine/zstdlib/zkeyspack.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/debugbreak.h"

// 0x00125c8c: ZKeysDepack::DepackV3 (356 bytes)
void ZKeysDepack::DepackV3(float *p0, float fTime, uint32 lNrFrames, const char *pOffsets, const char *pTimes, const float *pKeys) const {
    int32 lTime = static_cast<int32>(fTime);
    int32 lPosKeyNr = ReadOffset(pOffsets, lTime);
    int32 lPosKeyFrame = ReadOffset(pTimes, lPosKeyNr);
    const float *pPosKey = pKeys + lPosKeyNr * 3;
    float x = pPosKey[0];
    float y = pPosKey[1];
    float z = pPosKey[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
    if (lTime < static_cast<int32>(lNrFrames - 1)) {
        int32 lNextPosKeyFrame = ReadOffset(pTimes, lPosKeyNr + 1);
        if (lTime >= lNextPosKeyFrame) {
            ZDebugBreak();
        }
        float t = (fTime - lPosKeyFrame) / (lNextPosKeyFrame - lPosKeyFrame);
        if (t != 0) {
            vpul(p0, p0, pPosKey + 3, t);
        }
    }
}

// 0x00125df0: ZKeysDepack::DepackQ4 (324 bytes)
void ZKeysDepack::DepackQ4(float *q0, float fTime, uint32 lNrFrames, const char *pOffsets, const char *pTimes, const int16 *pKeys) const {
    int32 lTime = static_cast<int32>(fTime);
    int32 lQuatKeyNr = ReadOffset(pOffsets, lTime);
    int32 lQuatKeyFrame = ReadOffset(pTimes, lQuatKeyNr);
    const int16 *pQuatKey = pKeys + lQuatKeyNr * 4;
    DepackQuatKey(q0, pQuatKey);
    if (lTime < static_cast<int32>(lNrFrames - 1)) {
        float q1[4];
        int32 lNextQuatKeyFrame = ReadOffset(pTimes, lQuatKeyNr + 1);
        DepackQuatKey(q1, pQuatKey + 4);
        if (lTime >= lNextQuatKeyFrame) {
            ZDebugBreak();
        }
        float t = (fTime - lQuatKeyFrame) / (lNextQuatKeyFrame - lQuatKeyFrame);
        if (t != 0) {
            qpul(q0, q0, q1, t);
        }
    }
}

// 0x00125f34: ZKeysDepack::ReadOffset (104 bytes)
int32 ZKeysDepack::ReadOffset(const char *pOffsets, int32 lOffsetNr) const {
    if (lOffsetNr == 0) {
        return 0;
    }
    int32 lPosKeyNr = lOffsetNr - 1;
    int32 lNrBits = pOffsets[0];
    int32 lAndValue = (1 << lNrBits) - 1;
    lPosKeyNr *= lNrBits;
    int32 lSourceOffset = lPosKeyNr >> 3;
    int32 lSourceBit = lPosKeyNr & 7;
    const unsigned char *pSource = reinterpret_cast<const unsigned char *>(pOffsets) + lSourceOffset + 1;
    int32 lBits = pSource[0] << 24 | pSource[1] << 16 | pSource[2] << 8;
#if defined(OPENBLOOD_TARGET_PS2)
    return (lBits >> (-lNrBits - lSourceBit)) & lAndValue;
#else
    // The EE shift masks the count to five bits; the negative count comes from
    // writing the right-aligned bit field position as a subtraction.
    return (lBits >> ((-lNrBits - lSourceBit) & 31)) & lAndValue;
#endif
}

// 0x00125f9c: ZKeysDepack::DepackQuatKey (96 bytes)
void ZKeysDepack::DepackQuatKey(float *q0, const int16 *pQuatKey) const {
    const float scale = 1.0f / 32512.0f;
    float x = pQuatKey[0];
    float y = pQuatKey[1];
    float z = pQuatKey[2];
    float w = pQuatKey[3];
    q0[0] = x * scale;
    q0[3] = w * scale;
    q0[1] = y * scale;
    q0[2] = z * scale;
}

