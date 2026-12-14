#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zcontrol.h"
#include "openblood/replaceable.h"

// 0x00225040: IWindowInterface::IWindowInterface (164 bytes)
IWindowInterface::IWindowInterface(ZMenuElements *pMenuElements)
    : m_pResourceManager(0), m_bPopOnBack(true), m_pWinGroupBackGround(0), m_pFrameBackground(0),
      m_bUseBackgroundIngame(false), m_bBackgroundIsFrame(false), m_iWindowAlignment(EALIGN_TO_PARENT),
      m_iLineSpace(3), m_eNavigation(EVERTICAL), m_bOpen(false), m_bRollBackMark(false), m_bPauseEngine(true) {
    m_v2WindowSize[0] = 640.0f;
    m_v2WindowSize[1] = 480.0f;
}

// 0x00225dc0: IWindowInterface::GetTopLeftPos (344 bytes)
void IWindowInterface::GetTopLeftPos(V2 &v2TopLeftPos, float *v2ParentSize) {
    if (m_iWindowAlignment & EALIGN_TO_PARENT) {
        if (m_iWindowAlignment & EALIGN_LEFT) {
            v2TopLeftPos[0] = m_v2Pos[0];
        } else if (m_iWindowAlignment & EALIGN_RIGHT) {
            v2TopLeftPos[0] = v2ParentSize[0] - m_v2Pos[0] - m_v2WindowSize[0];
        } else {
            v2TopLeftPos[0] = v2ParentSize[0] * 0.5f + m_v2Pos[0] - m_v2WindowSize[0] * 0.5f;
        }
        if (m_iWindowAlignment & EALIGN_TOP) {
            v2TopLeftPos[1] = m_v2Pos[1];
        } else if (m_iWindowAlignment & EALIGN_BOTTOM) {
            v2TopLeftPos[1] = v2ParentSize[1] - m_v2Pos[1] - m_v2WindowSize[1];
        } else {
            v2TopLeftPos[1] = v2ParentSize[1] * 0.5f + m_v2Pos[1] - m_v2WindowSize[1] * 0.5f;
        }
    } else {
        if (m_iWindowAlignment & EALIGN_LEFT) {
            v2TopLeftPos[0] = m_v2Pos[0];
        } else if (m_iWindowAlignment & EALIGN_RIGHT) {
            v2TopLeftPos[0] = m_v2Pos[0] - m_v2WindowSize[0];
        } else {
            v2TopLeftPos[0] = m_v2Pos[0] - m_v2WindowSize[0] * 0.5f;
        }
        if (m_iWindowAlignment & EALIGN_TOP) {
            v2TopLeftPos[1] = m_v2Pos[1];
        } else if (m_iWindowAlignment & EALIGN_BOTTOM) {
            v2TopLeftPos[1] = m_v2Pos[1] - m_v2WindowSize[1];
        } else {
            v2TopLeftPos[1] = m_v2Pos[1] - m_v2WindowSize[1] * 0.5f;
        }
    }
}

// 0x002250e4: IWindowInterface::readParams (296 bytes)
void IWindowInterface::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    ReadBool(m_bPopOnBack, atts, "PopOnBack", false);
    ReadText(m_sBackground, "Background", atts);
    ReadText(m_sRollBackWindow, "RollBackWindow", atts);
    ReadAlignment(m_iWindowAlignment, atts);
    ReadFloat(m_v2WindowSize[0], atts, "W");
    ReadFloat(m_v2WindowSize[1], atts, "H");
    ReadBool(m_bUseBackgroundIngame, atts, "UseBackgroundIngame", false);
    ReadInt(m_iLineSpace, atts, "LineSpace");
    ReadNavigation(m_eNavigation, atts);
    ReadBool(m_bBackgroundIsFrame, atts, "Frame", false);
    ReadBool(m_bRollBackMark, atts, "RollBackMark", false);
    ReadBool(m_bPauseEngine, atts, "PauseEngine", false);
}

// 0x0022520c: IWindowInterface::SetupGUIElements (2188 bytes)
ZGUIElementLink IWindowInterface::SetupGUIElements(float *v2Pos, ENavigation eAlignment,
    std::vectorS<IGUIElement *, 44> &vecGUIElements,
    ZResourceManager *pResourceManager, ZWINGROUP *pParent,
    ZGUIElementLink *pElementLink) {
    V2 v2StartPos;
    v2copy(v2StartPos, v2Pos);
    V2 v2AbsoluteStartPos = { 0.0f, 0.0f };
    std::vectorS<ZGUIElementLink, 44> vecGUIElementLink;
    for (IGUIElement **it = vecGUIElements.begin(); it != vecGUIElements.end(); ++it) {
        if (eAlignment == EVERTICAL) {
            switch ((*it)->GetAlignment()) {
            case ZResourceManager::ECENTER:
                v2StartPos[0] = m_v2WindowSize[0] * 0.5f;
                break;
            case ZResourceManager::ELEFT:
                v2StartPos[0] = v2Pos[0];
                break;
            case ZResourceManager::ERIGHT:
                v2StartPos[0] = m_v2WindowSize[0];
                break;
            }
        }
        ZGUIElementLink GUIElementLink;
        if ((*it)->IsPositioned()) {
            V2 v2ElementPos;
            (*it)->GetPos(v2ElementPos);
            if (v2ElementPos[0] != -5000.0f) {
                v2ElementPos[0] += v2AbsoluteStartPos[0];
            } else {
                v2ElementPos[0] = v2StartPos[0];
            }
            if (v2ElementPos[1] > -5000.0f) {
                v2ElementPos[1] += v2AbsoluteStartPos[1];
            } else {
                v2ElementPos[1] = v2StartPos[1];
            }
            GUIElementLink = (*it)->Setup(v2ElementPos, pResourceManager, pParent);
            v2copy(v2StartPos, v2ElementPos);
        } else {
            GUIElementLink = (*it)->Setup(v2StartPos, pResourceManager, pParent);
        }
        if (eAlignment == EVERTICAL) {
            v2StartPos[1] += GUIElementLink.m_fSizeY + m_iLineSpace;
            v2Pos[1] = v2StartPos[1];
        } else if (eAlignment == EHORIZONTAL) {
            v2StartPos[0] += GUIElementLink.m_fSizeX + 5.0f;
        }
        vecGUIElementLink.push_back(GUIElementLink);
    }
    if (eAlignment != EVERTICAL && vecGUIElementLink.size()) {
        v2Pos[1] += vecGUIElementLink[0].m_fSizeY + m_iLineSpace;
    }
    if (eAlignment == EVERTICAL) {
        bool bAnyLink = false;
        for (uint32 i = 0; i < vecGUIElementLink.size() && !bAnyLink; i++) {
            bAnyLink = vecGUIElementLink[i].UsesLinks();
        }
        if (bAnyLink) {
            if (pElementLink) {
                vecGUIElementLink.insert(0, *pElementLink);
            }
            for (uint32 i = 0; i < vecGUIElementLink.size(); i++) {
                ZGUIElementLink &link = vecGUIElementLink[i];
                if (link.UsesLinks()) {
                    link.m_apFocusIn[ZGUIElementLink::UP]->SetNextFocus(GetUpLink(i, vecGUIElementLink), Up);
                    link.m_apFocusIn[ZGUIElementLink::DOWN]->SetNextFocus(GetDownLink(i, vecGUIElementLink), Down);
                }
            }
        } else {
            if (pElementLink) {
                return *pElementLink;
            }
            return ZGUIElementLink(0.0f, 0.0f);
        }
    } else {
        for (uint32 i = 0; i < vecGUIElementLink.size(); i++) {
            ZGUIElementLink &link = vecGUIElementLink[i];
            if (link.UsesLinks()) {
                link.m_apFocusIn[ZGUIElementLink::LEFT]->SetNextFocus(GetUpLink(i, vecGUIElementLink), Left);
                link.m_apFocusIn[ZGUIElementLink::RIGHT]->SetNextFocus(GetDownLink(i, vecGUIElementLink), Right);
            }
        }
        if (pElementLink) {
            bool bFirst = true;
            for (uint32 i = 0; i < vecGUIElementLink.size(); i++) {
                if (vecGUIElementLink[i].UsesLinks()) {
                    if (bFirst) {
                        if (pElementLink->m_apFocusIn[ZGUIElementLink::DOWN]) {
                            pElementLink->m_apFocusIn[ZGUIElementLink::DOWN]->SetNextFocus(vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::UP], Down);
                            vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::UP]->SetNextFocus(pElementLink->m_apFocusIn[ZGUIElementLink::DOWN], Up);
                        }
                        if (pElementLink->m_apFocusIn[ZGUIElementLink::UP]) {
                            pElementLink->m_apFocusIn[ZGUIElementLink::UP]->SetNextFocus(vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::DOWN], Up);
                            vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::DOWN]->SetNextFocus(pElementLink->m_apFocusIn[ZGUIElementLink::UP], Down);
                        }
                        bFirst = false;
                    } else {
                        vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::UP]->SetNextFocus(pElementLink->m_apFocusIn[ZGUIElementLink::DOWN], Up);
                    }
                }
            }
        }
    }
    ZCONTROL *pUpLink = 0;
    ZCONTROL *pDownLink = 0;
    if (eAlignment == EVERTICAL) {
        pUpLink = GetDownLink(vecGUIElementLink.size(), vecGUIElementLink);
        pDownLink = GetUpLink(0, vecGUIElementLink);
    } else {
        for (uint32 i = 0; i < vecGUIElementLink.size(); i++) {
            if (vecGUIElementLink[i].UsesLinks()) {
                pUpLink = vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::UP];
                pDownLink = vecGUIElementLink[i].m_apFocusIn[ZGUIElementLink::DOWN];
                break;
            }
        }
    }
    if (pElementLink && pElementLink->m_apFocusIn[ZGUIElementLink::UP]) {
        pUpLink = pElementLink->m_apFocusIn[ZGUIElementLink::UP];
    }
    return ZGUIElementLink(0.0f, 0.0f, pUpLink, pDownLink);
}

// 0x00225a98: IWindowInterface::GetUpLink (108 bytes)
ZCONTROL *IWindowInterface::GetUpLink(int iIndex, const std::vectorS<ZGUIElementLink, 44> &vecGUIElementLink) {
    for (int i = iIndex - 1; i >= 0; i--) {
        const ZGUIElementLink &link = vecGUIElementLink.m_Data[i];
        if (link.UsesLinks()) {
            return link.m_apFocusIn[ZGUIElementLink::DOWN];
        }
    }
    for (int i = vecGUIElementLink.m_iSize - 1; i >= iIndex; i--) {
        const ZGUIElementLink &link = vecGUIElementLink.m_Data[i];
        if (link.UsesLinks()) {
            return link.m_apFocusIn[ZGUIElementLink::DOWN];
        }
    }
    return 0;
}

// 0x00225b04: IWindowInterface::GetDownLink (120 bytes)
ZCONTROL *IWindowInterface::GetDownLink(int iIndex, const std::vectorS<ZGUIElementLink, 44> &vecLinks) {
    for (uint32 i = iIndex + 1; i < vecLinks.m_iSize; i++) {
        const ZGUIElementLink &link = vecLinks.m_Data[i];
        if (link.UsesLinks()) {
            return link.m_apFocusIn[ZGUIElementLink::UP];
        }
    }
    for (int i = 0; i < iIndex; i++) {
        const ZGUIElementLink &link = vecLinks.m_Data[i];
        if (link.UsesLinks()) {
            return link.m_apFocusIn[ZGUIElementLink::UP];
        }
    }
    return 0;
}

// 0x00225b7c: IWindowInterface::SetFirstFocus (100 bytes)
void IWindowInterface::SetFirstFocus(std::vectorS<IGUIElement *, 44> &vecGUIElements) {
    IGUIElement **ppElement = vecGUIElements.m_Data;
    while (ppElement != vecGUIElements.m_Data + vecGUIElements.m_iSize && !(*ppElement++)->SetFocus(false)) {
    }
}

// 0x00225be0: IWindowInterface::OpenWindow (268 bytes)
OBM_FN void IWindowInterface::OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) {
    m_bOpen = true;
    V2 v2Pos = { 0.0f, 0.0f };
    ZWINGROUP *pBackgroundParent = pParent;
    ZColorSet ColorSet;
    if (!m_sBackground.empty() && !IsDialog() && !IsTRC()) {
        V3 v3Pos;
        pParent->GetPos(v3Pos);
        v2copy(v2Pos, v3Pos);
        pBackgroundParent = pResourceManager->GetBackgroundWinGroup();
    }
    if (m_bBackgroundIsFrame) {
        m_pFrameBackground = pResourceManager->GetFrame(v2Pos, &ColorSet, pBackgroundParent, m_v2WindowSize,
            m_sBackground.c_str(), ZResourceManager::ELEFT);
    } else {
        m_pWinGroupBackGround = pResourceManager->GetGraphic(v2Pos, &ColorSet, pBackgroundParent, m_sBackground.c_str(),
            ZResourceManager::ELEFT, -1);
    }
}

// 0x00225cec: IWindowInterface::CloseWindow (80 bytes)
void IWindowInterface::CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow) {
    m_bOpen = false;
    pResourceManager->ReleaseGraphic(m_pWinGroupBackGround);
    pResourceManager->ReleaseFrame(m_pFrameBackground);
    m_pWinGroupBackGround = 0;
    m_pFrameBackground = 0;
}

// 0x00225d3c: IWindowInterface::CallCancel (104 bytes)
void IWindowInterface::CallCancel(std::vectorS<IGUIElement *, 44> &vecGUIElements) {
    for (uint32 i = 0; i < vecGUIElements.m_iSize; i++) {
        vecGUIElements.m_Data[i]->Cancel();
    }
}

// 0x00225da4: IWindowInterface::ZElementExtraInfo::ZElementExtraInfo (20 bytes)
IWindowInterface::ZElementExtraInfo::ZElementExtraInfo(IGUIElement *pGUIElement, ENavigation eNavigation, int32 iMask) {
    m_pGUIElement = pGUIElement;
    m_iAlignmentOverride = (iMask << 16) + eNavigation;
}

// 0x00225db8: IWindowInterface::ZElementExtraInfo::GetNavigation (8 bytes)
ENavigation IWindowInterface::ZElementExtraInfo::GetNavigation() {
    return static_cast<ENavigation>(m_iAlignmentOverride & 0xFFFFu);
}

// 0x0044e4f8: IWindowInterface::PushSubWindow (8 bytes)
void IWindowInterface::PushSubWindow(const char *pszName, IGUIElement *pCallbackElement, bool bGrapFocus, bool bResetStack) {}

// 0x0044e500: IWindowInterface::PopSubWindow (8 bytes)
bool IWindowInterface::PopSubWindow() { return false; }

// 0x0044e508: IWindowInterface::GetTopSubWindow (8 bytes)
IWindowInterface *IWindowInterface::GetTopSubWindow() {
    return 0;
}

// 0x0044e510: IWindowInterface::GetButtomSubWindow (8 bytes)
IWindowInterface *IWindowInterface::GetButtomSubWindow() {
    return 0;
}

// 0x0044e518: IWindowInterface::GetCurrentElements (8 bytes)
const vectorS<IGUIElement *, 44> *IWindowInterface::GetCurrentElements() const {
    return 0;
}

// 0x0044e520: IWindowInterface::Cancel (8 bytes)
void IWindowInterface::Cancel() {}

// 0x0044e528: IWindowInterface::Invalidate (8 bytes)
void IWindowInterface::Invalidate() {}

// 0x0044e530: IWindowInterface::GrapFocus (8 bytes)
void IWindowInterface::GrapFocus() {}

// 0x0044e538: IWindowInterface::IsDialog (8 bytes)
bool IWindowInterface::IsDialog() const {
    return false;
}

// 0x0044e540: IWindowInterface::IsTRC (8 bytes)
bool IWindowInterface::IsTRC() const {
    return false;
}

// 0x0044e548: IWindowInterface::GetTRCPriority (8 bytes)
int IWindowInterface::GetTRCPriority() const {
    return 0;
}

// 0x0044e550: IWindowInterface::Click (8 bytes)
void IWindowInterface::Click(IGUIElement *pGUIelement, eZWUserEvents eUserEvent, uint32 iSubCommand) {}

