#include "common/basic/zvector2.h"
#include "engine/system/sqrt.h"

// 0x00438d1c: ZVector2<float>::operator+ (48 bytes)
template <> ZVector2<float> ZVector2<float>::operator+(const ZVector2<float> &v2) const {
    ZVector2<float> result;
    result.x = x + v2.x;
    result.y = y + v2.y;
    return result;
}

// 0x00438d4c: ZVector2<float>::operator-= (40 bytes)
template <> ZVector2<float> &ZVector2<float>::operator-=(const ZVector2<float> &v2) {
    x -= v2.x;
    y -= v2.y;
    return *this;
}

// 0x00438d74: ZVector2<float>::operator* (40 bytes)
template <> ZVector2<float> ZVector2<float>::operator*(float fS) const {
    ZVector2<float> result;
    result.x = fS * x;
    result.y = fS * y;
    return result;
}

// 0x00438d9c: ZVector2<float>::operator*= (32 bytes)
template <> ZVector2<float> &ZVector2<float>::operator*=(float fS) {
    x *= fS;
    y *= fS;
    return *this;
}

// 0x00438dbc: ZVector2<float>::LengthSquared (20 bytes)
template <> float ZVector2<float>::LengthSquared() const {
    return x * x + y * y;
}

// 0x00438dd0: ZVector2<float>::Length (36 bytes)
template <> float ZVector2<float>::Length() const {
    return ZSqrt(LengthSquared());
}

// 0x00438df4: ZVector2<float>::Normalize (108 bytes)
template <> ZVector2<float> ZVector2<float>::Normalize() const {
    ZVector2<float> result = *this * (1.0f / Length());
    return result;
}

// 0x00438e60: ZVector2<float>::SetLength (108 bytes)
template <> ZVector2<float> ZVector2<float>::SetLength(float newLen) {
    *this *= newLen / Length();
    return *this;
}

