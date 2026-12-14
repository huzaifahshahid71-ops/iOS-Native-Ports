#include "hitman3/levelcontrol/levelcontrolm09.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/background/hm3hmas.h"
#include "hitman3/background/clothbundle.h"
#include "engine/geomsextend/waterbox.h"
#include "hitman3/levelcontrol/musiccontroller.h"
using namespace Audio::Definitions::Project::Music;
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/gui/osd.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZBoxPrimitive_LevelControlM09_ClassInfo("ZBoxPrimitive_LevelControlM09", sizeof(ZHM3LevelControlM09), 0, "LevelControlM09", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM09> ZHM3LevelControlM09_Producer("ZBoxPrimitive_LevelControlM09", ZBoxPrimitive_LevelControlM09_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM09> ZHM3LevelControlM09_Producer2("LevelControlM09", ZBoxPrimitive_LevelControlM09_ClassInfo);
ZMessageResolver ZHM3LevelControlM09::s_msgWeddingbellActivated("WeddingbellActivated");
ZMessageResolver ZHM3LevelControlM09::s_msgWeddingbellDeactivated("WeddingbellDeactivated");
ZMessageResolver ZHM3LevelControlM09::s_msgFatness("Fatness");

static bool g_MusicControllerM09__Event__ChangedClothes__Priest = false;
static bool g_MusicControllerM09__Event__ChangedClothes__Guests = false;
static bool g_MusicControllerM09__Event__WeddingBell = false;
static bool g_MusicControllerM09__Event__PlacedBomb = false;
static bool g_MusicControllerM09__Event__PickupInvitation = false;

enum {
    ZMSG_RemoveWaterBoxGeom = 0x811,
    ZMSG_NeedKeyToEscape = 0x8e2,
    ZMSG_GroomOnBandstand = 0x8e5,
    ZMSG_GroomOffBandstand = 0x8e6,
    ZMSG_AllowHitmanDance = 0x8e9,
    ZMSG_ForbidHitmanDance = 0x8ea,
    ZMSG_HitmanWantsToDance = 0x8ec,
    ZMSG_StopDancing = 0x8ed,
    ZMSG_ExitHMBoat = 0x8e0,
    ZMSG_M09HitmanWantsToDance = 0x8eb
};

struct _zmsg_dinnerisserved {
    REF target;
};
typedef _zmsg_dinnerisserved zmsg_dinnerisserved;

struct _zmsg_removewaterboxgeom {
    REF geom;
};
typedef _zmsg_removewaterboxgeom zmsg_removewaterboxgeom;

// 0x003f64e0: ZHM3LevelControlM09::ZHM3LevelControlM09 (100 bytes)
ZHM3LevelControlM09::ZHM3LevelControlM09()
    : m_rtAlligators(3, 0), m_fWaterBoxSendTime(0.0f), m_rtNoobs(1, 0), m_bBoatArriveDone(false), m_rtFemaleDancers(1, 0) {}

// 0x003f6544: ZHM3LevelControlM09::Init (180 bytes)
void ZHM3LevelControlM09::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M09");
    }
    m_bIsGroomOnBandstand = false;
    m_bNoobsDone = false;
    m_bCanHitmanDance = false;
    m_bDancing = false;
    m_fDanceWaitTimer = 0.0f;
    m_rDancePartner = 0;
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(2);
    }
}

// 0x003f65f8: ZHM3LevelControlM09::PostInit2 (64 bytes)
void ZHM3LevelControlM09::PostInit2() {
    ZHM3LevelControl::PostInit2();
    m_pAnimSquareDance = GetHM3GameData()->GetHitman()->GetAnimHeaderFromHandleName("/_Special/SquareDance");
}

// 0x003f6638: ZHM3LevelControlM09::Command (792 bytes)
int32 ZHM3LevelControlM09::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgWeddingbellActivated) {
        if (!g_MusicControllerM09__Event__WeddingBell) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eChoir5, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM09__Event__WeddingBell = true;
        }
    } else if (Msg == s_msgWeddingbellDeactivated) {
        return 0;
    } else if (Msg == ZMSG_GroomOnBandstand) {
        m_bIsGroomOnBandstand = true;
        return 0;
    } else if (Msg == ZMSG_GroomOffBandstand) {
        m_bIsGroomOnBandstand = false;
        return 0;
    } else if (Msg == ZMSG_RemoveWaterBoxGeom) {
        ZWaterBox *pWaterBox = static_cast<ZWaterBox *>(ZGEOM::RefToPtr(m_rWaterBox));
        if (!pWaterBox) {
            return 0;
        }
        zmsg_removewaterboxgeom *pMsg = static_cast<zmsg_removewaterboxgeom *>(pData);
        REF rGeom = pMsg->geom;
        if (!rGeom) {
            return 0;
        }
        pWaterBox->Remove(rGeom);
        return 0;
    } else if (Msg == ZMSG_NeedKeyToEscape) {
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info", "NeedKeyToEscape"), true);
        }
        return 0;
    } else if (Msg == s_msgFatness && !m_bNoobsDone) {
        m_bNoobsDone = true;
        if (&m_rtNoobs) {
            RefRun run;
            (&m_rtNoobs)->RunInitNxtRef(&run);
            for (REF rNoob = (&m_rtNoobs)->RunNxtRef(&run); run._RunPtr; rNoob = (&m_rtNoobs)->RunNxtRef(&run)) {
                ZHM3Actor *pNoob = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rNoob));
                if (pNoob) {
                    pNoob->OnChangeNude();
                    pNoob->SendCommand(ZMSG_ExitHMBoat, 0, static_cast<ZGEOM *>(0));
                }
            }
        }
    } else if (Msg == ZMSG_AllowHitmanDance) {
        m_bCanHitmanDance = true;
        return 0;
    } else if (Msg == ZMSG_ForbidHitmanDance) {
        m_bCanHitmanDance = false;
        return 0;
    } else if (Msg == ZMSG_HitmanWantsToDance) {
        if (m_fDanceWaitTimer == 999.0f) {
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            if (pHitman->GetRHandItem()) {
                return 0;
            }
            if (pHitman->GetLHandItem()) {
                return 0;
            }
            GetHM3GameData()->GetHitman()->StopAllAnims(true);
            pHitman->ActivateAnim(m_pAnimSquareDance, ANIMCON_StopMatching | ANIMCON_Loop);
            m_bDancing = true;
        } else if (m_rDancePartner) {
            ZGEOM::RefToPtr(m_rDancePartner)->SendCommand(ZMSG_StopDancing, 0, static_cast<ZGEOM *>(0));
        }
        return 0;
    } else if (Msg == ZMSG_StopDancing) {
        m_fDanceWaitTimer = 0.0f;
        if (m_bDancing) {
            m_bDancing = false;
            GetHM3GameData()->GetHitman()->StopAllAnims(true);
        }
        return 0;
    }
    return 0;
}

// 0x003f6950: ZHM3LevelControlM09::MusicInit (184 bytes)
void ZHM3LevelControlM09::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction5, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation09;
    m_pMusicController->StoppedCallback = MusicCallBackStopped09;
    m_pMusicController->EventCallback = MusicCallBackEvent09;
    m_pMusicController->ActionCallback = MusicCallBackAction09;
    g_MusicControllerM09__Event__ChangedClothes__Priest = false;
    g_MusicControllerM09__Event__ChangedClothes__Guests = false;
    g_MusicControllerM09__Event__WeddingBell = false;
    g_MusicControllerM09__Event__PlacedBomb = false;
    g_MusicControllerM09__Event__PickupInvitation = false;
}

// 0x003f6a08: ZHM3LevelControlM09::HitmanUseItem (20 bytes)
void ZHM3LevelControlM09::HitmanUseItem(ZItem *pItem) {
    ZHM3LevelControl::HitmanUseItem(pItem);
}

// 0x003f6a1c: ZHM3LevelControlM09::HitmanPickupItem (156 bytes)
void ZHM3LevelControlM09::HitmanPickupItem(ZItem *pItem) {
    ZHM3LevelControl::HitmanPickupItem(pItem);
    if (!g_MusicControllerM09__Event__PickupInvitation) {
        if (stristr(BaseGeomName(pItem->m_pBaseGeom), "invitation")) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunterIntro, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM09__Event__PickupInvitation = true;
        }
    }
}

// 0x003f6ab8: ZHM3LevelControlM09::OnHitmanBreakUtilBox (116 bytes)
void ZHM3LevelControlM09::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    if (pObject->GetRef() == m_rFuseBox01) {
        ZGEOM *pGuard = ZGEOM::RefToPtr(m_rFuseBoxGuard01);
        REF rObject = pObject->GetRef();
        pGuard->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
    }
}

// 0x003f6b2c: ZHM3LevelControlM09::OnHitmanChangeClothes (348 bytes)
void ZHM3LevelControlM09::OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom) {
    ZHM3LevelControl::OnHitmanChangeClothes(pClothes, pSourceGeom);
    if (GetMusicController()->m_lMode == ZMC_ACTION) {
        return;
    }
    if (!pSourceGeom) {
        return;
    }
    if (!IsGeomType<ZHM3Actor>(pSourceGeom)) {
        return;
    }
    const char *pName = pClothes->GetClothBundle()->Name();
    if (!g_MusicControllerM09__Event__ChangedClothes__Priest && stristr(pName, "priest")) {
        g_MusicControllerM09__Event__ChangedClothes__Priest = true;
        GetMusicController()->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
    }
    if (!g_MusicControllerM09__Event__ChangedClothes__Guests && stristr(pName, "guest")) {
        g_MusicControllerM09__Event__ChangedClothes__Guests = true;
        GetMusicController()->AddToPlayList(ZMC_EVENT, eHunterIntro, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003f6c88: ZHM3LevelControlM09::CompleteObjective (176 bytes)
void ZHM3LevelControlM09::CompleteObjective(int32 iObjective) {
    ZHM3LevelControl::CompleteObjective(iObjective, true);
    switch (iObjective) {
    case 0:
        break;
    case 1:
        if (m_pMusicController->GetCurrentMusic() == eClubHeaven) {
            m_pMusicController->ClearPlayList(ZMC_LOCATION);
        }
        m_pMusicController->AddToPlayList(ZMC_EVENT, eSecretInvasion, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 2:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eScary, 0, 0.0f, 2.0f, 0.0f);
        break;
    }
}

// 0x003f6d38: ZHM3LevelControlM09::OnBombPlaced (56 bytes)
void ZHM3LevelControlM09::OnBombPlaced(ZHM3ItemBomb *pBomb) {
    m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
}

// 0x003f6d70: ZHM3LevelControlM09::OnHitmanPlaceItemToContainer (196 bytes)
void ZHM3LevelControlM09::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    const char *pContainerName = BaseGeomName(pItemContainer->m_pBaseGeom);
    const char *pItemName = BaseGeomName(pItem->m_pBaseGeom);
    if (!g_MusicControllerM09__Event__PlacedBomb) {
        if (stristr(pItemName, "bomb") && stristr(pContainerName, "bible")) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM09__Event__PlacedBomb = true;
        }
    }
}

// 0x003f6e34: ZHM3LevelControlM09::IsGroomOnBandstand (8 bytes)
bool ZHM3LevelControlM09::IsGroomOnBandstand() const {
    return m_bIsGroomOnBandstand;
}

// 0x003f6e3c: ZHM3LevelControlM09::FrameUpdate (804 bytes)
void ZHM3LevelControlM09::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    PollWaterBox();
    if (!m_bBoatArriveDone && g_pSysInterface->FrameTime > 3.0f) {
        m_bBoatArriveDone = true;
        V3 vSoundPos = { 7000.0f, 0.0f, -6000.0f };
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(GetBaseGeom()->Parent()->AddSound3d(
            GetBaseGeom()->BaseGeom()->m_mMat, vSoundPos, m_rSoundBoatArrive, 0, 0, 0));
        if (pSound) {
            pSound->ChangeCon(SOUNDCON_Bit5, SOUNDCON_Bit2);
        }
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!m_bCanHitmanDance || (pHitman->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) || pHitman->CurrentLnkActionId()
        || GetHM3GameData()->GetTension() > 50.0f) {
        m_fDanceWaitTimer = 0.0f;
        if (m_bDancing) {
            m_bDancing = false;
            pHitman->StopAllAnims(true);
            ZGEOM::RefToPtr(m_rDancePartner)->SendCommand(ZMSG_StopDancing, 0, static_cast<ZGEOM *>(0));
        }
        return;
    }
    if (!m_bCanHitmanDance || m_bDancing) {
        return;
    }
    if (m_fDanceWaitTimer < 60.0f) {
        m_fDanceWaitTimer += g_pSysInterface->DeltaFrameTime;
        return;
    } else if (m_fDanceWaitTimer == 999.0f) {
        return;
    }
    float fSmallestDist = 999.0f;
    m_fDanceWaitTimer = 999.0f;
    if (&m_rtFemaleDancers) {
        RefRun RRun;
        (&m_rtFemaleDancers)->RunInitNxtRef(&RRun);
        REF rGeom = (&m_rtFemaleDancers)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            V3 vHitman;
            V3 vGeom;
            vreset(vHitman);
            vreset(vGeom);
            GetHM3GameData()->GetHitman()->GetRootPoint(vHitman);
            ZGEOM *pDancer = ZGEOM::RefToPtr(rGeom);
            pDancer->GetRootPoint(vGeom);
            vsub(vHitman, vHitman, vGeom);
            float fDist = vlen(vHitman);
            if (fDist < fSmallestDist) {
                fSmallestDist = fDist;
                m_rDancePartner = rGeom;
            }
            rGeom = (&m_rtFemaleDancers)->RunNxtRef(&RRun);
        }
    }
    ZGEOM::RefToPtr(m_rDancePartner)->SendCommand(ZMSG_M09HitmanWantsToDance, 0, static_cast<ZGEOM *>(0));
}

// 0x003f7160: ZHM3LevelControlM09::LoadObject (200 bytes)
void ZHM3LevelControlM09::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("g_MusicControllerM09__Event__ChangedClothes__Priest", g_MusicControllerM09__Event__ChangedClothes__Priest);
        stream.Exchange("g_MusicControllerM09__Event__ChangedClothes__Guests", g_MusicControllerM09__Event__ChangedClothes__Guests);
        stream.Exchange("g_MusicControllerM09__Event__WeddingBell", g_MusicControllerM09__Event__WeddingBell);
        stream.Exchange("g_MusicControllerM09__Event__PlacedBomb", g_MusicControllerM09__Event__PlacedBomb);
        stream.Exchange("g_MusicControllerM09__Event__PickupInvitation", g_MusicControllerM09__Event__PickupInvitation);
    }
}

// 0x003f7228: ZHM3LevelControlM09::SaveObject (288 bytes)
void ZHM3LevelControlM09::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    ZToken token;
    if (stream.IsSavedGame()) {
        token = stream.GetToken("g_MusicControllerM09__Event__ChangedClothes__Priest");
        stream.Exchange(token, g_MusicControllerM09__Event__ChangedClothes__Priest);
        token = stream.GetToken("g_MusicControllerM09__Event__ChangedClothes__Guests");
        stream.Exchange(token, g_MusicControllerM09__Event__ChangedClothes__Guests);
        token = stream.GetToken("g_MusicControllerM09__Event__WeddingBell");
        stream.Exchange(token, g_MusicControllerM09__Event__WeddingBell);
        token = stream.GetToken("g_MusicControllerM09__Event__PlacedBomb");
        stream.Exchange(token, g_MusicControllerM09__Event__PlacedBomb);
        token = stream.GetToken("g_MusicControllerM09__Event__PickupInvitation");
        stream.Exchange(token, g_MusicControllerM09__Event__PickupInvitation);
    }
}

// 0x003f7348: ZHM3LevelControlM09::PollWaterBox (388 bytes)
void ZHM3LevelControlM09::PollWaterBox() {
    float fFrame = g_pSysInterface->FrameTime;
    if (m_fWaterBoxSendTime > fFrame) {
        return;
    }
    m_fWaterBoxSendTime = fFrame + 5.0f;
    ZWaterBox *pWaterBox = static_cast<ZWaterBox *>(ZGEOM::RefToPtr(m_rWaterBox));
    if (pWaterBox) {
        const REFTAB32 *pGeoms = &pWaterBox->m_Geoms;
        if (pGeoms) {
            RefRun RRun;
            pGeoms->RunInitNxtRef(&RRun);
            REF rGeom = pGeoms->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom && IsGeomType<ZHM3Actor>(pGeom)) {
                    if (&m_rtAlligators) {
                        RefRun alligatorRun;
                        (&m_rtAlligators)->RunInitNxtRef(&alligatorRun);
                        for (REF rAlligator = (&m_rtAlligators)->RunNxtRef(&alligatorRun); alligatorRun._RunPtr; rAlligator = (&m_rtAlligators)->RunNxtRef(&alligatorRun)) {
                            ZGEOM *pAlligator = ZGEOM::RefToPtr(rAlligator);
                            if (pAlligator) {
                                zmsg_dinnerisserved _xmit_data;
                                _xmit_data.target = rGeom;
                                pAlligator->SendCommand(ZMSG_DinnerIsServed, &_xmit_data, 0);
                            }
                        }
                    }
                    return;
                }
                rGeom = pGeoms->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x003f74cc: MusicCallBackLocation09 (400 bytes)
eLocationCallBack MusicCallBackLocation09(ZMusicController &Control, int32 lLocation) {
    if (Control.m_lMode == ZMC_LOCATION && Control.m_lPreviousLocationId == 6) {
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    }
    if (lLocation != 1 && lLocation != 6) {
        eLocationCallBack state;
        if (Control.GeneralLocationMusicHandler(state)) {
            return state;
        }
    }
    switch (lLocation) {
    case 0:
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    case 1:
        if (Control.m_lMode != ZMC_LOCATION) {
            break;
        }
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    case 2:
        Control.AddToPlayList(ZMC_LOCATION, eAmbientDark, 0, 12.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 3:
        if (!GetHM3GameData()->GetHitman()->IsCarryingSuitcase(true)) {
            break;
        }
        if (!static_cast<ZHM3LevelControlM09 *>(
                GetHM3GameData()->GetLevelControl())
                ->IsGroomOnBandstand()) {
            break;
        }
        Control.AddToPlayList(ZMC_LOCATION, eAmbientBeats, 0, 10.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 4:
        Control.AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 15.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 5:
        if (!static_cast<ZHM3LevelControlM09 *>(
                GetHM3GameData()->GetLevelControl())
                ->IsGroomOnBandstand()) {
            break;
        }
        Control.AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 15.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 6:
        Control.AddToPlayList(ZMC_LOCATION, eM09_BallRoom, 0, 15.0f, 2.0f, 0.0f);
        return LC_Ok;
    }
    return LC_NoMusicChange;
}

// 0x003f765c: MusicCallBackStopped09 (60 bytes)
eStoppedCallBack MusicCallBackStopped09(ZMusicController &Control, EType lMusicID) {
    if (Control.m_lMode == ZMC_LOCATION || Control.m_lMode == ZMC_IDLE) {
        Control.Start3DMusic(8.0f);
    }
    return MU_Ok;
}

// 0x003f7698: MusicCallBackEvent09 (68 bytes)
eEventCallBack MusicCallBackEvent09(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event) {
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 7.0f;
    return EV_Ok;
}

// 0x003f76dc: MusicCallBackAction09 (68 bytes)
eActionCallBack MusicCallBackAction09(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry) {
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 7.0f;
    return AC_Ok;
}

// 0x003f7720: __static_initialization_and_destruction_0 (856 bytes)

// 0x003f7a78: global constructors keyed to ZBoxPrimitive_LevelControlM09_ClassInfo (28 bytes)

// 0x003f7a94: global destructors keyed to ZBoxPrimitive_LevelControlM09_ClassInfo (28 bytes)

// 0x00477d5c: ZHM3LevelControlM09::~ZHM3LevelControlM09 (180 bytes)
ZHM3LevelControlM09::~ZHM3LevelControlM09() {}

// 0x00477e10: ZHM3LevelControlM09::~ZHM3LevelControlM09 (196 bytes)

// 0x00477ed4: ZHM3LevelControlM09::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM09::GetProperties() const {
    return Info;
}

// 0x00477ee0: ZFactoryProducer<ZHM3LevelControlM09>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM09>::Create(ZROUTCLASSINFO &);
