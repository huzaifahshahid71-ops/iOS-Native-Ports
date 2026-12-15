#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3TEXTBLOCKS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3TEXTBLOCKS_H

#include "engine/zwindows/xmlinterface/elements/textblock.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/gui/menu/elements/textslider.h"

class ZSelectedWeapons : public ZTextBlock {
public:
    ZSelectedWeapons();
    virtual void Update(bool bPushed);
    virtual void SetText();

private:
    int32 m_iNumOfSelectedItems; // 0x80
};

bool IsItemUpgradeOrDefault(EHM3ItemType eHM3Item);
zstring FormatDollar(zstring Text, bool bMakeNegative);

class ZGeneralTextBlock : public ZTextBlock {
public:
    virtual void Update(bool bPushed);
    void SetText(const char *pString);

private:
    zstring m_str; // 0x80
};

class ZMenuStatValueString : public ZTextBlock {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);

private:
    int32 m_iId; // 0x80
};

typedef char check_zmenustatvaluestring_size[(sizeof(void *) != 4 || (sizeof(ZMenuStatValueString) == 0x84)) ? 1 : -1];
typedef char check_zselectedweapons_size[(sizeof(void *) != 4 || (sizeof(ZSelectedWeapons) == 0x84)) ? 1 : -1];
typedef char check_zgeneraltextblock_size[(sizeof(void *) != 4 || (sizeof(ZGeneralTextBlock) == 0x8c)) ? 1 : -1];

class ZBuildID : public ZTextBlock {
public:
    virtual void SetText();
};

class ZTextSliderGeneric : public ZTextSlider {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);

private:
    zstring m_strID; // 0xd8
};

class ZTextBlockGeneric : public ZTextBlock {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void SetText();
    virtual void Update(bool bPushed);

private:
    zstring m_strID; // 0x80
};

class ZMissionBreakDown : public ZTextBlock {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void SetText();

private:
    int32 GetExpenses();

    bool m_bObjectDone; // 0x80
    zstring m_strID;    // 0x84
};

class ZShowVar : public ZTextBlock {
public:
    ZShowVar() : m_iLastValue(0) {}
    virtual void Update(bool bHasFocus);
    virtual void SetText();

private:
    int32 m_iLastValue; // 0x80
};

class ZLimitSaveGameTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZHeader : public ZTextBlock {
public:
    virtual void SetText();
};

class ZProfileName : public ZTextBlock {
public:
    virtual void SetText();
};

class ZProfileTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZMaxProfileTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZSaveGameSizeTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZMissingSpaceGameSizeTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZSaveGameTextBlock : public ZTextBlock {
public:
    virtual void SetText();
};

class ZSaveGameCountTextBlock : public ZTextBlock {
public:
    virtual void SetText();
    virtual void Update(bool bPushed);

private:
    int32 m_iNumOfSaveGames; // 0x80
};

typedef char check_zsgcounttextblock_size[(sizeof(void *) != 4 || (sizeof(ZSaveGameCountTextBlock) == 0x84)) ? 1 : -1];

typedef char check_ztextblockgeneric_size[(sizeof(void *) != 4 || (sizeof(ZTextBlockGeneric) == 0x8c)) ? 1 : -1];
typedef char check_zmissionbreakdown_size[(sizeof(void *) != 4 || (sizeof(ZMissionBreakDown) == 0x90)) ? 1 : -1];
typedef char check_zshowvar_size[(sizeof(void *) != 4 || (sizeof(ZShowVar) == 0x84)) ? 1 : -1];
typedef char check_zlimitsavegametextblock_size[(sizeof(void *) != 4 || (sizeof(ZLimitSaveGameTextBlock) == 0x80)) ? 1 : -1];

#endif
