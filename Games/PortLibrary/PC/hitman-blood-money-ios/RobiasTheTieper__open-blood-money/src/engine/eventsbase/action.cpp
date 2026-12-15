#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/ztreftab.h"
#include "engine/zstdlib/zstring.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/gamedata.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "openblood/crt.h"

static inline int32 ZActionsPerFrame(int32 lTotalActions) {
    float a = lTotalActions * 0.2f;
    int l = static_cast<int32>(a);
    if (a != static_cast<float>(l)) {
        if (a < 0.0f) {
            a = static_cast<float>(l);
        } else {
            a = static_cast<float>(l + 1);
        }
    }
    return static_cast<int32>(a);
}
template <int N, class T>
static inline void CopyStackArray(ZStackArray<N, T> &dest, const ZStackArray<N, T> &source) {
    dest.m_lNrEntries = source.m_lNrEntries;
    for (uint32 i = 0; i != dest.m_lNrEntries; i++) {
        dest.m_Array[i] = source.m_Array[i];
    }
}

ZROUTCLASSINFO ZGEOM_MsgForward_ClassInfo("ZGEOM_MsgForward", sizeof(ZMsgForward), 0, "MsgForward", "ZGEOM", 0, ZEventBase::ROUTCASE_Command | 0x200, 0);
REFTAB *ZActionController::m_pDeleteActions = 0;
uint32 lupdy = 0;

ZFactoryProducer<ZMsgForward> ZMsgForward_Producer("ZGEOM_MsgForward",
    ZGEOM_MsgForward_ClassInfo);
ZFactoryProducer<ZMsgForward> ZMsgForward_Producer2("MsgForward",
    ZGEOM_MsgForward_ClassInfo);
ZROUTCLASSINFO ZLIST_ActionController_ClassInfo("ZLIST_ActionController", sizeof(ZActionController), 0, "ActionController", "ZLIST", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZActionController> ZActionController_Producer("ZLIST_ActionController",
    ZLIST_ActionController_ClassInfo);
ZFactoryProducer<ZActionController> ZActionController_Producer2("ActionController",
    ZLIST_ActionController_ClassInfo);
ZROUTCLASSINFO ZGEOM_Action_ClassInfo("ZGEOM_Action", sizeof(ZAction), 0, "Action", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAction> ZAction_Producer("ZGEOM_Action",
    ZGEOM_Action_ClassInfo);
ZFactoryProducer<ZAction> ZAction_Producer2("Action",
    ZGEOM_Action_ClassInfo);

ZMessageResolver ZAction::s_msgGetActionList("Action_GetActionList");
ZMessageResolver ZAction::s_msgCharacterEnterRange("CharacterEnterRange");
ZMessageResolver ZAction::s_msgCharacterLeaveRange("CharacterLeaveRange");
ZMessageResolver ZAction::s_msgEnterItemRange("MSG_ENTERITEMRANGE");
ZMessageResolver ZAction::s_msgLeaveItemRange("MSG_LEAVEITEMRANGE");
ZMessageResolver ZAction::s_msgOptionsChanged("ACTIONCHANGE");
ZMessageResolver ZAction::s_msgRequestGreying("MSG_REQUESTGRAYING");
ZMessageResolver ZAction::s_msgCanOperateObject("CanOperateObject");
ZMessageResolver ZAction::s_msgRemove("ActionRemove");
ZMessageResolver ZAction::s_msgEnableAction("EnableAction");
ZMessageResolver ZAction::s_msgDisableAction("DisableAction");
ZMessageResolver ZAction::s_msgGetNearObjects("GetNearObjects");
ZMessageResolver ZAction::s_msgRemoveNamedAction("RemoveNamedAction");

// 0x001d156c: ZMsgForward::ZMsgForward (56 bytes)
ZMsgForward::ZMsgForward() {
    m_rReceiver = 0;
    m_msgFilter = 0;
}

// 0x001d15a4: ZMsgForward::Init (64 bytes)
void ZMsgForward::Init() {
    if (!m_rReceiver) {
        m_rReceiver = m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetRef();
    }
}

// 0x001d15e4: ZMsgForward::Command (148 bytes)
int32 ZMsgForward::Command(ZMSG Msg, void *pData) {
    bool bRemoved = m_Status >= STATUS_Remove;
    if (!bRemoved) {
        ZGEOM *pReceiver = ZGEOM::RefToPtr(m_rReceiver);
        if (pReceiver && m_pBaseGeom != pReceiver) {
            if (m_msgFilter == 0 || m_msgFilter == Msg) {
                m_pBaseGeom->SendCommand(pReceiver, Msg, pData);
            }
        }
    }
    return 0;
}

// 0x001d1678: ZDistCheck::ZDistCheck (84 bytes)
ZDistCheck::ZDistCheck() {
    memset(m_aLimits, -1, sizeof(m_aLimits));
    float *pPrio = m_fPrio;
    for (int i = 7; i >= 0; i--) {
        *pPrio++ = 1.0f;
    }
}

// 0x001d16cc: ZDistCheck::Migrate (104 bytes)
void ZDistCheck::Migrate(ZDistCheck *pMigrateTo) {
    pMigrateTo->m_rOtherObject = m_rOtherObject;
    memcpy(pMigrateTo->m_pArray, m_pArray, sizeof(m_pArray));
    memcpy(pMigrateTo->m_aLimits, m_aLimits, sizeof(m_aLimits));
    memcpy(pMigrateTo->m_fPrio, m_fPrio, sizeof(m_fPrio));
}

// 0x001d1734: ZDistCheck::Init (52 bytes)
void ZDistCheck::Init() {
    m_rOtherObject = g_pGameData->GetPlayer(0)->GetRef();
}

// 0x001d1768: ZDistCheck::GetSectionNr (84 bytes)
int32 ZDistCheck::GetSectionNr(int32 lIdx) {
    for (int32 lSection = 0; lSection < 8; lSection++) {
        int32 lFirst = lSection ? m_aLimits[lSection - 1] + 1 : 0;
        int32 lLast = m_aLimits[lSection];
        if (lIdx >= lFirst && lIdx <= lLast) {
            return lSection;
        }
    }
    ZDebugBreak();
    return 0;
}

// 0x001d17bc: ZDistCheck::Promote (200 bytes)
int32 ZDistCheck::Promote(int32 lIdx) {
    int32 lSection = GetSectionNr(lIdx);
    int32 lNewIdx = m_aLimits[lSection - 1] + 1;
    if (lNewIdx != lIdx) {
        REF rTemp = m_pArray[lIdx];
        m_pArray[lIdx] = m_pArray[lNewIdx];
        m_pArray[lNewIdx] = rTemp;
    }
    for (int32 lNext = lSection + 1; lNext < 8; lNext++) {
        if (m_aLimits[lNext] != m_aLimits[lSection - 1]) {
            break;
        }
        m_aLimits[lNext]++;
    }
    m_aLimits[lSection - 1]++;
    m_fPrio[lSection - 1] = 1.0f;
    return lNewIdx;
}

// 0x001d1884: ZDistCheck::Demote (244 bytes)
int32 ZDistCheck::Demote(int32 lIdx) {
    REF rAction = m_pArray[lIdx];
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rAction));
    int32 iSection = GetSectionNr(lIdx);
    int32 iBorder = m_aLimits[iSection];
    if (iBorder != lIdx) {
        REF rTemp = m_pArray[lIdx];
        m_pArray[lIdx] = m_pArray[iBorder];
        m_pArray[iBorder] = rTemp;
    }
    for (int32 i = iSection - 1; i > 0; i--) {
        if (m_aLimits[i] != m_aLimits[iSection]) {
            break;
        }
        m_aLimits[i]--;
    }
    m_aLimits[iSection]--;
    pAction->DisableActions(ZGEOM::RefToPtr(m_rOtherObject));
    return iBorder;
}

// 0x001d1978: ZDistCheck::Update (268 bytes)
void ZDistCheck::Update() {
    int32 a;
    int32 iHighestSection = 0;
    float fHighestPrio = 0.0f;
    float *pPrio = m_fPrio;
    int32 lPrioStep;
    for (a = 0; a < 8; a++) {
        lPrioStep = GetSectionDist(a);
        pPrio[a] += 1.0f / static_cast<float>(lPrioStep + 1);
        if (fHighestPrio < pPrio[a]) {
            fHighestPrio = pPrio[a];
            iHighestSection = a;
        }
    }
    m_fPrio[iHighestSection] = 0.0f;
    TIMETYPE fCurrentTime = g_pSysInterface->FrameTime;
    V3 vOtherObjPos;
    if (ZBaseGeom *pOtherObj = ZBaseGeom::RefToPtr(GetOtherObj())) {
        lupdy = 3;
        vreset(vOtherObjPos);
        pOtherObj->GetRootPoint(vOtherObjPos);
        UpdateSection(iHighestSection, vOtherObjPos);
    }
}

// 0x001d1a84: ZDistCheck::UpdateSection (428 bytes)
void ZDistCheck::UpdateSection(int32 iSection, float *vOtherObjPos) {
    int32 i;
    if (iSection > 0) {
        i = m_aLimits[iSection - 1] + 1;
    } else {
        i = 0;
    }
    float fPromote = static_cast<float>(GetSectionDist(iSection - 1));
    float fDemote;
    if (iSection < 7) {
        fDemote = static_cast<float>(GetSectionDist(iSection));
    } else {
        fDemote = 1.0e38f;
    }
    if (m_aLimits[iSection] < i) {
        return;
    }
    while (i <= m_aLimits[iSection]) {
        V3 vObjpos;
        vreset(vObjpos);
        REF rAction = m_pArray[i];
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rAction);
        if (!pEvent) {
            Remove(i);
            continue;
        }
        pEvent->GetBaseGeom()->GetRootPoint(vObjpos);
        float fDist = vdist(vObjpos, vOtherObjPos);
        if (fDist < fPromote) {
            int32 p = Promote(i);
            if (i != p) {
                continue;
            }
        }
        if (fDemote < fDist) {
            int32 a[8];
            memcpy(a, m_aLimits, sizeof(m_aLimits));
            int32 d = Demote(i);
            if (i != d) {
                continue;
            }
        }
        i++;
    }
}

// 0x001d1c30: ZDistCheck::UpdateSingleObject (280 bytes)
void ZDistCheck::UpdateSingleObject(REF rObject) {
    int32 iIdx = Find(rObject);
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rObject));
    ZBaseGeom *pOtherObj = ZBaseGeom::RefToPtr(GetOtherObj());
    if (!GetOtherObj()) {
        return;
    }
    V3 vObjpos;
    V3 vOtherObjPos;
    vreset(vOtherObjPos);
    vreset(vObjpos);
    pAction->GetBaseGeom()->GetRootPoint(vObjpos);
    pOtherObj->GetRootPoint(vOtherObjPos);
    float fDist = vdist(vObjpos, vOtherObjPos);
    int32 iSection = GetSectionNr(iIdx);
    while (iSection > 0) {
        if (fDist < static_cast<float>(GetSectionDist(iSection - 1))) {
            iIdx = Promote(iIdx);
            iSection--;
        } else {
            return;
        }
    }
}

// 0x001d1d48: ZDistCheck::Add (60 bytes)
int32 ZDistCheck::Add(REF rObject) {
    int32 lIdx = m_aLimits[7] + 1;
    if (lIdx >= 1024) {
        ZDebugBreak();
    }
    m_aLimits[7] = lIdx;
    m_pArray[lIdx] = rObject;
    m_fPrio[7] = 1.0f;
    return lIdx;
}

// 0x001d1d84: ZDistCheck::Remove (260 bytes)
void ZDistCheck::Remove(int32 lIdx) {
    int32 i;
    for (i = 0; m_aLimits[i] < lIdx; i++) {
    }
    if (i == 7) {
        m_pArray[lIdx] = m_pArray[m_aLimits[7]];
    } else {
        while (i < 7 && lIdx < Count()) {
            lIdx = Demote(lIdx);
            i++;
        }
    }
    int32 iCount = Count();
    if (lIdx < iCount) {
        swap(lIdx, iCount);
    }
    for (i = 7; m_aLimits[i] == iCount; i--) {
        m_aLimits[i]--;
    }
}

// 0x001d1e88: ZDistCheck::Find (68 bytes)
int32 ZDistCheck::Find(REF rObject) const {
    for (int32 lIdx = 0; lIdx < m_aLimits[7] + 1; lIdx++) {
        if (m_pArray[lIdx] == rObject) {
            return lIdx;
        }
    }
    return -1;
}

// 0x001d1ecc: ZActionController::ZActionController (100 bytes)
ZActionController::ZActionController() {
    g_pEngineData->GetSceneCom()->SetVal("rActionController", m_Ref, CCOM_TYPE_REF);
}

// 0x001d1f30: ZActionController::GetCurrentController (240 bytes)
ZActionController *ZActionController::GetCurrentController(bool bCreateIfNotExist) {
    ZActionController *pController;
    REF rController = CComRead(g_pEngineData->GetSceneCom(), "rActionController");
    if (rController) {
        pController = static_cast<ZActionController *>(ZEventBuffer::Instance().ConvEventRefToPtr(rController));
    } else if (bCreateIfNotExist) {
        ZLIST *pList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->CreateGeom("ActionController", GEOMCLASS_List, true));
        pController = static_cast<ZActionController *>(pList->AddEvent("ZLIST_ActionController"));
        if (!pController) {
            return 0;
        }
        pList->DoInit();
        return pController;
    } else {
        pController = 0;
    }
    return pController;
}

// 0x001d2020: ZActionController::End (172 bytes)
void ZActionController::End() {
    CCom *pSceneCom = g_pEngineData->GetSceneCom();
    pSceneCom->RemoveVal("rActionController", 0);
    pSceneCom->RemoveVal("rActionControllerGeom", 0);
    for (int i = 0; i < m_iEvaluators; i++) {
        delete m_apDistCheck[i];
        m_apDistCheck[i] = 0;
    }
    m_iEvaluators = 0;
}

// 0x001d20cc: ZActionController::Init (228 bytes)
void ZActionController::Init() {
    CCom *pSceneCom = g_pEngineData->GetSceneCom();
    pSceneCom->SetVal("rActionControllerGeom", m_pBaseGeom->GetRef(), CCOM_TYPE_REF);
    m_msgAddEvaluator = g_pEngineData->RegisterZMsg("AddActionEvaluator", 0, 0, 0);
    m_msgRemoveEvaluator = g_pEngineData->RegisterZMsg("RemoveActionEvaluator", 0, 0, 0);
    for (int i = 0; i < 4; i++) {
        m_apDistCheck[i] = 0;
        m_alNextAction[i] = 0;
    }
    m_iEvaluators = 0;
    m_DistCheck.Init();
}

// 0x001d21b0: ZActionController::Add (172 bytes)
void ZActionController::Add(ZAction *pAction) {
    REF rAction = pAction->m_Ref;
    if (!m_DistCheck.Exists(rAction)) {
        m_DistCheck.Add(rAction);
    }
    for (int i = 0; i < m_iEvaluators; i++) {
        if (!m_apDistCheck[i]->Exists(rAction)) {
            m_apDistCheck[i]->Add(rAction);
        }
    }
}

// 0x001d225c: ZActionController::UpdateSingleObject (112 bytes)
void ZActionController::UpdateSingleObject(ZAction *pAction) {
    REF rAction = pAction->m_Ref;
    for (int i = 0; i < m_iEvaluators; i++) {
        m_apDistCheck[i]->UpdateSingleObject(rAction);
    }
}

// 0x001d22cc: ZActionController::Remove (164 bytes)
void ZActionController::Remove(ZAction *pAction) {
    REF rAction = pAction->m_Ref;
    int32 lIdx = m_DistCheck.Find(rAction);
    if (lIdx != -1) {
        m_DistCheck.Remove(lIdx);
    }
    for (int i = 0; i < m_iEvaluators; i++) {
        lIdx = m_apDistCheck[i]->Find(rAction);
        if (lIdx != -1) {
            m_apDistCheck[i]->Remove(lIdx);
        }
    }
}

// 0x001d2370: ZActionController::FrameUpdate (776 bytes)
void ZActionController::FrameUpdate() {
    int32 iC;
    for (iC = 0; iC < m_iEvaluators; iC++) {
        m_apDistCheck[iC]->Update();
    }
    if (m_pDeleteActions) {
        RefRun RRun;
        m_pDeleteActions->RunInitNxtRef(&RRun);
        REF rDelete = m_pDeleteActions->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rDelete);
            if (pEvent) {
                pEvent->Call(ZEventBase::ROUTCASE_Command, 0, ZAction::s_msgRemove);
            }
            rDelete = m_pDeleteActions->RunNxtRef(&RRun);
        }
        delete m_pDeleteActions;
        m_pDeleteActions = 0;
    }
    for (iC = 0; iC < m_iEvaluators; iC++) {
        int32 lTotalActions = m_apDistCheck[iC]->m_aLimits[0] + 1;
        if (lTotalActions <= 0) {
            continue;
        }
        int32 lNumActions = ZActionsPerFrame(lTotalActions);
        if (lTotalActions < lNumActions) {
            lNumActions = lTotalActions;
        }
        m_alNextAction[iC] = m_alNextAction[iC] % lTotalActions;
        int32 lEnd2 = m_alNextAction[iC] + lNumActions < lTotalActions ? m_alNextAction[iC] + lNumActions : lTotalActions;
        int32 lEnd1 = m_alNextAction[iC] + lNumActions - lTotalActions < 0 ? 0 : m_alNextAction[iC] + lNumActions - lTotalActions;
        int32 i;
        for (i = 0; i < lEnd1; i++) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_apDistCheck[iC]->Get(i)));
            if (!pAction) {
                m_apDistCheck[iC]->Remove(i);
                i--;
                lEnd1--;
                continue;
            }
            pAction->FrameUpdate(ZGEOM::RefToPtr(m_apDistCheck[iC]->GetOtherObj()));
        }
        for (i = m_alNextAction[iC]; i < lEnd2; i++) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_apDistCheck[iC]->Get(i)));
            if (!pAction) {
                m_apDistCheck[iC]->Remove(i);
                i--;
                lEnd2--;
                continue;
            }
            pAction->FrameUpdate(ZGEOM::RefToPtr(m_apDistCheck[iC]->GetOtherObj()));
        }
        m_alNextAction[iC] += lNumActions;
    }
}

// 0x001d2678: ZActionController::AddEvaluator (164 bytes)
void ZActionController::AddEvaluator(REF rOther) {
    if (m_iEvaluators < 4) {
        m_apDistCheck[m_iEvaluators] = new ZDistCheck;
        m_DistCheck.Migrate(m_apDistCheck[m_iEvaluators]);
        m_apDistCheck[m_iEvaluators]->SetOtherObj(rOther);
        m_iEvaluators++;
    }
}

// 0x001d271c: ZActionController::RemoveEvaluator (164 bytes)
void ZActionController::RemoveEvaluator(REF rOther) {
    for (int iEvaluator = 0; iEvaluator < m_iEvaluators; iEvaluator++) {
        ZDistCheck *pDistCheck = m_apDistCheck[iEvaluator];
        if (rOther == pDistCheck->GetOtherObj()) {
            delete pDistCheck;
            if (iEvaluator != m_iEvaluators - 1) {
                m_apDistCheck[iEvaluator] = m_apDistCheck[m_iEvaluators - 1];
                m_alNextAction[iEvaluator] = m_alNextAction[m_iEvaluators - 1];
            }
            m_iEvaluators--;
        }
    }
}

// 0x001d27c0: ZActionController::Command (80 bytes)
int32 ZActionController::Command(ZMSG Msg, void *pData) {
    if (m_msgAddEvaluator == Msg) {
        AddEvaluator(reinterpret_cast<REF>(pData));
    } else if (m_msgRemoveEvaluator == Msg) {
        RemoveEvaluator(reinterpret_cast<REF>(pData));
    }
    return 0;
}

// 0x001d2810: ZAction::ZAction (228 bytes)
ZAction::ZAction()
    : m_szOriginalString(0) {
    UserData = 0;
    m_pActiveActionArray = 0;

    m_eType = AT_BUTTON;
    m_msgMessage = 0;
    m_rReceiver = 0;
    m_lPriority = 0;
    m_lRange = 5;
    m_bIsInitialized = false;
}

// 0x001d28f4: ZAction::LoadInit (24 bytes)
void ZAction::LoadInit() {
    m_bIsMaster = false;
    m_lChanged = 3;
    m_lActionControl = 2;
}

// 0x001d290c: ZAction::GetActionName (12 bytes)
void ZAction::GetActionName(ZRTString &original_action_name) {
    ZDebugBreak();
}

// 0x001d2918: ZAction::SetActionName (124 bytes)
void ZAction::SetActionName(const ZRTString &original_action_name) {
    const char *szName = original_action_name.GetString();
    if (szName[0]) {
        szName = g_pEngineData->m_pLocaleResources->GetResourceText("", szName);
    }
    SetNames(szName, original_action_name.GetString());
}

// 0x001d2994: ZAction::GetVisible (20 bytes)
void ZAction::GetVisible(bool &visible) {
    visible = !(m_lActionControl & ACTIONCONTROL_Hidden);
}

// 0x001d29a8: ZAction::SetVisible (32 bytes)
void ZAction::SetVisible(const bool &visible) {
    if (!visible) {
        m_lActionControl |= ACTIONCONTROL_Hidden;
    }
}

// 0x001d29c8: ZAction::PostLoad (116 bytes)
bool ZAction::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    bool bLevelFile = ((1 << stream.GetContent()) >> ISerializerStream::CONTENT_LevelFile) & 1;
    if (bLevelFile && m_bHitmanReceiver) {
        m_rReceiver = g_pGameData->GetPlayer(0)->GetRef();
    }
    return bLoaded;
}

// 0x001d2a3c: ZAction::Init (124 bytes)
void ZAction::Init() {
    LoadInit();
    m_bIsItem = IsGeomType<ZItem>(m_pBaseGeom);
    m_bColi2Enabled = (static_cast<int32>(m_pBaseGeom->m_pBaseGeom->m_lControl) >> 1) & 1;
    ZActionController::GetCurrentController(true);
    InitLists();
}

// 0x001d2ab8: ZAction::InitLists (124 bytes)
void ZAction::InitLists() {
    GetActionArray()->Add(this);
    if (m_bIsMaster) {
        ZActionController::GetCurrentController(true)->Add(this);
    }
    Changed(true);
}

// 0x001d2b34: ZAction::Init2 (24 bytes)
void ZAction::Init2() {
    if (!m_bIsInitialized) {
        m_bIsInitialized = true;
    }
}

// 0x001d2b4c: ZAction::PostInit (48 bytes)
void ZAction::PostInit() {
    m_bColi2Enabled = (static_cast<int32>(m_pBaseGeom->m_pBaseGeom->m_lControl) >> 1) & 1;
    if (m_bIsMaster) {
        m_pActiveActionArray = &m_ActionArray;
    }
}

// 0x001d2b7c: ZAction::Command (512 bytes)
int32 ZAction::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgGetActionList) {
        ActionArray *pActions = m_pActiveActionArray;
        if (pActions && pData) {
            *static_cast<ActionArray **>(pData) = pActions;
        }
        return 0;
    }
    if (Msg == s_msgRemove) {
        Remove();
        return 0;
    }
    if (Msg == m_msgActionHide) {
        m_lActionControl |= ACTIONCONTROL_Hidden;
    } else if (Msg == m_msgActionShow) {
        m_lActionControl &= ~ACTIONCONTROL_Hidden;
    }
    if (!m_bIsInitialized) {
        Init2();
    }
    if (m_bIsMaster) {
        if (Msg == s_msgCharacterEnterRange) {
            EnableActions(static_cast<ZGEOM *>(pData));
            return 0;
        } else if (Msg == s_msgCharacterLeaveRange) {
            DisableActions(static_cast<ZGEOM *>(pData));
            return 0;
        } else if (Msg == s_msgEnableAction) {
            EnableActions(static_cast<const char *>(pData), true);
            return 0;
        } else if (Msg == s_msgDisableAction) {
            EnableActions(static_cast<const char *>(pData), false);
            return 0;
        } else if (Msg == s_msgGetNearObjects) {
            ZDebugBreak();
            return 0;
        } else if (Msg == s_msgRemoveNamedAction) {
            if (pData) {
                ActionArray *pActions = GetActionArray();
                for (uint32 lIdx = 0; lIdx != pActions->Count(); lIdx++) {
                    ZAction *pAction = (*pActions)[lIdx];
                    if (!strcasecmp(static_cast<const char *>(pData), pAction->m_szActionName.GetString())) {
                        pAction->SafeDelete();
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}

// 0x001d2d7c: ZAction::End (1584 bytes)
void ZAction::End() {
    ZActionController *pController = ZActionController::GetCurrentController(false);
    if (pController) {
        pController->Remove(this);
    }
    if (m_pActiveActionArray) {
        for (uint32 a = 0; m_pActiveActionArray && a != m_pActiveActionArray->Count(); a++) {
            ZAction *pAction = (*m_pActiveActionArray)[a];
            if (pAction == this) {
                m_pActiveActionArray->RemoveAt(a);
                break;
            }
        }
    }
    if (m_bIsMaster) {
        if (m_ActionArray.Count() != 0) {
            ZAction *pNewMaster = m_ActionArray[0];
            pNewMaster->m_bIsMaster = true;
            if (pController) {
                pController->Add(pNewMaster);
            }
            CopyStackArray(pNewMaster->m_NearObjects, m_NearObjects);
            pNewMaster->m_lChanged = 3;
            CopyStackArray(pNewMaster->m_ActionArray, m_ActionArray);
            if (&GetBaseGeom()->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                REF rEvent;
                GetBaseGeom()->pExData->_Events.InitValueRun(RRun);
                rEvent = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rEvent));
                    if (pAction && pAction->EventName() && !strcmp(pAction->EventName(), "Action")) {
                        pAction->m_pActiveActionArray = &pNewMaster->m_ActionArray;
                    }
                    GetBaseGeom()->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    rEvent = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        } else {
            m_bIsMaster = false;
            m_pActiveActionArray = 0;
            for (uint32 a = 0; a != m_NearObjects.Count(); a++) {
                REF rNear = m_NearObjects[a];
                GetBaseGeom()->SendCommand(rNear, s_msgLeaveItemRange,
                    reinterpret_cast<void *>(GetBaseGeom()->GetRef()));
            }
            ZGROUP *pRoot = g_pEngineData->m_pRoot;
            if (!pRoot) {
                return;
            }
            ZLIST *pList = static_cast<ZLIST *>(pRoot->FindGeom("ActionObjects", 0));
            if (pList) {
                REF rGeom = GetBaseGeom()->GetRef();
                if (pList->m_pZList->Exists(rGeom)) {
                    pList->RemoveGeom(rGeom);
                }
            }
            if (!m_bColi2Enabled) {
                GetBaseGeom()->m_pBaseGeom->SetControl(0, COLIMASK_Background);
            }
        }
    } else {
        for (uint32 a = 0; m_pActiveActionArray && a != m_pActiveActionArray->Count(); a++) {
            ZAction *pAction = (*m_pActiveActionArray)[a];
            if (pAction->m_bIsMaster) {
                pAction->m_lChanged = 3;
                break;
            }
        }
    }
    m_szActionName = 0;
    m_szOriginalString = 0;
}

// 0x001d33ac: ZAction::LoadObject (20 bytes)
void ZAction::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x001d33c0: ZAction::SaveObject (20 bytes)
void ZAction::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

// 0x001d33d4: ZAction::InRange (196 bytes)
bool ZAction::InRange(ZGEOM *pGeom) {
    if (m_lActionControl & (ACTIONCONTROL_Hidden | ACTIONCONTROL_Disabled)) {
        return false;
    }
    if (m_eType == AT_ALWAYSINRANGE) {
        return true;
    }
    if (IsGeomType<ZPlayer>(pGeom)) {
        return static_cast<ZCTRLIKLNKOBJ *>(pGeom)->CanOperateObject(this, 0, 0, false);
    }
    ZAction *pData = this;
    pGeom->SendCommand(s_msgCanOperateObject, &pData, 0);
    return pData == reinterpret_cast<ZAction *>(1);
}

// 0x001d3498: ZAction::GetActionArray (112 bytes)
ActionArray *ZAction::GetActionArray() {
    if (m_pActiveActionArray) {
        return m_pActiveActionArray;
    }
    m_pBaseGeom->SendCommand(s_msgGetActionList, &m_pActiveActionArray, m_pBaseGeom);
    if (m_pActiveActionArray) {
        return m_pActiveActionArray;
    }
    m_pActiveActionArray = &m_ActionArray;
    m_bIsMaster = true;
    return m_pActiveActionArray;
}

// 0x001d3508: ZAction::EnableActions (300 bytes)
void ZAction::EnableActions(ZGEOM *pActivator) {
    if (!m_bIsMaster) {
        return;
    }
    if (!IsGeomType<ZIKLNKOBJ>(pActivator)) {
        return;
    }
    REF rActivator = pActivator->GetRef();
    if (m_NearObjects.Exists(rActivator)) {
        return;
    }
    if (m_NearObjects.Count() >= 2) {
        return;
    }
    m_NearObjects.Add(pActivator->GetRef());
    ZGEOM *pBaseGeom = m_pBaseGeom;
    pBaseGeom->SendCommand(pActivator, s_msgEnterItemRange, reinterpret_cast<void *>(pBaseGeom->GetRef()));
}

// 0x001d3634: ZAction::DisableActions (284 bytes)
void ZAction::DisableActions(ZGEOM *pActivator) {
    if (!m_bIsMaster) {
        return;
    }
    if (!m_NearObjects.Exists(pActivator->GetRef())) {
        return;
    }
    int32 lIndex = m_NearObjects.Find(pActivator->GetRef());
    if (lIndex != -1) {
        m_NearObjects.RemoveAt(lIndex);
    }
    if (pActivator == g_pGameData->GetPlayer(0)) {
        for (uint32 i = 0; i != m_ActionArray.Count(); i++) {
            ZAction *pAction = m_ActionArray[i];
            pAction->m_lActionControl |= ACTIONCONTROL_OutOfRange;
        }
    }
    ZGEOM *pBaseGeom = m_pBaseGeom;
    pBaseGeom->SendCommand(pActivator, s_msgLeaveItemRange, reinterpret_cast<void *>(pBaseGeom->GetRef()));
}

// 0x001d3750: ZAction::FrameUpdate (68 bytes)
void ZAction::FrameUpdate(ZGEOM *pActivator) {
    if (m_bIsItem) {
        bool bActive = !(m_pBaseGeom->m_pBaseGeom->m_lControl & BASEGEOM_Inactive);
        if (!bActive) {
            return;
        }
    }
    UpdateObjectsInRange(pActivator);
}

// 0x001d3794: ZAction::UpdateObjectsInRange (316 bytes)
void ZAction::UpdateObjectsInRange(ZGEOM *pActivator) {
    if (!pActivator) {
        return;
    }
    bool bEnabled = false;
    for (uint32 i = 0; i != m_ActionArray.Count(); i++) {
        ZAction *pAction = m_ActionArray[i];
        if (!pAction) {
            continue;
        }
        if (pAction->InRange(pActivator)) {
            bEnabled = true;
            if (pAction->m_lActionControl & ACTIONCONTROL_OutOfRange) {
                pAction->Changed(false);
            }
            pAction->m_lActionControl &= ~ACTIONCONTROL_OutOfRange;
        } else {
            if (!(pAction->m_lActionControl & ACTIONCONTROL_OutOfRange)) {
                pAction->Changed(false);
            }
            pAction->m_lActionControl |= ACTIONCONTROL_OutOfRange;
        }
    }
    if (bEnabled) {
        EnableActions(pActivator);
    } else {
        DisableActions(pActivator);
    }
}

// 0x001d38d0: ZAction::Run (332 bytes)
void ZAction::Run(REF rActivator) {
    ZGEOM *pActivator = ZGEOM::RefToPtr(rActivator);
    if (!InRange(pActivator)) {
        return;
    }
    if (m_eType == AT_PLACEITEM) {
        ZGEOM *pBaseGeom = m_pBaseGeom;
        pBaseGeom->SendCommand(pActivator, g_pEngineData->RegisterZMsg("PlaceItem2", 0, 0, 0), this);
        if (!m_rReceiver) {
            return;
        }
        if (!m_msgMessage) {
            return;
        }
        m_pBaseGeom->SendCommand(m_rReceiver, m_msgMessage, reinterpret_cast<void *>(rActivator));
        return;
    }
    if (m_eType == AT_GENERIC && m_rReceiver && m_msgMessage) {
        m_pBaseGeom->SendCommand(m_rReceiver, m_msgMessage, reinterpret_cast<void *>(rActivator));
        return;
    }
    if (IsGeomType<ZCTRLIKLNKOBJ>(pActivator)) {
        static_cast<ZCTRLIKLNKOBJ *>(pActivator)->OperateObject(this);
    }
}

// 0x001d3a1c: ZAction::RunMultiple (276 bytes)
void ZAction::RunMultiple(REF rActivator) {
    ActionArray *pActions = GetActionArray();
    ActionArray sa;
    uint32 a;
    for (a = 0; a != pActions->Count(); a++) {
        ZAction *pAction = (*pActions)[a];
        if (m_szActionName.GetString() == 0 || strcasecmp(m_szActionName.GetString(), pAction->m_szActionName.GetString()) == 0) {
            sa.Add(pAction);
        }
    }
    for (a = 0; a != sa.Count(); a++) {
        sa[a]->Run(rActivator);
    }
}

// 0x001d3b30: ZAction::Initialize (236 bytes)
void ZAction::Initialize(const char *szActionName, const char *szOptionName, EActionType eType, ZMSG msgMessage, REF rReceiver, int32 lPriority, int32 lRange, REF rItemTemplate) {
    SetNames(szActionName, szOptionName);
    m_eType = eType;
    m_msgMessage = msgMessage;
    m_rReceiver = rReceiver;
    SetPriority(lPriority);
    m_lRange = lRange;
    UserData = rItemTemplate;
    m_msgActionHide = g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0);
    m_msgActionShow = g_pEngineData->RegisterZMsg("ActionShow", 0, 0, 0);
}

// 0x001d3c1c: ZAction::AddAction (248 bytes)
ZAction *ZAction::AddAction(ZGEOM *pGeom, const char *szActionName, const char *szOptionName, EActionType eType, ZMSG msgMessage, REF rReceiver, int32 lPriority, uint32 rItemTemplate) {
    ZAction *pAction = static_cast<ZAction *>(pGeom->AddEvent("ZGEOM_Action"));
    if (!pAction) {
        return 0;
    }
    REF rAction = pAction->m_Ref;
    pAction->Initialize(g_pEngineData->m_pLocaleResources->GetResourceText("", szActionName), szOptionName, eType, msgMessage, rReceiver, lPriority, 0, rItemTemplate);
    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rAction);
    ZAction *pResult = static_cast<ZAction *>(pEvent);
    return pResult;
}

// 0x001d3d14: ZAction::SetNames (472 bytes)
void ZAction::SetNames(const char *szActionName, const char *szOriginalString) {
    m_szActionName = szActionName;
    if (szOriginalString) {
        m_szOriginalString = szOriginalString;
    }
}

// 0x001d3eec: ZAction::ChangeNames (48 bytes)
void ZAction::ChangeNames(const char *szActionName) {
    SetNames(szActionName, 0);
    Changed(true);
}

// 0x001d3f1c: ZAction::SetType (28 bytes)
void ZAction::SetType(EActionType eType) {
    m_eType = eType;
    Changed(true);
}

// 0x001d3f38: ZAction::SetPriority (28 bytes)
void ZAction::SetPriority(int lPrio) {
    m_lPriority = lPrio;
    Changed(true);
}

// 0x001d3f54: ZAction::SetMessage (12 bytes)
void ZAction::SetMessage(ZMSG msgMessage) {
    m_msgMessage = msgMessage;
}

// 0x001d3f60: ZAction::Changed (76 bytes)
void ZAction::Changed(bool bBigChange) {
    if (m_bIsInitialized) {
        m_pBaseGeom->SendCommand(s_msgOptionsChanged, reinterpret_cast<void *>(bBigChange ? 1 : 2), m_pBaseGeom);
    }
}

// 0x001d3fac: ZAction::FindAction (760 bytes)
ZAction *ZAction::FindAction(const char *szActionName, const char *szOptionName, EActionType eType, uint32 lUserData) {
    if (m_bIsInitialized) {
        ActionArray *pActions = GetActionArray();
        for (uint32 a = 0; a != pActions->Count(); a++) {
            ZAction *pAction = (*pActions)[a];
            if (szActionName && strcasecmp(szActionName, pAction->GetOriginalName())) {
                continue;
            }
            if (eType != ACTION_TYPE_ANY && pAction->GetType() != eType) {
                continue;
            }
            if (lUserData && pAction->UserData != lUserData) {
                continue;
            }
            return pAction;
        }
    } else if (&GetBaseGeom()->pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        REF rEdat;
        GetBaseGeom()->pExData->_Events.InitValueRun(RRun);
        rEdat = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rEdat));
            if (pAction->EventName() && !striwcmp(pAction->EventName(), "Action") && (!szActionName || !strcasecmp(szActionName, pAction->GetOriginalName())) && (eType == ACTION_TYPE_ANY || pAction->GetType() == eType) && (!lUserData || pAction->UserData == lUserData)) {
                return pAction;
            }
            GetBaseGeom()->pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            rEdat = GetBaseGeom()->pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    return 0;
}

// 0x001d42a4: ZAction::EnableActions (200 bytes)
void ZAction::EnableActions(const char *szName, bool bEnable) {
    ActionArray *pActions = GetActionArray();
    for (uint32 lIdx = 0; lIdx != pActions->m_lNrEntries; lIdx++) {
        ZAction *pAction = pActions->m_Array[lIdx];
        if (!szName || !*szName || !strcasecmp(szName, pAction->m_szOriginalString.GetString())) {
            if (bEnable) {
                pAction->m_lActionControl &= ~ACTIONCONTROL_Disabled;
            } else {
                pAction->m_lActionControl |= ACTIONCONTROL_Disabled;
            }
        }
    }
}

// 0x001d436c: ZAction::SafeDelete (120 bytes)
void ZAction::SafeDelete() {
    if (ZActionController::GetCurrentController(false)) {
        if (!ZActionController::m_pDeleteActions) {
            ZActionController::m_pDeleteActions = new REFTAB32;
        }
        ZActionController::m_pDeleteActions->Add(m_Ref);
    }
}

// 0x001d43e4: ZAction::Show (92 bytes)
void ZAction::Show() {
    m_lActionControl &= ~ACTIONCONTROL_Hidden;
    if (m_bIsMaster) {
        ZActionController::GetCurrentController(true)->UpdateSingleObject(this);
    }
}

// 0x001d4440: ZAction::Hide (16 bytes)
void ZAction::Hide() {
    m_lActionControl |= ACTIONCONTROL_Hidden;
}

// 0x001d4dc8: __tcf_1 (28 bytes)

// 0x00445ecc: ZMsgForward::~ZMsgForward (36 bytes)
ZMsgForward::~ZMsgForward() {}

// 0x00445ef0: ZMsgForward::~ZMsgForward (64 bytes)

// 0x00445f30: ZActionController::~ZActionController (36 bytes)
ZActionController::~ZActionController() {}

// 0x00445f54: ZActionController::~ZActionController (64 bytes)

// 0x00445f94: ZAction::~ZAction (224 bytes)

// 0x00446074: ZAction::~ZAction (240 bytes)
ZAction::~ZAction() {
}

// 0x00446164: ZMsgForward::GetProperties (12 bytes)
const ZPropertyInfo &ZMsgForward::GetProperties() const {
    return Info;
}

// 0x00446170: ZActionController::GetProperties (12 bytes)
const ZPropertyInfo &ZActionController::GetProperties() const {
    return Info;
}

// 0x0044617c: ZAction::GetProperties (12 bytes)
const ZPropertyInfo &ZAction::GetProperties() const {
    return Info;
}

// 0x00446188: ZAction::RunFinished (8 bytes)
void ZAction::RunFinished(ZGEOM *pActivator) {}

// 0x00446190: ZAction::CopyData (8 bytes)
void ZAction::CopyData(ZEventBase *pSource) {}

// 0x00446198: ZStackArray<2, unsigned int>::Find (60 bytes)
template int32 ZStackArray<2, unsigned int>::Find(const unsigned int &) const;

// 0x004461d4: ZFactoryProducer<ZMsgForward>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZMsgForward>::Create(ZROUTCLASSINFO &);

// 0x00446230: ZFactoryProducer<ZActionController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZActionController>::Create(ZROUTCLASSINFO &);

// 0x0044628c: ZFactoryProducer<ZAction>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAction>::Create(ZROUTCLASSINFO &);

