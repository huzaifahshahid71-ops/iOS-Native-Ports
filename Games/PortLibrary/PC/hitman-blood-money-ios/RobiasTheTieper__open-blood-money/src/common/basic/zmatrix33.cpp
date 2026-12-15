#include "common/basic/zvector3.h"
#include "engine/system/sqrt.h"

template <> ZVector3<float> ZVector3<float>::operator*(float fS) const;
template <> float ZVector3<float>::LengthSquared() const;
template <> float ZVector3<float>::Length() const;

// 0x00438b1c: ZVector3<float>::Normalize (116 bytes)
template <> ZVector3<float> ZVector3<float>::Normalize() const {
    return *this * (1.0f / Length());
}

// 0x00438b90: ZVector3<float>::Length (36 bytes)
template <> float ZVector3<float>::Length() const {
    return ZSqrt(LengthSquared());
}

// 0x00438bb4: ZVector3<float>::operator*= (44 bytes)
template <> ZVector3<float> &ZVector3<float>::operator*=(float fS) {
    x *= fS;
    y *= fS;
    z *= fS;
    return *this;
}

// 0x00438be0: ZVector3<float>::operator* (52 bytes)
template <> ZVector3<float> ZVector3<float>::operator*(float fS) const {
    ZVector3<float> result;
    result.x = fS * x;
    result.y = fS * y;
    result.z = fS * z;
    return result;
}

// 0x00438c14: ZVector3<float>::LengthSquared (28 bytes)
template <> float ZVector3<float>::LengthSquared() const {
    return x * x + y * y + z * z;
}

