#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/gui/menu/system/hm3options.h"
#include "hitman3/gui/menu/system/hm3menufactory.h"
#include "hitman3/gui/saveps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zwindows/winsys.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/gui.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"

// 0x003d6008: ZHM3MenuElements::ZHM3MenuElements (144 bytes)
ZHM3MenuElements::ZHM3MenuElements() {
    m_pSaveInterface = 0;
    m_pHM3MenuFactory = new ZHM3MenuFactory;
    AddFactory(m_pHM3MenuFactory);
    m_pSaveInterface = new ZHM3SavePS2;
    m_pHM3Options = new ZHM3Options;
}

// 0x003d6098: ZHM3MenuElements::~ZHM3MenuElements (132 bytes)
ZHM3MenuElements::~ZHM3MenuElements() {
    delete m_pHM3MenuFactory;
    delete m_pHM3Options;
    delete m_pSaveInterface;
}

// 0x003d611c: ZHM3MenuElements::~ZHM3MenuElements (136 bytes)

// 0x003d61a4: ZHM3MenuElements::Init (56 bytes)
void ZHM3MenuElements::Init() {
    ZMenuElements::Init();
    m_pHM3Options->Init();
}

// 0x003d61dc: ZHM3MenuElements::ReadXML (372 bytes)
void ZHM3MenuElements::ReadXML() {
    const char *sceneName = g_pEngineData->GetSceneName();
    const char *files[5];
    int count = 0;
    files[count++] = "default.xml";
    if (!striwcmp(sceneName, "*postmission*")) {
        files[count++] = "postmiss.xml";
    } else if (!striwcmp(sceneName, "*bootmenu*")) {
        files[count++] = "boot.xml";
    } else if (!striwcmp(sceneName, "*hitmanbloodmoney.*") || !striwcmp(sceneName, "*bootmenu*")) {
        files[count++] = "frontend.xml";
    } else if (!striwcmp(sceneName, "*premission*")) {
        files[count++] = "premiss.xml";
        files[count++] = "briefing.xml";
    } else if (!striwcmp(sceneName, "*saveandcontinue*")) {
        files[count++] = "saveandc.xml";
    } else {
        files[count++] = "briefing.xml";
        files[count++] = "inventor.xml";
        files[count++] = "ingame.xml";
    }
    files[count] = 0;
    ReadFiles(files);
}

// 0x003d6350: ZHM3MenuElements::WindowClosed (352 bytes)
void ZHM3MenuElements::WindowClosed(const char *pszWindowName) {
    if (!pszWindowName)
        return;
    if (strcmp(pszWindowName, "MissionBriefing") == 0 || strcmp(pszWindowName, "TrainingBriefing") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3BriefingMenu);
    if (strcmp(pszWindowName, "IngameMenu") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3IngameMenu);
    if (strcmp(pszWindowName, "TutorialMenu") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3TutorialMenu);
    if (strcmp(pszWindowName, "InventoryMenu") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3InventoryMenu);
    if (strcmp(pszWindowName, "LoadSuccessMenu") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3LoadSuccessMenu);
    if (strcmp(pszWindowName, "LoadErrorMenu") == 0)
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3LoadSuccessMenu);
}

// 0x003d64b0: ZHM3MenuElements::GetOptionsInterface (8 bytes)
IOptionsInterface *ZHM3MenuElements::GetOptionsInterface() {
    return m_pHM3Options;
}

// 0x003d64b8: ZHM3MenuElements::GetActivatedBy (120 bytes)
int ZHM3MenuElements::GetActivatedBy(int iId) {
    REF windowsRef = CComRead(g_pEngineData->GetSceneCom(), "rWindows");
    ZWINDOWS *windows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(windowsRef));
    if (windows)
        return windows->GetActivateBy(iId);
    return 0;
}

