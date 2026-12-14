#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINSYS_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINSYS_H

#include "openblood/engine_types.h"
#include "engine/zwindows/winevents.h"
#include "engine/zwindows/wininput.h"
#include "engine/zstdlib/reftab.h"
class ZWINDOW;

#include "engine/zwindows/interface.h"

class ZWinGfxHandler;
class ZWINDOWS;
class ZGEOM;

struct ZWINDOWSLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZWINDOWS : public ZWINGROUP {
    friend struct cProperties;
    friend class ZXMLGUISystem;
    friend struct ZWINDOWSLayoutCheck;

public:
    ZWINDOWS(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWINDOWS();
    virtual void ClassInit();
    virtual void ClassFrameUpdate();
    virtual bool Notify(ZWMEVENT *pEv, ZWINGROUP *pReceiver);
    virtual bool NotifySubscribers(ZWMEVENT *pEv);
    virtual void CheckCommands();
    virtual void SetFocusedControl(ZWINGROUP *pControl);
    virtual ZWINGROUP *GetFocusedControl() const;
    virtual void ReleaseFocusedControl(ZWINGROUP *pControl, bool bFindNewFocus);
    virtual void PushWindow(ZWINDOW *pWindow);
    virtual void PushWindow(REF rWindow);
    virtual void PopWindow();
    virtual REF SetMousePos(float *v2MousePos);
    virtual void GetMousePos(V2 &v2MousePos);
    virtual void SetShowMouse(bool bShow);
    virtual REF UpdateMouse();
    virtual void SetMouseSpeed(float fSpeed);
    virtual void SetMousePosition(float *vPos);
    virtual void SetMouseDeltaPos(float *v2DeltaPos);
    virtual REF GetMouseGeom() const;
    virtual void ForceUpdateMouse();
    virtual void AddCamera(ZCAMERA *pCam);
    virtual void RemoveCamera(ZCAMERA *pCam);
    virtual void SetUseZBuffer(bool bUse);
    virtual bool SetClearScreen(bool bClear);
    virtual void SetBackColor(int32 r, int32 g, int32 b);
    virtual void SetBackColor(int32 rgb);
    virtual void SetGfxHandler(ZWinGfxHandler *pNewHandler);
    virtual ZWinGfxHandler *GetGfxHandler() const;
    float GetBgScale() const { return m_fBgScale; }
    virtual bool Notify(ZWM_MESSAGE msg, _evdata Param1, _evdata Param2, ZWINGROUP *pReceiver);
    virtual void AddSubscriber(uint32 dwMessages, _evdata dwParam1, ZWINGROUP *pSubscriber, float fPrio, bool bCompareParam);
    virtual void RemoveSubscriber(uint32 dwMessages, _evdata dwParam1, ZWINGROUP *pSubscriber);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    void CopyData(const ZGEOM *Source);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    ZGEOM *Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive);
    void GetMainCamera(REF &ref);
    ZCAMERA *GetMainCamera() { return m_pMainCamera; }
    void SetMainCamera(const REF &ref);
    void GetGfxHandler(REF &ref);
    void SetGfxHandler(const REF &ref);
    enum EInputMask { INPUT_KEY_DOWN = 0x200 };
    static int OnInput(int iKey, int iMask, void *pThis);
    int GetActivateBy(int iId);
    void InvalidateView();
    void LoadInit();
    void EnableFade(bool bFade);
    void UpdateAlpha();
    void FadeGroup(uint8 lAlpha, ZWINGROUP *pWinGroup);
    void BackupAlpha(ZWINGROUP *pWingroup);
    void RestoreAlpha(ZWINGROUP *pWingroup);
    bool HasFocus() { return m_Subscribers.Count() > 0 && m_pControlInFocus != 0; }
    bool IsMouseActive() const { return m_bMouseActive; }
    void SetLeftMouseDown(bool bDown) { m_bLeftMouseDown = bDown; }

private:
    friend struct ZWINDOWSControlLayoutCheck;
    friend struct ZWINDOWSGfxHandlerLayoutCheck;
    friend struct ZWINDOWSMouseFocusLayoutCheck;
    friend struct ZWINDOWSMouseGeomLayoutCheck;
    friend struct ZWINDOWSMouseSpeedLayoutCheck;
    ZWINGROUP *m_pControlInFocus;                   // 0x50
    ZCAMERA *m_pMainCamera;
    REF m_rMouse;                                   // 0x58
    V2 m_v2MousePos;                                // 0x5c
    V2 m_v2glMouse;                                 // 0x64
    V2 m_v2MouseDelta;                              // 0x6c
    V2 m_v2Pos;                                     // 0x74
    float m_fMouseSpeed;                            // 0x7c
    float m_fBgScale;                               // 0x80
    LINKSORTREFTAB m_Subscribers;                   // 0x84
    LINKREFTAB m_WindowStack;                       // 0xb0
    REFTAB32 m_rtFreeSpriteArrays;                  // 0xd8
    REF m_rLastHit;                                 // 0x184
    REF m_rLastPushed;                              // 0x188
    LINKSORTREFTAB m_Cameras;                       // 0x18c
    REF m_rHitGeom;                                 // 0x1b8
    ZWinGfxHandler *m_pGfxHandler;                  // 0x1bc
    // Each entry packs the input mask above the 16-bit key code.
    enum { INPUT_QUEUE_CAPACITY = 5,
        INPUT_KEY_BITS = 16,
        INPUT_KEY_MASK = (1 << INPUT_KEY_BITS) - 1 };
    int m_aiInputQue[INPUT_QUEUE_CAPACITY];
    int m_iInputQuePos;
    bool m_bLeftMouseDownLastFrame;
    bool m_bLeftMouseDown;
    bool m_bMouseActive;
    bool m_bUseZBuffer;
    bool m_bClearScreen;
    bool m_bUpdateMouseFocus;                       // 0x1dd
    unsigned char unknown_1de[0x1e0 - 0x1de];
    ZWINGROUP *m_pExternalMouseColiGroup;           // 0x1e0
    bool m_bShow2d;                                 // 0x1e4
    bool m_bFadeEnabled;                            // 0x1e5
    unsigned char unknown_1e6[0x1e8 - 0x1e6];
    float m_fFade;                                  // 0x1e8
    ZWinInput m_WinInput;                           // 0x1ec
    int m_iNumOfAlphaBackups;                       // 0x3ac
    int8 m_aAlphaBackups[8];                        // 0x3b0
    static const int NUM_OF_ALPHA_BACKUP = 8;
};

// Record held in ZWINDOWS::m_Subscribers for every registered message
// subscriber: the receiver, the message mask it wants, the parameter it
// compares against and whether the comparison is done at all.
struct ZWMSUBSCRIPTION {
    REF rSubscriber;      // 0x0
    uint32 dwMessages;    // 0x4
    _evdata Param1;       // 0x8
    bool bCompareParam;   // 0xc
};

typedef char check_zwmsubscription_size[(sizeof(void *) != 4 || (sizeof(ZWMSUBSCRIPTION) == 0x10)) ? 1 : -1];

typedef char check_zwindows_size[(sizeof(void *) != 4 || (sizeof(ZWINDOWS) == 0x3b8)) ? 1 : -1];
typedef char check_zwindows_align[(sizeof(void *) != 4 || (__alignof__(ZWINDOWS) == 4)) ? 1 : -1];

// GetFocusedControl reads the focused control reference at 0x50.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINDOWSControlLayoutCheck {
    typedef char check_zwindows_control_offset[((unsigned int)&(((ZWINDOWS *)0)->m_pControlInFocus) == 0x50) ? 1 : -1];
};
#endif

// SetMouseSpeed stores the mouse sensitivity at 0x7c.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINDOWSMouseSpeedLayoutCheck {
    typedef char check_zwindows_mousespeed_offset[((unsigned int)&(((ZWINDOWS *)0)->m_fMouseSpeed) == 0x7c) ? 1 : -1];
};
#endif

// GetMouseGeom reads the mouse geometry reference at 0x58.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINDOWSMouseGeomLayoutCheck {
    typedef char check_zwindows_mousegeom_offset[((unsigned int)&(((ZWINDOWS *)0)->m_rMouse) == 0x58) ? 1 : -1];
};
#endif

// GetGfxHandler reads the handler reference at 0x1bc.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINDOWSGfxHandlerLayoutCheck {
    typedef char check_zwindows_gfxhandler_offset[((unsigned int)&(((ZWINDOWS *)0)->m_pGfxHandler) == 0x1bc) ? 1 : -1];
};
#endif

// ForceUpdateMouse sets the pending mouse-focus flag at 0x1dd.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINDOWSMouseFocusLayoutCheck {
    typedef char check_zwindows_mousefocus_offset[((unsigned int)&(((ZWINDOWS *)0)->m_bUpdateMouseFocus) == 0x1dd) ? 1 : -1];
};
#endif

#endif
