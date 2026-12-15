#include "common/basic/zvector3.h"

// 0x00438c30: ZVector3<float>::operator== (68 bytes)
template <> bool ZVector3<float>::operator==(const ZVector3<float> &v2) const {
    return x == v2.x && y == v2.y && z == v2.z;
}

// 0x00438c74: ZVector3<float>::operator+ (64 bytes)
template <> ZVector3<float> ZVector3<float>::operator+(const ZVector3<float> &v2) const {
    ZVector3<float> result;
    result.x = x + v2.x;
    result.y = y + v2.y;
    result.z = z + v2.z;
    return result;
}

// 0x00438cb4: ZVector3<float>::operator- (64 bytes)
template <> ZVector3<float> ZVector3<float>::operator-(const ZVector3<float> &v2) const {
    ZVector3<float> result;
    result.x = x - v2.x;
    result.y = y - v2.y;
    result.z = z - v2.z;
    return result;
}

// 0x00438cf4: ZVector3<float>::operator* (40 bytes)
template <> float ZVector3<float>::operator*(const ZVector3<float> &v2) const {
    return x * v2.x + y * v2.y + z * v2.z;
}

