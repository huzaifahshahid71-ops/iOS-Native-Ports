#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/levelcontrol/levelcontrolm06.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/sysinterface.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/gui/osd.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/background/humanflow.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/boids/clients/human.h"
#include "common/basic/zvector3.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zitem.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

static const ZMSG ZMSG_M06_BriefcasePickedUp = 0x8d3;

ZMessageResolver ZHM3LevelControlM06::m_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM06::m_msgNotifyStopped("MSG_SOUNDNOTIFYSTOPPED");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM06_ClassInfo("ZBoxPrimitive_LevelControlM06", sizeof(ZHM3LevelControlM06), 0, "LevelControlM06", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM06> ZHM3LevelControlM06_Producer("ZBoxPrimitive_LevelControlM06", ZBoxPrimitive_LevelControlM06_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM06> ZHM3LevelControlM06_Producer2("LevelControlM06", ZBoxPrimitive_LevelControlM06_ClassInfo);

using namespace Audio::Definitions::Project::Music;

static bool g_MusicControllerM06__Event__ChangedClothes__Rock = false;
static bool g_MusicControllerM06__Event__ChangedClothes__Salsa = false;
static bool g_MusicControllerM06__Event__ChangedClothes__Blues = false;
static bool g_MusicControllerM06__Event__ChangedClothes__Chicken = false;
static int g_MusicControllerM06__Event__TargetsCompleted = 0;

template <> ZMardiGrassFloat *ref_cast<ZMardiGrassFloat>(REF ref);
template <> ZGEOM *ref_cast<ZGEOM>(REF ref);
template <> ZHM3Actor *ref_cast<ZHM3Actor>(REF ref);
template <> ZROOM *ref_cast<ZROOM>(REF ref);

// 0x003f275c: ZHM3LevelControlM06::ZHM3LevelControlM06 (148 bytes)
ZHM3LevelControlM06::ZHM3LevelControlM06()
    : m_bSniperRifleInCurrentRoom(false), m_bTargetInSight(false), m_bAssassinInMeeting(false), m_rBarfingGuy(0), m_lPuke(1, 0), m_pLeader(0), m_pRaymond(0), m_pAngelina(0), m_pRaymondRifle(0), m_ttLastMoveTime(0), m_bFloatsMoving(false), m_rClubMusic(0), m_rRaymondInWalkie(0), m_lPosEnum(0), m_lClubMusicId(0), m_pOldHitmanRoom(0) {}

// 0x003f27f0: ZHM3LevelControlM06::Init (156 bytes)
void ZHM3LevelControlM06::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M06");
    }
    m_ttLastMoveTime = g_pSysInterface->FrameTime;
    m_bDancing = false;
}

// 0x003f288c: ZHM3LevelControlM06::PostInit2 (384 bytes)
void ZHM3LevelControlM06::PostInit2() {
    ZHM3LevelControl::PostInit2();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->SetMaxGraphReflections(1);
    }
    m_pAnimBlues = GetHM3GameData()->GetHitman()->GetAnimHeaderFromHandleName("/_Special/Dance_B");
    m_pAnimRock = GetHM3GameData()->GetHitman()->GetAnimHeaderFromHandleName("/_Special/Dance_R");
    m_pAnimSalsa = GetHM3GameData()->GetHitman()->GetAnimHeaderFromHandleName("/_Special/Dance_S");
    m_rtFloatActors.Count();
    m_rtFloatActorsPos.Count();
    if (m_rtFloatActors.Count() < 6) {
        m_rtFloatActors.Count();
    }
    for (int i = 0; i < 5; i++) {
        m_apFloatActors[i] = ref_cast<ZHM3Actor>(m_rtFloatActors.GetRefNr(i));
        m_apFloatActorsPos[i] = ref_cast<ZGEOM>(m_rtFloatActorsPos.GetRefNr(i));
    }
    m_pFloat = ref_cast<ZMardiGrassFloat>(m_rFloatPolitician);
    ZMardiGrassFloat::m_bMoveEnabled = m_bFloatsMoving;
    m_pRaymondRifle = ref_cast<ZGEOM>(m_rRaymondRifle);
    m_pLeader = ref_cast<ZGEOM>(m_rLeader);
    m_pRaymond = ref_cast<ZGEOM>(m_rRaymond);
    m_pAngelina = ref_cast<ZGEOM>(m_rAngelina);
}

// 0x003f2a0c: ZHM3LevelControlM06::End (20 bytes)
void ZHM3LevelControlM06::End() {
    ZHM3LevelControl::End();
}

enum {
    ZMSG_M06_SendActivateRecursive = 0x8d2,
    ZMSG_M06_PlayWalkieSpeech = 0x8d4,
    ZMSG_M06_WalkieSpeechRef = 0x8d5,
    ZMSG_M06_EnableFloatsMove = 0x8d7,
    ZMSG_M06_DisableFloatsMove = 0x8d8,
    ZMSG_M06_SetupClubMusic = 0x8d9,
    ZMSG_M06_AssassinInMeeting = 0x8da
};

struct _zmsg_m06_sendactivaterecursive {
    REF robject;
};
typedef _zmsg_m06_sendactivaterecursive zmsg_m06_sendactivaterecursive;

struct _zmsg_m06_walkiespeechref {
    REF raudiosourceref;
};
typedef _zmsg_m06_walkiespeechref zmsg_m06_walkiespeechref;

struct _zmsg_m06_assassininmeeting {
    unsigned char binmeeting;
};
typedef _zmsg_m06_assassininmeeting zmsg_m06_assassininmeeting;

// 0x003f2a20: ZHM3LevelControlM06::Command (548 bytes)
int32 ZHM3LevelControlM06::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_M06_PlayWalkieSpeech) {
        zmsg_m06_walkiespeechref data;
        zmsg_m06_playwalkiespeech *pSpeech = static_cast<zmsg_m06_playwalkiespeech *>(pData);
        data.raudiosourceref = PlayWalkieSpeech(pSpeech->rcharacter, pSpeech->rcharacterwalkie, pSpeech->slocaleid, pSpeech->rwalkielist);
        m_pBaseGeom->SendCommand(pSpeech->rcharacter, ZMSG_M06_WalkieSpeechRef, &data);
    } else if (Msg == ZMSG_M06_SetupClubMusic) {
        zmsg_m06_raymondpos *pRaymondPos = static_cast<zmsg_m06_raymondpos *>(pData);
        m_rRaymond = pRaymondPos->rraymond;
        SetupClubMusic(pRaymondPos->lposenum);
    } else if (Msg == ZMSG_M06_SendActivateRecursive) {
        zmsg_m06_sendactivaterecursive *pActivate = static_cast<zmsg_m06_sendactivaterecursive *>(pData);
        m_pBaseGeom->SendCommandRecursive(pActivate->robject, m_msgActivate, 0);
    } else if (Msg == m_msgNotifyStopped) {
        SSndMsg *pStopped = static_cast<SSndMsg *>(pData);
        if (pStopped->rObject != m_rRaymondInWalkie) {
            return 0;
        }
        if (&m_rtRadioMusicSources) {
            RefRun RRun;
            (&m_rtRadioMusicSources)->RunInitNxtRef(&RRun);
            SREF rSource = (&m_rtRadioMusicSources)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                if (rSource != m_rClubMusic) {
                    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                    if (pSource) {
                        delete pSource;
                    }
                }
                rSource = (&m_rtRadioMusicSources)->RunNxtRef(&RRun);
            }
        }
        m_rtRadioMusicSources.Clear();
        m_rRaymondInWalkie = 0;
    } else if (Msg == ZMSG_M06_EnableFloatsMove) {
        m_bFloatsMoving = true;
        ZMardiGrassFloat::SetMoveEnabled(true);
    } else if (Msg == ZMSG_M06_DisableFloatsMove) {
        m_bFloatsMoving = false;
        ZMardiGrassFloat::SetMoveEnabled(false);
    } else if (Msg == ZMSG_M06_AssassinInMeeting) {
        zmsg_m06_assassininmeeting *pMeeting = static_cast<zmsg_m06_assassininmeeting *>(pData);
        m_bAssassinInMeeting = pMeeting->binmeeting != 0;
        if (m_bAssassinInMeeting && MusicControl().GetCurrentLocationId() == 5) {
            MusicControl().AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 1.0f, 3.0f, 0.0f);
        }
    }
    return 0;
}

// 0x003f2c44: ZHM3LevelControlM06::OnHitmanChangeClothes (440 bytes)
void ZHM3LevelControlM06::OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom) {
    ZHM3LevelControl::OnHitmanChangeClothes(pClothes, pSourceGeom);
    if (!pClothes) {
        return;
    }
    const char *pName = BaseGeomName(pClothes->m_pBaseGeom);
    if (!g_MusicControllerM06__Event__ChangedClothes__Rock) {
        if (stristr(pName, "waiter")) {
            g_MusicControllerM06__Event__ChangedClothes__Rock = true;
            GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
        }
    }
    if (!g_MusicControllerM06__Event__ChangedClothes__Salsa) {
        if (stristr(pName, "waiter")) {
            g_MusicControllerM06__Event__ChangedClothes__Salsa = true;
            GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort2, 0, 0.0f, 2.0f, 0.0f);
        }
    }
    if (!g_MusicControllerM06__Event__ChangedClothes__Blues) {
        if (stristr(pName, "waiter")) {
            g_MusicControllerM06__Event__ChangedClothes__Blues = true;
            GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
        }
    }
    if (!g_MusicControllerM06__Event__ChangedClothes__Chicken) {
        if (stristr(pName, "assassin")) {
            g_MusicControllerM06__Event__ChangedClothes__Chicken = true;
            GetMusicController()->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
        }
    }
}

// 0x003f2dfc: ZHM3LevelControlM06::HitmanPickupItem (408 bytes)
void ZHM3LevelControlM06::HitmanPickupItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Briefcase")) {
        m_pBaseGeom->SendCommand(ZMSG_M06_BriefcasePickedUp, 0, static_cast<ZGEOM *>(0));
        CompleteObjective(6);
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Walkie")) {
        ZHM3GameData *pGameData = GetHM3GameData();
        if (pGameData->GetLevelLinking()->GetDifficulty() > 0 && pGameData->GetIngameMap()) {
            ZOSD *pOSD = pGameData->GetOSD();
            if (pOSD) {
                pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText("M06/Info", "Info_TargetsPositions"), true);
            }
            ZHM3Actor *pRaymond = ref_cast<ZHM3Actor>(m_rRaymond);
            ZHM3Actor *pAngelina = ref_cast<ZHM3Actor>(m_rAngelina);
            pRaymond->InitMapIcon(false);
            if (pRaymond->IsDead()) {
                ChangeToDeadIcon(pRaymond);
            }
            pAngelina->InitMapIcon(false);
            if (pAngelina->IsDead()) {
                ChangeToDeadIcon(pAngelina);
            }
        }
    }
}

// 0x003f2f94: ZHM3LevelControlM06::CompleteObjective (192 bytes)
void ZHM3LevelControlM06::CompleteObjective(int32 iObjective) {
    ZHM3LevelControl::CompleteObjective(iObjective, true);
    switch (g_MusicControllerM06__Event__TargetsCompleted) {
    case 0:
        if (m_pMusicController->TimesPlayed(eHunter) == 0) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunterIntro, 0, 0.0f, 2.0f, 0.0f);
        } else {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
        }
        break;
    case 1:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eSuspenseFast, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 2:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
        break;
    }
    g_MusicControllerM06__Event__TargetsCompleted++;
}

// 0x003f3054: ZHM3LevelControlM06::HitmanDropItem (96 bytes)
void ZHM3LevelControlM06::HitmanDropItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Briefcase")) {
        UnCompleteObjective(6);
    }
}

// 0x003f30b4: ZHM3LevelControlM06::GetClubMusic (116 bytes)
int32 ZHM3LevelControlM06::GetClubMusic(bool bRadio) {
    int32 lMusic = 0;
    switch (m_lPosEnum) {
    case 1:
        lMusic = bRadio ? 38 : 26;
        break;
    case 2:
        lMusic = bRadio ? 39 : 27;
        break;
    case 3:
        lMusic = bRadio ? 37 : 25;
        break;
    }
    if (!bRadio) {
        m_lClubMusicId = lMusic;
    }
    return m_Music.GetSoundFromEnumIndex(lMusic);
}

// 0x003f3128: ZHM3LevelControlM06::SetupClubMusic (204 bytes)
void ZHM3LevelControlM06::SetupClubMusic(int32 lPosEnum) {
    float fAttenuation = 0.0f;
    m_lPosEnum = lPosEnum;
    m_rClubMusic = g_pEngineData->m_pRoot->AddSound2d(GetClubMusic(false));
    m_pMusicController->m_rAlienSource = m_rClubMusic;
    m_pMusicController->m_lAlienResourceEnum = static_cast<EType>(m_lClubMusicId);
    REFTAB32 rTab;
    rTab.Add(m_rClubMusic);
    g_pSysInterface->m_pSoundDll->GroupSources(rTab);
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_rClubMusic);
    if (pSource) {
        pSource->SetLooping(true);
        pSource->SetVolumeAttenuation(fAttenuation, 0);
    }
}

// 0x003f31f4: ZHM3LevelControlM06::PlayWalkieSpeech (924 bytes)
SREF ZHM3LevelControlM06::PlayWalkieSpeech(REF rCharacter, REF rCharacterWalkie, char *sLocaleId, REF rWalkieList) {
    if (!g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    ZLIST *pZList = static_cast<ZLIST *>(ZGEOM::RefToPtr(rWalkieList));
    if (!pZList) {
        return 0;
    }
    ZLNKWHANDS *pCharacter = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rCharacter));
    if (!pCharacter) {
        return 0;
    }
    REFTAB32 rSources;
    REF rWalkie;
    SREF rOrigSource = 0;
    char szRadioVersion[256];
    strcpy(szRadioVersion, sLocaleId);
    strcat(szRadioVersion, "R");
    Resource Res;
    int32 lResOrig;
    int32 lResRadio;
    uint32 lRadioMusicResource;
    bool bPlayRadioMusic;
    g_pEngineData->m_pLocaleResources->GetResource(sLocaleId, &Res);
    lResOrig = Res.GetSoundResourceId();
    g_pEngineData->m_pLocaleResources->GetResource(szRadioVersion, &Res);
    lResRadio = Res.GetSoundResourceId();
    lRadioMusicResource = GetClubMusic(true);
    bPlayRadioMusic = m_pMusicController->m_lMode != ZMC_ACTION;
    RefRun RRun;
    if (pZList->m_pZList) {
        pZList->m_pZList->RunInitNxtRef(&RRun);
        rWalkie = pZList->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            SREF rCurrentSource = 0;
            SREF rCurrentMusicSource = 0;
            if (rCharacterWalkie == rWalkie) {
                rOrigSource = pCharacter->PlaySpeechResource(lResOrig, 0);
                rCurrentSource = rOrigSource;
                if (rCharacter == m_rRaymond) {
                    m_rRaymondInWalkie = rOrigSource;
                    ZSoundObject *pRaymond = g_pEngineData->SRefToPtr(rOrigSource);
                    if (pRaymond) {
                        pRaymond->AddNotifyTarget(m_pBaseGeom->GetRef());
                    }
                }
            } else {
                ZItem *pWalkie = static_cast<ZItem *>(ZGEOM::RefToPtr(rWalkie));
                ZGEOM *pOwner = pWalkie->GetItemOwner();
                if (pOwner) {
                    V3 vPos;
                    v3copy(vPos, pOwner->BaseGeom()->Pos());
                    vPos[1] += 90.0f;
                    rCurrentSource = pOwner->BaseGeom()->ParentGroup()->AddSound3d(pOwner->BaseGeom()->m_mMat, vPos, lResRadio, 0, 0, 0);
                    if (rCharacter == m_rRaymond && bPlayRadioMusic) {
                        rCurrentMusicSource = pOwner->BaseGeom()->ParentGroup()->AddSound3d(pOwner->BaseGeom()->m_mMat, vPos, lRadioMusicResource, 0, 0, 0);
                    }
                } else {
                    ZROOM *pRoom = pWalkie->BaseGeom()->GetOwnerRoom();
                    rCurrentSource = pRoom->AddSound3d(pWalkie->BaseGeom()->m_mMat, pWalkie->BaseGeom()->m_vPos, lResRadio, 0, 0, 0);
                    if (rCharacter == m_rRaymond && bPlayRadioMusic) {
                        rCurrentMusicSource = pRoom->AddSound3d(pWalkie->BaseGeom()->m_mMat, pWalkie->BaseGeom()->m_vPos, lRadioMusicResource, 0, 0, 0);
                    }
                }
            }
            if (rCurrentSource) {
                rSources.Add(rCurrentSource);
            }
            if (rCurrentMusicSource) {
                m_rtRadioMusicSources.Add(rCurrentMusicSource);
            }
            rWalkie = pZList->m_pZList->RunNxtRef(&RRun);
        }
    }
    g_pSysInterface->m_pSoundDll->GroupSources(rSources);
    if (rCharacter == m_rRaymond) {
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_rClubMusic);
        if (pSource) {
            g_pSysInterface->m_pSoundDll->FreeRefChain(pSource->m_lChainIdxGroup);
            m_rtRadioMusicSources.Add(m_rClubMusic);
            g_pSysInterface->m_pSoundDll->GroupSources(m_rtRadioMusicSources);
        }
    }
    return rOrigSource;
}

// 0x003f3590: ZHM3LevelControlM06::MusicInit (144 bytes)
void ZHM3LevelControlM06::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->LocationCallback = MusicCallBackLocation06;
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction1, 0, 1.5f, 3.0f, 0.0f);
    g_MusicControllerM06__Event__ChangedClothes__Rock = false;
    g_MusicControllerM06__Event__ChangedClothes__Salsa = false;
    g_MusicControllerM06__Event__ChangedClothes__Blues = false;
    g_MusicControllerM06__Event__ChangedClothes__Chicken = false;
    g_MusicControllerM06__Event__TargetsCompleted = 0;
}

// 0x003f3620: MusicCallBackLocation06 (700 bytes)
eLocationCallBack MusicCallBackLocation06(ZMusicController &Control, int32 lLocation) {
    eLocationCallBack state;
    if (static_cast<uint32>(lLocation) >= 4 && Control.GeneralLocationMusicHandler(state)) {
        return state;
    }
    Control.PreventActionMode(false);
    if (lLocation == 0) {
        if (Control.m_lMode == ZMC_LOCATION) {
            Control.SetFadeOut(6.0f);
        } else {
            Control.ClearPlayList(ZMC_LOCATION);
        }
        return LC_Ok;
    }
    ZMusicController::SPlayListEntry *pEntry = 0;
    ZHM3LevelControlM06 *pLevelControl = static_cast<ZHM3LevelControlM06 *>(GetHM3GameData()->GetLevelControl());
    switch (lLocation) {
    case 0:
        Control.SetFadeOut(6.0f);
        break;
    case 1:
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eM06PartyBlues, 0, 1.0f, 3.0f, 0.0f);
        pEntry->m_lFlags |= ZMusicController::PLF_GroupSources | ZMusicController::PLF_Loop;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 6.0f;
        Control.SetFadeOut(0.2f);
        break;
    case 2:
        Control.PreventActionMode(true);
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eM06PartyRock, 0, 1.0f, 3.0f, 0.0f);
        pEntry->m_lFlags |= ZMusicController::PLF_GroupSources | ZMusicController::PLF_Loop;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 6.0f;
        Control.SetFadeOut(0.2f);
        break;
    case 3:
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eM06PartySalsa, 0, 1.0f, 3.0f, 0.0f);
        pEntry->m_lFlags |= ZMusicController::PLF_GroupSources | ZMusicController::PLF_Loop;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 6.0f;
        Control.SetFadeOut(0.2f);
        break;
    case 4:
        Control.AddToPlayList(ZMC_LOCATION, eElevator_EQ, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 5:
        if (pLevelControl->m_bAssassinInMeeting) {
            Control.AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 1.0f, 3.0f, 0.0f);
        }
        break;
    case 6:
        if (Control.GetCurrentMusic() != eHunter) {
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            if (stristr(BaseGeomName(pHitman->m_pCurrentSuit->m_pBaseGeom), "red") && pHitman->IsCarryingSuitcase(false)) {
                Control.AddToPlayList(ZMC_LOCATION, eScaryNoIntro, 0, 1.0f, 3.0f, 0.0f);
            }
        }
        break;
    }
    if (pEntry && pEntry->m_eMusic == Control.m_lAlienResourceEnum) {
        pEntry->m_lFlags = (pEntry->m_lFlags | ZMusicController::PLF_KeepSource | ZMusicController::PLF_AlienSource) & ~ZMusicController::PLF_GroupSources;
    }
    return LC_Ok;
}

// 0x003f38dc: ZHM3LevelControlM06::SetEmitterPosDir (388 bytes)
void ZHM3LevelControlM06::SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId) {
    if (!rActor) {
        return;
    }
    if (!rEffect) {
        return;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    ZGEOM *pEffect = ZGEOM::RefToPtr(rEffect);
    if (!pActor) {
        return;
    }
    if (!pEffect) {
        return;
    }
    M33 m;
    V3 v;
    V3 offset;
    M33 rotation;
    mreset(m);
    vreset(v);
    pActor->GetBoneMatPos(m, v, lBoneId);
    if (lBoneId == HEAD) {
        zmath::vset(offset, 13.0f, 0.0f, 1.0f);
    } else {
        vreset(offset);
    }
    vmmul(offset, offset, m);
    vadd(v, offset);
    pActor->GetRootMatPos(m, v);
    mrotaxis(90.0f, m[3], m[4], m[5], rotation);
    mmmul(m, rotation);
    pEffect->SetRootTM(m, v);
}

// 0x003f3a60: ZHM3LevelControlM06::FrameUpdate (456 bytes)
void ZHM3LevelControlM06::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    for (int32 i = 0; i < 5; i++) {
        V3 p;
        M33 m;
        vreset(p);
        mreset(m);
        m_apFloatActorsPos[i]->GetRootMatPos(m, p);
        m_apFloatActors[i]->SetActorRootTM(m, p);
        ZVector3f &tracker = m_apFloatActors[i]->m_pkBoid->m_Tracker;
        tracker = ZVector3f(p[0], p[1], p[2]);
    }
    ZHM3Actor *pBarfingGuy = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rBarfingGuy));
    if (pBarfingGuy && pBarfingGuy->GetActorState() != ZActor::ACTORSTATE_DEAD) {
        if (&m_lPuke) {
            RefRun run;
            (&m_lPuke)->RunInitNxtRef(&run);
            REF pukeRef = (&m_lPuke)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (pukeRef) {
                    SetEmitterPosDir(m_rBarfingGuy, pukeRef, 7);
                }
                pukeRef = (&m_lPuke)->RunNxtRef(&run);
            }
        }
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if ((pHitman->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) == 0 && pHitman->CurrentLnkActionId() == 0) {
        return;
    }
    m_ttLastMoveTime = g_pSysInterface->FrameTime;
    if (!m_bDancing) {
        return;
    }
    pHitman->StopAllAnims(true);
    m_bDancing = false;
}

// 0x003f3c28: ZHM3LevelControlM06::TimeUpdate (684 bytes)
void ZHM3LevelControlM06::TimeUpdate() {
    ZROOM *pHitmanCurrentRoom = GetHM3GameData()->GetHitman()->m_pCurrentRoom;
    if (pHitmanCurrentRoom != m_pOldHitmanRoom) {
        m_pOldHitmanRoom = pHitmanCurrentRoom;
        bool bRifleInRoom = m_pOldHitmanRoom == m_pRaymondRifle->m_pBaseGeom->GetOwnerRoom();
        if (m_bSniperRifleInCurrentRoom != bRifleInRoom) {
            m_bSniperRifleInCurrentRoom = bRifleInRoom;
        }
    }
    bool bTargetInSight = (m_pLeader->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)
        || (m_pRaymond->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)
        || (m_pAngelina->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList);
    if (m_bTargetInSight != bTargetInSight) {
        ZHM3CameraEventCameraClass *pEventCamera = GetHM3GameData()->GetEventCamera();
        if (pEventCamera && !pEventCamera->IsEventCameraRunning()) {
            m_bTargetInSight = bTargetInSight;
            if (m_pMusicController->m_lCurrentLocationId == 7) {
                m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbientBeats, 0, 1.0f, 3.0f, 0.0f);
            } else if (GetHM3GameData()->GetHitman()->IsCarryingSuitcase(true)
                || m_bSniperRifleInCurrentRoom) {
                m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbientBeats, 0, 1.0f, 3.0f, 0.0f);
            }
        }
    }
    if (30.0f < g_pSysInterface->FrameTime - m_ttLastMoveTime && !m_bDancing
        && GetHM3GameData()->GetTension() < 10.0f) {
        m_ttLastMoveTime = g_pSysInterface->FrameTime;
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman->GetRHandItem()) {
            return;
        }
        if (pHitman->GetLHandItem()) {
            return;
        }
        if (ref_cast<ZROOM>(m_rBluesRoom) == pHitmanCurrentRoom) {
            pHitman->ActivateAnim(m_pAnimBlues, ANIMCON_StopMatching | ANIMCON_Loop);
            m_bDancing = true;
        } else if (ref_cast<ZROOM>(m_rRockRoom) == pHitmanCurrentRoom) {
            pHitman->ActivateAnim(m_pAnimRock, ANIMCON_StopMatching | ANIMCON_Loop);
            m_bDancing = true;
        } else if (ref_cast<ZROOM>(m_rRockRoom2) == pHitmanCurrentRoom) {
            pHitman->ActivateAnim(m_pAnimRock, ANIMCON_StopMatching | ANIMCON_Loop);
            m_bDancing = true;
        } else if (ref_cast<ZROOM>(m_rSalsaRoom) == pHitmanCurrentRoom) {
            pHitman->ActivateAnim(m_pAnimSalsa, ANIMCON_StopMatching | ANIMCON_Loop);
            m_bDancing = true;
        }
    }
}

// 0x003f3ed4: __static_initialization_and_destruction_0 (776 bytes)

// 0x003f41dc: global constructors keyed to ZHM3LevelControlM06::m_msgActivate (28 bytes)

// 0x003f41f8: global destructors keyed to ZHM3LevelControlM06::m_msgActivate (28 bytes)

template <> ZROOM *geom_cast<ZROOM>(ZGEOM *pObj);
template <> ZMardiGrassFloat *geom_cast<ZMardiGrassFloat>(ZGEOM *pObj);

// 0x0047770c: ref_cast<ZMardiGrassFloat> (32 bytes)
template <> ZMardiGrassFloat *ref_cast<ZMardiGrassFloat>(REF ref) {
    return geom_cast<ZMardiGrassFloat>(ZGEOM::RefToPtr(ref));
}

// 0x0047772c: ref_cast<ZROOM> (32 bytes)
template <> ZROOM *ref_cast<ZROOM>(REF ref) {
    return geom_cast<ZROOM>(ZGEOM::RefToPtr(ref));
}

// 0x0047774c: geom_cast<ZMardiGrassFloat> (88 bytes)
template <> ZMardiGrassFloat *geom_cast<ZMardiGrassFloat>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZMardiGrassFloat>(pObj))
        return static_cast<ZMardiGrassFloat *>(pObj);
    return 0;
}

// 0x004777a4: geom_cast<ZROOM> (88 bytes)
template <> ZROOM *geom_cast<ZROOM>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZROOM>(pObj))
        return static_cast<ZROOM *>(pObj);
    return 0;
}

// 0x004777fc: ZHM3LevelControlM06::~ZHM3LevelControlM06 (188 bytes)
ZHM3LevelControlM06::~ZHM3LevelControlM06() {}

// 0x00477984: ZHM3LevelControlM06::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM06::GetProperties() const {
    return Info;
}

// 0x00477990: ZFactoryProducer<ZHM3LevelControlM06>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM06>::Create(ZROUTCLASSINFO &);
