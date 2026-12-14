#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_STANDARDWINDOW_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_STANDARDWINDOW_H

#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "common/zstl/zstlvector.h"

class ZStandardWindow : public IWindowInterface {
public:
    ZStandardWindow(ZMenuElements *pMenuElements);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus);
    virtual void CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow);
    virtual bool Update(int iFocusId);
    virtual const std::vectorS<IGUIElement *, 44> *GetCurrentElements() const;
    virtual void Cancel();
    virtual void Invalidate();
    virtual void GrapFocus();
    virtual bool IsDialog() const;
    virtual bool IsTRC() const;
    virtual int GetTRCPriority() const;

private:
    // Element metadata, one entry per GUI element this window manages.
    std::vector<IWindowInterface::ZElementExtraInfo,
        std::allocator<IWindowInterface::ZElementExtraInfo> >
        m_vecGUIElementExtraInfo; // 0x90
    std::vectorS<IGUIElement *, 44> m_vecCurrentElements; // 0x9c
    int32 m_iAlignmentId;
    bool m_bDialogWindow;
    bool m_bTRCWindow;
    int m_iTRCPriority;
};

typedef char check_zstandardwindow_size[(sizeof(void *) != 4 || (sizeof(ZStandardWindow) == 0x15c)) ? 1 : -1];

#endif
