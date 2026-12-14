#include "common/basic/zvector3.h"

// 0x00438ecc: ZVector3<float>::operator!= (36 bytes)
template <> bool ZVector3<float>::operator!=(const ZVector3<float>& v2) const {
    return !(*this == v2);
}

