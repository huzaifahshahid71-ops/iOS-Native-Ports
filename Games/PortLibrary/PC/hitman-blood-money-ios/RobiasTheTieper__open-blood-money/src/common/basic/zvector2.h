#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZVECTOR2_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZVECTOR2_H

#include "common/basic/zvector3.h"

template <typename T>
class ZVector2 {
public:
    T x;
    T y;

    ZVector2() {}
    ZVector2(T fX, T fY) : x(fX), y(fY) {}
    ZVector2(const ZVector2 &v2) : x(v2.x), y(v2.y) {}
    ZVector2(const ZVector3<T> &v);
    T operator[](unsigned int i) const { return (&x)[i]; }
    T &operator[](unsigned int i) { return (&x)[i]; }
    ZVector2 operator+(const ZVector2 &v2) const;
    ZVector2 operator-(const ZVector2 &v2) const {
        ZVector2 result;
        result.x = x - v2.x;
        result.y = y - v2.y;
        return result;
    }
    ZVector2 &operator-=(const ZVector2 &v2);
    T operator*(const ZVector2 &v2) const {
        return x * v2.x + y * v2.y;
    }
    ZVector2 operator*(T fS) const;
    ZVector2 &operator*=(T fS);
    T LengthSquared() const;
    T Length() const;
    ZVector2 Normalize() const;
    ZVector2 SetLength(T fLength);
    T *ptr() { return &x; }
    const T *ptr() const { return &x; }
};

template <typename T>
inline ZVector2<T> operator*(const T fS, const ZVector2<T> &v) {
    return v * fS;
}

template <typename T>
inline ZVector2<T>::ZVector2(const ZVector3<T> &v) : x(v.x), y(v.z) {}

typedef ZVector2<float> ZVector2f;

typedef char check_zvector2f_size[(sizeof(ZVector2f) == 0x8) ? 1 : -1];

#endif
