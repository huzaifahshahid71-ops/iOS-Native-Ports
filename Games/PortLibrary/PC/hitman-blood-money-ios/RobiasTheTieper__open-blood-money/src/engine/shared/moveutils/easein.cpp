#include "engine/shared/moveutils/easein.h"

// 0x002602c8: ZEaseIn::MapFunction (56 bytes)
float ZEaseIn::MapFunction(float fIn) {
    float fOut = fIn;
    for (int32 i = 0; i < m_iPolyDegree - 1; i++) {
        fOut *= fIn;
    }
    return fOut;
}
