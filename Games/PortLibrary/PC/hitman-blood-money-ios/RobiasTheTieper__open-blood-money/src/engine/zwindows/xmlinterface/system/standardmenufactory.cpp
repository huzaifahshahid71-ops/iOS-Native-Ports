#include "engine/zwindows/xmlinterface/system/standardmenufactory.h"
#include "engine/zwindows/xmlinterface/windows/standardwindow.h"
#include "engine/zwindows/xmlinterface/windows/componentwindow.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/guivk.h"
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_HM3SAVEBASE_H
#include "engine/zwindows/xmlinterface/elements/toggletext.h"
#include "engine/zwindows/xmlinterface/elements/guitoggle.h"
#include "engine/zwindows/xmlinterface/elements/xmlslider.h"
#include "engine/zwindows/xmlinterface/elements/slidertext.h"
#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/zwindows/xmlinterface/elements/textblock.h"
#include "engine/zwindows/xmlinterface/elements/graphic.h"
#include "engine/zwindows/xmlinterface/elements/xmlframe.h"
#include "engine/zwindows/xmlinterface/elements/guilist.h"
#include "engine/zwindows/xmlinterface/elements/guitable.h"
#include "engine/zwindows/xmlinterface/elements/animation.h"
#include "engine/zwindows/xmlinterface/elements/_ps2/adjustscreen.h"
#include "engine/zwindows/xmlinterface/elements/_ps2/setpalntsc.h"
#include "openblood/crt.h"

// 0x00223f50: ZStandardMenuFactory::WindowFactory (160 bytes)
IWindowInterface *ZStandardMenuFactory::WindowFactory(const char *pszType, ZMenuElements *pMenuElements) {
    if (strcmp(pszType, "Standard") == 0) {
        return new ZStandardWindow(pMenuElements);
    }
    if (strcmp(pszType, "Component") == 0) {
        return new ZComponentWindow(pMenuElements);
    }
    return 0;
}

// 0x00223ff0: ZStandardMenuFactory::GUIElementFactory (1444 bytes)
IGUIElement *ZStandardMenuFactory::GUIElementFactory(const char *pszType) {
    if (strcmp(pszType, "ZGuiEdit") == 0) {
        return new ZGUIEdit();
    }
    if (strcmp(pszType, "ZGUIVirtualKeyboard") == 0) {
        return new ZGUIVirtualKeyboard();
    }
    if (strcmp(pszType, "ToggleText") == 0) {
        return new ZToggleText();
    }
    if (strcmp(pszType, "ToggleTextSimple") == 0) {
        return new ZToggleTextSimple();
    }
    if (strcmp(pszType, "Slider") == 0) {
        return new ZGUISlider();
    }
    if (strcmp(pszType, "SliderText") == 0) {
        return new ZGUISliderText();
    }
    if (strcmp(pszType, "CloseWindow") == 0) {
        return new ZCloseWindow();
    }
    if (strcmp(pszType, "CloseAndDeleteTextMessage") == 0) {
        return new ZCloseAndDeleteTextMessage();
    }
    if (strcmp(pszType, "CloseAndDeleteVoiceMessage") == 0) {
        return new ZCloseAndDeleteVoiceMessage();
    }
    if (strcmp(pszType, "OpenWindow") == 0) {
        return new ZOpenWindow();
    }
    if (strcmp(pszType, "OpenWindowTimer") == 0) {
        return new ZOpenWindowTimer();
    }
    if (strcmp(pszType, "QuitGame") == 0) {
        return new ZQuitGame();
    }
    if (strcmp(pszType, "TextBlock") == 0) {
        return new ZTextBlock();
    }
    if (strcmp(pszType, "TextBlockSpeech") == 0) {
        return new ZTextBlockSpeech();
    }
    if (strcmp(pszType, "Graphic") == 0) {
        return new ZGraphic();
    }
    if (strcmp(pszType, "OpenSubwindow") == 0) {
        return new ZOpenSubwindow();
    }
    if (strcmp(pszType, "Frame") == 0) {
        return new ZXMLFrame();
    }
    if (strcmp(pszType, "GUIList") == 0) {
        return new ZGUIList();
    }
    if (strcmp(pszType, "GUITable") == 0) {
        return new ZGUITable();
    }
    if (strcmp(pszType, "Animation") == 0) {
        return new ZAnimation();
    }
    if (strcmp(pszType, "GUIToggle") == 0) {
        return new ZGUIToggle();
    }
    if (strcmp(pszType, "AdjustScreen") == 0) {
        return new ZAdjustScreen();
    }
    if (strcmp(pszType, "ResetScreenOffset") == 0) {
        return new ZResetScreenOffset();
    }
    if (strcmp(pszType, "CloseTestWindowTimeout") == 0) {
        return new ZCloseTestWindowTimeout();
    }
    if (strcmp(pszType, "OpenRenderTestTimer") == 0) {
        return new ZOpenRenderTestTimer();
    }
    return 0;
}

// 0x0044e4cc: ZStandardMenuFactory::GetListDataInterface (8 bytes)
ZListDataInterface *ZStandardMenuFactory::GetListDataInterface(const char *pszName) {
    return 0;
}

// 0x0044e4d4: ZStandardMenuFactory::GetTableDataInterface (8 bytes)
ITableDataInterface *ZStandardMenuFactory::GetTableDataInterface(const char *pszName) {
    return 0;
}

