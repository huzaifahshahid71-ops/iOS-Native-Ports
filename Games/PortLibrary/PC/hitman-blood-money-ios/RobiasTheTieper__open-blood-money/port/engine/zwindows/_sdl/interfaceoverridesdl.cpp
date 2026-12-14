// Port replacement of ZWINOBJ::CalcPosScale
// (src/engine/zwindows/interface.cpp, 0x00203fc0).
//
// The PC release drops the PS2's 0.05f half-texel TV offset
// (docs/development/pc-differences/README.md).
#include "engine/zwindows/interface.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/_sdl/settingssdl.h"

void ZWINOBJ::CalcPosScale(ZCameraSpace *pCameraSpace, const float *m0, const float *p0,
    V3 &vPos, V3 &vScale, M33 &mMat, ZDrawBuffer *pDrawBuffer)
{
    float fViewport[4];
    int32 iX;
    int32 iY;
    V3 vAlignmentScaled;
    float fXW;
    float fYW;
    float fScaleY;
    float fPers;

    mcpy(mMat, m0);
    CopyV3(vPos, p0);
    pCameraSpace->GetViewport(fViewport);
    if (pDrawBuffer) {
        iX = pDrawBuffer->GetSizeX();
        iY = pDrawBuffer->GetSizeY();
    } else {
        iX = g_pSysInterface->m_lResolution[0];
        iY = g_pSysInterface->m_lResolution[1];
    }
    fXW = fViewport[2] * static_cast<float>(iX >> 1);
    fYW = fViewport[3] * static_cast<float>(iY >> 1);
    vPos[0] -= fXW;
    vPos[1] -= fYW;
    vPos[2] += 6.0f;
    zmath::vset(vAlignmentScaled, m_vAlignmentOffset[0], m_vAlignmentOffset[1]);
    m_pBaseGeom->ParentGroup()->GetRootVect(vAlignmentScaled);
    v2add(vPos, vAlignmentScaled);
    if (Settings().lVersion != GAME_VERSION_PC) {
        vPos[0] += 0.05f;
        vPos[1] += 0.05f;
    }
    if (m_v2Scale[0] == 0.0f)
        vPos[0] = 0.0f;
    else
        vPos[0] /= m_v2Scale[0];
    if (m_v2Scale[1] == 0.0f)
        vPos[1] = 0.0f;
    else
        vPos[1] /= m_v2Scale[1];
    fScaleY = static_cast<float>(iX) * (fViewport[2] - fViewport[0]) / (static_cast<float>(iY) * (fViewport[3] - fViewport[1]));
    fPers = pCameraSpace->m_fPers / vPos[2];
    vScale[0] = m_v2Scale[0] / (static_cast<float>(iX) * (fViewport[2] - fViewport[0]) * fPers);
    vScale[1] = -m_v2Scale[1] / ((fViewport[3] - fViewport[1]) * static_cast<float>(iY) * fPers * fScaleY);
    vScale[2] = 1.0f;
}
