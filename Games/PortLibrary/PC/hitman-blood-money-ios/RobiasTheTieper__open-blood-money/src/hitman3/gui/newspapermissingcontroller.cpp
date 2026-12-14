#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/newspapermissingcontroller.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/userevents.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/interface.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/globals/globals.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/zstdlib/ccom.h"

ZROUTCLASSINFO ZWINGROUP_NewsPaperMissingController_ClassInfo("ZWINGROUP_NewsPaperMissingController", sizeof(ZNewsPaperMissingController), 0, "NewsPaperMissingController", "ZWINGROUP", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZNewsPaperMissingController> ZNewsPaperMissingController_Producer("ZWINGROUP_NewsPaperMissingController", ZWINGROUP_NewsPaperMissingController_ClassInfo);
ZFactoryProducer<ZNewsPaperMissingController> ZNewsPaperMissingController_Producer2("NewsPaperMissingController", ZWINGROUP_NewsPaperMissingController_ClassInfo);

// 0x003a2014: ZNewsPaperMissingController::ZNewsPaperMissingController (48 bytes)
ZNewsPaperMissingController::ZNewsPaperMissingController() {}

// 0x003a2044: ZNewsPaperMissingController::Init (40 bytes)
void ZNewsPaperMissingController::Init() {
    m_pBaseGeom->Hide(true);
}

// 0x003a206c: ZNewsPaperMissingController::OnKeyPress (212 bytes)
bool ZNewsPaperMissingController::OnKeyPress(uint32 lKey) {
    if (lKey == eZW_START) {
        ZWINDOWS *pZWindows = GetSystem();
        int iActivateBy = pZWindows->GetActivateBy(eZW_START);
        SysInput::instance->SetActiveController(iActivateBy);
        pZWindows->PopWindow();
        if (m_bMissingCable) {
            REF rCable = CComRead(g_pEngineData->GetSceneCom(), "NewsPaperMissingCable");
            pZWindows->PushWindow(rCable);
            // The original stores the flag again after re-pushing the window.
            m_bMissingCable = true;
        }
    }
    return true;
}

// 0x003a2140: ZNewsPaperMissingController::OnWindowOpen (320 bytes)
bool ZNewsPaperMissingController::OnWindowOpen(REF rPrevWindow, bool bPush) {
    if (g_bSLUSBuild == 0) {
        REF rMessage = CComRead(g_pEngineData->GetSceneCom(), "ControllerLossMessage");
        ZCHAROBJ *pMessage = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(rMessage));
        pMessage->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Dialog", "ControllerLossPS2_SCEE"));
    }
    ZCUSTOMFRAME *pFrame = static_cast<ZCUSTOMFRAME *>(ZGEOM::RefToPtr(m_rCustomFrame));
    int32 iSizeX;
    int32 iSizeY;
    pFrame->GetOuterSize(iSizeX, iSizeY);
    V3 v3Pos;
    zmath::vset(v3Pos, static_cast<float>((g_pSysInterface->m_lResolution[0] - iSizeX) / 2), static_cast<float>((g_pSysInterface->m_lResolution[1] - iSizeY) / 2));
    m_pBaseGeom->SetPos(v3Pos);
    m_bOpen = true;
    return false;
}

// 0x003a2280: ZNewsPaperMissingController::OnWindowClose (12 bytes)
bool ZNewsPaperMissingController::OnWindowClose(REF, bool) {
    m_bOpen = false;
    return false;
}

// 0x003a228c: ZNewsPaperMissingController::Command (260 bytes)
int32 ZNewsPaperMissingController::Command(ZMSG Msg, void *pData) {
    ZMSG msgMissingCable = g_pEngineData->RegisterZMsg("MissingCable", 0, 0, 0);
    if (Msg == msgMissingCable) {
        if (m_bOpen)
            m_bMissingCable = true;
        else {
            REF rCable = CComRead(g_pEngineData->GetSceneCom(), "NewsPaperMissingCable");
            ZWINDOWS *pZWindows = GetSystem();
            pZWindows->PushWindow(rCable);
        }
        return 0;
    }
    return CWinEvent<ZWINGROUP>::Command(Msg, pData);
}

// 0x003a2390: __static_initialization_and_destruction_0 (616 bytes)

// 0x003a25f8: global constructors keyed to ZWINGROUP_NewsPaperMissingController_ClassInfo (28 bytes)

// 0x003a2614: global destructors keyed to ZWINGROUP_NewsPaperMissingController_ClassInfo (28 bytes)

// 0x00468a14: ZNewsPaperMissingController::~ZNewsPaperMissingController (36 bytes)
ZNewsPaperMissingController::~ZNewsPaperMissingController() {}

// 0x00468a38: ZNewsPaperMissingController::~ZNewsPaperMissingController (64 bytes)

// 0x00468a78: ZNewsPaperMissingController::GetProperties (12 bytes)
const ZPropertyInfo &ZNewsPaperMissingController::GetProperties() const {
    return Info;
}

// 0x00468a84: CWinEvent<ZWINGROUP>::OnCommand (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnCommand(uint32 iCommand) { return false; }

// 0x00468a8c: CWinEvent<ZWINGROUP>::OnKeyDown (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnKeyDown(uint32 lKey) { return false; }

// 0x00468a94: CWinEvent<ZWINGROUP>::OnKeyUp (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnKeyUp(uint32 lKey) { return false; }

// 0x00468a9c: ZFactoryProducer<ZNewsPaperMissingController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZNewsPaperMissingController>::Create(ZROUTCLASSINFO &);
