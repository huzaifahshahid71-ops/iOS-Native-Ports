#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/ztextureanim.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZSTDOBJ_TextureAnim_ClassInfo("ZSTDOBJ_TextureAnim", sizeof(ZTextureAnim), 0, "TextureAnim", "ZSTDOBJ", 100, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZTextureAnim> ZTextureAnim_Producer("ZSTDOBJ_TextureAnim",
    ZSTDOBJ_TextureAnim_ClassInfo);
ZFactoryProducer<ZTextureAnim> ZTextureAnim_Producer2("TextureAnim",
    ZSTDOBJ_TextureAnim_ClassInfo);

// 0x001f07b0: ZTextureAnim::ZTextureAnim (52 bytes)
ZTextureAnim::ZTextureAnim() {
    m_fFrameNr = 0;
}

// 0x001f07e4: ZTextureAnim::Init (40 bytes)
void ZTextureAnim::Init() {
    m_pBaseGeom->CameraMessages(true);
}

// 0x001f080c: ZTextureAnim::Command (76 bytes)
int32 ZTextureAnim::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_CamEnterCamera) {
        g_pRenderDll->m_pPrimControl->SetPrimTextureFrameNr(m_pBaseGeom->m_pBaseGeom, m_fFrameNr);
    }
    return 0;
}

// 0x001f0858: ZTextureAnim::FrameUpdate (228 bytes)
void ZTextureAnim::FrameUpdate() {
    uint32 lNrFrames;
    if (!g_pRenderDll->m_pPrimControl->GetPrimTextureAnimData(m_pBaseGeom->m_pBaseGeom->m_lPrim, &lNrFrames)) {
        Remove();
        return;
    }
    m_fFrameNr += g_pSysInterface->DeltaFrameTime * m_fFPS;
    m_fFrameNr = fast_mod(m_fFrameNr, lNrFrames);
    ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
    g_pRenderDll->m_pPrimControl->SetPrimTextureFrameNr(pBaseGeom, m_fFrameNr);
}

// 0x0044952c: ZTextureAnim::~ZTextureAnim (36 bytes)
ZTextureAnim::~ZTextureAnim() {}

// 0x00449550: ZTextureAnim::~ZTextureAnim (64 bytes)

// 0x00449590: ZTextureAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZTextureAnim::GetProperties() const {
    return Info;
}

// 0x0044959c: ZTextureAnim::GetEventPriority (8 bytes)
EEventPriority ZTextureAnim::GetEventPriority() const {
    return PRIORITY_VeryHigh;
}

// 0x004495a4: ZFactoryProducer<ZTextureAnim>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZTextureAnim>::Create(ZROUTCLASSINFO &);

