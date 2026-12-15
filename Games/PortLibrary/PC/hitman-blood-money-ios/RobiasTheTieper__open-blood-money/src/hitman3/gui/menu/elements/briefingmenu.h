#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_BRIEFINGMENU_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_BRIEFINGMENU_H

#include "openblood/engine_types.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigators.h"

class ZTextSlider;

class ZHM3GuiElementContainingTextSlider : public IGUIElement {
public:
    virtual void FlipPage();

    ZTextSlider *m_pTextSlider; // 0x68
    bool m_bNextUp; // 0x6c
};

typedef char check_zhm3guielementcontainingtextslider_size[(sizeof(void *) != 4 || (sizeof(ZHM3GuiElementContainingTextSlider) == 0x70)) ? 1 : -1];

class ZHM3DetailUpDown : public ZNavigator {
public:
    ZHM3DetailUpDown();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    void SetupMembers();

protected:
    static int8 m_iCurrentIdx;
    ZHM3GuiElementContainingTextSlider *m_pTargetElement;
    bool m_bEnabled;
    zstring m_szTargetName;
};

typedef char check_zhm3detailupdown_size[(sizeof(void *) != 4 || (sizeof(ZHM3DetailUpDown) == 0xa8)) ? 1 : -1];

class ZHM3DetailUp : public ZHM3DetailUpDown {
public:
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

class ZHM3DetailDown : public ZHM3DetailUpDown {
public:
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

class ZHM3BriefingDetail : public ZHM3GuiElementContainingTextSlider {
public:
    ZHM3BriefingDetail();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    zstring AppendDetail(const char *pObjectiveNum, const char *pType);

private:
    ZWINGROUP *m_pWhoOrWhat;
    ZWINGROUP *m_pPic;
    ZWINGROUP *m_pDetails;
};

typedef char check_zhm3briefingdetail_size[(sizeof(void *) != 4 || (sizeof(ZHM3BriefingDetail) == 0x7c)) ? 1 : -1];

class ZReplayBriefing : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZHM3NextPrev : public ZNavigator {
public:
    ZHM3NextPrev();

protected:
    static int8 m_iCurrentIdx;
    static bool m_bPrevTakeFocus;
    static bool m_bNextTakeFocus;
};

class ZHM3TrainingPrev : public ZHM3NextPrev {
public:
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    int8 m_iOldIdx;
};

class ZHM3TrainingNext : public ZHM3NextPrev {
public:
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    int8 m_iOldIdx;
};

class ZHM3DianaSpeech : public ZHM3GuiElementContainingTextSlider {
public:
    ZHM3DianaSpeech();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
};

class ZHM3BriefingDetailButton : public ZOpenSubwindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void SetText();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual bool Use();

private:
    static int32 m_lElementCount;
    static int32 m_lCurrentTargetNumber;
    int32 m_iResourceIdx; // 0xd8
};

typedef char check_zhm3briefingdetailbutton_size[(sizeof(void *) != 4 || (sizeof(ZHM3BriefingDetailButton) == 0xdc)) ? 1 : -1];

class ZHM3HintButton : public ZOpenSubwindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void SetText();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual bool Use();

private:
    static int32 m_lElementCount;
    static int32 m_lCurrentHintNumber;
    int32 m_iResourceIdx; // 0xd8
};

typedef char check_zhm3hintbutton_size[(sizeof(void *) != 4 || (sizeof(ZHM3HintButton) == 0xdc)) ? 1 : -1];

class ZHM3TrainingInfo : public ZOpenWindow {
public:
    ZHM3TrainingInfo();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void SetText();
    virtual void Invalidate();
    virtual void Update(bool bPushed);

private:
    ZWINGROUP *m_pHeader; // 0xb4
    ZWINGROUP *m_pInfoText; // 0xb8
    ZResourceManager *m_pResourceManager; // 0xbc
    V2 m_v2DefaultPos; // 0xc0
    ZWINGROUP *m_pParent; // 0xc8
    uint32 m_iPlayingSoundRef; // 0xcc
    uint32 m_iSoundToPlay; // 0xd0
    int8 m_iSoundDelay; // 0xd4
};

class ZHM3OpenHint : public ZOpenWindow {
public:
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

class ZHM3HintDetail : public IGUIElement {
public:
    ZHM3HintDetail();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);

private:
    ZWINGROUP *m_pText; // 0x68
};

class ZHM3InfoList : public ZOpenWindow {
public:
    ZHM3InfoList();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void SetText();

private:
    ZWINGROUP *m_apInfoText[20]; // 0xb4
    ZResourceManager *m_pResourceManager; // 0x104
    V2 m_v2DefaultPos; // 0x108
    bool m_bShortList; // 0x110
};

class ZHM3ObjectivesBrief : public ZOpenWindow {
public:
    ZHM3ObjectivesBrief();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);

private:
    ZWINGROUP *m_apObjectiveText[6]; // 0xb4
    ZWINGROUP *m_pParent; // 0xcc
    ZResourceManager *m_pResourceManager; // 0xd0
    V2 m_v2DefaultPos; // 0xd4
};

class ZHM3Objectives : public ZOpenWindow {
public:
    ZHM3Objectives();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);

private:
    ZWINGROUP *m_apObjectiveText[6]; // 0xb4
    ZWINGROUP *m_apCompletedText[6]; // 0xcc
    ZWINGROUP *m_apArrow[6]; // 0xe4
    ZWINGROUP *m_pParent; // 0xfc
    ZResourceManager *m_pResourceManager; // 0x100
    V2 m_v2DefaultPos; // 0x104
};

typedef char check_zhm3traininginfo_size[(sizeof(void *) != 4 || (sizeof(ZHM3TrainingInfo) == 0xd8)) ? 1 : -1];
typedef char check_zhm3hintdetail_size[(sizeof(void *) != 4 || (sizeof(ZHM3HintDetail) == 0x6c)) ? 1 : -1];
typedef char check_zhm3infolist_size[(sizeof(void *) != 4 || (sizeof(ZHM3InfoList) == 0x114)) ? 1 : -1];
typedef char check_zhm3objectivesbrief_size[(sizeof(void *) != 4 || (sizeof(ZHM3ObjectivesBrief) == 0xdc)) ? 1 : -1];
typedef char check_zhm3objectives_size[(sizeof(void *) != 4 || (sizeof(ZHM3Objectives) == 0x10c)) ? 1 : -1];

#endif
