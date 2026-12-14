#include "hitman3/levelcontrol/levelcontrolm05.h"
#include "hitman3/hitman3/hm3audioevents.h"
#include "hitman3/hitman3/hm3properties.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/eventbuffer.h"
#include "hitman3/background/cuiaction.h"
#include "engine/audio/soundengine/sound.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

static const ZMSG ZMSG_M05_BurnWife = 0x8be;
static const ZMSG ZMSG_M05_SwapWifeModel = 0x8bf;
static const ZMSG ZMSG_M05_StopBurnWife = 0x8c0;
static const ZMSG ZMSG_M05_BbqFire = 0x8c1;
static const ZMSG ZMSG_M05_PickupDarts = 0x8c2;
static const ZMSG ZMSG_M05_OpenGarageDoor = 0x8c8;
static const ZMSG ZMSG_M05_CloseGarageDoor = 0x8c9;
static const ZMSG ZMSG_M05_CallForSupport = 0x8ca;
static const ZMSG ZMSG_M05_KnockOnDoor = 0x8cf;
static const ZMSG ZMSG_M05_PourFluid = 0x8d0;
static const ZMSG ZMSG_M05_StopCars = 0x8d1;

using namespace Audio::Definitions::Project::Music;

ZGEOMREF m_rDonutCrate;
SAudioEvent MyHM3AudioEvents[22] = {
    { 0, "None", 0.0f, 0, 0 },
    { 1, "Shot", 40.0f, 3, 10 },
    { 2, "ShotSilenced", 7.0f, 0, 10 },
    { 3, "ShotSilenced", 3.0f, 0, 10 },
    { 4, "Pain", 7.0f, 0, 10 },
    { 5, "Die", 7.0f, 0, 10 },
    { 6, "Strangulate", 5.0f, 0, 10 },
    { 7, "CutThroat", 5.0f, 0, 10 },
    { 8, "FootStep", 5.0f, 0, 1 },
    { 9, "WeaponDrawn", 3.0f, 0, 5 },
    { 10, "Weapon_Reload", 3.0f, 0, 4 },
    { 11, "BulletImpact", 4.0f, 0, 5 },
    { 12, "Alarm_local", 30.0f, 3, 10 },
    { 13, "Alarm_global", 30.0f, 3, 10 },
    { 14, "Explosion", 50.0f, 3, 10 },
    { 15, "HelpRequest", 5.0f, 3, 8 },
    { 16, "DOOR", 4.0f, 0, 3 },
    { 17, "DISTRACTION", 6.0f, 0, 3 },
    { 18, "Moaning", 3.0f, 0, 4 },
    { 19, "HitmanSuspicious", 5.0f, 0, 4 },
    { 20, "HitmanThreatening", 10.0f, 0, 4 },
    { 21, "ShotLowVelAmmo", 10.0f, 0, 10 }
};

SAudioEventNoiseLevel MyHM3NoiseLevels[5] = {
    { 1, 1.8f },
    { 2, 1.0f },
    { 3, 0.61f },
    { 4, 0.2f },
    { 5, 0.0f }
};
ZGEOMREF m_rDonutHack;
ZMessageResolver ZHM3LevelControlM05::m_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM05::m_msgDeactivate("Deactivate");
ZMessageResolver ZHM3LevelControlM05::m_msgRemoveItemFromInventory("MSG_REMOVEITEMFROMINVENTORY");
ZMessageResolver ZHM3LevelControlM05::m_msgActionHide("ActionHide");
ZMessageResolver ZHM3LevelControlM05::m_msgActionShow("ActionShow");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM05_ClassInfo("ZBoxPrimitive_LevelControlM05", sizeof(ZHM3LevelControlM05), 0, "LevelControlM05", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM05> ZHM3LevelControlM05_Producer("ZBoxPrimitive_LevelControlM05", ZBoxPrimitive_LevelControlM05_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM05> ZHM3LevelControlM05_Producer2("LevelControlM05", ZBoxPrimitive_LevelControlM05_ClassInfo);

// 0x003f049c: ZHM3LevelControlM05::ZHM3LevelControlM05 (160 bytes)
ZHM3LevelControlM05::ZHM3LevelControlM05()
    : m_lBurn(10, 0),
      m_lBurnFireEmitters(10, 0),
      m_lBurnSmokeEmitters(10, 0),
      m_bBurnWife(false),
      m_fTimeSmokeWife(0.0f),
      m_fTimeBurnWife(0.0f),
      m_fTimeEmitBurnWife(0.0f),
      m_fNewEmitTime(0.7f),
      m_bNecklacePickedUp(false),
      m_bSwapWifeModel(true),
      m_bWifeBurned(false) {
}

// 0x003f053c: ZHM3LevelControlM05::Init (532 bytes)
void ZHM3LevelControlM05::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M05");
    }
    m_pDonutCrate = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rDonutCrate));
    m_pDonutHack = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rDonutHack));
    m_bGetMoreGuards = true;
    m_KilledFBIGuards = 0;
    m_iSuspiciousGuards = 0;
    m_iAllowedSuspiciousGuards = 5;
    m_iThreateningGuards = 0;
    m_iBodiesFound = 0;
    m_iAllowedThreateningGuards = 3 - GetHM3GameData()->GetDifficulty();
    m_iAllowedBodiesFound = 1;
    m_msgAddSuspiciousGuard = g_pEngineData->RegisterZMsg("M05_AddSuspiciousGuard", 0, 0, 0);
    m_msgSubSuspiciousGuard = g_pEngineData->RegisterZMsg("M05_DecSuspiciousGuard", 0, 0, 0);
    m_msgAddThreateningGuard = g_pEngineData->RegisterZMsg("M05_AddThreateningGuard", 0, 0, 0);
    m_msgSubThreateningGuard = g_pEngineData->RegisterZMsg("M05_DecThreateningGuard", 0, 0, 0);
    m_msgAddDeadBodyFound = g_pEngineData->RegisterZMsg("M05_AddDeadBodyFound", 0, 0, 0);
    m_msgImmediateBackup = g_pEngineData->RegisterZMsg("M05_ImmediateBackup", 0, 0, 0);
    m_LevelEnd = g_pEngineData->RegisterZMsg("M05_LevelComplete", 0, 0, 0);
    m_iLevelStartTime = static_cast<int>(g_pSysInterface->FrameTime);
    SetTargetNum(m_rWitness, 1);
    ResetGasolineAndBurnEmitters();
}

// 0x003f0750: ZHM3LevelControlM05::Init2 (464 bytes)
OBM_FN void ZHM3LevelControlM05::Init2() {
    m_pGarageGeom = ZGEOM::RefToPtr(m_rGarageDoor);
    m_pGarageGeom->GetRootTM(m_mGarageDoorOffset, m_vGarageDoorOffset);
    CHUNKFILE *pChunk = m_pGarageGeom->GetChunkData('KEYS');
    m_GarageAnim.Create(pChunk, 0, false, 25.0f);
    m_eState = eGOpened;
    m_fGarageAnimTime = 0.0f;
    m_pGarageDoorActionArea = ZGEOM::RefToPtr(m_rGarageDoorActionArea);
    m_rGarageDoorAction = AddCUIAction(m_pGarageDoorActionArea, "OpenGaragedoor", "Open Garage Door", AT_GENERIC, ZMSG_M05_OpenGarageDoor, m_pBaseGeom->GetRef(), 1000, 0);
    ZBoxPrimitive *pBox = ref_cast<ZBoxPrimitive>(m_rGaragePathfinderExitBox);
    V3 &vMin = m_vGaragePathfinderLinksBoxMin;
    V3 &vMax = m_vGaragePathfinderLinksBoxMax;
    pBox->Getscale(vMin);
    float fMax0 = vMin[0];
    float fMax1 = vMin[1];
    float fMax2 = vMin[2];
    zmath::vset(vMax, fMax0, fMax1, fMax2);
    vneg(vMin);
    pBox->GetRootPoint(vMin);
    pBox->GetRootPoint(vMax);
    CloseGarage();
    if (m_rBBQ) {
        m_pBaseGeom->SendCommandRecursive(m_rBBQ, m_msgDeactivate, 0);
    }
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->RegisterAudioEvents(MyHM3AudioEvents, MyHM3NoiseLevels);
    }
    ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pDoorSound) {
        pDoorSound->SendCommand(pDoorSound, m_msgDeactivate, 0);
    }
}

// 0x003f0920: ZHM3LevelControlM05::PostInit2 (92 bytes)
void ZHM3LevelControlM05::PostInit2() {
    ZHM3LevelControl::PostInit2();
    if (m_eState == eGOpened) {
        g_pSysInterface->m_pEngineData->m_pPathfinder4Data->OpenLinks(m_vGaragePathfinderLinksBoxMin, m_vGaragePathfinderLinksBoxMax, 0xffff);
    }
}

// 0x003f097c: ZHM3LevelControlM05::Command (1112 bytes)
int32 ZHM3LevelControlM05::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == m_msgAddDeadBodyFound) {
        m_iBodiesFound++;
        if (m_iBodiesFound > m_iAllowedBodiesFound) {
            GetMoreGuards();
        }
    } else if (Msg == m_msgAddSuspiciousGuard) {
        m_iSuspiciousGuards++;
        if (m_iSuspiciousGuards > m_iAllowedSuspiciousGuards) {
            GetMoreGuards();
        }
    } else if (Msg == m_msgAddThreateningGuard) {
        m_iThreateningGuards++;
        if (m_iThreateningGuards > m_iAllowedThreateningGuards) {
            GetMoreGuards();
        }
    } else if (Msg == m_msgSubSuspiciousGuard) {
        m_iSuspiciousGuards--;
        if (m_iSuspiciousGuards < 0) {
            m_iSuspiciousGuards = 0;
        }
    } else if (Msg == m_msgSubThreateningGuard) {
        m_iThreateningGuards--;
        if (m_iThreateningGuards < 0) {
            m_iThreateningGuards = 0;
        }
    } else if (Msg == m_msgImmediateBackup) {
        GetMoreGuards();
    } else if (Msg == ZMSG_M05_BurnWife) {
        m_pMusicController->EventMusic(eSecretInvasion, 2);
        m_bBurnWife = true;
        m_fTimeBurnWife = g_pSysInterface->FrameTime + 22.0f;
        m_fTimeSmokeWife = g_pSysInterface->FrameTime + 33.0f;
    } else if (Msg == ZMSG_M05_StopBurnWife) {
        m_bBurnWife = false;
    } else if (Msg == ZMSG_M05_SwapWifeModel) {
        if (m_bSwapWifeModel) {
            m_bWifeBurned = true;
            ZHM3Actor *pWife = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rWitnessWife));
            m_bSwapWifeModel = false;
            pWife->ChangeMesh(static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rWifeBurnedModel)));
        }
    } else if (Msg == ZMSG_M05_BbqFire) {
        if (m_rBBQ) {
            m_pBaseGeom->SendCommandRecursive(m_rBBQ, m_msgActivate, 0);
        }
    } else if (Msg == ZMSG_M05_OpenGarageDoor) {
        OpenGarage();
    } else if (Msg == ZMSG_M05_CloseGarageDoor) {
        CloseGarage();
    } else if (Msg == ZMSG_M05_PickupDarts) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rAirgun));
        ZMSG msgAddItemToInv = g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0);
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pItem && IsGeomType<ZItemWeapon>(pItem)) {
            ZItemTemplateAmmo *pItemTemplateAmmo = static_cast<ZItemWeapon *>(pItem)->GetAmmoTemplate();
            if (pItemTemplateAmmo) {
                ZHM3ItemAmmo *pAmmo = pHitman->GetInventoryAmmo(pItemTemplateAmmo);
                if (pAmmo) {
                    pAmmo->SetNrProjectiles(12);
                } else {
                    ZHM3ItemAmmo *pNewAmmo = static_cast<ZHM3ItemAmmo *>(pItemTemplateAmmo->CreateItem(pItem, 'ITEM', false, false));
                    pNewAmmo->SetNrProjectiles(12);
                    pHitman->SendCommand(msgAddItemToInv, reinterpret_cast<void *>(pNewAmmo->GetRef()), 0);
                    pNewAmmo->Hide(true);
                }
            }
        }
    } else if (Msg == ZMSG_M05_PourFluid) {
        const zmsg_m05_pourfluid *pPour = static_cast<const zmsg_m05_pourfluid *>(pData);
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pPour->rbottle));
        ZGEOM *pDevice = ZGEOM::RefToPtr(pPour->robject);
        if (pHitman && pItem && pDevice && IsGeomType<ZHM3Item>(pItem)) {
            pHitman->StartActionPourFluidOverDevice(pItem, pDevice);
        }
    } else if (Msg == ZMSG_M05_KnockOnDoor) {
        REF *pRefs = static_cast<REF *>(pData);
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        ZGEOM *pObject = ZGEOM::RefToPtr(pRefs[0]);
        if (pHitman && pObject) {
            Animation::Header *pAh = pHitman->GetAnimHeaderFromHandleName("/_Special/UB_Knock_On_Door");
            if (pAh) {
                pHitman->StartActionKnockOnDoor(pAh, pObject);
            }
        }
    }
    return 0;
}

// 0x003f0dd4: ZHM3LevelControlM05::MusicInit (148 bytes)
void ZHM3LevelControlM05::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->m_UseGeneralRules = true;
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction5, 0, 0.0f, 3.0f, 0.0f);
    m_pMusicController->m_fActionTime = 10.0f;
    m_pMusicController->LocationCallback = MusicCallBackLocation05;
    m_pMusicController->StoppedCallback = MusicCallBackStopped05;
    m_pMusicController->IdleCallback = MusicCallBackIdle05;
}

// 0x003f0e68: ZHM3LevelControlM05::End (20 bytes)
void ZHM3LevelControlM05::End() {
    ZHM3LevelControl::End();
}

// 0x003f0e7c: ZHM3LevelControlM05::CopyData (20 bytes)
void ZHM3LevelControlM05::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003f0e90: ZHM3LevelControlM05::HitmanPickupItem (168 bytes)
void ZHM3LevelControlM05::HitmanPickupItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Necklace")) {
        m_bNecklacePickedUp = true;
        if (!m_bWifeBurned) {
            ZHM3Actor *pWife = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rWitnessWife));
            if (pWife) {
                pWife->SetVariantId(5);
                IDraw::Instance().RemoveBaseGeom(pWife->m_pBaseGeom, true);
            }
        }
        m_pMusicController->EventMusic(eAction3End, 1);
    }
    return;
}

// 0x003f0f38: ZHM3LevelControlM05::HitmanDropItem (8 bytes)
void ZHM3LevelControlM05::HitmanDropItem(ZItem *pItem) {}

// 0x003f0f40: ZHM3LevelControlM05::HitmanUseItem (8 bytes)
void ZHM3LevelControlM05::HitmanUseItem(ZItem *pItem) {}

// 0x003f0f48: ZHM3LevelControlM05::HitmanDied (64 bytes)
void ZHM3LevelControlM05::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
    m_pBaseGeom->SendCommand(ZMSG_M05_StopCars, 0, static_cast<ZGEOM *>(0));
}

// 0x003f0f88: ZHM3LevelControlM05::CharacterKilled (216 bytes)
void ZHM3LevelControlM05::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    ZGEOM *pCharacter = ZGEOM::RefToPtr(rCharacter);
    if (rCharacter == m_rWitness) {
        if (m_pMusicController->m_lCurrentLocationId == 10) {
            m_pMusicController->EventMusic(eHarpMixed, 3);
        } else {
            m_pMusicController->EventMusic(eScaryIntro, 3);
        }
    } else if (stristr(BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "FBI")) {
        int iKilled = m_KilledFBIGuards;
        m_KilledFBIGuards = iKilled + 1;
        if (iKilled >= 3 && iKilled < 98) {
            GetMoreGuards();
            m_KilledFBIGuards = 100;
        }
    }
}

// 0x003f1060: ZHM3LevelControlM05::FrameUpdate (548 bytes)
void ZHM3LevelControlM05::FrameUpdate() {
    if (m_eState == eGClosing) {
        M33 m0;
        V3 v0;
        float fFrameNr = Animate(m_fGarageAnimTime, m0, v0);
        m_pGarageGeom->SetMatPos(m0, v0);
        m_fGarageAnimTime += g_pSysInterface->DeltaFrameTime;
        if (fFrameNr == -1.0f) {
            m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionShow), 0, 0);
            ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
            if (pDoorSound) {
                pDoorSound->SendCommand(pDoorSound, m_msgDeactivate, 0);
            }
            m_eState = eGClosed;
        }
    } else if (m_eState == eGOpening) {
        M33 m0;
        V3 v0;
        float fFrameNr = Animate(m_fGarageAnimTime, m0, v0);
        m_pGarageGeom->SetMatPos(m0, v0);
        m_fGarageAnimTime -= g_pSysInterface->DeltaFrameTime;
        if (fFrameNr == 0.0f) {
            m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionShow), 0, 0);
            ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
            if (pDoorSound) {
                pDoorSound->SendCommand(pDoorSound, m_msgDeactivate, 0);
            }
            m_eState = eGOpened;
            g_pSysInterface->m_pEngineData->m_pPathfinder4Data->OpenLinks(m_vGaragePathfinderLinksBoxMin, m_vGaragePathfinderLinksBoxMax, 0xffff);
        }
    }
    if (m_pDonutCrate && m_pDonutHack) {
        M33 m0;
        V3 p0;
        m_pDonutCrate->GetMainItemRootTM(m0, p0);
        m_pDonutHack->SetRootTM(m0, p0);
    }
    ZHM3LevelControl::FrameUpdate();
    BurnWife();
}

// 0x003f1284: ZHM3LevelControlM05::GetMoreGuards (180 bytes)
void ZHM3LevelControlM05::GetMoreGuards() {
    if (m_bGetMoreGuards) {
        ZHM3Actor *pCameraGuard01 = ref_cast<ZHM3Actor>(m_rCameraGuard01);
        ZHM3Actor *pCameraGuard02 = ref_cast<ZHM3Actor>(m_rCameraGuard02);
        if (pCameraGuard01->IsAwake() || pCameraGuard02->IsAwake()) {
            m_bGetMoreGuards = false;
            m_pBaseGeom->SendCommand(ZMSG_M05_CallForSupport, 0, static_cast<ZGEOM *>(0));
            m_pMusicController->EventMusic(eSuspenseFast, 1);
        }
    }
    return;
}

// 0x003f1338: ZHM3LevelControlM05::OnHitmanBreakUtilBox (72 bytes)
void ZHM3LevelControlM05::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    ZGEOM *pBaseGeom = m_pBaseGeom;
    REF rObject = pObject->GetRef();
    pBaseGeom->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
}

// 0x003f1380: ZHM3LevelControlM05::OnUtilBoxRepaired (72 bytes)
void ZHM3LevelControlM05::OnUtilBoxRepaired(ZGEOM *pObject) {
    ZGEOM *pBaseGeom = m_pBaseGeom;
    REF rObject = pObject->GetRef();
    pBaseGeom->SendCommand(ZMSG_UtilBoxRepaired, &rObject, 0);
}

// 0x003f13c8: ZHM3LevelControlM05::OnHitmanReloadWeapon (252 bytes)
void ZHM3LevelControlM05::OnHitmanReloadWeapon(ZItem *pWeapon) {
    if (!stristr(BaseGeomName(pWeapon->m_pBaseGeom), "Airgun")) {
        return;
    }
    if (!IsGeomType<ZItemWeapon>(pWeapon)) {
        return;
    }
    ZItemTemplateAmmo *pAmmoTemplate = static_cast<ZItemWeapon *>(pWeapon)->GetAmmoTemplate();
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZHM3ItemAmmo *pAmmo;
    uint32 pAmmoLeft;
    if (pAmmoTemplate
        && (pAmmo = pHitman->GetInventoryAmmo(pAmmoTemplate))
        && (pAmmoLeft = pAmmo->GetNrProjectiles()) < 2
        && m_rDarts) {
        GetHM3GameData()->GetHitman()->SendCommand(static_cast<ZMSG>(m_msgRemoveItemFromInventory), reinterpret_cast<void *>(m_rDarts), 0);
    }
}

// 0x003f14c4: ZHM3LevelControlM05::CanHitmanOperateGenericAction (448 bytes)
bool ZHM3LevelControlM05::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    ZGEOM *pActionObject = pAction->m_pBaseGeom;
    if (pActionObject
        && IsGeomType<ZItem>(pActionObject)
        && stristr(BaseGeomName(pActionObject->m_pBaseGeom), "Panties_Item")) {
        bHandled = true;
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        V3 s1;
        V3 s0 = { 90.0f, 90.0f, 90.0f };
        s0[1] = GetHM3GameData()->GetHitman()->GetCenterHeight();
        pActionObject->GetRootTM(m1, p1);
        pActionObject->GetCen(p0);
        pActionObject->GetSize(s1);
        s1[1] += 20.0f;
        vmmul(p0, m1);
        vadd(p1, p0);
        GetHM3GameData()->GetHitman()->GetRootCenter(m0, p0);
        int32 lResult = rectBoxColi(m0, p0, s0, m1, p1, s1);
        return lResult != 0;
    }
    return false;
}

// 0x003f1684: ZHM3LevelControlM05::Animate (236 bytes)
float ZHM3LevelControlM05::Animate(float fTime, float *m0, float *v0) {
    float fFrame = m_GarageAnim.Run(fTime, m0, v0, -1.0f);
    V3 vHolyHackfestBatman;
    mmmul(m0, m_mGarageDoorOffset);
    vadd(v0, m_vGarageDoorOffset);
    zmath::vset(vHolyHackfestBatman, 0.0f, 150.407f, 164.82f);
    vsub(v0, vHolyHackfestBatman);
    return fFrame;
}

// 0x003f1770: ZHM3LevelControlM05::OpenGarage (240 bytes)
OBM_FN bool ZHM3LevelControlM05::OpenGarage() {
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGarageDoorAction));
    if (m_eState == eGOpened || m_eState == eGOpening || m_eState == eGClosing) {
        return false;
    }
    m_eState = eGOpening;
    m_fGarageAnimTime = m_GarageAnim.GetFrameEnd() * 0.04f;
    pAction->SetNames("CloseGarageDoor", "Close Garage Door");
    pAction->SetMessage(ZMSG_M05_CloseGarageDoor);
    m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionHide), 0, 0);
    ZGEOM *pGarageDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pGarageDoorSound) {
        pGarageDoorSound->SendCommand(pGarageDoorSound, m_msgActivate, 0);
    }
    return true;
}

// 0x003f1860: ZHM3LevelControlM05::CloseGarage (272 bytes)
OBM_FN bool ZHM3LevelControlM05::CloseGarage() {
    REF rDoorAction = m_rGarageDoorAction;
    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rDoorAction);
    if (m_eState == eGClosed || m_eState == eGClosing || m_eState == eGOpening) {
        return false;
    }
    m_eState = eGClosing;
    m_fGarageAnimTime = 0.0f;
    ZAction *pAction = static_cast<ZAction *>(pEvent);
    if (pAction) {
        pAction->SetNames("OpenGarageDoor", "Open Garage Door");
        pAction->SetMessage(ZMSG_M05_OpenGarageDoor);
    }
    m_pGarageDoorActionArea->SendCommand(static_cast<ZMSG>(m_msgActionHide), 0, 0);
    ZGEOM *pDoorSound = ZGEOM::RefToPtr(m_rGarageDoorSound);
    if (pDoorSound) {
        pDoorSound->SendCommand(pDoorSound, m_msgActivate, 0);
    }
    PF4::ZInterface *pPF = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    pPF->CloseLinks(m_vGaragePathfinderLinksBoxMin, m_vGaragePathfinderLinksBoxMax, 0xffff);
    return true;
}

// 0x003f1970: MusicCallBackLocation05 (668 bytes)
eLocationCallBack MusicCallBackLocation05(ZMusicController &Control, int32 lLocation) {
    int32 previousLocation = Control.m_lPreviousLocationId;
    if (Control.m_bPlaying) {
        Control.GetCurrentMusic();
    }
    switch (lLocation) {
    case 0:
        if (Control.m_bPlaying) {
            ZMusicController::SPlayListEntry Entry = Control.m_CurrentMusic;
            if (Entry.m_lFlags & ZMusicController::PLF_LocationList) {
                Control.StopCurrentMusic(10.0f);
            }
        }
        Control.ClearPlayList(ZMC_LOCATION);
        Control.ClearPlayList(ZMC_EVENT);
        return LC_NoBackupList;
    case 2:
        if (Control.m_bPlaying || previousLocation != 0) {
            return LC_NoMusicChange;
        }
        return Control.AddGeneralLocationMusicToPlaylist(eBeforeTheStorm, 0, 0.0f, 4.0f);
    case 3:
        if (previousLocation != 11 || Control.m_bPlaying) {
            if (previousLocation != 1) {
                break;
            }
        }
        return Control.AddGeneralLocationMusicToPlaylist(eAmbientLight, 0, 0.0f, 4.0f);
    case 4:
    case 10:
        return Control.AddGeneralLocationMusicToPlaylist(eAmbientBeats, 0, 0.0f, 4.0f);
    case 5:
        return Control.AddGeneralLocationMusicToPlaylist(eScaryIntro, 0, 0.0f, 4.0f);
    case 6: {
        const char *pSuitName = BaseGeomName(GetHM3GameData()->GetHitman()->m_pCurrentSuit->m_pBaseGeom);
        if (stristr(pSuitName, "garbage") && Control.TimesPlayed(eScaryNoIntro) < 2) {
            return Control.AddGeneralLocationMusicToPlaylist(eScaryNoIntro, 0, 0.0f, 4.0f);
        }
        return LC_NoMusicChange;
    }
    case 8: {
        const char *pSuitName = BaseGeomName(GetHM3GameData()->GetHitman()->m_pCurrentSuit->m_pBaseGeom);
        if (!stristr(pSuitName, "garbage") && Control.TimesPlayed(eScaryNoIntro) < 2) {
            return Control.AddGeneralLocationMusicToPlaylist(eScaryNoIntro, 0, 0.0f, 4.0f);
        }
        return LC_NoMusicChange;
    }
    case 9:
        return Control.AddGeneralLocationMusicToPlaylist(eScaryShort3, 0, 0.0f, 4.0f);
    }
    return LC_NoMusicChange;
}

// 0x003f1c0c: ZHM3LevelControlM05::DisguiseUsed (200 bytes)
void ZHM3LevelControlM05::DisguiseUsed(REF rDisguise) {
    ZHM3LevelControl::DisguiseUsed(rDisguise);
    const char *pName = BaseGeomName(ZGEOM::RefToPtr(rDisguise)->m_pBaseGeom);
    if (!strcmp(pName, "HitmanAs!Clown_01")) {
        m_pMusicController->EventMusic(eAmbZone, 0);
    } else if (!strcmp(pName, "HitmanAs!PoolCleaner_01")) {
        m_pMusicController->EventMusic(eBeforeTheStorm, 0);
    } else if (!strcmp(pName, "HitmanAs!GarbageMan_01")) {
        m_pMusicController->EventMusic(eHunterIntro, 0);
    } else {
        strcmp(pName, "HitmanAs!CatererMale_01");
    }
}

// 0x003f1cd4: ZHM3LevelControlM05::SetEmitterPosDir (396 bytes)
void ZHM3LevelControlM05::SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId) {
    if (!rActor) {
        return;
    }
    if (!rEffect) {
        return;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    ZGROUP *pEffectGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rEffect));
    if (!pActor) {
        return;
    }
    if (!pEffectGroup) {
        return;
    }
    M33 mEmit;
    V3 vEmit;
    V3 vOffset;
    M33 mRot;
    mreset(mEmit);
    vreset(vEmit);
    pActor->GetBoneMatPos(mEmit, vEmit, lBoneId);
    if (lBoneId == HEAD) {
        zmath::vset(vOffset, 13.0f, 0.0f, 1.0f);
    } else {
        vreset(vOffset);
    }
    vmmul(vOffset, vOffset, mEmit);
    vadd(vEmit, vOffset);
    pActor->GetRootMatPos(mEmit, vEmit);
    mrotaxis(90.0f, mEmit[3], mEmit[4], mEmit[5], mRot);
    mmmul(mEmit, mRot);
    mreset(mEmit);
    pEffectGroup->SetRootTM(mEmit, vEmit);
}

// 0x003f1e60: ZHM3LevelControlM05::ResetGasolineAndBurnEmitters (280 bytes)
void ZHM3LevelControlM05::ResetGasolineAndBurnEmitters() {
    m_bBurnWife = false;
    m_bSwapWifeModel = true;
    m_fTimeEmitBurnWife = 0.0f;
    m_fTimeBurnWife = 0.0f;
    m_fTimeSmokeWife = 0.0f;
    if (&m_lBurnFireEmitters) {
        RefRun run;
        (&m_lBurnFireEmitters)->RunInitNxtRef(&run);
        REF rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rEmitter) {
                m_pBaseGeom->SendCommand(rEmitter, m_msgDeactivate, 0);
            }
            rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&run);
        }
    }
    if (&m_lBurnSmokeEmitters) {
        RefRun run;
        (&m_lBurnSmokeEmitters)->RunInitNxtRef(&run);
        REF rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rEmitter) {
                m_pBaseGeom->SendCommand(rEmitter, m_msgDeactivate, 0);
            }
            rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&run);
        }
    }
}

// 0x003f1f78: ZHM3LevelControlM05::BurnWife (616 bytes)
void ZHM3LevelControlM05::BurnWife() {
    if (!m_rWitnessWife) {
        return;
    }
    ZHM3Actor *pWife = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rWitnessWife));
    if (!pWife) {
        return;
    }
    if (m_bBurnWife) {
        if (&m_lBurn) {
            RefRun run;
            (&m_lBurn)->RunInitNxtRef(&run);
            REF rEmitter = (&m_lBurn)->RunNxtRef(&run);
            uint8 iBone = 0;
            while (run._RunPtr) {
                if (rEmitter) {
                    SetEmitterPosDir(m_rWitnessWife, rEmitter, GetWifeBurnBones(iBone++));
                }
                rEmitter = (&m_lBurn)->RunNxtRef(&run);
            }
        }
    }
    float fTime = g_pSysInterface->FrameTime;
    if (m_bBurnWife && m_fTimeEmitBurnWife < fTime) {
        if (fTime < m_fTimeBurnWife) {
            if (&m_lBurnFireEmitters) {
                RefRun run;
                (&m_lBurnFireEmitters)->RunInitNxtRef(&run);
                REF rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&run);
                while (run._RunPtr) {
                    if (rEmitter) {
                        m_pBaseGeom->SendCommand(rEmitter, m_msgActivate, 0);
                    }
                    rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&run);
                }
            }
        }
        if (fTime < m_fTimeSmokeWife) {
            if (&m_lBurnSmokeEmitters) {
                RefRun run;
                (&m_lBurnSmokeEmitters)->RunInitNxtRef(&run);
                REF rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&run);
                while (run._RunPtr) {
                    if (rEmitter) {
                        m_pBaseGeom->SendCommand(rEmitter, m_msgActivate, 0);
                    }
                    rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&run);
                }
            }
            if (pWife->IsDead()) {
                m_fNewEmitTime += 0.05f;
            }
        }
        m_fTimeEmitBurnWife = fTime + m_fNewEmitTime;
    }
}

// 0x003f21e0: ZHM3LevelControlM05::GetWifeBurnBones (120 bytes)
uint32 ZHM3LevelControlM05::GetWifeBurnBones(uint8 i) {
    switch (i) {
    case 0:
        return 14;
    case 1:
        return 19;
    case 2:
        return 24;
    case 3:
        return 10;
    case 4:
        return 9;
    case 5:
        return 2;
    case 6:
        return 17;
    case 7:
        return 22;
    case 8:
        return 3;
    case 9:
        return 7;
    default:
        return 14;
    }
}

// 0x003f2258: ZHM3LevelControlM05::HitmanDropDeadBody (64 bytes)
void ZHM3LevelControlM05::HitmanDropDeadBody(REF rBody, int iType) {
    if (rBody == m_rWitnessWife && !m_bNecklacePickedUp) {
        MissionFailed("/AllLevels/Interface/MissionFailed/m05_microfilmlost");
    }
}

// 0x003f2298: MusicCallBackStopped05 (48 bytes)
eStoppedCallBack MusicCallBackStopped05(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == eSecretInvasion) {
        Control.EventMusic(eHarpLoop, 0);
    }
    return MU_Ok;
}

// 0x003f22c8: MusicCallBackIdle05 (100 bytes)
eIdleCallBack MusicCallBackIdle05(ZMusicController &Control) {
    if (!Control.m_bPlaying && Control.m_lCurrentLocationId == 3) {
        if (Control.m_PreviousMusicId == eAmbientLight) {
            Control.AddGeneralLocationMusicToPlaylist(eAmbientDark, 0, 0.0f, 4.0f);
            return IC_PlayLocationMusic;
        } else if (Control.m_PreviousMusicId == eAmbientDark) {
            Control.AddGeneralLocationMusicToPlaylist(eAmbientLight, 0, 0.0f, 4.0f);
            return IC_PlayLocationMusic;
        }
    }
    return IC_ResetIdleList;
}

// 0x003f232c: __static_initialization_and_destruction_0 (1016 bytes)

// 0x003f2724: global constructors keyed to m_rDonutCrate (28 bytes)

// 0x003f2740: global destructors keyed to m_rDonutCrate (28 bytes)

// 0x0047752c: ZHM3LevelControlM05::~ZHM3LevelControlM05 (180 bytes)
ZHM3LevelControlM05::~ZHM3LevelControlM05() {}

// 0x004775e0: ZHM3LevelControlM05::~ZHM3LevelControlM05 (196 bytes)
// The deleting destructor is generated from the definition above.

// 0x004776a4: ZHM3LevelControlM05::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM05::GetProperties() const {
    return Info;
}

// 0x004776b0: ZFactoryProducer<ZHM3LevelControlM05>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM05>::Create(ZROUTCLASSINFO &);

