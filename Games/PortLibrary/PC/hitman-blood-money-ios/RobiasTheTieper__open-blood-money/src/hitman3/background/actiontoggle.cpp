#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/actiontoggle.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinterface.h"

ZROUTCLASSINFO ZGEOM_ActionToggle_ClassInfo("ZGEOM_ActionToggle", sizeof(ZActionToggle), 0,
    "ActionToggle", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZActionToggle> ZActionToggle_Producer("ZGEOM_ActionToggle", ZGEOM_ActionToggle_ClassInfo);
ZFactoryProducer<ZActionToggle> ZActionToggle_Producer2("ActionToggle", ZGEOM_ActionToggle_ClassInfo);

// 0x002e7bc0: ZActionToggle::ZActionToggle (60 bytes)
ZActionToggle::ZActionToggle() {
    m_sActionName1.m_StringObject = 0;
    m_sActionName2.m_StringObject = 0;
    m_pAction = 0;
}

// 0x002e7bfc: ZActionToggle::Init (8 bytes)
void ZActionToggle::Init() {}

// 0x002e7c04: ZActionToggle::Init2 (156 bytes)
void ZActionToggle::Init2() {
    DeactivateTimeUpdate();
    const char *szAction = g_pEngineData->m_pLocaleResources->GetResourceText("", m_sActionName1);
    m_pAction = ZAction::AddAction(GetBaseGeom(), szAction, szAction, AT_GENERIC, m_msg1, GetBaseGeom()->GetRef(), 100, 0);
    m_pAction->Show();
    m_bAction1Active = true;
}

// 0x002e7ca0: ZActionToggle::End (8 bytes)
void ZActionToggle::End() {}

// 0x002e7ca8: ZActionToggle::Command (284 bytes)
int32 ZActionToggle::Command(ZMSG Msg, void *pData) {
    if (Msg == 0) {
        return 0;
    }
    if (Msg == m_msg1 || Msg == m_msg2) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rReceiver);
        if (IsGeomType<ZLIST>(pGeom)) {
            static_cast<ZLIST *>(pGeom)->SendCommandToList(Msg, 0);
        } else if (IsGeomType<ZGROUP>(pGeom)) {
            static_cast<ZGROUP *>(pGeom)->SendCommandRecursive(Msg, 0, 0);
        } else {
            m_pBaseGeom->SendCommand(m_rReceiver, Msg, 0);
        }
        ToggleAction();
    }
    return 0;
}

// 0x002e7dc4: ZActionToggle::TimeUpdate (100 bytes)
void ZActionToggle::TimeUpdate() {
    if (g_pSysInterface->FrameTime > m_fToggleTime) {
        m_pAction->Show();
        DeactivateTimeUpdate();
    }
}

// 0x002e7e28: ZActionToggle::ToggleAction (356 bytes)
void ZActionToggle::ToggleAction() {
    m_pAction->Hide();
    if (m_bAction1Active) {
        if (!m_sActionName2) {
            Remove();
            return;
        }
        m_pAction->ChangeNames(g_pEngineData->m_pLocaleResources->GetResourceText("", m_sActionName2));
        m_pAction->SetMessage(m_msg2);
    } else {
        m_pAction->ChangeNames(g_pEngineData->m_pLocaleResources->GetResourceText("", m_sActionName1));
        m_pAction->SetMessage(m_msg1);
    }
    m_bAction1Active = !m_bAction1Active;
    ActivateTimeUpdate(0.0f);
    m_fToggleTime = TIMETYPE(g_pSysInterface->FrameTime + TIMETYPE(m_fDelay));
}

// 0x002e7f8c: __static_initialization_and_destruction_0 (616 bytes)

// 0x002e81f4: global constructors keyed to ZGEOM_ActionToggle_ClassInfo (28 bytes)

// 0x002e8210: global destructors keyed to ZGEOM_ActionToggle_ClassInfo (28 bytes)

// 0x0045eb20: ZActionToggle::~ZActionToggle (224 bytes)
ZActionToggle::~ZActionToggle() {}

// 0x0045ec00: ZActionToggle::~ZActionToggle (240 bytes)

// 0x0045ecf0: ZActionToggle::GetProperties (12 bytes)
const ZPropertyInfo &ZActionToggle::GetProperties() const {
    return Info;
}

// 0x0045ecfc: ZFactoryProducer<ZActionToggle>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZActionToggle>::Create(ZROUTCLASSINFO &);

