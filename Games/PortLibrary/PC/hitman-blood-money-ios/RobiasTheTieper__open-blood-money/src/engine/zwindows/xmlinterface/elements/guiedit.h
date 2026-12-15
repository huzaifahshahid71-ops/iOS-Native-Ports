#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIEDIT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIEDIT_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/userevents.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
class ZCONTROL;
class ZMenuElements;
class ZResourceManager;
class ZWINGROUP;
class ZXMLGUISystem;
class ZColorSet;
class ZLINEOBJ;
class ZBUTTON;
class ZButtonGraphic;
struct ZGUIElementLink {
    friend class IGUIElement;
    friend class ZWeaponDetails;
    friend class IWindowInterface;

    enum EFocusIn {
        LEFT = 0,
        RIGHT = 1,
        UP = 2,
        DOWN = 3,
        NUM_OF_FOCUS_IN = 4
    };

    float m_fSizeX;
    float m_fSizeY;
    ZCONTROL *m_apFocusIn[NUM_OF_FOCUS_IN];

    ZGUIElementLink() {
        m_fSizeX = 0;
        m_fSizeY = 0;
        for (int i = 0; i < NUM_OF_FOCUS_IN; i++) {
            m_apFocusIn[i] = 0;
        }
        m_bUseLinks = false;
    }
    ZGUIElementLink(float fSizeX, float fSizeY) {
        m_fSizeX = fSizeX;
        m_fSizeY = fSizeY;
        for (int i = 0; i < NUM_OF_FOCUS_IN; i++) {
            m_apFocusIn[i] = 0;
        }
        m_bUseLinks = false;
    }
    ZGUIElementLink(float fSizeX, float fSizeY, ZCONTROL *pFocusIn);
    // The debug record places this four-argument form in elementlink.h with
    // the parameters fSizeX, fSizeY, pFocusInUp and pFocusInDown; it is only
    // ever inlined, so the reference carries no out-of-line copy of it.
    ZGUIElementLink(float fSizeX, float fSizeY, ZCONTROL *pFocusInUp, ZCONTROL *pFocusInDown) {
        m_fSizeX = fSizeX;
        m_fSizeY = fSizeY;
        m_apFocusIn[LEFT] = 0;
        m_apFocusIn[RIGHT] = 0;
        m_apFocusIn[UP] = pFocusInUp;
        m_apFocusIn[DOWN] = pFocusInDown;
        m_bUseLinks = pFocusInUp != 0 || pFocusInDown != 0;
    }
    bool UsesLinks() const { return m_bUseLinks; }

    friend class ZStandardWindow;

private:
    bool m_bUseLinks;
};

typedef char check_zguielementlink_size[(sizeof(void *) != 4 || (sizeof(ZGUIElementLink) == 0x1c)) ? 1 : -1];

class ZGUIBase {
public:
    friend class IWindowInterface;
    ZGUIBase();
    enum ENavigation {
        EVERTICAL = 0,
        EHORIZONTAL = 1
    };

    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    const char *GetName() const { return m_szName; }
    // ZGUIBase's constructor parks an unset position at -5000.0f in both axes.
    bool IsPositioned() const { return m_v2Pos[0] != -5000.0f || m_v2Pos[1] > -5000.0f; }
    void GetPos(V2 &v2Pos) const {
        v2Pos[0] = m_v2Pos[0];
        v2Pos[1] = m_v2Pos[1];
    }

private:
    char m_szName[64]; // 0x04
protected:
    bool ReadNavigation(ENavigation &eNavigation, const char **atts);
    void GetSize(ZWINGROUP *pWinGroup, float *v2Size) const;
    void SetStr(char *pszDestination, const char *pszSource);
    void LinkVertical(ZCONTROL *pControlUp, ZCONTROL *pControlDown);
    bool ReadType(uint32 &iType, const char **atts);
    bool ReadElementAlignment(ZResourceManager::EAlignment &eAlignment, const char **atts, const char *pszAttributeName);
    void SetChecked(bool bChecked, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked);

    V2 m_v2Pos; // 0x44
};

typedef char check_zguibase_size[(sizeof(void *) != 4 || (sizeof(ZGUIBase) == 0x4c)) ? 1 : -1];

#include "engine/zwindows/xmlinterface/elements/colorset.h"

class IGUIElement : public ZGUIBase {
    friend class ZMenuElements;
    friend class ZStandardWindow;
    friend class ZComponentWindow;
public:
    // A control ID combines the element index with an optional subcommand.
    enum {
        SUBCOMMAND_SHIFT = 16,
        ELEMENT_INDEX_MASK = (1 << SUBCOMMAND_SHIFT) - 1
    };

    enum EControlPrompt {
        NONE = 0,
        SELECT = 1,
        TOGGLE = 2,
        CHANGE_SETTINGS = 4,
        SCROLL = 8,
        BACK = 16
    };

    IGUIElement();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void OpenSubwindow();
    virtual void SetValue(int32 iValue);
    virtual bool Use();
    virtual void FocusUpdate();
    // 0x0044da70: IGUIElement::Setup (120 bytes)
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
        ZGUIElementLink temp;
        return temp;
    }
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void Cancel();
    virtual void Invalidate();
    virtual const char *GetWindow();
    ZResourceManager::EAlignment GetAlignment() const { return m_eAlignment; }
    ZColorSet *GetColorSet() const { return m_pColorSet; }
    ZResourceManager::EFontType GetFontType() const { return m_eFontType; }
    bool UseShadow() const { return m_bShadow; }
    void SetColorSet(ZColorSet *pColorSet) { m_pColorSet = pColorSet; }
protected:
    int32 GenerateSubId(int32 iId);
    int32 GetId(int32 iSubId);
    int32 GetIndexFromId(int32 iId);
    void Fade(ZWINGROUP *pWinGroup, unsigned char iAlpha);
    void SetLineSpace(ZWINGROUP *pWinGroup, int32 iLineSpace);
    void SetLineWidth(ZWINGROUP *pWinGroup, int32 iLineWidth);
    int8 GetNumberOfLines(ZWINGROUP *pWinGroup);
    void GetRightPosOfTextGroup(ZWINGROUP *pWinGroup, V3 &v3Pos, int32 iSpace);
    void ChangeType(ZWINGROUP *pWinGroup, unsigned char iType);
    void SetColor(uint32 iColor, ZWINGROUP *pWinGroup, uint32 iType);
    void ChangeColorSet(ZWINGROUP *pWinGroup, ZColorSet *pColorSet);
    void ChangeColor(ZWINGROUP *pWinGroup, ZColorSet *pColorSet, ZColorSet::EColorIndex eColorIndex);
    void SetAnimateAlpha(ZWINGROUP *pWinGroup, bool bAnimate);
    void SetAnimateAlphaRecur(ZWINGROUP *pWinGroup, bool bAnimate);
    void FadeRecur(ZWINGROUP *pWinGroup, unsigned char iAlpha);
    ZLINEOBJ *GetFirstLineObj(ZWINGROUP *pWinGroup);
    void OpenWindow(const char *pszWindowName, bool bPushOnStack, bool bResetStack);
    void CloseWindow(bool bCloseAll);
    void RollBackIfOnStack(const char *pszWindow, bool bPushOnStack, bool bResetStack);

protected:
    ZColorSet *m_pColorSet; // 0x4c
    int32 m_iIndex; // 0x50
    int32 m_iControlPrompt; // 0x54
    ZResourceManager::EFontType m_eFontType; // 0x58
    ZResourceManager::EAlignment m_eAlignment; // 0x5c
    ZButtonGraphic *m_pButtonGraphic; // 0x60
    bool m_bShadow; // 0x64
};

typedef char check_iguielement_size[(sizeof(void *) != 4 || (sizeof(IGUIElement) == 0x68)) ? 1 : -1];

enum { ALLOWED_CHAR_COUNT = 129 };
extern UTC4CHAR ALLOWED_CHAR[ALLOWED_CHAR_COUNT];

typedef std::vectorS<ZLINEOBJ *, 8> VecLineObjs;

class ZGUIEdit : public IGUIElement {
public:
    ZGUIEdit();
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Done();
    void SetText(zstring sText);
    zstring GetText();

private:
    void UpdateText();

    float m_fCursorTime; // 0x68
    bool m_bCursor; // 0x6c
    ZWINGROUP *m_pWinGroup_Cursor; // 0x70
    ZBUTTON *m_pButton_Text; // 0x74
    char m_sText[256]; // 0x78
    uint32 m_dwLen; // 0x178
    char m_szCursor[128]; // 0x17c
    bool m_bStateActive; // 0x1fc
    int32 m_dwTextLimit; // 0x200
    int32 m_iTextPixelLimit; // 0x204
    bool m_bPassword; // 0x208
    zstring m_InfoText; // 0x20c
    VecLineObjs m_vecLineObjs; // 0x218
    bool m_bDisableAnimateAlpha; // 0x23c
    bool m_bUseCharList; // 0x23d
};

typedef char check_zguiedit_size[(sizeof(void *) != 4 || (sizeof(ZGUIEdit) == 0x240)) ? 1 : -1];

#endif
