#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_XMLGUISYSTEM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_XMLGUISYSTEM_H

#include "openblood/engine_types.h"
#include "engine/camera/basecamera.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/zwindows/winevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/vectorS"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"

class IGUIElement;
class IWindowInterface;
class ZCAMERA;
class ZFRAME;
class ZGROUP;
class ZMenuElements;
class ZWINGROUP;

struct SOpenWindowParams {
    bool bOpenWindow;
    zstring sWindow;
    bool bPushOnStack;
    bool bResetStack;
};

struct SCloseWindowParams {
    bool bCloseWindow;
    bool bCloseAll;
};

struct SRollBackParams {
    bool bRollBack;
    zstring sWindow;
    zstring sPushWindow;
    bool bKeepRollbackWindow;
};

class ZWINDOW;

class ZXMLGUISystem : public CWinEvent<ZWINDOW> {
public:
    enum EMenuLayer {
        EMENU = 0,
        EDIALOG = 1,
        ETRC = 2,
        NUM_OF_LAYERS = 3
    };

    struct SMenuLayer {
        ZWINGROUP *pParent;
        std::vectorS<IGUIElement *, 16> vReceiveAllInput;
        ZFRAME *pOverlayFrame;

        ~SMenuLayer() {}
    };

    static ZMessageResolver m_msgCreateViews;
    ZXMLGUISystem();
    virtual ~ZXMLGUISystem();
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init();
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnKeyPress(uint32 iKey);
    virtual bool OnSliderChange(REF rSlider, uint32 iValue);
    virtual void SetFocus();
    virtual void AddOtherWindowCount(int32 iNumWindows);
    void GetResources(REF &p);
    void GetFont(REF &p);
    void SetResources(const REF &p);
    void SetFont(const REF &p);
    void SetupCameras();
    void Cancel();
    void ResetCachedFunctions();
    void Set2DBackgroundCamClear(bool bClear);
    bool Get2DBackgroundCamClear() const;
    IWindowInterface *GetTopWindow();
    ZWINGROUP *GetCurrentWindowParent();
    void AddRecieveAllInput(IGUIElement *pElement);
    void RemoveRecieveAllInput(IGUIElement *pElement);
    void SendEventToRecieveAll(uint32 iKey, IGUIElement *pGUIElement);
    void UnPauseSpecificAudio();
    void ActivateMenu(const char *pszMenu, bool bShowMouse);
    void PopWindow();
    void OpenWindow(const char *pszWindowName, bool bPushOnStack, bool bResetStack);
    void OpenWindow(IWindowInterface *pWindowInterface, bool bPushWindow, ZWINGROUP *pParent);
    void RollBack(const char *pszWindowName, const char *pszPushWindowName, bool bKeepRollBackOnStack);
    void CloseWindow(bool bCloseAll);
    bool IsOnStack(const char *pszWindow);
    IGUIElement *GetElementInFocus();
    void HandleCachedFunctions();
    void ChangeLayer(EMenuLayer eMenuLayer);
    void AddOverlayFrame(SMenuLayer &MenuLayer);
    void ReleaseOverlayFrame(SMenuLayer &MenuLayer);
    EMenuLayer GetWindowLayer(IWindowInterface *pWindowInterface);
    IWindowInterface *GetNextTRCWindow();
    void AddTRCWindow(IWindowInterface *pTRCWindow);
    int32 GetNumOfWindows() const { return m_iNumOfWindows; }
    bool IsTRCWindowOpen() const { return m_iNumOfWindows > 0 && m_eCurrentLayer == ETRC; }
    bool HasWaitingTRCWindow() const { return m_iNumOfTRCWindows > 0; }
    ZResourceManager *GetResourceManager() { return &m_ResourceManager; }
    bool IsWindowPush() const { return m_bWindowPush; }

    bool m_bUnpauseGame;
    unsigned char unknown_031[0x3];

private:
    ZWINGROUP *m_pWinGroupResources;
    ZGROUP *m_pGroupFonts;
    ZResourceManager m_ResourceManager;
    int32 m_iLastFocusedElement;
    int32 m_iNumOfWindows;
    int32 m_iNumOtherWindows;
    IWindowInterface *m_apWindowStack[32];
    int32 m_aLastIndex[32];
    ZWINGROUP *m_pWinGroupHeader;
    ZMenuElements *m_pMenuElements;
    int32 m_iPlayerActivatedMenu;
    bool m_bInsideUpdate;
    bool m_bCloseSystem;
    bool m_bGot3dBackground;
    bool m_bAddBackgroundCamAnd3DCams;
    ZCAMERA *m_pBackgroundCam;
    ZCAMERA *m_pMenuCam;
    ZCAMERA *m_pDialogCam;
    ZCAMERA *m_pTRCCam;
    SOpenWindowParams m_OpenWindowParams;
    SCloseWindowParams m_CloseWindowParams;
    SRollBackParams m_RollBackParams;
    SMenuLayer m_aMenuLayer[3];
    EMenuLayer m_eCurrentLayer;
    bool m_bWindowPush;
    bool m_bRollBack;
    IWindowInterface *m_apTRCWindows[4];
    int m_iNumOfTRCWindows;
};

typedef char check_zxmlguisystem_size[(sizeof(void *) != 4 || (sizeof(ZXMLGUISystem) == 0x57c)) ? 1 : -1];

#endif
