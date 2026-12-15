#include "hitman3/levelcontrol/levelcontrolm01.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/hm3actor.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const ZMSG ZMSG_M01_SendActivateRecursive = 0x892;

ZMessageResolver ZHM3LevelControlM01::s_msgActivateDelayed("ActivateDelayed");
ZMessageResolver ZHM3LevelControlM01::s_msgDeactivateDelayed("DeactivateDelayed");
ZMessageResolver ZHM3LevelControlM01::s_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM01::s_msgActivateForGood("ActivateForGood");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM01_ClassInfo("ZBoxPrimitive_LevelControlM01", sizeof(ZHM3LevelControlM01), 0, "LevelControlM01", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM01> ZHM3LevelControlM01_Producer("ZBoxPrimitive_LevelControlM01", ZBoxPrimitive_LevelControlM01_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM01> ZHM3LevelControlM01_Producer2("LevelControlM01", ZBoxPrimitive_LevelControlM01_ClassInfo);
bool ZHM3LevelControlM01::m_bDonSonKilled = false;

static bool g_MusicControllerM01__Event__DonRoom = false;

static bool g_MusicControllerM01__Event__ChangedClothes = false;
static bool g_MusicControllerM01__Event__BreakUtilBox = false;
static bool g_MusicControllerM01__Event__ChangedClothes_Worker = false;
static bool g_MusicControllerM01__Event__ChangedClothes_Guard = false;
static bool g_MusicControllerM01__Event__ChangedClothes_Guard_VIP = false;

using namespace Audio::Definitions::Project::Music;

// 0x003e6ad4: ZHM3LevelControlM01::ZHM3LevelControlM01 (60 bytes)
ZHM3LevelControlM01::ZHM3LevelControlM01() {
    m_bDonKilled = false;
    m_bDonSonKilled = false;
}

// 0x003e6b10: ZHM3LevelControlM01::Init (288 bytes)
void ZHM3LevelControlM01::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M01");
    }
    m_pCamera = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M01_Camera"));
    m_pCameraFlash = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M01_CameraFlash"));
    m_bAllTargetsDead = false;
    m_M01_MissionComplete = g_pEngineData->RegisterZMsg("M01_MissionComplete", 0, 0, 0);
}

// 0x003e6c30: ZHM3LevelControlM01::Init2 (80 bytes)
void ZHM3LevelControlM01::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(2);
    }
    InitCelloMusic();
}

// 0x003e6c80: ZHM3LevelControlM01::MusicInit (300 bytes)
void ZHM3LevelControlM01::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction3, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction2, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation01;
    m_pMusicController->StoppedCallback = MusicCallBackStopped01;
    m_pMusicController->EventCallback = MusicCallBackEvent01;
    m_pMusicController->ActionCallback = MusicCallBackAction01;
    m_pMusicController->SetLocationStall(4.0f);
    m_pMusicController->m_fAdditionalActionTime = 8.0f;
    g_MusicControllerM01__Event__ChangedClothes = false;
    g_MusicControllerM01__Event__BreakUtilBox = false;
    g_MusicControllerM01__Event__ChangedClothes_Worker = false;
    g_MusicControllerM01__Event__ChangedClothes_Guard = false;
    g_MusicControllerM01__Event__ChangedClothes_Guard_VIP = false;
    g_MusicControllerM01__Event__DonRoom = false;
}

// 0x003e6dac: ZHM3LevelControlM01::End (20 bytes)
void ZHM3LevelControlM01::End() {
    ZHM3LevelControl::End();
}

// 0x003e6dc0: ZHM3LevelControlM01::CopyData (20 bytes)
void ZHM3LevelControlM01::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003e6dd4: ZHM3LevelControlM01::HitmanPickupItem (8 bytes)
void ZHM3LevelControlM01::HitmanPickupItem(ZItem *pItem) {}

// 0x003e6ddc: ZHM3LevelControlM01::HitmanDropItem (8 bytes)
void ZHM3LevelControlM01::HitmanDropItem(ZItem *pItem) {}

// 0x003e6de4: ZHM3LevelControlM01::HitmanUseItem (8 bytes)
void ZHM3LevelControlM01::HitmanUseItem(ZItem *pItem) {}

// 0x003e6dec: ZHM3LevelControlM01::HitmanDied (20 bytes)
void ZHM3LevelControlM01::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
}

// 0x003e6e00: ZHM3LevelControlM01::CharacterKilled (320 bytes)
void ZHM3LevelControlM01::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    ZGEOM *pCharacter = ZGEOM::RefToPtr(rCharacter);
    if (strstr(pCharacter->Parent()->Name(), "DonChilean")) {
        m_bDonKilled = true;
        GetMusicController()->AddSilenceToPlayList(ZMC_EVENT, 6.0f);
        GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort2, 0, 0.0f, 2.0f, 0.0f);
    } else if (strstr(pCharacter->Parent()->Name(), "DonChileanSon")) {
        m_bDonSonKilled = true;
        GetMusicController()->AddSilenceToPlayList(ZMC_EVENT, 6.0f);
        GetMusicController()->AddToPlayList(ZMC_EVENT, eChoir5, 0, 0.0f, 2.0f, 0.0f);
    }
    if (m_bDonKilled && m_bDonSonKilled && !m_bAllTargetsDead) {
        m_bAllTargetsDead = true;
    }
}

// 0x003e6f40: ZHM3LevelControlM01::Command (236 bytes)
int32 ZHM3LevelControlM01::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == ZMSG_CutSequenceEnd) {
        MissionCompleted();
    } else if (Msg == ZMSG_M01_SendActivateRecursive) {
        m_pBaseGeom->SendCommandRecursive(*static_cast<REF *>(pData), s_msgActivate, 0);
        m_pBaseGeom->SendCommand(m_pCameraFlash, s_msgActivate, 0);
    } else if (Msg == ZSNDOBJ::m_msgActivateSound) {
        if (IsCelloPlaying()) {
            m_pMusicController->StopCurrentMusic(3.0f);
        }
    }
    return 0;
}

// 0x003e702c: ZHM3LevelControlM01::OnHitmanBreakUtilBox (172 bytes)
void ZHM3LevelControlM01::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    ZGEOM *pGuard = ZGEOM::RefToPtr(m_rGuardHouseGuard);
    REF rObject = pObject->GetRef();
    pGuard->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
    if (!g_MusicControllerM01__Event__BreakUtilBox) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
        g_MusicControllerM01__Event__BreakUtilBox = true;
    }
}

// 0x003e70d8: ZHM3LevelControlM01::OnUtilBoxRepaired (56 bytes)
void ZHM3LevelControlM01::OnUtilBoxRepaired(ZGEOM *pObject) {
    ZGEOM::RefToPtr(m_rGuardHouseGuard)->SendCommand(ZMSG_ActionShow, 0, static_cast<ZGEOM *>(0));
}

// 0x003e7110: ZHM3LevelControlM01::OnHitmanChangeClothes (536 bytes)
void ZHM3LevelControlM01::OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom) {
    ZHM3LevelControl::OnHitmanChangeClothes(pClothes, pSourceGeom);
    if (IsCelloPlaying())
        return;
    if (!pSourceGeom)
        return;
    if (!IsGeomType<ZHM3Actor>(pSourceGeom))
        return;
    const char *pName = pClothes->GetClothBundle()->Name();
    if (!g_MusicControllerM01__Event__ChangedClothes_Worker) {
        if (strstr(pName, "Worker") || strstr(pName, "TVCrew")) {
            if (m_pMusicController->m_lMode == ZMC_EVENT)
                m_pMusicController->AddSilenceToPlayList(ZMC_EVENT, 20.0f);
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
            return;
        }
    }
    if (!g_MusicControllerM01__Event__ChangedClothes_Guard && strstr(pName, "Guard")) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        g_MusicControllerM01__Event__ChangedClothes_Guard = true;
        return;
    }
    if (!g_MusicControllerM01__Event__ChangedClothes_Guard_VIP && strstr(pName, "Soldier")) {
        if (!m_pMusicController->TimesPlayed(eAmbZone)) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        } else if (!m_pMusicController->TimesPlayed(eHunter)) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
        } else {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eSuspenseFast, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM01__Event__ChangedClothes_Guard_VIP = true;
        }
    }
}

// 0x003e7328: ZHM3LevelControlM01::CompleteObjective (180 bytes)
void ZHM3LevelControlM01::CompleteObjective(int32 iObjective) {
    ZHM3LevelControl::CompleteObjective(iObjective, true);
    switch (iObjective) {
    case 1:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 2:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eSecretInvasion, 0, 0.0f, 2.0f, 0.0f)->m_fStartTime = 140.0f;
        break;
    }
}

// 0x003e73dc: ZHM3LevelControlM01::OnBombPlaced (80 bytes)
void ZHM3LevelControlM01::OnBombPlaced(ZHM3ItemBomb *pBomb) {
    if (m_pMusicController->m_lMode != ZMC_ACTION) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eDeathSound, 0, 0.0f, 0.0f, 8.0f);
    }
}

// 0x003e742c: ZHM3LevelControlM01::FrameUpdate (220 bytes)
void ZHM3LevelControlM01::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    if (m_pCamera && m_pCameraFlash) {
        float fZero = 0.0f;
        V3 vPos;
        vPos[2] = fZero;
        vPos[1] = fZero;
        vPos[0] = fZero;
        M33 mRoot;
        mreset(mRoot);
        static_cast<ZItem *>(m_pCamera)->GetMainItemRootTM(mRoot, vPos);
        M33 mRotation;
        mreset(mRotation);
        mrotaxis(180.0f, fZero, 1.0f, fZero, mRotation);
        mmmul(mRoot, mRotation);
        m_pCameraFlash->SetRootTM(mRoot, vPos);
    }
}

// 0x003e7508: ZHM3LevelControlM01::LoadObject (200 bytes)
void ZHM3LevelControlM01::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("g_MusicControllerM01__Event__ChangedClothes", g_MusicControllerM01__Event__ChangedClothes);
        stream.Exchange("g_MusicControllerM01__Event__BreakUtilBox", g_MusicControllerM01__Event__BreakUtilBox);
        stream.Exchange("g_MusicControllerM01__Event__ChangedClothes_Worker", g_MusicControllerM01__Event__ChangedClothes_Worker);
        stream.Exchange("g_MusicControllerM01__Event__ChangedClothes_Guard", g_MusicControllerM01__Event__ChangedClothes_Guard);
        stream.Exchange("g_MusicControllerM01__Event__ChangedClothes_Guard_VIP", g_MusicControllerM01__Event__ChangedClothes_Guard_VIP);
    }
}

// 0x003e75d0: ZHM3LevelControlM01::SaveObject (288 bytes)
void ZHM3LevelControlM01::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        ZToken token;
        token = stream.GetToken("g_MusicControllerM01__Event__ChangedClothes");
        stream.Exchange(token, g_MusicControllerM01__Event__ChangedClothes);
        token = stream.GetToken("g_MusicControllerM01__Event__BreakUtilBox");
        stream.Exchange(token, g_MusicControllerM01__Event__BreakUtilBox);
        token = stream.GetToken("g_MusicControllerM01__Event__ChangedClothes_Worker");
        stream.Exchange(token, g_MusicControllerM01__Event__ChangedClothes_Worker);
        token = stream.GetToken("g_MusicControllerM01__Event__ChangedClothes_Guard");
        stream.Exchange(token, g_MusicControllerM01__Event__ChangedClothes_Guard);
        token = stream.GetToken("g_MusicControllerM01__Event__ChangedClothes_Guard_VIP");
        stream.Exchange(token, g_MusicControllerM01__Event__ChangedClothes_Guard_VIP);
    }
}

// 0x003e76f0: ZHM3LevelControlM01::InitCelloMusic (204 bytes)
void ZHM3LevelControlM01::InitCelloMusic() const {
    ZSNDOBJ *pCello = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CelloMusic")));
    if (pCello && IsGeomType<ZSNDOBJ>(pCello)) {
        pCello->MakeActive();
        pCello->Stop(0.0f);
        ZSoundObject *pSoundObject = pCello->GetSoundObject();
        if (pSoundObject) {
            pSoundObject->SoundCon = (pSoundObject->SoundCon | SOUNDCON_ResumeOnLoad) & ~SOUNDCON_RestartOnLoad;
        }
    }
}

// 0x003e77bc: ZHM3LevelControlM01::IsCelloPlaying (240 bytes)
bool ZHM3LevelControlM01::IsCelloPlaying() const {
    ZGEOM *pGeom = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CelloMusic"));
    if (!pGeom)
        return false;
    if (!IsGeomType<ZSNDOBJ>(pGeom))
        return false;
    ZSNDOBJ *pCello = static_cast<ZSNDOBJ *>(pGeom);
    if (!pCello->m_bPlayable)
        return false;
    ZSoundObject *pObject = pCello->GetSoundObject();
    return pObject && (IsSoundObjectPlaying(pObject) || pObject->m_eState == STATE_PENDING);
}

// 0x003e78ac: ZHM3LevelControlM01::PreventCelloFromPlaying (156 bytes)
void ZHM3LevelControlM01::PreventCelloFromPlaying(bool _state) {
    ZSNDOBJ *pCello = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CelloMusic")));
    if (pCello && IsGeomType<ZSNDOBJ>(pCello)) {
        pCello->m_bPlayable = _state;
    }
}

// 0x003e7948: MusicCallBackLocation01 (572 bytes)
eLocationCallBack MusicCallBackLocation01(ZMusicController &Control, int32 lLocation) {
    if (Control.GetMode() == ZMC_LOCATION && lLocation == 0) {
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    }
    if (lLocation != 4) {
        eLocationCallBack state;
        if (Control.GeneralLocationMusicHandler(state))
            return state;
    }
    switch (lLocation) {
    case 0:
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    case 1:
        Control.AddToPlayList(ZMC_LOCATION, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 2:
        if (!ZHM3LevelControlM01::m_bDonSonKilled) {
            Control.AddToPlayList(ZMC_LOCATION, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
            return LC_Ok;
        }
    case 3:
        Control.AddSilenceToPlayList(ZMC_LOCATION, 20.0f);
        Control.AddToPlayList(ZMC_LOCATION, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 4: {
        ZMusicController::SPlayListEntry *pEntry;
        Control.SetFadeOut(6.0f);
        Control.ClearPlayList(ZMC_LOCATION);
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eScary, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_fStartTime = 24.0f;
        return LC_Ok;
    }
    case 5:
        if (static_cast<ZHM3LevelControlM01 *>(GetHM3GameData()->GetLevelControl())->IsCelloPlaying())
            break;
        Control.AddToPlayList(ZMC_EVENT, eSecretInvasionSuspense, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 6:
        if (g_MusicControllerM01__Event__DonRoom)
            break;
        if (static_cast<ZHM3LevelControlM01 *>(GetHM3GameData()->GetLevelControl())->m_bDonKilled)
            break;
        Control.AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
        g_MusicControllerM01__Event__DonRoom = true;
        break;
    case 7:
    case 8:
        break;
    }
    return LC_NoMusicChange;
}

// 0x003e7b84: MusicCallBackStopped01 (84 bytes)
eStoppedCallBack MusicCallBackStopped01(ZMusicController &Control, EType lMusicID) {
    if (Control.m_lMode == ZMC_LOCATION || Control.m_lMode == ZMC_IDLE) {
        Control.Start3DMusic(8.0f);
    } else {
        static_cast<ZHM3LevelControlM01 *>(GetHM3GameData()->GetLevelControl())->PreventCelloFromPlaying(false);
    }
    return MU_Ok;
}

// 0x003e7bd8: MusicCallBackEvent01 (104 bytes)
eEventCallBack MusicCallBackEvent01(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event) {
    static_cast<ZHM3LevelControlM01 *>(GetHM3GameData()->GetLevelControl())->PreventCelloFromPlaying(true);
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 7.0f;
    return EV_Ok;
}

// 0x003e7c40: MusicCallBackAction01 (104 bytes)
eActionCallBack MusicCallBackAction01(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry) {
    static_cast<ZHM3LevelControlM01 *>(GetHM3GameData()->GetLevelControl())->PreventCelloFromPlaying(true);
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 7.0f;
    return AC_Ok;
}

// 0x003e7ca8: __static_initialization_and_destruction_0 (936 bytes)

// 0x003e8050: global constructors keyed to ZHM3LevelControlM01::s_msgActivateDelayed (28 bytes)

// 0x003e806c: global destructors keyed to ZHM3LevelControlM01::s_msgActivateDelayed (28 bytes)

// 0x00476da4: ZHM3LevelControlM01::~ZHM3LevelControlM01 (144 bytes)
ZHM3LevelControlM01::~ZHM3LevelControlM01() {}

// 0x00476ed4: ZHM3LevelControlM01::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM01::GetProperties() const {
    return Info;
}

// 0x00476ee0: ZFactoryProducer<ZHM3LevelControlM01>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM01>::Create(ZROUTCLASSINFO &);
