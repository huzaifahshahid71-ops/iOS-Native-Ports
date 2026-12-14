#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_WINDOWINTERFACE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_WINDOWINTERFACE_H

#include "openblood/engine_types.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlstring.h"

class ZMenuElements;
class ZResourceManager;
class ZWINGROUP;
class ZFRAME;

using std::vectorS;

// The recovered consistency checks and the debug records spell the type
// ENavigation at global scope; the enumeration itself is nested in ZGUIBase.
typedef ZGUIBase::ENavigation ENavigation;

// Layout of IWindowInterface, recovered from HITMAN3.ELF STABS: a 0x90 byte
// class deriving from the polymorphic ZGUIBase. Virtual methods are declared in original vtable slot order; slots 2, 3 and 6
// are pure in the original vtable and are overridden by ZStandardWindow and
// ZComponentWindow.
class IWindowInterface : public ZGUIBase {
public:
    IWindowInterface(ZMenuElements *pMenuElements);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) = 0;
    virtual void CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow) = 0;
    virtual void PushSubWindow(const char *pszName, IGUIElement *pCallbackElement, bool bGrapFocus, bool bResetStack);
    virtual bool PopSubWindow();
    virtual bool Update(int iFocusId) = 0;
    virtual IWindowInterface *GetTopSubWindow();
    virtual IWindowInterface *GetButtomSubWindow();
    virtual const vectorS<IGUIElement *, 44> *GetCurrentElements() const;
    virtual void Cancel();
    virtual void Invalidate();
    virtual void GrapFocus();
    virtual bool IsDialog() const;
    virtual bool IsTRC() const;
    virtual int GetTRCPriority() const;
    virtual void Click(IGUIElement *pGUIelement, eZWUserEvents eUserEvent, uint32 iSubCommand);

    struct ZElementExtraInfo {
        IGUIElement *m_pGUIElement; // 0x0

    private:
        // The reference packs the navigation into the low 16 bits of this
        // word; the constructor at 0x225da4 stores (iMask << 16) + eNavigation.
        int32 m_iAlignmentOverride; // 0x4

        friend struct ZElementExtraInfoLayoutCheck;

    public:
        ZElementExtraInfo(IGUIElement *pGUIElement, ENavigation eNavigation, int32 iMask);
        ENavigation GetNavigation();
        int32 GetNavigationId() { return m_iAlignmentOverride; }
    };

protected:
    void SetFirstFocus(std::vectorS<IGUIElement *, 44> &vecGUIElements);
    ZGUIElementLink SetupGUIElements(float *v2Pos, ENavigation eAlignment, std::vectorS<IGUIElement *, 44> &vecGUIElements,
        ZResourceManager *pResourceManager, ZWINGROUP *pParent, ZGUIElementLink *pElementLink);
    void CallCancel(std::vectorS<IGUIElement *, 44> &vecGUIElements);
    ZCONTROL *GetUpLink(int iIndex, const std::vectorS<ZGUIElementLink, 44> &vecGUIElementLink);
    ZCONTROL *GetDownLink(int iIndex, const std::vectorS<ZGUIElementLink, 44> &vecLinks);

public:
    enum EWindowAlignment {
        EALIGN_LEFT = 0x01,
        EALIGN_RIGHT = 0x02,
        EALIGN_TOP = 0x10,
        EALIGN_BOTTOM = 0x20,
        EALIGN_TO_PARENT = 0x100
    };

    void GetTopLeftPos(V2 &v2TopLeftPos, float *v2ParentSize);
    bool PopsOnBack() const { return m_bPopOnBack; }
    int32 GetLineSpace() const { return m_iLineSpace; }
    zstring GetRollBackWindow() {
        zstring window(m_sRollBackWindow);
        return static_cast<const zstring &>(window);
    }
    float *GetWindowSize() { return m_v2WindowSize; }
    bool IsOpen() const { return m_bOpen; }
    bool GetRollBackMark() const { return m_bRollBackMark; }
    bool GetPauseEngine() { return m_bPauseEngine; }

private:
    friend class ZXMLGUISystem;
    friend class ZStandardWindow;
    friend class ZComponentWindow;
    ZResourceManager *m_pResourceManager; // 0x4c
    bool m_bPopOnBack; // 0x50
    zstring m_sBackground; // 0x54
    zstring m_sRollBackWindow; // 0x60
    ZWINGROUP *m_pWinGroupBackGround; // 0x6c
    ZFRAME *m_pFrameBackground; // 0x70
    V2 m_v2WindowSize; // 0x74
    bool m_bUseBackgroundIngame; // 0x7c
    bool m_bBackgroundIsFrame; // 0x7d
    uint32 m_iWindowAlignment; // 0x80
    int32 m_iLineSpace; // 0x84
    ENavigation m_eNavigation; // 0x88
    bool m_bOpen; // 0x8c
    bool m_bRollBackMark; // 0x8d
    bool m_bPauseEngine; // 0x8e
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_iwindowinterface_size[(sizeof(IWindowInterface) == 0x90) ? 1 : -1];
typedef char check_iwindowinterface_align[(__alignof__(IWindowInterface) == 4) ? 1 : -1];
typedef char check_zelementextrainfo_size[(sizeof(IWindowInterface::ZElementExtraInfo) == 0x8) ? 1 : -1];
typedef char check_zelementextrainfo_align[(__alignof__(IWindowInterface::ZElementExtraInfo) == 4) ? 1 : -1];
#endif

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZElementExtraInfoLayoutCheck {
    typedef char check_gui_element_offset[(OPENBLOOD_MEMBER_OFFSET(IWindowInterface::ZElementExtraInfo, m_pGUIElement) == 0x0) ? 1 : -1];
    typedef char check_alignment_override_offset[(OPENBLOOD_MEMBER_OFFSET(IWindowInterface::ZElementExtraInfo, m_iAlignmentOverride) == 0x4) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

// The reference symbol _ZN16IWindowInterface17ZElementExtraInfo13GetNavigationEv
// carries no const qualifier, so the member itself is not const. The operand of
// static_cast is unevaluated and emits neither data nor code.
typedef ENavigation (IWindowInterface::ZElementExtraInfo::*ZElementExtraInfoGetNavigationMethod)();

#endif
