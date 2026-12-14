#ifndef OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_BBOX_H
#define OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_BBOX_H

#include "common/basic/zvector3.h"
#include "libraries/STLport-4.6.1/stlport/stl/_limits.h"
#include "engine/system/minmaxoperator.h"

struct ZBBox {
    ZBBox() { reset(); }

    void reset() {
        m_Min = ZVector3f(std::numeric_limits<float>::max(), std::numeric_limits<float>::max(),
            std::numeric_limits<float>::max());
        m_Max = ZVector3f(-std::numeric_limits<float>::max(), -std::numeric_limits<float>::max(),
            -std::numeric_limits<float>::max());
    }

    void expand(const ZVector3f &v) {
        m_Min = ZVector3f(ZMIN(v.x - 1.0f, m_Min.x), ZMIN(v.y - 100.0f, m_Min.y), ZMIN(v.z - 1.0f, m_Min.z));
        m_Max = ZVector3f(ZMAX(v.x + 1.0f, m_Max.x), ZMAX(v.y + 100.0f, m_Max.y), ZMAX(v.z + 1.0f, m_Max.z));
    }

    bool Inside(const float *vPos) const {
        if (m_Min.x <= vPos[0] && vPos[0] <= m_Max.x)
            if (m_Min.y <= vPos[1] && vPos[1] <= m_Max.y)
                if (m_Min.z <= vPos[2] && vPos[2] <= m_Max.z)
                    return true;
        return false;
    }

    bool Inside(const float *vPos, float fTolerance) const {
        if (m_Min.x <= vPos[0] + fTolerance && vPos[0] - fTolerance <= m_Max.x)
            if (m_Min.y <= vPos[1] + fTolerance && vPos[1] - fTolerance <= m_Max.y)
                if (m_Min.z <= vPos[2] + fTolerance && vPos[2] - fTolerance <= m_Max.z)
                    return true;
        return false;
    }

    bool InsideXZ(float x, float z) const {
        if (m_Min.x < x && x < m_Max.x)
            if (m_Min.z < z && z < m_Max.z)
                return true;
        return false;
    }

    ZVector3f m_Min;                              // 0x00
    ZVector3f m_Max;                              // 0x0c
};

typedef char check_zbbox_size[(sizeof(ZBBox) == 0x18) ? 1 : -1];

#endif
