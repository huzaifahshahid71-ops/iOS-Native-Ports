#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINGFX_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WINGFX_H

#include "engine/zwindows/interface.h"

class ZLINEOBJ;
class ZBUTTON;
class ZFRAME;
class ZPANEL;
class ZCONTROL;

enum EWinGfxConstant {
    GEOMCLASS_WINOBJ = 0x20002c,
    GEOMCLASS_CHAROBJ = 0x20002d,
    TEXTTYPE_BUTTON_LABEL = 0x2f
};

class ZWinGfxHandler : public ZWINGROUP {
public:
    ZWinGfxHandler(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWinGfxHandler();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pSource);
    virtual ZCHAROBJ *CreateText(ZWINGROUP *pParent, const char *szTextId, uint32 uClassType);
    virtual ZLINEOBJ *CreateMultiLineText(ZWINGROUP *pParent, const char *szTextId, uint32 lWidth);
    virtual ZBUTTON *CreateTextButton(ZWINGROUP *pParent, const char *szTextId, uint32 lId, uint32 dwAlignment);
    virtual ZFRAME *CreateFrame(ZWINGROUP *pParent, uint32 lWidth, uint32 lHeight, uint32 iTemplate);
    virtual ZPANEL *CreateSimpleDialog(ZWINGROUP *pParent, ZCONTROL *pSubscriber, const char *szTextId, uint32 lIdYes, uint32 lIdNo, uint32 lWidth);
    uint32 GetNormalColor() const { return m_dwNormalColor; }
    uint32 GetHoverColor() const { return m_dwHoverColor; }
    uint32 GetFocusColor() const { return m_dwFocusColor; }
    uint32 GetPushColor() const { return m_dwPushColor; }
    uint32 GetDisabledColor() const { return m_dwDisabledColor; }
    uint32 GetCheckColor() const { return m_dwCheckColor; }
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    REF m_rHoriScrollBar;
    REF m_rVertScrollBar;
    REF m_rCheckButton;
    REF m_rFrame0;
    REF m_rFrame1;
    uint32 m_rClickSound;
    uint32 m_rHoverSound;
    REF m_rDefaultFont;
    uint32 m_dwNormalColor;
    uint32 m_dwHoverColor;
    uint32 m_dwFocusColor;
    uint32 m_dwPushColor;
    uint32 m_dwDisabledColor;
    uint32 m_dwCheckColor;
    char *m_szYes;
    char *m_szNo;
};

typedef char check_zwingfxhandler_size[(sizeof(void *) != 4 || (sizeof(ZWinGfxHandler) == 0x90)) ? 1 : -1];

#endif
