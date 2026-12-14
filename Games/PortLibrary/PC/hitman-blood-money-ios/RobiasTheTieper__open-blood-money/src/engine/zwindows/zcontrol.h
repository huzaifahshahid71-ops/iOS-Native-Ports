#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZCONTROL_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZCONTROL_H

enum EFocusMove {
    Whatever = 0,
    Left = 1,
    Right = 2,
    Up = 3,
    Down = 4
};

class ZBaseGeom;
class ZGEOMCLASSINFO;
#include "openblood/engine_types.h"
#include "engine/zwindows/interface.h"

// Control-style flags stored in m_dwControlStyle. SetVisible and
// SetDisabled set or clear one bit each; Enable and Disable clear and set
// the disabled bit.
enum EControlStyle {
    CONTROLSTYLE_VISIBLE = 0x01,
    CONTROLSTYLE_DISABLED = 0x02
};

// Control-state flags stored in m_dwControlState. The state graphics
// dispatcher maps normal/push/hover/focus/check/disabled to the matching
// color fields, which identifies the disabled flag used by the button.
enum EControlState {
    CONTROLSTATE_NORMAL = 0x01,
    CONTROLSTATE_PUSHED = 0x02,
    CONTROLSTATE_HOVER = 0x04,
    CONTROLSTATE_FOCUS = 0x08,
    CONTROLSTATE_CHECKED = 0x10,
    CONTROLSTATE_DISABLED = 0x20
};

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZWinGfxHandler;

class ZCONTROL : public ZWINGROUP {
    friend struct cProperties;
    friend class ZWinGfxHandler;
public:
    ZCONTROL(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual void Hide(bool bHide);
    virtual void HideRecursive(bool bHide);
    virtual bool WndMessage(ZWMEVENT *pMsg);
    virtual void Enable();
    virtual void Disable();
    virtual bool NotifyControl();
    virtual void SetNotifyControl(bool bNotify);
    virtual void SetOwner(REF rOwner);
    virtual void SetState(uint32 dwState);
    virtual uint32 GetState();
    virtual void UpdateStateGraphics(uint32 dwState);
    virtual void SetAvailibleStates(uint32 dwAvailibleStates);
    virtual void MouseLeave();
    virtual void MouseEnter(bool bJustPushed);
    virtual void Push(bool bFirst);
    virtual void Release();
    virtual void Click();
    virtual void SetControlId(int32 dwId);
    virtual int32 GetControlId();
    virtual void GrabFocus();
    virtual ZCONTROL *GetNextFocus(EFocusMove eFocusMove);
    virtual void SetNextFocus(ZCONTROL *pNext, EFocusMove eFocusMove);
    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnMouseMove(float *vPosition);
    virtual bool OnKeyUp(uint32 lKey);
    virtual bool OnKeyDown(uint32 lKey);
    virtual bool OnKeyPress(uint32 lKey);
    virtual bool OnKeyRepeat(uint32 lKey);
    virtual bool OnFocusReceived(REF rPrevFocus);
    virtual bool OnFocusLost(REF rNextFocus);
    virtual bool OnClick(float *vMousePos, REF rTarget);
    virtual bool OnSliderChange(REF rSlider, uint32 iValue);
    virtual bool OnScrollbarChange(REF rScrollbar, float fValue);
    virtual bool OnFocusChanged(REF rNextFocus, REF rPrevFocus);
    virtual bool OnStateChanged(REF rControl, uint32 dwNewState);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassInit();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit2();
    void CopyData(const ZGEOM *Source);
    void GetVisible(bool &visible);
    void SetVisible(const bool &visible);
    void GetDisabled(bool &disabled);
    void SetDisabled(const bool &disabled);
    bool IsEnabled() { return m_dwControlState != CONTROLSTATE_DISABLED; }
    void HideNonStateObject(uint32 dwState, ZBaseGeom *pBase);
protected:
    ZCONTROL *ResolveFocus(REF rControl, EFocusMove direction);

    REF m_rOwner; // 0x50
    uint32 m_dwShortcut; // 0x54
    int32 m_dwId; // 0x58
    uint32 m_dwControlStyle; // 0x5c
    uint32 m_dwControlState; // 0x60
    uint32 m_dwStates; // 0x64
    REF m_rLeftControl; // 0x68
    REF m_rRightControl; // 0x6c
    REF m_rUpControl; // 0x70
    REF m_rDownControl; // 0x74
    bool m_bNotifyControl; // 0x78
    bool m_bTextControl; // 0x79
    unsigned char unknown_07a[0x2];
    uint32 m_dwNormalColor; // 0x7c
    uint32 m_dwHoverColor; // 0x80
    uint32 m_dwFocusColor; // 0x84
    uint32 m_dwPushColor; // 0x88
    uint32 m_dwDisabledColor; // 0x8c
    uint32 m_dwCheckColor; // 0x90
};

typedef char check_zcontrol_size[(sizeof(void *) != 4 || (sizeof(ZCONTROL) == 0x94)) ? 1 : -1];

class ZScrollbar : public ZCONTROL {
public:
    ZScrollbar(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZScrollbar();
    virtual void ClassInit2();
    virtual bool OnMouseMove(float *vPos);
    virtual bool OnStateChanged(REF rControl, uint32 dwNewState);
    virtual void Update();
    virtual void UpdateBarPos(float fPos);
    virtual void SetBarSize(int32 dwSize);
    virtual void SetMoveAxis(int32 dwMoveAxis);
    virtual int32 GetMoveAxis();
    virtual void SetSliderButton(REF rButton);
    virtual void SetPosition(float fPosition);
    virtual float GetPosition();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    ZGEOM *Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive);
    ZGEOM *DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName, bool Recursive);
protected:
    void CopyScrollbarSettings(ZScrollbar *copy) const;

    int32 m_dwMoveAxis; // 0x94
    REF m_rTop; // 0x98
    REF m_rBottom; // 0x9c
    REF m_rSlider; // 0xa0
    float m_v2MousePos[2]; // 0xa4
    float m_fBarPos; // 0xac
    int32 m_dwSize; // 0xb0
    int32 m_dwOffset; // 0xb4
    bool m_bTracking; // 0xb8
    unsigned char unknown_0b9[0x3];
};

typedef char check_zscrollbar_size[(sizeof(void *) != 4 || (sizeof(ZScrollbar) == 0xbc)) ? 1 : -1];

#endif
