#include "engine/shared/moveutils/mapping.h"
#include "engine/system/sysinterface.h"

// 0x0026043c: ZMapping::ZMapping (92 bytes)
ZMapping::ZMapping() : m_StartTime(0), m_TimeInterval(0) {
    m_bMirror = false;
    m_bFlip = false;
    m_fCurVal = 0;
    m_fDstVal = 0;
    m_fStartVal = 0;
    TIMETYPE startTime(0);
    m_StartTime = startTime;
    TIMETYPE interval(0);
    m_TimeInterval = interval;
    m_bRunWhenPause = false;
}

// 0x00260498: ZMapping::FrameUpdate (360 bytes)
bool ZMapping::FrameUpdate() {
    float time = (m_bRunWhenPause ? g_pSysInterface->m_fActualTime.secs : g_pSysInterface->FrameTime.secs) / 1024.0f;
    float startTime = m_StartTime;
    if (time < startTime)
        return false;
    float interval = m_TimeInterval;
    if (startTime + interval <= time) {
        m_fCurVal = m_fDstVal;
        return true;
    }
    float fraction = (time - startTime) / interval;
    float change = m_fDstVal - m_fStartVal;
    float start = m_fStartVal;
    if (m_bMirror) {
        if (fraction > 0.5f) {
            start = m_fDstVal;
            change = -change;
            fraction = 1.0f - fraction;
        }
        change *= 0.5f;
        fraction += fraction;
    }
    float mapped;
    if (m_bFlip)
        mapped = 1.0f - MapFunction(1.0f - fraction);
    else
        mapped = MapFunction(fraction);
    m_fCurVal = change * mapped + start;
    return false;
}

// 0x00260600: ZMapping::MapFunction (8 bytes)
float ZMapping::MapFunction(float fIn) {
    return fIn;
}

// 0x00260608: ZMapping::SetCurVal (88 bytes)
void ZMapping::SetCurVal(float fCurVal) {
    m_fCurVal = fCurVal;
    m_fStartVal = fCurVal;
    if (m_bRunWhenPause)
        m_StartTime = g_pSysInterface->m_fActualTime;
    else
        m_StartTime = g_pSysInterface->FrameTime;
}

