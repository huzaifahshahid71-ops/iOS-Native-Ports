#include "engine/shared/moveutils/EaseInEaseOut.h"
#include "openblood/crt.h"

// 0x00260300: EaseInEaseOut::PolyPow (316 bytes)
float EaseInEaseOut::PolyPow(const float ft) {
    switch (m_iPolyDegree) {
    case 0:
    case 1:
        return ft;
    case 2:
        return 2.0f * ft * ft;
    case 3:
        return 4.0f * ft * ft * ft;
    case 4: {
        const float ft1 = ft * ft;
        return 8.0f * ft1 * ft1;
    }
    case 5: {
        const float ft1 = ft * ft;
        return 16.0f * ft1 * ft1 * ft;
    }
    case 6: {
        const float ft1 = ft * ft;
        return 32.0f * ft1 * ft1 * ft1;
    }
    default:
        break;
    }
    return powf(ft, static_cast<float>(m_iPolyDegree)) * powf(2.0f, static_cast<float>(m_iPolyDegree - 1));
}
