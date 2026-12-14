#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "engine/system/sysinput.h"
#include "engine/system/actions_new.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zpanel.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "common/zstl/zstlstring.h"
#include "hitman3/gui/newspapermissingcable.h"

ZROUTCLASSINFO ZWINGROUP_NewsPaperMissingCable_ClassInfo("ZWINGROUP_NewsPaperMissingCable", sizeof(ZNewsPaperMissingCable), 0, "NewsPaperMissingCable", "ZWINGROUP", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZNewsPaperMissingCable> ZNewsPaperMissingCable_Producer("ZWINGROUP_NewsPaperMissingCable", ZWINGROUP_NewsPaperMissingCable_ClassInfo);
ZFactoryProducer<ZNewsPaperMissingCable> ZNewsPaperMissingCable_Producer2("NewsPaperMissingCable", ZWINGROUP_NewsPaperMissingCable_ClassInfo);

// 0x003a2630: ZNewsPaperMissingCable::ZNewsPaperMissingCable (48 bytes)
ZNewsPaperMissingCable::ZNewsPaperMissingCable() {}

// 0x003a2660: ZNewsPaperMissingCable::Init (40 bytes)
void ZNewsPaperMissingCable::Init() {
    m_pBaseGeom->Hide(true);
}

// 0x003a2688: ZNewsPaperMissingCable::OnCommand (128 bytes)
bool ZNewsPaperMissingCable::OnCommand(uint32 iCommand) {
    SysInput::instance->ResetTables(true);
    Action::instance->DisableInputTimer(0.3f);
    GetSystem()->PopWindow();
    return true;
}

// 0x003a2708: ZNewsPaperMissingCable::OnWindowOpen (312 bytes)
bool ZNewsPaperMissingCable::OnWindowOpen(REF rPrevWindow, bool bPush) {
    int iSizeX;
    int iSizeY;
    V3 v3Pos;
    static_cast<ZCUSTOMFRAME *>(ZGEOM::RefToPtr(m_rCustomFrame))->GetOuterSize(iSizeX, iSizeY);
    zmath::vset(v3Pos, (g_pSysInterface->m_lResolution[0] - iSizeX) / 2, (g_pSysInterface->m_lResolution[1] - iSizeY) / 2);
    GetBaseGeom()->SetPos(v3Pos);
    ZCHAROBJ *pButtonText = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rButtonText));
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Online/ActionContinue");
    zstring sText;
    g_pGameData->InsertIconsInText(sText, pszLocale, false);
    pButtonText->SetText(sText.c_str());
    return false;
}

// 0x003a2840: __static_initialization_and_destruction_0 (616 bytes)

// 0x003a2aa8: global constructors keyed to ZWINGROUP_NewsPaperMissingCable_ClassInfo (28 bytes)

// 0x003a2ac4: global destructors keyed to ZWINGROUP_NewsPaperMissingCable_ClassInfo (28 bytes)

// 0x00468af8: ZNewsPaperMissingCable::~ZNewsPaperMissingCable (36 bytes)
ZNewsPaperMissingCable::~ZNewsPaperMissingCable() {}

// 0x00468b1c: ZNewsPaperMissingCable::~ZNewsPaperMissingCable (64 bytes)

// 0x00468b5c: ZNewsPaperMissingCable::GetProperties (12 bytes)
const ZPropertyInfo &ZNewsPaperMissingCable::GetProperties() const {
    return Info;
}

// 0x00468b68: CWinEvent<ZWINGROUP>::OnWindowClose (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnWindowClose(REF rNextWindow, bool bPush) { return false; }

// 0x00468b70: ZFactoryProducer<ZNewsPaperMissingCable>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZNewsPaperMissingCable>::Create(ZROUTCLASSINFO &);
