#include "hitman3/levelcontrol/levelcontrolm12.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/gui/osd.h"
#include "engine/enginedata/locale.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "engine/eventsbase/checkinside.h"
#include "engine/eventsbase/relaymessage.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/rigidbody.h"
#include "openblood/crt.h"

static const ZMSG ZMSG_M12_SendActivateRecursive = 0x911;
static const ZMSG ZMSG_M12_BombExploded = 0x912;
static const ZMSG ZMSG_M12_HighNoonSilenceOn = 0x913;
static const ZMSG ZMSG_M12_HighNoonSilenceOff = 0x914;

ZMessageResolver ZHM3LevelControlM12::m_msgActivate("Activate");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM12_ClassInfo("ZBoxPrimitive_LevelControlM12", sizeof(ZHM3LevelControlM12), 0, "LevelControlM12", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM12> ZHM3LevelControlM12_Producer("ZBoxPrimitive_LevelControlM12", ZBoxPrimitive_LevelControlM12_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM12> ZHM3LevelControlM12_Producer2("LevelControlM12", ZBoxPrimitive_LevelControlM12_ClassInfo);

using namespace Audio::Definitions::Project::Music;

// 0x003fcfe0: ZHM3LevelControlM12::Init (256 bytes)
void ZHM3LevelControlM12::Init() {
    m_rMoveObject = 0;
    m_bHighNoonActive = false;
    m_bHighNoonSilenced = false;
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M12");
    }
    m_pCamera = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M12_Camera"));
    m_pCameraFlash = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M12_CameraFlash"));
}

// 0x003fd0e0: ZHM3LevelControlM12::Init2 (128 bytes)
void ZHM3LevelControlM12::Init2() {
    if (m_rMontre) {
        AddRelayMessageController(m_rMontre, m_rMontreAlarm);
    }
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(2);
    }
    if (m_pCameraFlash) {
        m_pCameraFlash->MakeActive();
    }
}

// 0x003fd160: ZHM3LevelControlM12::MusicInit (204 bytes)
void ZHM3LevelControlM12::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->m_UseGeneralRules = true;
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction2, 0, 0.0f, 8.0f, 0.0f);
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction3, 0, 0.0f, 8.0f, 0.0f);
    m_pMusicController->m_fActionTime = 10.0f;
    m_pMusicController->LocationCallback = MusicCallBackLocation12;
    m_pMusicController->StoppedCallback = MusicCallBackStopped12;
    m_pMusicController->IdleCallback = MusicCallBackIdle12;
}

// 0x003fd22c: ZHM3LevelControlM12::End (20 bytes)
void ZHM3LevelControlM12::End() {
    ZHM3LevelControl::End();
}

// 0x003fd240: ZHM3LevelControlM12::CharacterKilled (308 bytes)
void ZHM3LevelControlM12::CharacterKilled(REF rCharacter) {
    if (rCharacter != m_rAlbinoVictim) {
        ZHM3LevelControl::CharacterKilled(rCharacter);
    }
    ZGEOM *pCharacter = ZGEOM::RefToPtr(rCharacter);
    const char *pName = BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom);
    if (rCharacter != m_rAlbinoVictim) {
        if (!strcmp(pName, "Targets!AlbinoAssassin!AssassinAlbino_01")) {
            AfterHighNoon();
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 4, 0.0f, 2.0f, 0.0f);
        } else if (!strcmp(pName, "Targets!MrX!MrX_01")) {
            if (m_pMusicController->TimesPlayed(eHunter) == 0) {
                m_pMusicController->EventMusic(eHunter, 1);
            } else if (m_pMusicController->TimesPlayed(eHunterIntro) == 0) {
                m_pMusicController->EventMusic(eHunterIntro, 1);
            }
        }
    }
}

// 0x003fd374: ZHM3LevelControlM12::Command (192 bytes)
int32 ZHM3LevelControlM12::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == ZMSG_M12_SendActivateRecursive) {
        m_pBaseGeom->SendCommandRecursive(*static_cast<REF *>(pData), m_msgActivate, 0);
        m_pBaseGeom->SendCommand(m_pCameraFlash, m_msgActivate, 0);
    } else if (Msg == ZMSG_M12_HighNoonSilenceOn) {
        m_bHighNoonSilenced = true;
    } else if (Msg == ZMSG_M12_HighNoonSilenceOff) {
        m_bHighNoonSilenced = false;
    }
    return 0;
}

// 0x003fd434: ZHM3LevelControlM12::AddRelayMessageController (80 bytes)
void ZHM3LevelControlM12::AddRelayMessageController(REF rGeom, REF rRelayMessageReceiver) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
    if (pGeom) {
        ZRelayMessage *pRelayMessage = static_cast<ZRelayMessage *>(pGeom->FindEvent("RelayMessage"));
        if (pRelayMessage) {
            pRelayMessage->m_rReceiver = static_cast<uint16>(rRelayMessageReceiver);
        }
    }
}

// 0x003fd484: ZHM3LevelControlM12::MoveObjectReady (12 bytes)
bool ZHM3LevelControlM12::MoveObjectReady() {
    return m_rMoveObject == 0;
}

// 0x003fd490: ZHM3LevelControlM12::MoveObject (320 bytes)
void ZHM3LevelControlM12::MoveObject(REF rObject, REF rFrom, REF rTo, float fTime, float fPause) {
    if (!MoveObjectReady()) {
        return;
    }
    if (stristr(BaseGeomName(ZGEOM::RefToPtr(rObject)->m_pBaseGeom), "suitcase")) {
        m_fXrayYOffset = 4.0f;
    }
    V3 vFrom;
    V3 vTo;
    ZGEOM::RefToPtr(rFrom)->GetPos(vFrom);
    ZGEOM::RefToPtr(rTo)->GetPos(vTo);
    m_rMoveObject = rObject;
    vcopy(m_vMoveTo, vTo);
    vcopy(m_vMoveFrom, vFrom);
    m_fMoveTime = fTime;
    m_fMoveStartTime = static_cast<float>(g_pSysInterface->FrameTime) + fPause;
}

// 0x003fd5d0: ZHM3LevelControlM12::MoveObject_frameupdate (796 bytes)
void ZHM3LevelControlM12::MoveObject_frameupdate() {
    TIMETYPE ttElapsed = g_pSysInterface->FrameTime - TIMETYPE(m_fMoveStartTime);
    float fElapsed = ttElapsed;
    if (m_rMoveObject != 0 && fElapsed >= 0.0f) {
        float fProgress = fElapsed / m_fMoveTime;
        fProgress = fclamp(fProgress, 0.0f, 1.0f);
        V3 vPos;
        vsub(vPos, m_vMoveTo, m_vMoveFrom);
        vaddscalar(vPos, m_vMoveFrom, vPos, fProgress);
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rMoveObject));
        vPos[1] += m_fXrayYOffset;
        pItem->SetPos(vPos);
        if (fProgress == 1.0f) {
            ZEventBase *pRigidBody = pItem->AddEvent("ZGEOM_QRigidBody");
            if (pRigidBody) {
                uint32 Material[1];
                bool bSendImpactEvent[1];
                SRigidBodyVelocity sVelocity;
                V3 vdir;
                Material[0] = pItem->GetItemTemplate()->GetMaterial();
                pRigidBody->Call(ZEventBase::ROUTCASE_Command, 0, g_pEngineData->RegisterZMsg("Activate", 0, 0, 0));
                pRigidBody->Call(ZEventBase::ROUTCASE_Command, Material, g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
                bSendImpactEvent[0] = false;
                pRigidBody->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent, g_pEngineData->RegisterZMsg("SendImpactEvent", 0, 0, 0));
                pItem->GetRootTM(sVelocity.m_mOldMat, sVelocity.m_vOldPos);
                mcpy(sVelocity.m_mMat, sVelocity.m_mOldMat);
                vcopy(sVelocity.m_vPos, sVelocity.m_vOldPos);
                sVelocity.m_fTime = 0.035f;
                zmath::vset(vdir, -1.0f, 0.0f, 0.0f);
                vaddscalar(sVelocity.m_vPos, vdir, 0.035f);
                pRigidBody->Call(ZEventBase::ROUTCASE_Command, &sVelocity, g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
            }
            m_rMoveObject = 0;
        }
    }
}

// 0x003fd8ec: ZHM3LevelControlM12::FlashMove_frameupdate (212 bytes)
void ZHM3LevelControlM12::FlashMove_frameupdate() {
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

// 0x003fd9c0: ZHM3LevelControlM12::OnHighNoon (96 bytes)
void ZHM3LevelControlM12::OnHighNoon() {
    m_bHighNoonActive = true;
    GetHM3GameData()->GetEventCamera()->Enable(false);
    m_pMusicController->AddToPlayList(ZMC_EVENT, eAction5, 3, 0.0f, 2.0f, 0.0f);
}

// 0x003fda20: ZHM3LevelControlM12::AfterHighNoon (40 bytes)
void ZHM3LevelControlM12::AfterHighNoon() {
    m_bHighNoonActive = false;
    GetHM3GameData()->GetEventCamera()->Enable(true);
}

// 0x003fda48: ZHM3LevelControlM12::HighNoonActive (8 bytes)
bool ZHM3LevelControlM12::HighNoonActive() {
    return m_bHighNoonActive;
}

// 0x003fda50: ZHM3LevelControlM12::HighNoonSilenced (28 bytes)
bool ZHM3LevelControlM12::HighNoonSilenced() {
    return m_bHighNoonActive && m_bHighNoonSilenced;
}

// 0x003fda6c: ZHM3LevelControlM12::DisplayBombHint (112 bytes)
void ZHM3LevelControlM12::DisplayBombHint() {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText("M12/Info/", "AlbinoDisarmBomb"), true);
    }
}

// 0x003fdadc: ZHM3LevelControlM12::IsWeaponRemoteBomb (88 bytes)
bool ZHM3LevelControlM12::IsWeaponRemoteBomb(REF rWeapon) {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (pWeapon) {
        return pWeapon->GetWeaponTemplate()->GetWeaponType() == WT_KNIFE;
    }
    return false;
}

// 0x003fdb34: ZHM3LevelControlM12::OnHitmanMayDisarmTarget (92 bytes)
bool ZHM3LevelControlM12::OnHitmanMayDisarmTarget(ZHM3Actor *pActor) {
    return pActor != ZGEOM::RefToPtr(m_rMrX) && pActor != ZGEOM::RefToPtr(m_rAlbino);
}

// 0x003fdb90: ZHM3LevelControlM12::SetTrackObject (92 bytes)
void ZHM3LevelControlM12::SetTrackObject(ZGEOM *pGeom, ZItem *pItem) {
    REF rItem = pItem->GetRef();
    if (pGeom && rItem) {
        CCheckInside *pCheckInside = static_cast<CCheckInside *>(pGeom->FindEvent("CheckInside"));
        if (pCheckInside) {
            pCheckInside->m_TrackObj = rItem;
        }
    }
}

// 0x003fdbec: ZHM3LevelControlM12::HitmanThrowItem (308 bytes)
void ZHM3LevelControlM12::HitmanThrowItem(ZItem *pItem) {
    if (pItem) {
        if (m_rCheckInsideMontre) {
            if (IsGeomType<ZHM3ItemTemplateWeapon>(pItem) || IsGeomType<ZHM3ItemWeapon>(pItem) || pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
                SetTrackObject(ZGEOM::RefToPtr(m_rCheckInsideMontre), pItem);
            }
        }
        if (m_rCheckInsideEntrance) {
            SetTrackObject(ZGEOM::RefToPtr(m_rCheckInsideEntrance), pItem);
        }
        if (m_rCheckInsideEntranceTop) {
            SetTrackObject(ZGEOM::RefToPtr(m_rCheckInsideEntranceTop), pItem);
        }
    }
}

// 0x003fdd20: ZHM3LevelControlM12::BombExploded (100 bytes)
void ZHM3LevelControlM12::BombExploded(ZHM3ItemBomb *bomb) {
    ZGEOM *pOwner = m_pBaseGeom;
    REF rBomb = bomb->GetRef();
    pOwner->SendCommand(ZMSG_M12_BombExploded, &rBomb, 0);
    m_pMusicController->EventMusic(eSecretInvasionSuspense, 0);
}

// 0x003fdd84: ZHM3LevelControlM12::FrameUpdate (48 bytes)
void ZHM3LevelControlM12::FrameUpdate() {
    MoveObject_frameupdate();
    FlashMove_frameupdate();
    ZHM3LevelControl::FrameUpdate();
}

// 0x003fddb4: ZHM3LevelControlM12::DisguiseUsed (252 bytes)
void ZHM3LevelControlM12::DisguiseUsed(REF rDisguise) {
    ZHM3LevelControl::DisguiseUsed(rDisguise);
    const char *pName = BaseGeomName(ZGEOM::RefToPtr(rDisguise)->m_pBaseGeom);
    if (stristr(pName, "Carpenter")) {
        m_pMusicController->AddToPlayList(ZMC_LOCATION, eHunter, 0, 0.0f, 2.0f, 0.0f);
    } else if (stristr(pName, "MuseumStaffMale")) {
        m_pMusicController->AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
    } else if (stristr(pName, "SoldierUSMarine")) {
        m_pMusicController->AddToPlayList(ZMC_LOCATION, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
    } else if (stristr(pName, "BodyguardSecretService")) {
        m_pMusicController->AddToPlayList(ZMC_LOCATION, eApocalypse, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003fdeb0: ZHM3LevelControlM12::OnHitmanPlaceItemToContainer (168 bytes)
void ZHM3LevelControlM12::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (stristr(BaseGeomName(pItemContainer->m_pBaseGeom), "TouristSuitcase")) {
        if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Equip_Bomb_01")) {
            m_pMusicController->EventMusic(eDeathSound, 0);
        } else {
            m_pMusicController->EventMusic(eScaryShort3, 0);
        }
    }
}

// 0x003fdf58: MusicCallBackLocation12 (284 bytes)
eLocationCallBack MusicCallBackLocation12(ZMusicController &Control, int32 lLocation) {
    EType eCurrentMusic = eSilence;
    if (Control.m_bPlaying) {
        eCurrentMusic = Control.GetCurrentMusic();
    }
    const char *pName = BaseGeomName(GetHM3GameData()->GetHitman()->m_pCurrentSuit->m_pBaseGeom);
    switch (lLocation) {
    case 0:
        return LC_NoMusicChange;
    case 1:
        if (stristr(pName, "HMAS_MuseumStaffMale")) {
            return Control.AddGeneralLocationMusicToPlaylist(eSecretInvasion, 0, 0.0f, 4.0f);
        }
        break;
    case 2:
        if (eCurrentMusic == eSilence || eCurrentMusic == eSecretInvasion) {
            return Control.TimesPlayed(eBeforeTheStorm) > 0
                ? LC_Ok
                : Control.AddGeneralLocationMusicToPlaylist(eBeforeTheStorm, 0, 0.0f, 4.0f);
        }
        break;
    case 3:
        if (eCurrentMusic == eSilence) {
            return Control.AddGeneralLocationMusicToPlaylist(eApocalypse, 0, 0.0f, 4.0f);
        }
        break;
    case 4:
        break;
    }
    return LC_Ok;
}

// 0x003fe074: MusicCallBackStopped12 (32 bytes)
eStoppedCallBack MusicCallBackStopped12(ZMusicController &Control, EType lMusicID) {
    Control.m_bIdleListEnabled = true;
    Control.m_fMaxIdleTime = 120.0f;
    return MU_Ok;
}

// 0x003fe094: MusicCallBackIdle12 (180 bytes)
eIdleCallBack MusicCallBackIdle12(ZMusicController &Control) {
    if (Control.m_lCurrentLocationId == 3) {
        if (Control.TimesPlayed(eApocalypse) < 2) {
            Control.AddGeneralLocationMusicToPlaylist(eApocalypse, 0, 0.0f, 4.0f);
        } else {
            Control.AddGeneralLocationMusicToPlaylist(eAmbientBeats, 0, 0.0f, 4.0f);
        }
        return IC_PlayLocationMusic;
    }
    if (Control.GetCurrentMusic() == eSecretInvasion) {
        Control.AddGeneralLocationMusicToPlaylist(eSecretInvasionSuspense, 0, 0.0f, 4.0f);
        return IC_PlayLocationMusic;
    }
    return IC_ResetIdleList;
}

// 0x003fe148: __static_initialization_and_destruction_0 (696 bytes)

// 0x003fe400: global constructors keyed to ZHM3LevelControlM12::m_msgActivate (28 bytes)

// 0x003fe41c: global destructors keyed to ZHM3LevelControlM12::m_msgActivate (28 bytes)

// 0x00478144: ZHM3LevelControlM12::~ZHM3LevelControlM12 (144 bytes)
ZHM3LevelControlM12::~ZHM3LevelControlM12() {}

// 0x004781d4: ZHM3LevelControlM12::~ZHM3LevelControlM12 (160 bytes)

// 0x00478274: ZHM3LevelControlM12::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM12::GetProperties() const {
    return Info;
}

// 0x00478280: ZFactoryProducer<ZHM3LevelControlM12>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM12>::Create(ZROUTCLASSINFO &);
