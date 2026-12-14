#include "common/zstl/zstlalgo.h"
#include "hitman3/characters/hm3dialogcontrol.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/zhitman3.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/actorisspeaking.h"
#include "openblood/crt.h"

ZMessageResolver ZHM3DialogControl::s_msgSoundNotifyStopped("MSG_SOUNDNOTIFYSTOPPED");
ZMSG ZHM3DialogControl::s_msgReady = 0;

ZROUTCLASSINFO ZGEOM_DialogControl_ClassInfo("ZGEOM_DialogControl", sizeof(ZHM3DialogControl), 0, "DialogControl", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3DialogControl> ZHM3DialogControl_Producer("ZGEOM_DialogControl", ZGEOM_DialogControl_ClassInfo);
ZFactoryProducer<ZHM3DialogControl> ZHM3DialogControl_Producer2("DialogControl", ZGEOM_DialogControl_ClassInfo);

namespace Audio {
void StopSound(SREF &soundObject);
}

// 0x00381dbc: ZHM3DialogControl::ZHM3DialogControl (316 bytes)
ZHM3DialogControl::ZHM3DialogControl()
    : m_pActor1(0), m_pActor2(0), m_pCurrSpeaker(0), m_iCounter(0), m_fDialogTimer(0.0f),
      m_AudioEffect_InCutsequence(0), m_rNotifyOnEnd(0),
      m_bActive(false), m_bOneLiner(false), m_bPlayActorAnimA(true), m_bPlayActorAnimB(true),
      m_bSkipable(true), m_bSetHMPositionBeforeDialog(false), m_bTurnA(false), m_bTurnB(false),
      m_bFirstCut(true), m_bStop(false) {
    vset(m_vHMPosition, 0.0f, 0.0f, 0.0f);
    m_msgDialog = g_pEngineData->RegisterZMsg("MSG_DIALOGPLAYING", 0, 0, 0);
    s_msgReady = g_pEngineData->RegisterZMsg("Ready", 0, 0, 0);
}

// 0x00381ef8: ZHM3DialogControl::Init (20 bytes)
void ZHM3DialogControl::Init() {
    m_Audio_LastTimeOfSpeech.clear();
    GetHM3GameData()->SetDialogControl(this);
}

// 0x00381f0c: ZHM3DialogControl::PostLoad (120 bytes)
bool ZHM3DialogControl::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange("Vars", m_bVars);
    }
    return bResult;
}

// 0x00381f84: ZHM3DialogControl::PostSave (76 bytes)
void ZHM3DialogControl::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange("Vars", m_bVars);
    }
}

// 0x00381fd0: ZHM3DialogControl::LoadSave (96 bytes)
void ZHM3DialogControl::LoadSave(ISerializerStream &stream, const bool bSaving) {
    void *pLastTimeOfSpeech = &m_Audio_LastTimeOfSpeech;
    stream.ExchangeRaw(stream.GetToken("LastTimeOfSpeech"), pLastTimeOfSpeech, sizeof(m_Audio_LastTimeOfSpeech));
}

// 0x00382030: ZHM3DialogControl::StartDialog (1324 bytes)
void ZHM3DialogControl::StartDialog(ZLNKWHANDS *pActor1, ZLNKWHANDS *pActor2, const char *szDialogPrefix, const char *szPrefixActor1, const char *szPrefixActor2, int start, bool bTurnA, bool bTurnB, bool bPlayActorAnimA, bool bPlayActorAnimB) {
    m_bStop = false;
    m_pActor1 = pActor1;
    m_pActor2 = pActor2;
    if (IsGeomType<ZHitman3>(pActor1) || IsGeomType<ZHitman3>(m_pActor2)) {
        if (m_bSetHMPositionBeforeDialog) {
            GetHM3GameData()->GetHitman()->SetMovePoolWeight(0.0f);
            M33 m0;
            V3 v0;
            GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
            GetHM3GameData()->GetHitman()->MoveToMatPos(m0, m_vHMPosition);
        }
    }
    m_szPrefix = szDialogPrefix;
    m_szPostfix1 = szPrefixActor1;
    m_szPostfix2 = szPrefixActor2;
    m_bPlayActorAnimA = bPlayActorAnimA;
    m_bPlayActorAnimB = bPlayActorAnimB;
    m_pActor1->SetDialog(true);
    m_pActor2->SetDialog(true);
    if (bTurnA) {
        TurnActor(pActor1, pActor2);
    }
    if (bTurnB) {
        TurnActor(pActor2, pActor1);
    }
    m_bTurnA = bTurnA;
    m_bTurnB = bTurnB;
    m_bActive = true;
    m_pCurrSpeaker = 0;
    m_iCounter = start;
    m_fDialogTimer = 0.0f;
    m_bOneLiner = start == -1;
    m_bNext = true;
    m_bFirstCut = true;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    pHitman->RemoveAllActions();
    pHitman->StopAllAnims(false);
    pHitman->DisableControls(false);
    if (pHitman->IsDragging()) {
        pHitman->DragBody(0);
    }
    GetHM3GameData()->GetLevelControl()->Command(m_msgDialog, reinterpret_cast<void *>(1));
    FrameUpdate();
}

// 0x0038255c: ZHM3DialogControl::TurnActor (120 bytes)
void ZHM3DialogControl::TurnActor(ZLNKWHANDS *pWho, ZLNKWHANDS *pWhere) {
    float vTarget[3];
    float vPos[3];
    M33 mRoot;
    pWho->GetRootTM(mRoot, vPos);
    pWhere->GetWorldPosition(vTarget);
    pWho->ForceFacing(vTarget);
    SetLookAt(pWho, pWhere);
}

// 0x003825d4: ZHM3DialogControl::SetDialogSkipable (32 bytes)
void ZHM3DialogControl::SetDialogSkipable(bool bValue) {
    m_bSkipable = bValue;
}

// 0x003825f4: ZHM3DialogControl::FrameUpdate (292 bytes)
void ZHM3DialogControl::FrameUpdate() {
    if (!m_bStop && m_bActive) {
        ZGuiInputControl &rGuiInput = *GetHM3GameData()->GetGUI();
        bool bSkipDialog = rGuiInput.m_menusCommon.m_bSkipDialog;
        rGuiInput.m_menusCommon.m_bSkipDialog = false;
        if (bSkipDialog && m_bSkipable) {
            StopDialog();
            return;
        }
        if (m_bTurnA) {
            SetLookAt(m_pActor1, m_pActor2);
        }
        if (m_bTurnB) {
            SetLookAt(m_pActor2, m_pActor1);
        }
        m_fDialogTimer -= g_pSysInterface->DeltaFrameTime;
        if (m_fDialogTimer <= 0.0f) {
            if (m_bNext) {
                m_bNext = false;
                Next();
            }
        }
    }
}

// 0x00382718: ZHM3DialogControl::Command (84 bytes)
int32 ZHM3DialogControl::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgSoundNotifyStopped) {
        m_bNext = true;
    } else if (Msg == s_msgReady) {
        DoStopDialog();
    }
    return 0;
}

// 0x0038276c: ZHM3DialogControl::Next (1168 bytes)
bool ZHM3DialogControl::Next() {
    if (m_bOneLiner && !m_iCounter) {
        StopDialog();
        return false;
    }
    char szFullString[256] = { 0 };
    ZLNKWHANDS *pPrevSpeaker = m_pCurrSpeaker;
    int nType;
    if (m_bOneLiner) {
        strcpy(szFullString, m_szPrefix);
    } else {
        GenerateLocaleName(szFullString, m_iCounter,
            pPrevSpeaker == m_pActor1 ? m_szPostfix2 : m_szPostfix1);
    }
    if (g_pEngineData->m_pLocaleResources->HasResource(szFullString)) {
        m_pCurrSpeaker = m_pCurrSpeaker != m_pActor1 ? m_pActor1 : m_pActor2;
    } else {
        GenerateLocaleName(szFullString, m_iCounter,
            m_pCurrSpeaker == m_pActor1 ? m_szPostfix1 : m_szPostfix2);
        if (g_pEngineData->m_pLocaleResources->HasResource(szFullString)) {
            m_pCurrSpeaker = m_pCurrSpeaker == m_pActor1 ? m_pCurrSpeaker : m_pActor2;
        } else {
            StopDialog();
            return false;
        }
    }
    if (pPrevSpeaker != m_pCurrSpeaker) {
        if (m_bFirstCut) {
            ZLNKWHANDS *pOther = m_pCurrSpeaker == m_pActor1 ? m_pActor2 : m_pActor1;
            ZHitman3 *pHM = GetHM3GameData()->GetHitman();
            if (GetHM3GameData()->GetGUI()->m_menusCommon.m_bMap) {
                GetHM3GameData()->GetOSD()->ShowMap(false);
            }
            pHM->CameraControl()->SetupDialogCam(pOther->GetRef(), m_pCurrSpeaker->GetRef());
            pHM->CameraControl()->PushCameraMode(ZHM3Camera::eDialogCamera);
            if (!m_AudioEffect_InCutsequence) {
                m_AudioEffect_InCutsequence = g_pEngineData->SPtrToRef(
                    GetHM3GameData()->GetSoundDefEffects()->PlaySound(ZGameData::eInCutsequence));
            }
            m_bFirstCut = false;
        } else {
            GetHM3GameData()->GetHitman()->CameraControl()->SwitchDialogCam();
        }
    }
    if (g_pSysInterface->m_pSoundDll) {
        Resource Res;
        g_pEngineData->m_pLocaleResources->GetResource(szFullString, &Res);
        uint32 lResourceIdentifier = Res.GetSoundResourceId();
        if (m_pCurrSpeaker) {
            if (lResourceIdentifier) {
                SREF rSource = m_pCurrSpeaker->PlaySpeechResource(lResourceIdentifier, 0);
                if (rSource) {
                    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                    if (pSource) {
                        pSource->AddNotifyTarget(m_pBaseGeom->GetRef());
                        pSource->ChangeCon(0, SOUNDCON_Bit2);
                        GetHM3GameData()->GetOSD()->m_bUseTiming = false;
                    }
                }
            }
        }
    }
    if (m_pCurrSpeaker && !m_pCurrSpeaker->IsSpeechPlaying()) {
        m_bNext = true;
        m_fDialogTimer = 5.0f;
    } else {
        m_fDialogTimer = 2.0f;
    }
    GetHM3GameData()->GetOSD()->SetSubtitle(szFullString, 0.0f);
    m_iCounter++;
    if (g_pSysInterface->FRand(0, 0) < 0.5f) {
        nType = 0;
    } else {
        nType = 1;
    }
    if (m_pCurrSpeaker == m_pActor1) {
        if (m_bPlayActorAnimA) {
            m_pCurrSpeaker->DialogTalk(nType);
        }
        if (m_bPlayActorAnimB) {
            m_pActor2->DialogListen(nType);
        }
    } else {
        if (m_bPlayActorAnimB) {
            m_pCurrSpeaker->DialogTalk(nType);
        }
        if (m_bPlayActorAnimA) {
            m_pActor1->DialogListen(nType);
        }
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    pHitman->PlayAnimSegment(pHitman->m_pStandDoNothing, ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
    SendActorIsSpeaking(m_pCurrSpeaker);
    return true;
}

// 0x00382bfc: ZHM3DialogControl::GenerateLocaleName (56 bytes)
void ZHM3DialogControl::GenerateLocaleName(char *szOut, int iNum, const char *szPostFix) {
    sprintf(szOut, "%s%.2d%s", static_cast<const char *>(m_szPrefix), iNum, szPostFix);
}

// 0x00382c34: ZHM3DialogControl::StopDialog (232 bytes)
void ZHM3DialogControl::StopDialog() {
    if (m_rNotifyOnEnd && m_msgNotifyMessage) {
        ZGEOM *pNotify = ZGEOM::RefToPtr(m_rNotifyOnEnd);
        if (pNotify) {
            pNotify->SendCommand(m_msgNotifyMessage, 0, 0);
            REF rReplyTo = m_pBaseGeom->GetRef();
            pNotify->SendCommand(g_pEngineData->RegisterZMsg("ReplyWhenReady", 0, 0, 0), &rReplyTo, 0);
            if (rReplyTo == 0) {
                m_msgNotifyMessage = 0;
                m_rNotifyOnEnd = 0;
                m_bStop = true;
            } else {
                DoStopDialog();
            }
        }
    } else {
        DoStopDialog();
    }
}

// 0x00382d1c: ZHM3DialogControl::DoStopDialog (560 bytes)
void ZHM3DialogControl::DoStopDialog() {
    m_bStop = false;
    GetHM3GameData()->GetLevelControl()->Command(m_msgDialog, 0);
    if (m_pActor1) {
        m_pActor1->StopAllAnims(false);
    }
    if (m_pActor2) {
        m_pActor2->StopAllAnims(false);
    }
    if (m_pActor1) {
        m_pActor1->StopSpeech(true);
    }
    if (m_pActor2) {
        m_pActor2->StopSpeech(true);
    }
    GetHM3GameData()->GetHitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    GetHM3GameData()->GetOSD()->ClearSubtitle();
    GetHM3GameData()->GetHitman()->EnableControls();
    if (m_pActor1) {
        m_pActor1->SetDialog(false);
    }
    if (m_pActor2) {
        m_pActor2->SetDialog(false);
    }
    if (m_pActor1) {
        ResetLookat(m_pActor1);
    }
    if (m_pActor2) {
        ResetLookat(m_pActor2);
    }
    m_bActive = false;
    m_bSkipable = true;
    if (m_bSetHMPositionBeforeDialog) {
        if (IsGeomType<ZHitman3>(m_pActor1) || IsGeomType<ZHitman3>(m_pActor2)) {
            GetHM3GameData()->GetHitman()->SetMovePoolWeight(1.0f);
        }
    }
    V3 &vHMPosition = m_vHMPosition;
    float fZero = 0.0f;
    m_bSetHMPositionBeforeDialog = false;
    m_pCurrSpeaker = 0;
    m_pActor2 = 0;
    vHMPosition[2] = fZero;
    vHMPosition[1] = fZero;
    vHMPosition[0] = fZero;
    m_bPlayActorAnimB = true;
    m_pActor1 = 0;
    m_bPlayActorAnimA = true;
    Audio::StopSound(m_AudioEffect_InCutsequence);
}

// 0x00382f4c: ZHM3DialogControl::ResetLookat (72 bytes)
void ZHM3DialogControl::ResetLookat(ZLNKWHANDS *pActor) {
    if (pActor) {
        V3 position;
        vset(position, 0.0f, 0.0f, 0.0f);
        Animation::Model *model = pActor->m_Model;
        if (model) {
            vcopy(model->m_Targets[Animation::eLookAt].m_Pos, position);
            model->m_Targets[Animation::eLookAt].m_Weight = 0.0f;
            model->m_Targets[Animation::eLookAt].m_LookAt.m_Mode = Animation::eLookAtHead | Animation::eLookAtExact;
            model->m_Targets[Animation::eLookAt].m_LookAt.m_Speed = 0.0f;
        }
    }
}

// 0x00382f94: ZHM3DialogControl::SetLookAt (180 bytes)
void ZHM3DialogControl::SetLookAt(ZLNKWHANDS *pWho, ZLNKWHANDS *pWhere) {
    if (!pWho) {
        return;
    }
    if (!pWhere) {
        return;
    }
    M33 mRoot;
    V3 vPos;
    pWhere->GetBoneMatPos(mRoot, vPos, Animation::LLLeg);
    pWhere->GetRootPoint(vPos);
    Animation::Model *pModel = pWho->m_Model;
    if (!pModel) {
        return;
    }
    vcopy(pModel->m_Targets[Animation::eLookAt].m_Pos, vPos);
    pModel->m_Targets[Animation::eLookAt].m_Weight = 1.0f;
    pModel->m_Targets[Animation::eLookAt].m_LookAt.m_Mode = Animation::eLookAtHead | Animation::eLookAtExact;
    pModel->m_Targets[Animation::eLookAt].m_LookAt.m_Speed = 2.0f;
}

// 0x00383048: ZHM3DialogControl::SetLastTimeSoundPlayed (236 bytes)
void ZHM3DialogControl::SetLastTimeSoundPlayed(uint32 lResourceIdx, TIMETYPE _time) {
    SAudioLastPlayedPair findMe;
    findMe.first = lResourceIdx;
    findMe.second = 0;
    SAudioLastPlayedPair *last = m_Audio_LastTimeOfSpeech.end();
    SAudioLastPlayedPair *i = std::find(m_Audio_LastTimeOfSpeech.begin(), last, findMe);
    if (i != last) {
        i->second = _time;
    } else {
        SAudioLastPlayedPair pair;
        pair.first = lResourceIdx;
        pair.second = _time;
        m_Audio_LastTimeOfSpeech.push_back(pair);
    }
}

// 0x00383134: ZHM3DialogControl::GetLastTimeSoundPlayed (116 bytes)
TIMETYPE ZHM3DialogControl::GetLastTimeSoundPlayed(uint32 lResourceIdx) const {
    SAudioLastPlayedPair findMe;
    findMe.first = lResourceIdx;
    findMe.second = 0;
    const SAudioLastPlayedPair *last = m_Audio_LastTimeOfSpeech.end();
    const SAudioLastPlayedPair *i = std::find(m_Audio_LastTimeOfSpeech.begin(), last, findMe);
    if (i == last) {
        return 0.0f;
    }
    return i->second;
}

// 0x003831a8: __static_initialization_and_destruction_0 (696 bytes)

// 0x00383460: __tcf_0 (28 bytes)

// 0x0038347c: global constructors keyed to ZHM3DialogControl::s_msgSoundNotifyStopped (28 bytes)

// 0x00383498: global destructors keyed to ZHM3DialogControl::s_msgSoundNotifyStopped (28 bytes)

// 0x00465620: std::find<ZHM3DialogControl::SAudioLastPlayedPair*, ZHM3DialogControl::SAudioLastPlayedPair> (32 bytes)
template ZHM3DialogControl::SAudioLastPlayedPair *std::find<ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair>(ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair &);

// 0x00465640: std::find<ZHM3DialogControl::SAudioLastPlayedPair const*, ZHM3DialogControl::SAudioLastPlayedPair> (32 bytes)
template const ZHM3DialogControl::SAudioLastPlayedPair *std::find<const ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair>(const ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair &);

// 0x00465660: std::__find<ZHM3DialogControl::SAudioLastPlayedPair*, ZHM3DialogControl::SAudioLastPlayedPair> (208 bytes)
template ZHM3DialogControl::SAudioLastPlayedPair *std::__find<ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair>(ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair &, const std::random_access_iterator_tag &);

// 0x00465730: std::__find<ZHM3DialogControl::SAudioLastPlayedPair const*, ZHM3DialogControl::SAudioLastPlayedPair> (208 bytes)
template const ZHM3DialogControl::SAudioLastPlayedPair *std::__find<const ZHM3DialogControl::SAudioLastPlayedPair *, ZHM3DialogControl::SAudioLastPlayedPair>(const ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair *, const ZHM3DialogControl::SAudioLastPlayedPair &, const std::random_access_iterator_tag &);

// 0x00465800: ZHM3DialogControl::~ZHM3DialogControl (300 bytes)
ZHM3DialogControl::~ZHM3DialogControl() {
}

// 0x00465a68: ZHM3DialogControl::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3DialogControl::GetProperties() const {
    return Info;
}

// 0x00465a74: ZFactoryProducer<ZHM3DialogControl>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3DialogControl>::Create(ZROUTCLASSINFO &);
