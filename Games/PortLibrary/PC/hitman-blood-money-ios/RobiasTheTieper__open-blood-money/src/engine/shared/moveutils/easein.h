#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_EASEIN_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_EASEIN_H

#include "openblood/engine_types.h"
#include "engine/shared/moveutils/mapping.h"

class ZEaseIn : public ZMapping {
public:
    ZEaseIn() : m_iPolyDegree(1) {}

    void SetPolyDegree(int32 iPolyDegree) { m_iPolyDegree = iPolyDegree; }
    int32 GetPolyDegree() const { return m_iPolyDegree; }

protected:
    virtual float MapFunction(float fIn);

private:
    int32 m_iPolyDegree; // 0x1c
};

typedef char check_zeasein_size[(sizeof(void *) != 4 || (sizeof(ZEaseIn) == 0x20)) ? 1 : -1];

#endif
