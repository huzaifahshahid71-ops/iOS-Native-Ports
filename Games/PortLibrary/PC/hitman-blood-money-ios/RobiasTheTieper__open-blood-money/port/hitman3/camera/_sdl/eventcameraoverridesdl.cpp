// The event camera's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): on a widescreen picture the
// picture-in-picture feed anchors to the displayed right edge.
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/eglobaltreetype.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/animation/animation.h"
#include "hitman3/characters/fightcontroller.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

extern float g_fPIPViewSlideInTime;
extern float g_fPIPCameraSlideInTime;

// Port copy of ZHM3CameraEventCameraClass::UpdateViewportSize (src/hitman3/camera/hm3cameraeventcameraclass.cpp, 0x00311984).
void ZHM3CameraEventCameraClass::UpdateViewportSize()
{
    // Port: the game reads the main camera's field of view here and takes a
    // tangent of it for the right and the bottom feed (tanf, 0x00311984), but uses
    // neither; both are left out.
    float fTime = static_cast<float>(g_pSysInterface->FrameTime - m_ttActivateTime);
    if (m_fPrc < 1.0f) {
        uint32 lSizeX = g_pSysInterface->WindowFirst->GetSizeX();
        uint32 lSizeY = g_pSysInterface->WindowFirst->GetSizeY();
        m_fXMinVal = 0.0f;
        m_fYMinVal = 0.0f;
        m_fXMaxVal = static_cast<float>(lSizeX);
        m_fYMaxVal = static_cast<float>(lSizeY);
        float fPrc = fTime / g_fPIPViewSlideInTime;
        m_fPrc = fPrc < 1.0f ? fPrc : 1.0f;
        switch (m_eViewPosition) {
        case EventCamera::eRight: {
            float fX = static_cast<float>(lSizeX) - static_cast<float>(lSizeX) / 3.0f;
            float fMin = (m_fXMaxVal - fX) * m_fPrc;
            m_fXMinVal = m_fXMaxVal - (fMin > 10.0f ? fMin : 10.0f);
            // Anchor the whole feed to the displayed edge. The camera projection,
            // main-view scissor, border and CCTV overlay all use these bounds.
            float fOffset = static_cast<float>(GetRenderRightEdge()) - m_fXMaxVal;
            m_fXMinVal += fOffset;
            m_fXMaxVal += fOffset;
            break;
        }
        case EventCamera::eBottom: {
            float fY = static_cast<float>(lSizeY) - static_cast<float>(lSizeY) / 3.0f;
            float fMin = (m_fYMaxVal - fY) * m_fPrc;
            m_fYMinVal = m_fYMaxVal - (fMin > 10.0f ? fMin : 10.0f);
            break;
        }
        default:
            break;
        }
        if (m_pOverlayCamera) {
            float fW = m_fXMaxVal - m_fXMinVal;
            float fH = m_fYMaxVal - m_fYMinVal;
            m_pOverlayCamera->HideTopLeftBorder(false);
            m_pOverlayCamera->SetupTopLeftBorder(fW, fH);
        }
        SetViewPorts();
    } else {
        float fSlide = fTime - g_fPIPViewSlideInTime;
        if (fSlide <= g_fPIPCameraSlideInTime) {
            float fPrc = 1.0f - fSlide / g_fPIPCameraSlideInTime;
            float fW = m_fXMaxVal - m_fXMinVal;
            float fH = m_fYMaxVal - m_fYMinVal;
            switch (m_eViewPosition) {
            case EventCamera::eRight:
                fH *= fPrc;
                break;
            case EventCamera::eBottom:
                fW *= fPrc;
                break;
            default:
                break;
            }
            if (m_pOverlayCamera) {
                m_pOverlayCamera->HideTopLeftBorder(false);
                m_pOverlayCamera->SetupTopLeftBorder(fW, fH);
            }
        } else {
            m_pOverlayCamera->HideTopLeftBorder(true);
        }
    }
}
