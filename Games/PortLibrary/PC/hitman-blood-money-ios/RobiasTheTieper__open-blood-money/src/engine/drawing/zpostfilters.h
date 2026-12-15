#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZPOSTFILTERS_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZPOSTFILTERS_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/zdrawsortlist.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zcameraspace.h"
class ZRenderViewBase;
class ZCurvesMenu;
class ZPostFilter {
public:
    ZPostFilter();
    virtual ~ZPostFilter();
    virtual void Flush();
    virtual void Update(ZRenderViewBase *pViewBase);
    virtual void Init();
    virtual void FrameUpdate();
    virtual void UpdateDynamic();
    virtual void SetViewport(uint32 x, uint32 y, uint32 w, uint32 h);
    virtual void FreeDeviceBuffers();
    virtual void AllocateDeviceBuffers();
    virtual uint32 *GetRedPalette(uint32 lIndex) = 0;
    virtual uint32 *GetGreenPalette(uint32 lIndex) = 0;
    virtual uint32 *GetBluePalette(uint32 lIndex) = 0;
    virtual uint8 *GetZBufferPalette() = 0;
    virtual int UnlockRedPalette(uint32 lIndex);
    virtual int UnlockGreenPalette(uint32 lIndex);
    virtual int UnlockBluePalette(uint32 lIndex);
    virtual int UnlockZBufferPalette();
    virtual int IsZPassEnable();
    virtual void EnableZPass(int bEnable);
    virtual void SetDepthBlurriness(float fValue);
    virtual void SetHeatShimmerSpeed(float fValue);
    virtual bool GotMotionBlur();
    virtual void UpdateCurvePalettes();
    virtual void SaveScreenShot();

    void HandleExternalEditing(bool bForceUpdate);

    void SetLastBlurriness(float fValue) { m_fLastBlur = fValue >= 0.0001220703125f ? fValue : 0.0f; }
    void SetLastBlendAmountLastBuffer(float fValue) { m_fLastBlendAmountLastBuffer = fValue >= 0.0001220703125f ? fValue : 0.0f; }
    void SetLastBlendAmountFrameBuffer(float fValue) { m_fLastBlendAmountFrameBuffer = fValue; }
    void SetLastBlendAngle(float fX, float fY) {
        m_fLastBlendAngleX = fX;
        m_fLastBlendAngleY = fY;
    }
    void SetLastBlendZoom(float fX, float fY) {
        m_fLastBlendZoomX = fX;
        m_fLastBlendZoomY = fY;
    }
    void SetFinishBlendAmount(float fValue) { m_fFinishBlendAmount = fValue >= 0.0001220703125f ? fValue : 0.0f; }
    void SetFinishSelectAmount(float fValue) { m_fFinishSelectAmount = fValue; }
    void SetFinishBlurriness(float fValue) { m_fFinishBlur = fValue >= 0.0001220703125f ? fValue : 0.0f; }
    void SetColorOffsets(float *pRed, float *pGreen, float *pBlue) {
        m_fOffset[0][0] = pRed[0];
        m_fOffset[0][1] = pRed[1];
        m_fOffset[1][0] = pGreen[0];
        m_fOffset[1][1] = pGreen[1];
        m_fOffset[2][0] = pBlue[0];
        m_fOffset[2][1] = pBlue[1];
    }
    void SetNoise(float fScale, float fMin, float fMax, float *vColor) {
        m_fNoiseScale = fScale;
        m_fNoiseMin = fMin >= 0.0001220703125f ? fMin : 0.0f;
        m_fNoiseMax = fMax >= 0.0001220703125f ? fMax : 0.0f;
        v3copy(m_fNoiseColor, vColor);
    }
    void SetBloom(float fAmount, float fBlurriness) {
        m_fBloomAmount = fAmount >= 0.0001220703125f ? fAmount : 0.0f;
        m_fBloomBlurriness = fBlurriness >= 0.0001220703125f ? fBlurriness : 0.0f;
    }

    void SetLastValues(const float fLastBlendAmountLastBuffer, const float fLastBlendAmountFrameBuffer, const float fLastBlurriness) {
        m_fLastBlendAmountLastBuffer = fLastBlendAmountLastBuffer >= 0.0001220703125f ? fLastBlendAmountLastBuffer : 0.0f;
        m_fLastBlendAmountFrameBuffer = fLastBlendAmountFrameBuffer;
        m_fLastBlur = fLastBlurriness >= 0.0001220703125f ? fLastBlurriness : 0.0f;
    }

    void SetValues(const float fLastBlendAngleX, const float fLastBlendAngleY, const float fLastBlendZoomX, const float fLastBlendZoomY,
        const float fFinishBlendAmount, const float fFinishSelectAmount, const float fFinishBlurriness,
        const V2 *pOffsets, const float fNoiseScale, const float fNoiseMin, const float fNoiseMax, const float *pNoiseColor,
        const float fBloomAmount, const float fBloomBlurriness) {
        m_fLastBlendAngleX = fLastBlendAngleX;
        m_fLastBlendAngleY = fLastBlendAngleY;
        m_fLastBlendZoomX = fLastBlendZoomX;
        m_fLastBlendZoomY = fLastBlendZoomY;
        m_fFinishBlendAmount = fFinishBlendAmount >= 0.0001220703125f ? fFinishBlendAmount : 0.0f;
        m_fFinishSelectAmount = fFinishSelectAmount;
        m_fFinishBlur = fFinishBlurriness >= 0.0001220703125f ? fFinishBlurriness : 0.0f;
        m_fOffset[0][0] = pOffsets[0][0];
        m_fOffset[0][1] = pOffsets[0][1];
        m_fOffset[1][0] = pOffsets[1][0];
        m_fOffset[1][1] = pOffsets[1][1];
        m_fOffset[2][0] = pOffsets[2][0];
        m_fOffset[2][1] = pOffsets[2][1];
        m_fNoiseScale = fNoiseScale;
        m_fNoiseMin = fNoiseMin >= 0.0001220703125f ? fNoiseMin : 0.0f;
        m_fNoiseMax = fNoiseMax >= 0.0001220703125f ? fNoiseMax : 0.0f;
        m_fNoiseColor[0] = pNoiseColor[0];
        m_fNoiseColor[1] = pNoiseColor[1];
        m_fNoiseColor[2] = pNoiseColor[2];
        m_fBloomAmount = fBloomAmount >= 0.0001220703125f ? fBloomAmount : 0.0f;
        m_fBloomBlurriness = fBloomBlurriness >= 0.0001220703125f ? fBloomBlurriness : 0.0f;
    }

    friend class ZHitman3;
    friend class ZPostFilterEvent;
    friend class ZOldViewBase;
    friend class ZOldViewPS2;
    friend class ZPostFilterPS2;
#if !defined(OPENBLOOD_TARGET_PS2)
    friend class ZPostFilterSDL;
#endif

private:
    ZOldDrawSortList<768> m_BloomSortList;
    ZOldDrawSortList<256> m_ZBlurSortList;
    ZOldDrawSortList<256> m_1stPersonEndLayer;
    bool m_bFirstPersonOnlyInBuffer1;
    bool m_bMenuEnabled;
    ZCurvesMenu *m_pCurvesMenu;
    bool m_bCurveMenuOverride;

protected:
    float m_fDepthBlur;
    float m_fLastBlur;
    float m_fLastBlendAmountLastBuffer;
    float m_fLastBlendAmountFrameBuffer;
    float m_fLastBlendAngleX;
    float m_fLastBlendAngleY;
    float m_fLastBlendZoomX;
    float m_fLastBlendZoomY;
    float m_fFinishBlendAmount;
    float m_fFinishSelectAmount;
    float m_fFinishBlur;
    V2 m_fOffset[3];
    bool m_bMotionBlur;
    float m_fNoiseScale;
    float m_fNoiseMin;
    float m_fNoiseMax;
    V3 m_fNoiseColor;
    float m_fBloomAmount;
    float m_fBloomBlurriness;
    float m_fHeatShimmerSpeed;
    float m_fHeatShimmerUScale;
    float m_fHeatShimmerVScale;
    ZMatrix m_mViewMatrix;
};

typedef char check_zpostfilter_size[(sizeof(void *) != 4 || (sizeof(ZPostFilter) == 0x28f0)) ? 1 : -1];

#endif
