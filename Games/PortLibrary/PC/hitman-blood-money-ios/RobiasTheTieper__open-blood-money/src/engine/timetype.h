#ifndef OPENBLOOD_INCLUDE_ENGINE_TIMETYPE_H
#define OPENBLOOD_INCLUDE_ENGINE_TIMETYPE_H

#include "openblood/engine_types.h"

class ISerializerStream;

struct TIMETYPE {
    void LoadSave(ISerializerStream &stream);
    int32 secs;
    TIMETYPE() { secs = 0; }
    TIMETYPE(const TIMETYPE &value) { secs = value.secs; }
#if defined(OPENBLOOD_TARGET_PS2)
    TIMETYPE(int value) { secs = value << 10; }
#else
    // Fixed-point seconds; the EE shifts the bit pattern, which is undefined
    // in C for negative values.
    TIMETYPE(int value) { secs = static_cast<int32>(static_cast<uint32>(value) << 10); }
#endif
    TIMETYPE(float value) { secs = convert(value); }
    int32 convert(float value) { return static_cast<int32>(value * 1024.0f); }
    const TIMETYPE operator+(const TIMETYPE &value) const {
        int32 s1 = secs;
        s1 += value.secs;
        TIMETYPE t2;
        t2.secs = s1;
        return t2;
    }
    const TIMETYPE operator-(const TIMETYPE &input) const {
        int32 s1 = secs;
        s1 -= input.secs;
        TIMETYPE t2;
        t2.secs = s1;
        return t2;
    }
    bool operator>=(const TIMETYPE &input) const { return secs >= input.secs; }
    const TIMETYPE operator-=(const TIMETYPE &input) {
        secs -= input.secs;
        return secs;
    }
    const TIMETYPE operator+=(const TIMETYPE &input) {
        secs += input.secs;
        return TIMETYPE(secs);
    }
    operator float() const { return static_cast<float>(secs) * 0.0009765625f; }
    operator int() const { return secs >> 10; }
    TIMETYPE &operator=(const TIMETYPE &value) {
        if (this == &value) {
            return *this;
        }
        secs = value.secs;
        return *this;
    }
};

inline const TIMETYPE operator-=(TIMETYPE &i1, const float i2) {
    TIMETYPE result = (i1 -= TIMETYPE(i2));
    return result;
}

inline const TIMETYPE operator+=(TIMETYPE &i1, const float i2) {
    TIMETYPE result = (i1 += TIMETYPE(i2));
    return result;
}

inline const TIMETYPE operator+(const float i1, const TIMETYPE &i2) { return TIMETYPE(i1) + i2; }
inline const TIMETYPE operator+(const TIMETYPE &i1, const float i2) { return i1 + TIMETYPE(i2); }
inline const TIMETYPE operator+(const TIMETYPE &i1, const int i2) { return i1 + TIMETYPE(i2); }
inline const TIMETYPE operator-(const float i1, const TIMETYPE &i2) { return TIMETYPE(i1) - i2; }
inline const TIMETYPE operator-(const TIMETYPE &i1, const float i2) { return i1 - TIMETYPE(i2); }
inline const TIMETYPE operator*(const TIMETYPE &i1, const TIMETYPE &i2) {
    int64 t = static_cast<int64>(i1.secs) * i2.secs;
    int32 t32 = static_cast<int32>(t >> 10);
    TIMETYPE t2;
    t2.secs = t32;
    return t2;
}
inline const TIMETYPE operator*(const TIMETYPE &i1, const float i2) {
    TIMETYPE t2 = i1 * TIMETYPE(i2);
    return t2;
}
inline const TIMETYPE operator*(const TIMETYPE &i1, const int i2) {
    TIMETYPE t2 = i1 * TIMETYPE(i2);
    return t2;
}
inline const TIMETYPE operator*(const float i1, const TIMETYPE &i2) {
    TIMETYPE t2 = TIMETYPE(i1) * i2;
    return t2;
}
inline const TIMETYPE operator-(const TIMETYPE &i1) {
    TIMETYPE t2(0);
    t2.secs -= i1.secs;
    return t2;
}
inline bool operator>(const TIMETYPE &i1, const TIMETYPE &i2) { return i1.secs > i2.secs; }
inline bool operator<(const TIMETYPE &i1, const TIMETYPE &i2) { return i1.secs < i2.secs; }
inline int operator<(const TIMETYPE &i1, const float i2) { return i1.secs < TIMETYPE(i2).secs; }
inline int operator<(const float i1, const TIMETYPE &i2) { return TIMETYPE(i1).secs < i2.secs; }
inline int operator<(const TIMETYPE &i1, const int i2) { return i1.secs < TIMETYPE(i2).secs; }
inline int operator>(const TIMETYPE &i1, const float i2) { return i1.secs > TIMETYPE(i2).secs; }
inline int operator>(const TIMETYPE &i1, const int i2) { return i1.secs > TIMETYPE(i2).secs; }
inline int operator>=(const TIMETYPE &i1, const float i2) { return !(i1.secs < TIMETYPE(i2).secs); }
inline int operator<=(const TIMETYPE &i1, const float i2) { return !(i1.secs > TIMETYPE(i2).secs); }
inline int operator<=(const float i1, const TIMETYPE &i2) { return TIMETYPE(i1).secs <= i2.secs; }
inline int operator==(const TIMETYPE &i1, const TIMETYPE &i2) { return i1.secs == i2.secs; }
inline int operator==(const float i1, const TIMETYPE &i2) { return TIMETYPE(i1) == i2; }
inline int operator==(const TIMETYPE &i1, const float i2) { return i1 == TIMETYPE(i2); }
inline int operator==(const TIMETYPE &i1, const int i2) { return i1 == TIMETYPE(i2); }
inline int operator!=(const TIMETYPE &i1, const TIMETYPE &i2) { return i1.secs != i2.secs; }
inline int operator!=(const TIMETYPE &i1, const float i2) { return i1 != TIMETYPE(i2); }
inline int operator!=(const TIMETYPE &i1, const int i2) { return i1 != TIMETYPE(i2); }

#endif
