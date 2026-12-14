#include "engine/zwindows/xmlinterface/elements/animation.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/interface.h"
#include "openblood/crt.h"

// 0x0021b760: ZAnimation::ZAnimation (76 bytes)
ZAnimation::ZAnimation() {
    m_pGraphicGroup = 0;
    m_papWinObjs = 0;
    m_iNumOfFrames = 0;
    m_iCurrentFrame = 0;
    m_fDeltaTime = 0;
    m_iFramesPerSecond = 15;
}

// 0x0021b7ac: ZAnimation::Setup (452 bytes)
ZGUIElementLink ZAnimation::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pGraphicGroup = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, GetName(), m_eAlignment, -1);
    m_iNumOfFrames = m_pGraphicGroup->m_NrAttachGeom;
    m_papWinObjs = new ZWINOBJ *[m_iNumOfFrames];
    memset(m_papWinObjs, 0, m_iNumOfFrames * sizeof(ZWINOBJ *));
    for (ZBaseGeom *pBaseGeom = m_pGraphicGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        pGeom->Hide(true);
        const char *pszName = pGeom->Name();
        while (pszName && *pszName != '#') {
            pszName++;
        }
        if (pszName) {
            int32 iIndex = atoi(pszName + 1);
            if (iIndex < m_iNumOfFrames) {
                m_papWinObjs[iIndex] = static_cast<ZWINOBJ *>(pGeom);
            }
        }
    }
    m_iCurrentFrame = 0;
    m_fDeltaTime = 0;
    if (m_papWinObjs[0]) {
        m_papWinObjs[0]->Hide(false);
    }
    V2 v2Size;
    GetSize(m_pGraphicGroup, v2Size);
    ZGUIElementLink link(v2Size[0], v2Size[1]);
    return link;
}

// 0x0021b970: ZAnimation::ReleaseResources (68 bytes)
void ZAnimation::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseGraphic(m_pGraphicGroup);
    if (m_papWinObjs) {
        delete[] m_papWinObjs;
    }
    m_papWinObjs = 0;
}

// 0x0021b9b4: ZAnimation::Update (240 bytes)
void ZAnimation::Update(bool bPushed) {
    float fFrameTime = 1.0f / m_iFramesPerSecond;
    int32 iPreviousFrame = m_iCurrentFrame;
    m_fDeltaTime += g_pSysInterface->m_fActualTimeDelta;
    while (fFrameTime < m_fDeltaTime) {
        m_fDeltaTime -= fFrameTime;
        m_iCurrentFrame++;
        if (m_iCurrentFrame >= m_iNumOfFrames) {
            m_iCurrentFrame = 0;
        }
    }
    if (iPreviousFrame != m_iCurrentFrame) {
        if (m_papWinObjs[iPreviousFrame]) {
            m_papWinObjs[iPreviousFrame]->Hide(true);
        }
        if (m_papWinObjs[m_iCurrentFrame]) {
            m_papWinObjs[m_iCurrentFrame]->Hide(false);
        }
    }
}

// 0x0021baa4: ZAnimation::readParams (68 bytes)
void ZAnimation::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadInt(m_iFramesPerSecond, atts, "FramesPerSecond");
}

