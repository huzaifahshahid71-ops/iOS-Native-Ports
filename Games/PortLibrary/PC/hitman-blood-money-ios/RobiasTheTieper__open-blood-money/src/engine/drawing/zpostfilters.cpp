#include "engine/drawing/zpostfilters.h"
#include "engine/drawing/old/zdrawsortlist.h"
#include "engine/system/debugbreak.h"
#include "engine/system/actions_new.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

void EnablePostFilterMenu(const void *pData, bool bEnable) {}

// 0x0013e5ec: ZPostFilter::ZPostFilter (260 bytes)
ZPostFilter::ZPostFilter() {
    m_fDepthBlur = 0;
    m_fLastBlur = 0;
    m_fLastBlendAmountLastBuffer = 0;
    m_fLastBlendAmountFrameBuffer = 1;
    m_fLastBlendAngleX = 0;
    m_fLastBlendAngleY = 0;
    m_fLastBlendZoomX = 1;
    m_fLastBlendZoomY = 1;
    m_fFinishBlendAmount = 0;
    m_fFinishSelectAmount = 0;
    m_fFinishBlur = 0;
    m_fNoiseScale = 1;
    m_fNoiseMin = 0;
    m_fNoiseMax = 0;
    vsetzero(m_fNoiseColor);
    m_bFirstPersonOnlyInBuffer1 = false;
    m_bMenuEnabled = false;
    m_bMotionBlur = false;
    m_bCurveMenuOverride = false;
    m_fBloomAmount = 0;
    m_fBloomBlurriness = 0;
    m_fHeatShimmerSpeed = 0;
    m_fHeatShimmerUScale = 0;
    m_fHeatShimmerVScale = 0;
}

// 0x0013e6f0: ZPostFilter::~ZPostFilter (16 bytes)
ZPostFilter::~ZPostFilter() {}

// 0x0013e730: ZPostFilter::HandleExternalEditing (8 bytes)
void ZPostFilter::HandleExternalEditing(bool bForceUpdate) {}

// 0x0013e738: ZPostFilter::Init (8 bytes)
void ZPostFilter::Init() {}

// 0x0013e740: ZPostFilter::Flush (88 bytes)
void ZPostFilter::Flush() {
    m_BloomSortList.Clear();
    memset(m_BloomSortList.Entries(), 0, 768 * sizeof(ZSortEntry));
    m_ZBlurSortList.Clear();
    memset(m_ZBlurSortList.Entries(), 0, 256 * sizeof(ZSortEntry));
    m_1stPersonEndLayer.Clear();
    memset(m_1stPersonEndLayer.Entries(), 0, 256 * sizeof(ZSortEntry));
}

// 0x0013e798: ZPostFilter::FrameUpdate (28 bytes)
void ZPostFilter::FrameUpdate() {
    HandleExternalEditing(true);
    return;
}

static const char *pszActionMap =
    "DebugAlways={EditPostfilter={EPFViewFinishAlpha= hold(gc,left1);EPFViewZBufferAlpha= hold(gc,left2);EPFViewLast= hold(gc,right1);EPFViewBloom= hold(gc,right2);};};";
static Action::ZStaticBinds pszActionMapDef(pszActionMap);

Action::ZHandle a_EPFUp("DDTUp");
Action::ZHandle a_EPFDown("DDTDown");
Action::ZHandle a_EPFLeft("DDTLeft");
Action::ZHandle a_EPFRight("DDTRight");
Action::ZHandle a_EPFSelect("DDTSelect");
Action::ZHandle a_EPFExit("DDTExit");
Action::ZHandle a_EPFUpHold("DDTUpHold");
Action::ZHandle a_EPFDownHold("DDTDownHold");
Action::ZHandle a_EPFLeftHold("DDTLeftHold");
Action::ZHandle a_EPFRightHold("DDTRightHold");
Action::ZHandle a_EPFHideMenu("DDTHideMenu");
Action::ZHandle a_EPFViewFinishAlpha("EPFViewFinishAlpha");
Action::ZHandle a_EPFViewZBufferAlpha("EPFViewZBufferAlpha");
Action::ZHandle a_EPFViewLast("EPFViewLast");
Action::ZHandle a_EPFViewBloom("EPFViewBloom");

// 0x0043b9d8: ZPostFilter::Update (8 bytes)
void ZPostFilter::Update(ZRenderViewBase *pViewBase) {}

// 0x0043b9e0: ZPostFilter::UpdateDynamic (8 bytes)
void ZPostFilter::UpdateDynamic() {}

// 0x0043b9e8: ZPostFilter::SetViewport (8 bytes)
void ZPostFilter::SetViewport(uint32 x, uint32 y, uint32 w, uint32 h) {}

// 0x0043b9f0: ZPostFilter::FreeDeviceBuffers (8 bytes)
void ZPostFilter::FreeDeviceBuffers() {}

// 0x0043b9f8: ZPostFilter::AllocateDeviceBuffers (8 bytes)
void ZPostFilter::AllocateDeviceBuffers() {}

// 0x0043ba00: ZPostFilter::UnlockRedPalette (8 bytes)
int ZPostFilter::UnlockRedPalette(uint32 lIndex) { return 1; }

// 0x0043ba08: ZPostFilter::UnlockGreenPalette (8 bytes)
int ZPostFilter::UnlockGreenPalette(uint32 lIndex) { return 1; }

// 0x0043ba10: ZPostFilter::UnlockBluePalette (8 bytes)
int ZPostFilter::UnlockBluePalette(uint32 lIndex) { return 1; }

// 0x0043ba18: ZPostFilter::UnlockZBufferPalette (8 bytes)
int ZPostFilter::UnlockZBufferPalette() { return 1; }

// 0x0043ba20: ZPostFilter::IsZPassEnable (8 bytes)
int ZPostFilter::IsZPassEnable() { return 0; }

// 0x0043ba28: ZPostFilter::EnableZPass (8 bytes)
void ZPostFilter::EnableZPass(int bEnable) {}

// 0x0043ba30: ZPostFilter::SetDepthBlurriness (32 bytes)
void ZPostFilter::SetDepthBlurriness(float fValue) {
    m_fDepthBlur = fValue >= 0.0001220703125f ? fValue : 0.0f;
}

// 0x0043ba50: ZPostFilter::SetHeatShimmerSpeed (32 bytes)
void ZPostFilter::SetHeatShimmerSpeed(float fValue) {
    m_fHeatShimmerSpeed = fValue >= 0.0001220703125f ? fValue : 0.0f;
}

// 0x0043ba70: ZPostFilter::GotMotionBlur (8 bytes)
bool ZPostFilter::GotMotionBlur() { return false; }

// 0x0043ba78: ZPostFilter::UpdateCurvePalettes (8 bytes)
void ZPostFilter::UpdateCurvePalettes() {}

// 0x0043ba80: ZPostFilter::SaveScreenShot (12 bytes)
void ZPostFilter::SaveScreenShot() {
    ZDebugBreak();
}

template ZSortEntry *ZOldDrawSortList<256>::Entries();
template ZSortEntry *ZOldDrawSortList<256>::EntriesEnd();
template uint32 ZOldDrawSortList<256>::GetSize() const;
template ZSortEntry *ZOldDrawSortList<768>::Entries();
template ZSortEntry *ZOldDrawSortList<768>::EntriesEnd();
template uint32 ZOldDrawSortList<768>::GetSize() const;
