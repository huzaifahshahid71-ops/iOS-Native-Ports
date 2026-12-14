// The water manager's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): ripples spread and fade as fast per second at
// any frame rate (docs/guide/frame-rate.md).
#include "engine/drawing/watermanager.h"
#include "openblood/replaceable.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/frameratesdl.h"

// Port copy of ZWaterManager::FrameUpdate (src/engine/drawing/watermanager.cpp, 0x0013f088).
void ZWaterManager::FrameUpdate(float fTime)
{
    // Port: a ripple loses fDamping of its amplitude and grows by fRadiusSpeed
    // once a frame on the PS2. Both are steps per 1/30 s here, so above 30
    // frames a second a ripple no longer fades and spreads sooner. The PS2's
    // VIF ripple chain is not built: the port draws the ripples itself
    // (zoldviewwatersdl.cpp).
    const float fFraction = PS2FrameFraction();
    int i;
    for (i = 0; i < m_iNumRipples; i++) {
        SWaterRippleInst *pRipple = &m_pRipples[i];
        pRipple->fAmplitude -= pRipple->fDamping * fFraction;
        if (pRipple->fAmplitude > 0.0f) {
            pRipple->fRadius += pRipple->fRadiusSpeed * fFraction;
            pRipple->fOneOverRadius = 1.0f / pRipple->fRadius;
            pRipple->fPhase = 2.0f * pRipple->fSpeed * fTime * 3.1415927f;
        } else {
            int iLast = m_iNumRipples - 1;
            m_iNumRipples = iLast;
            if (iLast != 0) {
                memcpy(&m_pRipples[i], &m_pRipples[iLast], sizeof(SWaterRippleInst));
                i--;
            }
        }
    }
    for (i = 0; i < m_iNumPatches; i++) {
        SWaterPatchInst *p = m_pPatches[i];
        UpdateRippleInfo(p);
        p->pSineWaves[0].fR = p->pSineWavesSpeed[0] * p->pSineWavesFreq[0] * fTime;
        p->pSineWaves[1].fR = p->pSineWavesSpeed[1] * p->pSineWavesFreq[1] * fTime;
        p->pSineWaves[2].fR = p->pSineWavesSpeed[2] * p->pSineWavesFreq[2] * fTime;
        p->pSineWaves[3].fR = p->pSineWavesSpeed[3] * p->pSineWavesFreq[3] * fTime;
    }
}
