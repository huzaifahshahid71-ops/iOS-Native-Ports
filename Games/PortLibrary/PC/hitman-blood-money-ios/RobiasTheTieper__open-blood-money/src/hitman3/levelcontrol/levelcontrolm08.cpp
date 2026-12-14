#include "hitman3/levelcontrol/levelcontrolm08.h"
#include "hitman3/levelcontrol/musiccontroller.h"
using namespace Audio::Definitions::Project::Music;
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zlist.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sqrt.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/itemplaced.h"

static const ZMSG ZMSG_M08_DropPictures = 0x8dc;
static const ZMSG ZMSG_M08_PutDownCake = 0x8dd;
static const ZMSG ZMSG_M08_PlateInBuffetOne = 0x8de;
static const ZMSG ZMSG_M08_PlateInBuffetTwo = 0x8df;

ZROUTCLASSINFO ZBoxPrimitive_LevelControlM08_ClassInfo("ZBoxPrimitive_LevelControlM08", sizeof(ZHM3LevelControlM08), 0, "LevelControlM08", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM08> ZHM3LevelControlM08_Producer("ZBoxPrimitive_LevelControlM08", ZBoxPrimitive_LevelControlM08_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM08> ZHM3LevelControlM08_Producer2("LevelControlM08", ZBoxPrimitive_LevelControlM08_ClassInfo);

static bool g_MusicControllerM08__Event__Pictures = false;
static bool g_MusicControllerM08__Event__BrokeUtilsBox = false;
static bool g_MusicControllerM08__Event__Cake = false;
static bool g_MusicControllerM08__Event__VIPpass = false;
static int g_MusicControllerM08__Killed_GangMembers = 0;

static const ZMSG MSG_PickupPictures = 0x8db;

// 0x003f476c: ZHM3LevelControlM08::Init (456 bytes)
void ZHM3LevelControlM08::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M08");
    }
    REF rValue = CComRead(g_pEngineData->GetSceneCom(), "RiverBanksList");
    ZGEOM *pRiverBanks = ZGEOM::RefToPtr(rValue);
    if (!pRiverBanks) {
        Remove();
        return;
    }
    if (IsGeomType<ZLIST>(pRiverBanks)) {
        m_pRiverBanksList = static_cast<ZLIST *>(pRiverBanks);
    }
    float fHeight = -180000.0f;
    for (int i = 0; i < m_pRiverBanksList->m_pZList->Count(); i++) {
        V3 v;
        vreset(v);
        REF r = m_pRiverBanksList->m_pZList->GetRefNr(i);
        ZGEOM *pG = ZGEOM::RefToPtr(r);
        if (pG) {
            pG->GetRootPoint(v);
            v[2] = fHeight;
            fHeight += 60000.0f;
            pG->SetWorldPosition(v);
        }
    }
}

// 0x003f4934: ZHM3LevelControlM08::ZHM3LevelControlM08 (80 bytes)
ZHM3LevelControlM08::ZHM3LevelControlM08()
    : m_pRightSidePropellarObjects(4, 0), m_pLeftSidePropellarObjects(4, 0) {}

// 0x003f4984: ZHM3LevelControlM08::Init2 (100 bytes)
void ZHM3LevelControlM08::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(1);
    }
    m_pCake = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rCake));
    m_pCakeHack = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rCakeHack));
}

// 0x003f49e8: ZHM3LevelControlM08::MusicInit (216 bytes)
void ZHM3LevelControlM08::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction5, 0, 0.0f, 2.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation08;
    m_pMusicController->StoppedCallback = MusicCallBackStopped08;
    m_pMusicController->EventCallback = MusicCallBackEvent08;
    m_pMusicController->ActionCallback = MusicCallBackAction08;
    m_pMusicController->SetLocationStall(4.0f);
    m_pMusicController->m_fAdditionalActionTime = 4.0f;
    g_MusicControllerM08__Event__Pictures = false;
    g_MusicControllerM08__Event__BrokeUtilsBox = false;
    g_MusicControllerM08__Event__Cake = false;
    g_MusicControllerM08__Event__VIPpass = false;
    g_MusicControllerM08__Killed_GangMembers = 0;
}

// 0x003f4ac0: ZHM3LevelControlM08::End (20 bytes)
void ZHM3LevelControlM08::End() {
    ZHM3LevelControl::End();
}

// 0x003f4ad4: ZHM3LevelControlM08::CharacterKilled (248 bytes)
void ZHM3LevelControlM08::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    if (stristr(BaseGeomName(ZGEOM::RefToPtr(rCharacter)->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "BoatGangMember")) {
        switch (g_MusicControllerM08__Killed_GangMembers) {
        case 1:
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort2, 0, 0.0f, 2.0f, 0.0f);
            break;
        case 0:
        case 3:
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
            break;
        case 2:
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
            break;
        }
        g_MusicControllerM08__Killed_GangMembers++;
    }
}

// 0x003f4bcc: ZHM3LevelControlM08::FrameUpdate (168 bytes)
void ZHM3LevelControlM08::FrameUpdate() {
    static bool bfirstFrame = true;
    ZHM3LevelControl::FrameUpdate();
    if (bfirstFrame) {
        if (m_pCakeHack) {
            m_pCakeHack->EnablePickup(false);
        }
        bfirstFrame = false;
    }
    if (m_pCake && m_pCakeHack) {
        M33 mRoot;
        V3 vRoot;
        m_pCake->GetMainItemRootTM(mRoot, vRoot);
        m_pCakeHack->SetRootTM(mRoot, vRoot);
    }
    MoveRiverbanks();
}

// 0x003f4c74: ZHM3LevelControlM08::MoveRiverbanks (2440 bytes)
void ZHM3LevelControlM08::MoveRiverbanks() {
    for (int i = 0; i < m_pRiverBanksList->m_pZList->Count(); i++) {
        V3 v;
        vreset(v);
        REF r = m_pRiverBanksList->m_pZList->GetRefNr(i);
        ZGEOM *pG = ZGEOM::RefToPtr(r);
        if (pG) {
            pG->GetRootPoint(v);
            v[2] -= g_pSysInterface->DeltaFrameTime * 350.0f;
            if (v[2] <= -180000.0f) {
                v[2] = 180000.0f;
            }
            pG->SetWorldPosition(v);
        }
    }
    {
        static float fRot;
        fRot += g_pSysInterface->DeltaFrameTime * 70.0f * 0.017453292f * 57.29578f;
        float B = 240.0f;
        float h = fast_cos(DegToRad(fRot)) * B;
        float s = fast_sin(DegToRad(fRot)) * B;
        float fRodReach = ZSqrt(1876900.0f - h * h);
        float fCrankReach = ZSqrt(57600.0f - h * h);
        float C = s > 0.0f ? fRodReach + fCrankReach : fRodReach - fCrankReach;
        RefRun RRun;
        REF Ref;
        if (&m_pRightSidePropellarObjects) {
            (&m_pRightSidePropellarObjects)->RunInitNxtRef(&RRun);
            Ref = (&m_pRightSidePropellarObjects)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                M33 m0;
                V3 p0;
                ZGEOM *pG = ZGEOM::RefToPtr(Ref);
                if (pG) {
                    pG->GetRootTM(m0, p0);
                    mreset(m0);
                    M33 mRot;
                    mrotaxis(fRot, -1.0f, 0.0f, 0.0f, mRot);
                    mmmul(m0, mRot);
                    pG->SetRootTM(m0, p0);
                }
                Ref = (&m_pRightSidePropellarObjects)->RunNxtRef(&RRun);
            }
        }
        ZGEOM *pG = ZGEOM::RefToPtr(m_rRightSidePlejelstang);
        M33 m0;
        V3 p0;
        if (pG) {
            M33 mRot;
            pG->GetRootTM(m0, p0);
            zmath::vset(p0, 500.0f, -715.75f + h, -3550.0f + s);
            mreset(m0);
            float ro = -atan2f(h, fRodReach);
            mrotaxis(RadToDeg(ro), 1.0f, 0.0f, 0.0f, mRot);
            mmmul(m0, mRot);
            pG->SetRootTM(m0, p0);
        }
        {
            ZGEOM *pG = ZGEOM::RefToPtr(m_rRightSidePiston);
            M33 m0;
            V3 p0;
            if (pG) {
                pG->GetRootTM(m0, p0);
                zmath::vset(p0, 500.0f, -700.0f, -3570.0f + C);
                pG->SetRootTM(m0, p0);
            }
        }
        {
            ZGEOM *pG = ZGEOM::RefToPtr(m_rRightSideValveStick);
            M33 m0;
            V3 p0;
            if (pG) {
                pG->GetRootTM(m0, p0);
                p0[0] = 646.0f;
                p0[1] = -670.0f;
                float lift = fast_sin(DegToRad(fRot + 90.0f)) - 0.8f;
                if (lift < 0.0f) {
                    lift = 0.0f;
                }
                lift *= 150.0f;
                p0[2] = -2340.0f + lift;
                pG->SetRootTM(m0, p0);
            }
        }
    }
    {
        static float fRotLeft;
        fRotLeft += g_pSysInterface->DeltaFrameTime * 71.2f * 0.017453292f * 57.29578f;
        float B = 240.0f;
        float h = fast_cos(DegToRad(fRotLeft)) * B;
        float s = fast_sin(DegToRad(fRotLeft)) * B;
        float fRodReach = ZSqrt(1876900.0f - h * h);
        float fCrankReach = ZSqrt(57600.0f - h * h);
        float C = s > 0.0f ? fRodReach + fCrankReach : fRodReach - fCrankReach;
        static int iParticleCountLeft;
        if (fRotLeft > 360.0f) {
            fRotLeft -= 360.0f;
            iParticleCountLeft = 0;
        }
        switch (iParticleCountLeft) {
        case 0:
            if (fRotLeft > 100.0f) {
                GetBaseGeom()->SendCommandRecursive(m_rLeftPartitlesystem1, g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0);
                iParticleCountLeft++;
            }
            break;
        case 1:
            if (fRotLeft > 220.0f) {
                GetBaseGeom()->SendCommand(m_rLeftPartitlesystem1, g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0);
                iParticleCountLeft++;
            }
            break;
        }
        RefRun RRun;
        REF Ref;
        if (&m_pLeftSidePropellarObjects) {
            (&m_pLeftSidePropellarObjects)->RunInitNxtRef(&RRun);
            Ref = (&m_pLeftSidePropellarObjects)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                M33 m0;
                V3 p0;
                ZGEOM *pG = ZGEOM::RefToPtr(Ref);
                if (pG) {
                    pG->GetRootTM(m0, p0);
                    mreset(m0);
                    M33 mRot;
                    mrotaxis(fRotLeft, -1.0f, 0.0f, 0.0f, mRot);
                    mmmul(m0, mRot);
                    pG->SetRootTM(m0, p0);
                }
                Ref = (&m_pLeftSidePropellarObjects)->RunNxtRef(&RRun);
            }
        }
        ZGEOM *pG = ZGEOM::RefToPtr(m_rLeftSidePlejelstang);
        M33 m0;
        V3 p0;
        if (pG) {
            M33 mRot;
            pG->GetRootTM(m0, p0);
            zmath::vset(p0, -500.0f, -715.75f + h, -3550.0f + s);
            mreset(m0);
            float ro = -atan2f(h, fRodReach);
            mrotaxis(RadToDeg(ro), 1.0f, 0.0f, 0.0f, mRot);
            mmmul(m0, mRot);
            pG->SetRootTM(m0, p0);
        }
        {
            ZGEOM *pG = ZGEOM::RefToPtr(m_rLeftSidePiston);
            M33 m0;
            V3 p0;
            if (pG) {
                pG->GetRootTM(m0, p0);
                zmath::vset(p0, -500.0f, -700.0f, -3570.0f + C);
                pG->SetRootTM(m0, p0);
            }
        }
        {
            ZGEOM *pG = ZGEOM::RefToPtr(m_rLeftSideValveStick);
            M33 m0;
            V3 p0;
            if (pG) {
                pG->GetRootTM(m0, p0);
                p0[0] = -646.0f;
                p0[1] = -670.0f;
                float lift = fast_sin(DegToRad(fRotLeft + 90.0f)) - 0.8f;
                if (lift < 0.0f) {
                    lift = 0.0f;
                }
                lift *= 150.0f;
                p0[2] = -2340.0f + lift;
                pG->SetRootTM(m0, p0);
            }
        }
    }
}

// 0x003f55fc: ZHM3LevelControlM08::HitmanPickupItem (460 bytes)
void ZHM3LevelControlM08::HitmanPickupItem(ZItem *pItem) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Parcel_pictures_01")) {
        m_pBaseGeom->SendCommand(MSG_PickupPictures, 0, static_cast<ZGEOM *>(0));
        if (!g_MusicControllerM08__Event__Pictures) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM08__Event__Pictures = true;
        }
        return;
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Cake_01")
        && stristr(BaseGeomName(pHitman->m_pCurrentSuit->m_pBaseGeom), "WaiterVIP")) {
        if (!g_MusicControllerM08__Event__Cake) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM08__Event__Cake = true;
        }
        return;
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_VIP_pass")) {
        if (!g_MusicControllerM08__Event__VIPpass) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM08__Event__VIPpass = true;
        }
    }
}

// 0x003f57c8: ZHM3LevelControlM08::HitmanDropItem (188 bytes)
void ZHM3LevelControlM08::HitmanDropItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Parcel_pictures_01")) {
        m_pBaseGeom->SendCommand(ZMSG_M08_DropPictures, 0, static_cast<ZGEOM *>(0));
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Cake_01")) {
        m_pCakeHack->EnablePickup(false);
    }
}

// 0x003f5884: ZHM3LevelControlM08::OnHitmanBreakUtilBox (212 bytes)
void ZHM3LevelControlM08::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    if (m_rPowerboxGuard) {
        ZGEOM *pPowerboxGuard = ZGEOM::RefToPtr(m_rPowerboxGuard);
        REF rObject = pObject->GetRef();
        pPowerboxGuard->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
        if (!g_MusicControllerM08__Event__BrokeUtilsBox) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
            g_MusicControllerM08__Event__BrokeUtilsBox = true;
        }
    }
    ZGEOM::RefToPtr(m_rUtilBoxControlledThings)->SendCommand(ZMSG_ActionHide, 0, static_cast<ZGEOM *>(0));
}

// 0x003f5958: ZHM3LevelControlM08::OnUtilBoxRepaired (56 bytes)
void ZHM3LevelControlM08::OnUtilBoxRepaired(ZGEOM *pObject) {
    ZGEOM::RefToPtr(m_rUtilBoxControlledThings)->SendCommand(ZMSG_ActionShow, 0, static_cast<ZGEOM *>(0));
}

// 0x003f5990: ZHM3LevelControlM08::OnHitmanChangeClothes (164 bytes)
void ZHM3LevelControlM08::OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom) {
    ZHM3LevelControl::OnHitmanChangeClothes(pClothes, pSourceGeom);
    if (pSourceGeom && IsGeomType<ZHM3Actor>(pSourceGeom)) {
        if (static_cast<ZHM3Actor *>(pSourceGeom)->m_eCharacterType) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
        }
    }
}

// 0x003f5a34: ZHM3LevelControlM08::OnPickLockOpenDoor (80 bytes)
void ZHM3LevelControlM08::OnPickLockOpenDoor(ZGEOM *pDoor) {
    if (m_pMusicController->m_lCurrentLocationId == 7) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003f5a84: ZHM3LevelControlM08::CompleteObjective (196 bytes)
void ZHM3LevelControlM08::CompleteObjective(int32 iObjective) {
    ZHM3LevelControl::CompleteObjective(iObjective, true);
    switch (iObjective) {
    case 1:
        m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 2:
        ZMusicController::SPlayListEntry *pEntry = m_pMusicController->AddToPlayList(ZMC_EVENT, eAction2, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_fStartTime = 96.0f;
        pEntry->m_fFadeIn = 1.0f;
        break;
    }
}

// 0x003f5b48: ZHM3LevelControlM08::Command (704 bytes)
int32 ZHM3LevelControlM08::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_ActorHeroCheckInsideEnter) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(*static_cast<REF *>(pData));
        if (pGeom) {
            static_cast<ZHM3Actor *>(pGeom)->Die();
        } else {
            ZDebugBreak();
        }
        m_pBaseGeom->SendCommand(m_rDeathBox1, ZMSG_ActorHeroCheckInsideReactivate, 0);
        m_pBaseGeom->SendCommand(m_rDeathBox2, ZMSG_ActorHeroCheckInsideReactivate, 0);
    } else if (Msg == ZMSG_M08_PlateInBuffetOne) {
        ZItem *pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
        if (pItem) {
            GetHM3GameData()->GetHitman()->StartActionPlacePlate(ZGEOM::RefToPtr(m_rBuffetOne));
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_rFoodCycleController);
            zmsg_itemplaced _xmit_data;
            _xmit_data.ritem = pItem->GetRef();
            _xmit_data.rrig = m_rBuffetOne;
            pGeom->SendCommand(ZMSG_ItemPlaced, &_xmit_data, 0);
        }
    } else if (Msg == ZMSG_M08_PlateInBuffetTwo) {
        ZItem *pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
        if (pItem) {
            GetHM3GameData()->GetHitman()->StartActionPlacePlate(ZGEOM::RefToPtr(m_rBuffetTwo));
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_rFoodCycleController);
            zmsg_itemplaced _xmit_data;
            _xmit_data.ritem = pItem->GetRef();
            _xmit_data.rrig = m_rBuffetTwo;
            pGeom->SendCommand(ZMSG_ItemPlaced, &_xmit_data, 0);
        }
    } else if (Msg == ZMSG_M08_PutDownCake) {
        ZItem *pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
        if (pItem) {
            GetHM3GameData()->GetHitman()->StartActionPlacePlate(ZGEOM::RefToPtr(m_rCakeGoesHere));
            zmsg_itemplaced _xmit_data;
            ZGEOM *pGeom = m_pBaseGeom;
            _xmit_data.ritem = pItem->GetRef();
            _xmit_data.rrig = 0;
            pGeom->SendCommand(ZMSG_ItemPlaced, &_xmit_data, 0);
            static_cast<ZHM3Item *>(pItem)->SetForceUnpickableByHM(true);
        }
    } else if (Msg == ZMSG_CheatZombie) {
        ZLIST *pActorList = ZLIST::m_TrackLinkObjectsInstance;
        if (pActorList && pActorList->m_pZList) {
            RefRun RRun;
            pActorList->m_pZList->RunInitNxtRef(&RRun);
            REF ref = pActorList->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom) {
                    pGeom->SendCommand(ZMSG_CheatZombie, 0, static_cast<ZGEOM *>(0));
                }
                ref = pActorList->m_pZList->RunNxtRef(&RRun);
            }
        }
    }
    return ZHM3LevelControl::Command(Msg, pData);
}

// 0x003f5e08: ZHM3LevelControlM08::LoadObject (200 bytes)
void ZHM3LevelControlM08::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("g_MusicControllerM08__Event__Pictures", g_MusicControllerM08__Event__Pictures);
        stream.Exchange("g_MusicControllerM08__Event__BrokeUtilsBox", g_MusicControllerM08__Event__BrokeUtilsBox);
        stream.Exchange("g_MusicControllerM08__Event__Cake", g_MusicControllerM08__Event__Cake);
        stream.Exchange("g_MusicControllerM08__Event__VIPpass", g_MusicControllerM08__Event__VIPpass);
        stream.Exchange("g_MusicControllerM08__Killed_GangMembers", g_MusicControllerM08__Killed_GangMembers);
    }
}

// 0x003f5ed0: ZHM3LevelControlM08::SaveObject (288 bytes)
void ZHM3LevelControlM08::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        ZToken token;
        token = stream.GetToken("g_MusicControllerM08__Event__Pictures");
        stream.Exchange(token, g_MusicControllerM08__Event__Pictures);
        token = stream.GetToken("g_MusicControllerM08__Event__BrokeUtilsBox");
        stream.Exchange(token, g_MusicControllerM08__Event__BrokeUtilsBox);
        token = stream.GetToken("g_MusicControllerM08__Event__Cake");
        stream.Exchange(token, g_MusicControllerM08__Event__Cake);
        token = stream.GetToken("g_MusicControllerM08__Event__VIPpass");
        stream.Exchange(token, g_MusicControllerM08__Event__VIPpass);
        token = stream.GetToken("g_MusicControllerM08__Killed_GangMembers");
        stream.Exchange(token, g_MusicControllerM08__Killed_GangMembers);
    }
}

// 0x003f5ff0: MusicCallBackLocation08 (396 bytes)
eLocationCallBack MusicCallBackLocation08(ZMusicController &Control, int32 lLocation) {
    if (lLocation != 1 && lLocation != 6) {
        eLocationCallBack state;
        if (Control.GeneralLocationMusicHandler(state)) {
            return state;
        }
    }
    switch (lLocation) {
    case 0:
        return LC_NoMusicChange;
    case 1: {
        EType eCurrentMusic = Control.GetCurrentMusic();
        if (eCurrentMusic < eBeforeTheStorm) {
            Control.SetFadeOut(6.0f);
            return LC_Ok;
        }
        if (eCurrentMusic < eHunterIntro || eCurrentMusic == eScaryShort3) {
            return LC_NoMusicChange;
        }
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    }
    case 2:
        if (Control.GetCurrentMusic() == eScary) {
            Control.SetFadeOut(3.0f);
        }
        return LC_Ok;
    case 3:
        Control.SetFadeOut(2.0f);
        Control.AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 4:
        if (!GetHM3GameData()->GetLevelControl()->IsHitmanAllowed()) {
            Control.AddToPlayList(ZMC_LOCATION, eScary, 0, 0.0f, 2.0f, 0.0f);
            return LC_Ok;
        }
        return LC_NoMusicChange;
    case 5:
        Control.AddToPlayList(ZMC_LOCATION, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
        return LC_Ok;
    case 6:
        Control.AddToPlayList(ZMC_LOCATION, eElevator_EQ, 0, 0.0f, 2.0f, 0.0f);
        return LC_Ok;
    }
    return LC_NoMusicChange;
}

// 0x003f617c: MusicCallBackStopped08 (60 bytes)
eStoppedCallBack MusicCallBackStopped08(ZMusicController &Control, EType lMusicID) {
    if (Control.m_lMode == ZMC_LOCATION || Control.m_lMode == ZMC_IDLE) {
        Control.Start3DMusic(8.0f);
    }
    return MU_Ok;
}

// 0x003f61b8: MusicCallBackEvent08 (68 bytes)
eEventCallBack MusicCallBackEvent08(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event) {
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 4.0f;
    return EV_Ok;
}

// 0x003f61fc: MusicCallBackAction08 (68 bytes)
eActionCallBack MusicCallBackAction08(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry) {
    Control.Stop3DMusic(6.0f);
    _entry.m_fDelay = 4.0f;
    return AC_Ok;
}

// 0x003f6240: __static_initialization_and_destruction_0 (616 bytes)

// 0x003f64a8: global constructors keyed to ZBoxPrimitive_LevelControlM08_ClassInfo (28 bytes)

// 0x003f64c4: global destructors keyed to ZBoxPrimitive_LevelControlM08_ClassInfo (28 bytes)

// 0x00477cf4: ZHM3LevelControlM08::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM08::GetProperties() const {
    return Info;
}

// 0x00477d00: ZFactoryProducer<ZHM3LevelControlM08>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM08>::Create(ZROUTCLASSINFO &);
