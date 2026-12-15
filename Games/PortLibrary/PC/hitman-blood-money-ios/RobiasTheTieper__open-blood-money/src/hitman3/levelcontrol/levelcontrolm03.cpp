#include "hitman3/levelcontrol/levelcontrolm03.h"
#include "hitman3/levelcontrol/musiccontroller.h"
using namespace Audio::Definitions::Project::Music;
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/eventsbase/checkinside.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/zstdlib/zmath.h"

static const ZMSG ZMSG_M03_StartOperaMusic = 0x8b5;
static const ZMSG ZMSG_M03_ChandelierBlownUp = 0x8b6;
static const ZMSG ZMSG_M03_RatRoomEnter = 0x8b7;
static const ZMSG ZMSG_M03_RatRoomLeave = 0x8b8;
static const ZMSG ZMSG_M03_SendActivateRecursive = 0x8bc;
static const ZMSG ZMSG_M03_IgnoreWeapons = 0x8bd;

ZMessageResolver ZHM3LevelControlM03::m_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM03::m_msgOperaAboutToStart("OperaAboutToStart");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM03_ClassInfo("ZBoxPrimitive_LevelControlM03", sizeof(ZHM3LevelControlM03), 0, "LevelControlM03", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM03> ZHM3LevelControlM03_Producer("ZBoxPrimitive_LevelControlM03", ZBoxPrimitive_LevelControlM03_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM03> ZHM3LevelControlM03_Producer2("LevelControlM03", ZBoxPrimitive_LevelControlM03_ClassInfo);
bool ZHM3LevelControlM03::s_Music_OperaSingerKilled = false;
bool ZHM3LevelControlM03::s_Music_AmbassadorKilled = false;
bool ZHM3LevelControlM03::s_Music_AmbZoneStarted = false;
bool ZHM3LevelControlM03::s_Music_ApocalypseStarted = false;

extern bool s_Music_OperaSingerKilled;
extern bool s_Music_AmbassadorKilled;
extern bool s_Music_AmbZoneStarted;
extern bool s_Music_ApocalypseStarted;

// 0x003ea208: ZHM3LevelControlM03::ZHM3LevelControlM03 (196 bytes)
ZHM3LevelControlM03::ZHM3LevelControlM03()
    : m_rtFightRats(4, 0), m_rtFightRatsGloves(8, 0), m_rtPokerRats(4, 0), m_rtPokerRatsCards(4, 0), m_rtPokerRatsHats(4, 0), m_rtPokerRatsCigars(4, 0), m_rtWaitressRats(2, 0), m_rtWaitressRatsTrays(2, 0), m_rOperaSinger(0), m_rAmbassador(0), m_bIgnoreWeapons(false), m_bHitmanInRatRoom(false), m_iBombAddedToHitmanGeomNumber(0) {}

// 0x003ea2cc: ZHM3LevelControlM03::Init (316 bytes)
void ZHM3LevelControlM03::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M03");
    }
    m_pCamera = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M03_Camera"));
    m_pCameraFlash = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M03_CameraFlash"));
    m_msg_evM03_EscapeCutEnd = g_pEngineData->RegisterZMsg("evM03_EscapeCutEnd", 0, 0, 0);
    s_Music_OperaSingerKilled = false;
    s_Music_AmbassadorKilled = false;
    s_Music_AmbZoneStarted = false;
    s_Music_ApocalypseStarted = false;
}

// 0x003ea408: ZHM3LevelControlM03::Init2 (100 bytes)
void ZHM3LevelControlM03::Init2() {
    ZHM3LevelControl::Init2();
    if (m_pCameraFlash) {
        m_pCameraFlash->MakeActive();
    }
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(1);
    }
}

// 0x003ea46c: ZHM3LevelControlM03::LoadObject (196 bytes)
void ZHM3LevelControlM03::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        bool bValue = false;
        stream.Exchange("s_Music_OperaSingerKilled", bValue);
        s_Music_OperaSingerKilled = bValue;
        stream.Exchange("s_Music_AmbassadorKilled", bValue);
        s_Music_AmbassadorKilled = bValue;
        stream.Exchange("s_Music_AmbZoneStarted", bValue);
        s_Music_AmbZoneStarted = bValue;
        stream.Exchange("s_Music_ApocalypseStarted", bValue);
        s_Music_ApocalypseStarted = bValue;
    }
}

// 0x003ea530: ZHM3LevelControlM03::SaveObject (176 bytes)
void ZHM3LevelControlM03::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("s_Music_OperaSingerKilled", s_Music_OperaSingerKilled);
        stream.Exchange("s_Music_AmbassadorKilled", s_Music_AmbassadorKilled);
        stream.Exchange("s_Music_AmbZoneStarted", s_Music_AmbZoneStarted);
        stream.Exchange("s_Music_ApocalypseStarted", s_Music_ApocalypseStarted);
    }
}

// 0x003ea5e0: ZHM3LevelControlM03::FrameUpdate (228 bytes)
void ZHM3LevelControlM03::FrameUpdate() {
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
    Easter();
}

// 0x003ea6c4: ZHM3LevelControlM03::End (20 bytes)
void ZHM3LevelControlM03::End() {
    ZHM3LevelControl::End();
}

// 0x003ea6d8: ZHM3LevelControlM03::CopyData (20 bytes)
void ZHM3LevelControlM03::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003ea6ec: ZHM3LevelControlM03::Command (808 bytes)
int32 ZHM3LevelControlM03::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == g_pEngineData->RegisterZMsg("ContainerOpen", 0, 0, 0)) {
        g_lInvisible = 1;
    } else if (Msg == g_pEngineData->RegisterZMsg("ContainerClose", 0, 0, 0)) {
        g_lInvisible = 0;
    } else if (Msg == ZMSG_M03_StartOperaMusic) {
        zmsg_m03_operastart *pOperaStart = static_cast<zmsg_m03_operastart *>(pData);
        int32 lSoundDefEntry = eOperaPlayBackLong;
        if (!pOperaStart->bplayback) {
            lSoundDefEntry = eTosca;
        } else {
            GetMusicController()->SetMusicStartReceiver(GetBaseGeom()->GetRef(), m_msgOperaAboutToStart);
            m_rOperaSinger = pOperaStart->rsinger;
            GetMusicController()->PreventActionMode(true);
            GetMusicController()->ExitActionModeAtOnce();
        }
        ZMusicController::SPlayListEntry *pEntry = m_pMusicController->EventMusic(static_cast<EType>(lSoundDefEntry), 1);
        if (pEntry) {
            pEntry->m_lFlags |= ZMusicController::PLF_PreemptUnfinished | ZMusicController::PLF_PreemptAlways | ZMusicController::PLF_PreemptEvent | ZMusicController::PLF_NoPreemptInLocation;
            pEntry->m_lFlags |= ZMusicController::PLF_NotifyStartReceiver | ZMusicController::PLF_ResumeOnLoad;
            pEntry->m_lFlags &= ~ZMusicController::PLF_RestartOnLoad;
        }
        GetMusicController()->AddMusicStartReceiver(pOperaStart->rreceiver);
    } else if (Msg == m_msgOperaAboutToStart) {
        ZLNKWHANDS *pSinger = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(m_rOperaSinger));
        if (pSinger) {
            uint32 lResVocals = m_Music.GetSoundFromEnumIndex(eOperaSingerLong);
            SREF rVocals = pSinger->PlaySpeechResource(lResVocals, 0);
            REFTAB32 rtOperaSources;
            rtOperaSources.Add(rVocals);
            rtOperaSources.Add(reinterpret_cast<REF>(pData));
            static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GroupSources(rtOperaSources);
            if (&rtOperaSources) {
                RefRun RRun;
                rtOperaSources.RunInitNxtRef(&RRun);
                SREF rSource = rtOperaSources.RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                    if (pSource) {
                        pSource->SoundCon |= SOUNDCON_ResumeOnLoad;
                    }
                    rSource = rtOperaSources.RunNxtRef(&RRun);
                }
            }
        }
    } else if (Msg == ZMSG_M03_ChandelierBlownUp) {
        if (m_rChandelierDebris) {
            m_pBaseGeom->SendCommandRecursive(m_rChandelierDebris, m_msgActivate, 0);
        }
    } else if (Msg == ZMSG_M03_SendActivateRecursive) {
        m_pBaseGeom->SendCommandRecursive(*static_cast<REF *>(pData), m_msgActivate, 0);
        m_pBaseGeom->SendCommand(m_pCameraFlash, m_msgActivate, 0);
    } else if (Msg == ZMSG_M03_IgnoreWeapons) {
        m_bIgnoreWeapons = *static_cast<uint8 *>(pData) != 0;
    } else if (Msg == ZMSG_M03_RatRoomEnter) {
        m_bHitmanInRatRoom = true;
        MakeEasterDynamic(true);
    } else if (Msg == ZMSG_M03_RatRoomLeave) {
        m_bHitmanInRatRoom = false;
        MakeEasterDynamic(false);
    } else if (Msg == m_msg_evM03_EscapeCutEnd) {
        MissionCompleted();
    }
    return 0;
}

// 0x003eaa14: ZHM3LevelControlM03::CharacterKilled (352 bytes)
void ZHM3LevelControlM03::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    if (rCharacter == m_rOperaSinger) {
        s_Music_OperaSingerKilled = true;
        if (!(m_pMusicController->m_bPlaying && m_pMusicController->GetCurrentMusic() == eOperaSingerLong)
            && m_pMusicController->GetCurrentMusic() != eOperaPlayBackLong
            && !s_Music_ApocalypseStarted) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eApocalypse, 0, 0.0f, 2.0f, 0.0f);
            s_Music_ApocalypseStarted = true;
        }
        m_rOperaSinger = 0;
    } else if (rCharacter == m_rAmbassador) {
        s_Music_AmbassadorKilled = true;
        if (!(m_pMusicController->m_bPlaying && m_pMusicController->GetCurrentMusic() == eOperaSingerLong)
            && m_pMusicController->GetCurrentMusic() != eOperaPlayBackLong
            && !s_Music_AmbZoneStarted) {
            ZMusicController::SPlayListEntry *pEntry = m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
            if (pEntry) {
                pEntry->m_lFlags |= ZMusicController::PLF_Bit18;
            }
            s_Music_AmbZoneStarted = true;
        }
    }
}

// 0x003eab74: ZHM3LevelControlM03::IsIgnoredWeapon (112 bytes)
bool ZHM3LevelControlM03::IsIgnoredWeapon(ZItemWeapon *pWeapon) {
    if (m_bIgnoreWeapons) {
        bool bIgnored = false;
        if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3Gun_PropMauser_01 || ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3Gun_Mauser_01) {
            bIgnored = true;
        }
        return bIgnored;
    }
    return false;
}

// 0x003eabe4: ZHM3LevelControlM03::HitmanHideWeapon (164 bytes)
bool ZHM3LevelControlM03::HitmanHideWeapon() {
    ZGEOM *pClothes = ZGEOM::RefToPtr(m_rMauserClothes);
    ZItemWeapon *pWeaponRHand = GetHM3GameData()->GetHitman()->GetRHandWeapon();
    if (pWeaponRHand
        && GetHM3GameData()->GetHitman()->m_pCurrentSuit == pClothes
        && (ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3Gun_PropMauser_01
            || ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3Gun_Mauser_01)) {
        return false;
    }
    return true;
}

// 0x003eac88: ZHM3LevelControlM03::MusicInit (136 bytes)
void ZHM3LevelControlM03::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->ClearPlayList(ZMC_LOCATION);
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction1, 0, 0.0f, 2.0f, 0.0f);
    m_pMusicController->EventCallback = MusicCallBackEvent03;
    m_pMusicController->LocationCallback = MusicCallBackLocation03;
    m_pMusicController->StoppedCallback = MusicCallBackStopped03;
}

// 0x003ead10: ZHM3LevelControlM03::MakeEasterDynamic (472 bytes)
void ZHM3LevelControlM03::MakeEasterDynamic(bool bDynamic) {
    REF rRef;
    if (&m_rtFightRatsGloves) {
        RefRun RRun;
        (&m_rtFightRatsGloves)->RunInitNxtRef(&RRun);
        for (rRef = (&m_rtFightRatsGloves)->RunNxtRef(&RRun); RRun._RunPtr; rRef = (&m_rtFightRatsGloves)->RunNxtRef(&RRun)) {
            MakeEasterDynamicHelper(rRef, bDynamic);
        }
    }
    if (&m_rtPokerRatsCards) {
        RefRun RRun;
        (&m_rtPokerRatsCards)->RunInitNxtRef(&RRun);
        for (rRef = (&m_rtPokerRatsCards)->RunNxtRef(&RRun); RRun._RunPtr; rRef = (&m_rtPokerRatsCards)->RunNxtRef(&RRun)) {
            MakeEasterDynamicHelper(rRef, bDynamic);
        }
    }
    if (&m_rtPokerRatsHats) {
        RefRun RRun;
        (&m_rtPokerRatsHats)->RunInitNxtRef(&RRun);
        for (rRef = (&m_rtPokerRatsHats)->RunNxtRef(&RRun); RRun._RunPtr; rRef = (&m_rtPokerRatsHats)->RunNxtRef(&RRun)) {
            MakeEasterDynamicHelper(rRef, bDynamic);
        }
    }
    if (&m_rtPokerRatsCigars) {
        RefRun RRun;
        (&m_rtPokerRatsCigars)->RunInitNxtRef(&RRun);
        for (rRef = (&m_rtPokerRatsCigars)->RunNxtRef(&RRun); RRun._RunPtr; rRef = (&m_rtPokerRatsCigars)->RunNxtRef(&RRun)) {
            MakeEasterDynamicHelper(rRef, bDynamic);
        }
    }
    if (&m_rtWaitressRatsTrays) {
        RefRun RRun;
        (&m_rtWaitressRatsTrays)->RunInitNxtRef(&RRun);
        for (rRef = (&m_rtWaitressRatsTrays)->RunNxtRef(&RRun); RRun._RunPtr; rRef = (&m_rtWaitressRatsTrays)->RunNxtRef(&RRun)) {
            MakeEasterDynamicHelper(rRef, bDynamic);
        }
    }
}

// 0x003eaee8: ZHM3LevelControlM03::MakeEasterDynamicHelper (120 bytes)
void ZHM3LevelControlM03::MakeEasterDynamicHelper(REF rObject, bool bDynamic) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
    if ((bDynamic && !(pObject->m_pBaseGeom->m_lControl & BASEGEOM_Dynamic)) || (!bDynamic && (pObject->m_pBaseGeom->m_lControl & BASEGEOM_Dynamic))) {
        pObject->MakeDynamic(bDynamic);
    }
}

// 0x003eaf60: ZHM3LevelControlM03::Easter (2308 bytes)
void ZHM3LevelControlM03::Easter() {
    if (!m_bHitmanInRatRoom) {
        return;
    }
    M33 mObj;
    V3 vObj;
    V3 vOffset;
    M33 mRot;
    for (int32 i = 0; i < m_rtFightRats.Count(); i++) {
        REF RRat = m_rtFightRats.GetRefNr(i);
        if (2 * i + 1 < m_rtFightRatsGloves.Count()) {
            REF RRatGloveLeft = m_rtFightRatsGloves.GetRefNr(2 * i);
            REF RRatGloveRight = m_rtFightRatsGloves.GetRefNr(2 * i + 1);
            ZLNKOBJ *pRat = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(RRat));
            ZGEOM *pRatGloveLeft = ZGEOM::RefToPtr(RRatGloveLeft);
            ZGEOM *pRatGloveRight = ZGEOM::RefToPtr(RRatGloveRight);
            if (pRat && pRatGloveLeft && pRatGloveRight) {
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, LEFT_HAND);
                zmath::vset(vOffset, 0.0f, 0.0f, 3.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(90.0f, mObj[3], mObj[4], mObj[5], mRot);
                mmmul(mObj, mRot);
                pRatGloveLeft->SetRootTM(mObj, vObj);
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, RIGHT_HAND);
                zmath::vset(vOffset, 0.75f, 1.0f, 3.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(90.0f, mObj[3], mObj[4], mObj[5], mRot);
                mmmul(mObj, mRot);
                pRatGloveRight->SetRootTM(mObj, vObj);
            }
        }
    }
    for (int32 i = 0; i < m_rtPokerRats.Count(); i++) {
        REF RRat = m_rtPokerRats.GetRefNr(i);
        if (i < m_rtPokerRatsCards.Count()) {
            REF RRatPokerRatsCard = m_rtPokerRatsCards.GetRefNr(i);
            ZLNKOBJ *pRat = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(RRat));
            ZGEOM *pRatCard = ZGEOM::RefToPtr(RRatPokerRatsCard);
            if (pRat && pRatCard) {
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, RIGHT_HAND);
                zmath::vset(vOffset, 0.0f, 4.5f, -3.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(90.0f, mObj[3], mObj[4], mObj[5], mRot);
                mmmul(mObj, mRot);
                mrotaxis(-90.0f, mObj[6], mObj[7], mObj[8], mRot);
                mmmul(mObj, mRot);
                pRatCard->SetRootTM(mObj, vObj);
            }
        }
    }
    for (int32 i = 0; i < m_rtPokerRats.Count(); i++) {
        REF RRat = m_rtPokerRats.GetRefNr(i);
        if (i < m_rtPokerRatsHats.Count()) {
            REF RRatPokerRatsHat = m_rtPokerRatsHats.GetRefNr(i);
            ZLNKOBJ *pRat = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(RRat));
            ZGEOM *pRatHat = ZGEOM::RefToPtr(RRatPokerRatsHat);
            if (pRat && pRatHat) {
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, HEAD);
                zmath::vset(vOffset, 6.0f, 0.0f, -2.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(-90.0f, mObj[6], mObj[7], mObj[8], mRot);
                mmmul(mObj, mRot);
                mrotaxis(-30.0f, mObj[0], mObj[1], mObj[2], mRot);
                mmmul(mObj, mRot);
                pRatHat->SetRootTM(mObj, vObj);
            }
        }
    }
    for (int32 i = 0; i < m_rtPokerRats.Count(); i++) {
        REF RRat = m_rtPokerRats.GetRefNr(i);
        if (i < m_rtPokerRatsCigars.Count()) {
            REF RPokerRatsCigars = m_rtPokerRatsCigars.GetRefNr(i);
            ZLNKOBJ *pRat = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(RRat));
            ZGEOM *pRatCigar = ZGEOM::RefToPtr(RPokerRatsCigars);
            if (pRat && pRatCigar) {
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, HEAD);
                zmath::vset(vOffset, 5.0f, -3.0f, -1.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(-75.0f, mObj[0], mObj[1], mObj[2], mRot);
                mmmul(mObj, mRot);
                pRatCigar->SetRootTM(mObj, vObj);
            }
        }
    }
    for (int32 i = 0; i < m_rtWaitressRats.Count(); i++) {
        REF RRat = m_rtWaitressRats.GetRefNr(i);
        if (i < m_rtWaitressRatsTrays.Count()) {
            REF RRatWaitress = m_rtWaitressRatsTrays.GetRefNr(i);
            ZLNKOBJ *pRat = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(RRat));
            ZGEOM *pRatWaitress = ZGEOM::RefToPtr(RRatWaitress);
            if (pRat && pRatWaitress) {
                mreset(mObj);
                vreset(vObj);
                pRat->GetBoneMatPos(mObj, vObj, RIGHT_HAND);
                zmath::vset(vOffset, 2.5f, 0.0f, 3.0f);
                vmmul(vOffset, vOffset, mObj);
                vadd(vObj, vObj, vOffset);
                pRat->GetRootMatPos(mObj, vObj);
                mrotaxis(90.0f, mObj[3], mObj[4], mObj[5], mRot);
                mmmul(mObj, mRot);
                pRatWaitress->SetRootTM(mObj, vObj);
            }
        }
    }
}

// 0x003eb864: ZHM3LevelControlM03::BombAddedToHitman (176 bytes)
void ZHM3LevelControlM03::BombAddedToHitman(ZItem *pBomb) {
    if (pBomb) {
        if (m_iBombAddedToHitmanGeomNumber < 2) {
            ZGEOM *pBox = 0;
            if (m_iBombAddedToHitmanGeomNumber == 0) {
                pBox = ZGEOM::RefToPtr(m_rBoxHitmanBomb1);
            } else if (m_iBombAddedToHitmanGeomNumber == 1) {
                pBox = ZGEOM::RefToPtr(m_rBoxHitmanBomb2);
            }
            if (pBox) {
                CCheckInside *pCheckInside = static_cast<CCheckInside *>(pBox->FindEvent("CheckInside"));
                if (pCheckInside) {
                    pCheckInside->m_TrackObj = pBomb->GetRef();
                    m_iBombAddedToHitmanGeomNumber++;
                }
            }
        }
    }
}

// 0x003eb914: MusicCallBackEvent03 (324 bytes)
eEventCallBack MusicCallBackEvent03(ZMusicController &Control, ZMusicController::SPlayListEntry &Entry, int32 lLocation) {
    if (Control.GetCurrentMusic() != eOperaPlayBackLong) {
        if (Control.GetCurrentMusic() != eTosca) {
            return EV_Ok;
        }
    }
    Entry.m_fFadeIn = 1.0f;
    Entry.m_fFadeOut = 1.0f;
    Entry.m_fMixTime = 2.0f;
    Entry.m_lFlags |= ZMusicController::PLF_Mix;
    switch (lLocation) {
    default:
        Entry.m_fVolume = 100.0f;
        Entry.m_fMixTarget = 0.0f;
        break;
    case 2:
        Entry.m_fVolume = 80.0f;
        Entry.m_fMixTarget = 10.0f;
        break;
    case 3:
        Entry.m_fVolume = 70.0f;
        Entry.m_fMixTarget = 20.0f;
        break;
    case 4:
        Entry.m_fVolume = 30.0f;
        Entry.m_fMixTarget = 45.0f;
        break;
    case 5:
        Entry.m_fVolume = 18.0f;
        Entry.m_fMixTarget = 50.0f;
        break;
    case 1:
        Entry.m_fVolume = 100.0f;
        Entry.m_fMixTarget = 0.0f;
        break;
    }
    return EV_Ok;
}

eEventCallBack MusicCallBackEvent03(ZMusicController &Control, ZMusicController::SPlayListEntry &Entry, int32 lLocation);

// 0x003eba58: MusicCallBackLocation03 (92 bytes)
eLocationCallBack MusicCallBackLocation03(ZMusicController &Control, int32 lLocation) {
    MusicCallBackEvent03(Control, Control.m_CurrentMusic, lLocation);
    if (Control.GetCurrentMusic() == eOperaPlayBackLong || Control.GetCurrentMusic() == eTosca) {
        return LC_Ok;
    }
    return LC_NoBackupList;
}

// 0x003ebab4: MusicCallBackStopped03 (328 bytes)
eStoppedCallBack MusicCallBackStopped03(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == eOperaPlayBackLong || lMusicID == eOperaSingerLong) {
        Control.PreventActionMode(false);
        if (ZHM3LevelControlM03::s_Music_AmbassadorKilled) {
            if (!ZHM3LevelControlM03::s_Music_AmbZoneStarted) {
                ZMusicController::SPlayListEntry *pEntry = Control.AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
                if (pEntry) {
                    pEntry->m_lFlags |= ZMusicController::PLF_Bit18;
                }
                ZHM3LevelControlM03::s_Music_AmbZoneStarted = true;
            }
        } else if (ZHM3LevelControlM03::s_Music_OperaSingerKilled) {
            if (!ZHM3LevelControlM03::s_Music_ApocalypseStarted) {
                Control.AddToPlayList(ZMC_EVENT, eApocalypse, 0, 0.0f, 2.0f, 0.0f);
                ZHM3LevelControlM03::s_Music_ApocalypseStarted = true;
            }
        }
    } else if (lMusicID == eTosca) {
        if (ZHM3LevelControlM03::s_Music_OperaSingerKilled) {
            if (!ZHM3LevelControlM03::s_Music_ApocalypseStarted) {
                Control.AddToPlayList(ZMC_EVENT, eApocalypse, 0, 0.0f, 2.0f, 0.0f);
                ZHM3LevelControlM03::s_Music_ApocalypseStarted = true;
            }
        }
    }
    return MU_Ok;
}

// 0x003ebbfc: __static_initialization_and_destruction_0 (776 bytes)

// 0x003ebf04: global constructors keyed to ZHM3LevelControlM03::m_msgActivate (28 bytes)

// 0x003ebf20: global destructors keyed to ZHM3LevelControlM03::m_msgActivate (28 bytes)

// 0x004770dc: ZHM3LevelControlM03::~ZHM3LevelControlM03 (220 bytes)
ZHM3LevelControlM03::~ZHM3LevelControlM03() {}

// 0x004771b8: ZHM3LevelControlM03::~ZHM3LevelControlM03 (236 bytes)

// 0x004772a4: ZHM3LevelControlM03::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM03::GetProperties() const {
    return Info;
}

// 0x004772b0: ZFactoryProducer<ZHM3LevelControlM03>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM03>::Create(ZROUTCLASSINFO &);
