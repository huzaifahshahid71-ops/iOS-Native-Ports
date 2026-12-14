#include "engine/system/actions_new.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zprimitive.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/levelcontrol/rating.h"
#include "hitman3/levelcontrol/money.h"
#include "engine/system/sysinput.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "hitman3/hitman3/hm3audioevents.h"
#include "engine/drawing/renderbase.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/serializerlib/serializerstream.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/gui/osd.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/gui/menu/elements/hm3textblocks.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/rendervideo/basevideo.h"
#include "hitman3/characters/hm3actoractions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

sStatStruct ZHM3LevelControl::m_stats;
int g_lNotifyWitnessAdded = 0;

static const char *HitmanLevelControlDefsDebug =
    "Debug={CompleteLevel=& tap(kb,c) hold(kb,lshift);"
    "FailLevel=& tap(kb,f) hold(kb,lshift);"
    "};";
static Action::ZStaticBinds HitmanLevelControlDefsBinding(HitmanLevelControlDefsDebug);
static Action::ZHandle a_completeLevel("CompleteLevel");
static Action::ZHandle a_FailLevel("FailLevel");
ZMessageResolver ZHM3LevelControl::s_msgStealTape("StealTape");
ZROUTCLASSINFO ZGEOM_NotorietyPapers_ClassInfo("ZGEOM_NotorietyPapers", sizeof(ZNotorietyPapers), 0, "NotorietyPapers", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZNotorietyPapers> ZNotorietyPapers_Producer("ZGEOM_NotorietyPapers", ZGEOM_NotorietyPapers_ClassInfo);
ZFactoryProducer<ZNotorietyPapers> ZNotorietyPapers_Producer2("NotorietyPapers", ZGEOM_NotorietyPapers_ClassInfo);
ZROUTCLASSINFO ZGEOM_PostMissionPF_ClassInfo("ZGEOM_PostMissionPF", sizeof(ZPostMissionPF), 0, "PostMissionPF", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZPostMissionPF> ZPostMissionPF_Producer("ZGEOM_PostMissionPF", ZGEOM_PostMissionPF_ClassInfo);
ZFactoryProducer<ZPostMissionPF> ZPostMissionPF_Producer2("PostMissionPF", ZGEOM_PostMissionPF_ClassInfo);

template <>
inline ZIntHash<uint32>::ZIntHash(uint32 lMinSize) : ZHash<int32, uint32>(lMinSize) {}

enum { ZMSG_HitmanDied = 0x81d };
struct _zmsg_hitmanchangeclothes {
    REF rhmas;
};
typedef _zmsg_hitmanchangeclothes zmsg_hitmanchangeclothes;

template <> ZHM3ItemTemplateWeapon *ref_cast<ZHM3ItemTemplateWeapon>(REF ref);

using namespace Audio::Definitions::Project::Music;

// 0x003db1dc: ZHM3LevelControl::IsContainerAllowedHere (356 bytes)
bool ZHM3LevelControl::IsContainerAllowedHere(REF rItem) {
    ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
    if (!pItem || !IsGeomType<ZHM3ItemContainer>(pItem))
        return true;
    V3 pos;
    V3 localPos;
    pItem->GetWorldPosition(pos);
    if (&m_rtSuitcaseBoxes) {
        RefRun RRun;
        static_cast<REFTAB *>(&m_rtSuitcaseBoxes)->RunInitNxtRef(&RRun);
        REF r = static_cast<REFTAB *>(&m_rtSuitcaseBoxes)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pBox = ZGEOM::RefToPtr(r);
            if (pBox && IsGeomType<ZBoxPrimitive>(pBox)) {
                v3copy(localPos, pos);
                pBox->GetLocalPoint(localPos);
                if (pBox->CheckPointInside(localPos, 0.0f))
                    return true;
            }
            r = static_cast<REFTAB *>(&m_rtSuitcaseBoxes)->RunNxtRef(&RRun);
        }
    }
    return false;
}

// 0x003db340: ZHM3LevelControl::MissionCompleted (244 bytes)
OBM_FN void ZHM3LevelControl::MissionCompleted() {
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(true, true);
    GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
    TIMETYPE ttCurTime = g_pSysInterface->ActualTime();
    if (g_ttLastVideoEndTime.secs) {
        const TIMETYPE &ttDelta = ttCurTime - g_ttLastVideoEndTime;
        g_ttLastVideoEndTime = 0;
        if (static_cast<float>(ttDelta) < 0.5f)
            MissionCompleted2();
    }
    m_PFFadeDir = 2;
}

// 0x003db434: ZHM3LevelControl::CalculateExtraStats (8 bytes)
void ZHM3LevelControl::CalculateExtraStats() {}

// 0x003db43c: ZHM3LevelControl::MissionCompleted2 (1828 bytes)
void ZHM3LevelControl::MissionCompleted2() {
    SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE,
                          SysInput::instance->m_iActiveController)
        ->StopHaptics();
    GetHM3GameData()->GetEventCamera()->Remove_Existing_EventCam();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZRatingSystem *pRatingSystem = GetHM3GameData()->GetRatingSystem();
    int32 iCustomWeaponsInStorage = 0;
    if (m_pNormalWeaponStorage) {
        m_pNormalWeaponStorage->EmptyStorage(pLevelLinking);
        iCustomWeaponsInStorage = m_pNormalWeaponStorage->NrOfCustomWeaponsInStorage();
    }
    if (m_pSmuggleWeaponStorage) {
        m_pSmuggleWeaponStorage->EmptyStorage(pLevelLinking);
        iCustomWeaponsInStorage += m_pSmuggleWeaponStorage->NrOfCustomWeaponsInStorage();
    }
    if (pLevelLinking->GetCurrentLevelNum() != LEVEL_M00)
        EmptyHMInventory();
    m_stats.lMainTargetNumber = 0;
    m_stats.lCurrentLevel = pLevelLinking->GetCurrentLevelNum();
    m_stats.lShotsMissed = m_stats.lShotsFired - m_stats.lShotsHit;
    sStatStruct oldStats;
    pLevelLinking->GetStatistics(m_stats.lCurrentLevel, oldStats);
    if (&m_rtWitnesses) {
        RefRun RRun;
        (&m_rtWitnesses)->RunInitNxtRef(&RRun);
        REF r = (&m_rtWitnesses)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZHM3Actor *pWitness = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(r));
            if (!pWitness->IsDead())
                m_stats.lWitnesses++;
            r = (&m_rtWitnesses)->RunNxtRef(&RRun);
        }
    }
    for (int32 i = 0; i < 6; i++) {
        ZGEOM *pKilledWith = ZGEOM::RefToPtr(m_arTargetsKilledWith[i]);
        if (pKilledWith && IsGeomType<ZHM3Item>(pKilledWith))
            m_stats.alTargetKilledWith[i] = static_cast<ZHM3Item *>(pKilledWith)->GetHM3ItemType();
        else if (pKilledWith && IsGeomType<ZHM3ItemWeapon>(pKilledWith))
            m_stats.alTargetKilledWith[i] = static_cast<ZHM3ItemWeapon *>(pKilledWith)->GetHM3ItemType();
        else
            m_stats.alTargetKilledWith[i] = eHM3NoType;
    }
    ZHM3ItemTemplateWeapon *pWeapon = GetMostUsedWeapon();
    if (pWeapon) {
        m_stats.ePreferredWeapon = pWeapon->GetHM3ItemType();
        if (uint32 *piKills = m_WeaponsUsedToKill.Get(pWeapon->GetRef()))
            m_stats.lPreferredWeaponKills = *piKills;
    }
    m_stats.lNoisyShots = GetNoisyShots();
    CalculateExtraStats();
    m_stats.lCustomWeaponsLeftOnLevel =
        m_iCustomWeaponsStart - (GetCustomWeaponsInventoryCount() + iCustomWeaponsInStorage);
    m_stats.lDisguisesUsed = m_iNumDisguisesUsed;
    m_stats.lTime = g_pSysInterface->FrameTime.secs;
    if (GetHM3GameData()->GetHitman()->GetCurrentSuit()
        != GetHM3GameData()->GetHitman()->GetHMAsHM())
        m_stats.lSuitLeftOnLevel = 1;
    else
        m_stats.lSuitLeftOnLevel = 0;
    m_stats.lRatingScore = pRatingSystem->CalculateRating(&m_stats);
    m_stats.eSpecial = pRatingSystem->CalculateSpecialRating(&m_stats);
    ZMoneySystem *pMoneySystem = GetHM3GameData()->GetMoneySystem();
    uint32 iObjectiveMoney = pMoneySystem->CalculateObjectiveMoney(&m_stats);
    uint32 iRatingMoney = pRatingSystem->GetRatingMoney(
        static_cast<EViolenceRating>(m_stats.eViolence),
        static_cast<ENoiseRating>(m_stats.eNoise),
        static_cast<ESpecialRating>(m_stats.eSpecial));
    int32 iExpenses = pMoneySystem->CalculateExpenses(&m_stats);
    m_stats.lMoney = iObjectiveMoney + iRatingMoney - iExpenses;
    int32 iNotoriety = GetHM3GameData()->GetNotorietySystem()->CalculateNotoriety(&m_stats);
    if (pLevelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore) {
        pLevelLinking->IncMoney(iRatingMoney);
        int32 iObjectiveMinusExpenses = iObjectiveMoney - iExpenses;
        int32 iOldObjectiveMinusExpenses = oldStats.lMoney - pRatingSystem->GetRatingMoney(static_cast<EViolenceRating>(oldStats.eViolence), static_cast<ENoiseRating>(oldStats.eNoise), static_cast<ESpecialRating>(oldStats.eSpecial));
        if (iOldObjectiveMinusExpenses < iObjectiveMinusExpenses)
            pLevelLinking->IncMoney(iObjectiveMinusExpenses - iOldObjectiveMinusExpenses);
        if (iNotoriety < oldStats.lNotoriety)
            pLevelLinking->IncNotoriety(iNotoriety);
        else
            pLevelLinking->IncNotoriety(oldStats.lNotoriety);
    } else {
        pLevelLinking->IncMoney(iObjectiveMoney);
        pLevelLinking->IncMoney(iRatingMoney);
        pLevelLinking->IncMoney(-iExpenses);
        pLevelLinking->IncNotoriety(iNotoriety);
    }
    m_stats.lTotalNotoriety = pLevelLinking->GetNotoriety();
    if (pLevelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore) {
        if (oldStats.lMoney < m_stats.lMoney || iNotoriety < oldStats.lNotoriety) {
            sStatStruct newStats;
            newStats = m_stats;
            if (newStats.lMoney < oldStats.lMoney)
                newStats.lMoney = oldStats.lMoney;
            if (oldStats.lNotoriety < newStats.lNotoriety)
                newStats.lNotoriety = oldStats.lNotoriety;
            pLevelLinking->SetStatistics(newStats);
        }
    } else {
        pLevelLinking->SetStatistics(m_stats);
    }
    DebugDumpStatistics();
    pLevelLinking->CompleteCurrentLevel();
    pLevelLinking->SetLastCompletedLevelStats(m_stats);
    if (pLevelLinking->IsGameInProgress()) {
        zstring sFileName = pLevelLinking->GetNextSceneName();
        g_pEngineData->UnloadScene();
        g_pEngineData->LoadScene(sFileName.c_str());
    } else {
        g_pEngineData->UnloadScene();
    }
    static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->KeepSave();
}

// 0x003dbb60: ZHM3LevelControl::DebugDumpStatistics (40 bytes)
void ZHM3LevelControl::DebugDumpStatistics() {
    g_pSysInterface->GetOption("SaveStats", 0);
}

// 0x003dbb88: ZHM3LevelControl::ObjectiveExists (40 bytes)
// Objectives are owned by the briefing control embedded in the game data.
bool ZHM3LevelControl::ObjectiveExists(int32 iObjective, bool bIncludeHidden) {
    ZHM3GameData *gameData = GetHM3GameData();
    ZHM3BriefingControl *briefingControl = gameData->GetBriefingControl();
    bool exists = briefingControl->ObjectiveExists(iObjective, bIncludeHidden);
    return exists;
}

// 0x003dbbb0: ZHM3LevelControl::IsObjectiveCompleted (36 bytes)
bool ZHM3LevelControl::IsObjectiveCompleted(int32 iObjective) {
    return GetHM3GameData()->GetBriefingControl()->IsObjectiveCompleted(iObjective);
}

// 0x003dbbd4: ZHM3LevelControl::ZHM3LevelControl (296 bytes)
ZHM3LevelControl::ZHM3LevelControl()
    : m_fHitmanDiedAt(0.0f), m_pMusicController(new ZMusicController()), m_rHitmanChangeClothesSubscribers(2, 0), m_WeaponsUsedToKill(0x80), m_WeaponsFired(0x80), m_iNumWeaponsUsed(0), m_iNumDisguisesUsed(0), m_bTapeStolen(false), m_iCustomWeaponsStart(0), m_HarmedCharacters(0x40, 0), m_fTimeSinceLastOneliner(0), m_lObjectiveHiddenFlags(0), m_lObjectiveCompletedFlags(0), m_bShowNotoriety(false), m_pNormalWeaponStorage(0), m_pSmuggleWeaponStorage(0), m_rBreathEmitter(0), m_rWaterSplashParticleSystem(0) {
    memset(m_arTargets, 0, sizeof(m_arTargets));
    memset(m_arTargetsKilledWith, 0, sizeof(m_arTargetsKilledWith));
    GetHM3GameData()->SetLevelControl(this);
}

// 0x003dbcfc: ZHM3LevelControl::Init (108 bytes)
void ZHM3LevelControl::Init() {
    MusicInit();
    float *pNormal = m_vN;
    zmath::vset(pNormal, 0.0f, 1.0f, 0.0f);
    memset(&m_stats, 0, sizeof(sStatStruct));
    m_iSyringeUsed_HeartAttack = 2;
    m_iSyringeUsed_Poison = 2;
    m_iSyringeUsed_Anastetic = 2;
}

// 0x003dbd68: ZHM3LevelControl::Init2 (80 bytes)
void ZHM3LevelControl::Init2() {
    RegisterAudioEvents();
    g_pSysInterface->WindowFirst->SetMaxFrameInterval(2);
    SubscribeHitmanChangeClothes(m_pBaseGeom->GetRef());
}

// 0x003dbdb8: ZHM3LevelControl::PostInit2 (1112 bytes)
OBM_FN void ZHM3LevelControl::PostInit2() {
    SetupPostFilters();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    bool bCompleted = pLevelLinking->IsCompleted(pLevelLinking->GetCurrentLevelNum());
    pLevelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore = bCompleted;
    if (!g_pEngineData->m_LoadingGame) {
        if (strcmp(pLevelLinking->GetCurrentLevelName(), "M00") != 0
            && strcmp(pLevelLinking->GetCurrentLevelName(), "M13") != 0
            && pLevelLinking->GetDifficulty() > 0)
            m_bShowNotoriety = true;
        else
            m_bShowNotoriety = false;
        ZMSG msgRemItemFromInv = g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0);
        if (&m_BeginningItems) {
            RefRun RRun;
            bool bItemAttachedToHand = false;
            static_cast<REFTAB *>(&m_BeginningItems)->RunInitNxtRef(&RRun);
            REF rRef = static_cast<REFTAB *>(&m_BeginningItems)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pItem = ZGEOM::RefToPtr(rRef);
                GetHM3GameData()->GetHitman()->AddItemToInventory(rRef);
                if (pItem && IsGeomType<ZHM3ItemTemplateWeapon>(pItem)
                    && static_cast<ZHM3ItemTemplateWeapon *>(pItem)->GetItemSize() == ITEMSIZE_LARGE) {
                    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(
                        GetHM3GameData()->GetHitman()->GetItemInInventory(
                            static_cast<ZHM3ItemTemplateWeapon *>(pItem)->GetHM3ItemType()));
                    if (GetHM3GameData()->GetLevelControl()->HitmanWeaponStorageExists(true)) {
                        GetHM3GameData()->GetHitman()->SendCommand(
                            msgRemItemFromInv, reinterpret_cast<void *>(pWeapon->GetRef()), 0);
                        pWeapon->SetItemOwner(0, 0, true, true);
                        pWeapon->SetState(IS_NORMAL, 0);
                        AddWeaponToHitmanWeaponStorage(pWeapon, true);
                    } else if (!bItemAttachedToHand) {
                        GetHM3GameData()->GetHitman()->AttachRHandItem(pWeapon->GetRef());
                        if (GetHM3GameData()->GetOSD())
                            GetHM3GameData()->GetOSD()->ActionGetItem(
                                ZHM3ItemTool::GetHM3Type(pItem->Name()));
                        bItemAttachedToHand = true;
                    }
                }
                rRef = static_cast<REFTAB *>(&m_BeginningItems)->RunNxtRef(&RRun);
            }
        }
        int32 iCustomWeaponsInStorage = 0;
        if (GetHM3GameData()->GetLevelControl()->HitmanWeaponStorageExists(true) && m_pNormalWeaponStorage)
            iCustomWeaponsInStorage = m_pNormalWeaponStorage->NrOfCustomWeaponsInStorage();
        m_iCustomWeaponsStart = GetCustomWeaponsInventoryCount() + iCustomWeaponsInStorage;
        m_iActorCount = CalcActorCount();
    }
    ZNotorietySystem *pNotorietySystem = GetHM3GameData()->GetNotorietySystem();
    int32 iCurrentLevel = pLevelLinking->GetCurrentLevelNum();
    pLevelLinking->SetNotoriety(0);
    if (pLevelLinking->GetDifficulty() > 0 && iCurrentLevel > 0) {
        int32 i = 0;
        do {
            sStatStruct stats;
            pLevelLinking->GetStatistics(i, stats);
            pLevelLinking->IncNotoriety(stats.lNotoriety);
            switch (stats.lBribesBought) {
            case 0:
                break;
            case 1:
                pLevelLinking->IncNotoriety(pNotorietySystem->GetModifiers()->iBribeInnocent);
                break;
            case 2:
                pLevelLinking->IncNotoriety(pNotorietySystem->GetModifiers()->iBribePolice);
                break;
            case 3:
                pLevelLinking->IncNotoriety(pNotorietySystem->GetModifiers()->iNewIdentity);
                break;
            }
            i++;
        } while (i < iCurrentLevel);
    }
}

// 0x003dc210: ZHM3LevelControl::End (72 bytes)
void ZHM3LevelControl::End() {
    delete m_pMusicController;
    m_pMusicController = 0;
}

// 0x003dc258: ZHM3LevelControl::CopyData (44 bytes)
void ZHM3LevelControl::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl *source = static_cast<ZHM3LevelControl *>(pSource);
    m_fHitmanDiedAt = source->m_fHitmanDiedAt;
    memcpy(&m_stats, &source->m_stats, sizeof(sStatStruct));
}

// 0x003dc284: ZHM3LevelControl::Command (60 bytes)
int32 ZHM3LevelControl::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgStealTape) {
        m_stats.lCaughtOnTape = 0;
    }
    m_pMusicController->Command(Msg, pData);
    return 0;
}

// 0x003dc2c0: ZHM3LevelControl::GetWaterSplashParticlesystem (8 bytes)
REF ZHM3LevelControl::GetWaterSplashParticlesystem() { return m_rWaterSplashParticleSystem; }

// 0x003dc2c8: ZHM3LevelControl::PostFilterFade (316 bytes)
void ZHM3LevelControl::PostFilterFade() {
    if (m_PFFadeDir == 1) {
        m_fPFBlend -= g_pSysInterface->DeltaFrameTime;
        if (m_fPFBlend <= 0.0f) {
            m_fPFBlend = 0.0f;
            m_PFFadeDir = 0;
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            if (m_pPFSet) {
                m_pPFSet->SetfPriorityBlend(m_fPFBlend);
                int32 iPrim = 0;
                m_pPFSet->SetiPrim(iPrim);
            }
            return;
        }
        if (m_pPFSet)
            m_pPFSet->SetfPriorityBlend(m_fPFBlend);
        return;
    }
    if (m_PFFadeDir == 2) {
        if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M13)
            m_fPFBlend += g_pSysInterface->m_fActualTimeDelta;
        else
            m_fPFBlend += g_pSysInterface->DeltaFrameTime;
        if (m_fPFBlend >= 1.0f) {
            m_fPFBlend = 1.0f;
            m_PFFadeDir = 0;
            MissionCompleted2();
        }
        if (m_pPFSet)
            m_pPFSet->SetfPriorityBlend(m_fPFBlend);
    }
}

// 0x003dc404: ZHM3LevelControl::FrameUpdate (1004 bytes)
void ZHM3LevelControl::FrameUpdate() {
    PostFilterFade();
    if (m_fHitmanDiedAt > 0.0f
        && g_pSysInterface->FrameTime - m_fHitmanDiedAt > g_pSysInterface->Get_TimeMultiplier() * 7.0f)
        MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
    if (a_completeLevel.Digital()) {
        if (g_pSysInterface->GetConfiguration()->AreCheatsEnabled()) {
            for (int i = 1; i < 7; i++)
                CompleteObjective(i, true);
            MissionCompleted2();
        }
    }
    int tension = GetHM3GameData()->GetTension();
    if (tension >= 91)
        GetMusicController()->EnterActionMode();
    else
        GetMusicController()->ExitActionMode();
    if (g_pSysInterface && g_pSysInterface->WindowFirst) {
        if (g_pSysInterface->WindowFirst->GetInCutSequence())
            GetMusicController()->EnterDialog(3);
        else
            GetMusicController()->EnterDialog(4);
    }
    if (g_pSysInterface->m_pSoundDll)
        GetMusicController()->Update();
    if (m_bShowNotoriety && g_pSysInterface->FrameTime > 5.0f) {
        m_bShowNotoriety = false;
        ZHM3GameData *pGameData = GetHM3GameData();
        ZLevelLinking *pLevelLinking = pGameData->GetLevelLinking();
        ZOSD *pOSD = pGameData->GetOSD();
        if (pOSD) {
            zstring sLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info/", "PlayThroughNotoriety");
            zstring sNotoriety;
            sNotoriety.format(" %d/100", pLevelLinking->GetNotoriety());
            sLocale += sNotoriety;
            pOSD->AddInfo(sLocale.c_str(), true);
            sStatStruct sLastPlayedStat;
            if (pLevelLinking->GetStatistics(pLevelLinking->GetCurrentLevelName(), sLastPlayedStat)) {
                sLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info/", "LastMissionNotoriety");
                sNotoriety.format(" %d/100", sLastPlayedStat.lNotoriety);
                sLocale += sNotoriety;
                pOSD->AddInfo(sLocale.c_str(), true);
            }
        }
    }
}

// 0x003dc7f0: ZHM3LevelControl::LoadSave (88 bytes)
void ZHM3LevelControl::LoadSave(ISerializerStream &stream, const bool bSaving) {
    GetHM3GameData()->GetIngameMap()->LoadSaveSelfOnly(stream, bSaving);
    stream.ExchangeRaw(ZToken::Void, &m_stats, sizeof(sStatStruct));
}

// 0x003dc848: ZHM3LevelControl::LoadObject (372 bytes)
void ZHM3LevelControl::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    bool savedGame = stream.IsSavedGame();
    if (savedGame) {
        uint32 count = 0;
        stream.Exchange("m_WeaponsUsedToKill", count);
        m_WeaponsUsedToKill.Clear();
        for (uint32 index = 0; index < count; ++index) {
            int32 key = 0;
            uint32 value = 0;
            stream.Exchange("m_WeaponsUsedToKill.iNumUsed", value);
            stream.Exchange("m_WeaponsUsedToKill.rWeapon", key);
            m_WeaponsUsedToKill.Put(key, value, true);
        }
        stream.Exchange("m_WeaponsFired", count);
        m_WeaponsFired.Clear();
        for (uint32 index = 0; index < count; ++index) {
            int32 key = 0;
            uint32 value = 0;
            stream.Exchange("m_WeaponsFired.iNumUsed", value);
            stream.Exchange("m_WeaponsFired.rWeapon", key);
            m_WeaponsFired.Put(key, value, true);
        }
        m_pMusicController->Exchange(stream);
    }
}

// 0x003dc9bc: ZHM3LevelControl::SaveObject (512 bytes)
void ZHM3LevelControl::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    bool savedGame = stream.IsSavedGame();
    if (savedGame) {
        const int32 *key;
        const uint32 *piNum;
        uint32 count = m_WeaponsUsedToKill.Count();
        stream.Exchange(stream.GetToken("m_WeaponsUsedToKill"), count);
        for (uint32 index = m_WeaponsUsedToKill.First(&key, &piNum); index; index = m_WeaponsUsedToKill.Next(index, &key, &piNum)) {
            uint32 &uses = *const_cast<uint32 *>(piNum);
            stream.Exchange(stream.GetToken("m_WeaponsUsedToKill.iNumUsed"), uses);
            int32 &weapon = *const_cast<int32 *>(key);
            stream.Exchange(stream.GetToken("m_WeaponsUsedToKill.rWeapon"), weapon);
        }
        uint32 firedCount = m_WeaponsFired.Count();
        stream.Exchange(stream.GetToken("m_WeaponsFired"), firedCount);
        for (uint32 index = m_WeaponsFired.First(&key, &piNum); index; index = m_WeaponsFired.Next(index, &key, &piNum)) {
            uint32 &uses = *const_cast<uint32 *>(piNum);
            stream.Exchange(stream.GetToken("m_WeaponsFired.iNumUsed"), uses);
            int32 &weapon = *const_cast<int32 *>(key);
            stream.Exchange(stream.GetToken("m_WeaponsFired.rWeapon"), weapon);
        }
        m_pMusicController->Exchange(stream);
    }
}

// 0x003dcbbc: ZHM3LevelControl::CharacterKilled (544 bytes)
OBM_FN void ZHM3LevelControl::CharacterKilled(REF rCharacter) {
    ZHM3Actor *pActor = ref_cast<ZHM3Actor>(rCharacter);
    if (!pActor->IsAccidentKilled() && pActor->flags.bits.m_bLastDamageWeaponOwnerIsHitman) {
        bool bRemoveHarmed = false;
        if (m_HarmedCharacters.Exists(rCharacter)) {
            m_HarmedCharacters.Remove(rCharacter);
            bRemoveHarmed = true;
        }
        switch (pActor->m_eCharacterType) {
        case eCharacterType_Civilian:
            ++m_stats.lInnocentsKilled;
            if (bRemoveHarmed)
                --m_stats.lInnocentsWounded;
            break;
        case eCharacterType_Policeman:
            ++m_stats.lPoliceMenKilled;
            if (bRemoveHarmed)
                --m_stats.lPoliceMenWounded;
            break;
        case eCharacterType_Enemy:
            ++m_stats.lEnemiesKilled;
            if (bRemoveHarmed)
                --m_stats.lEnemiesWounded;
            break;
        case eCharacterType_VIP:
            ++m_stats.lVIPsKilled;
            if (bRemoveHarmed)
                --m_stats.lVIPsWounded;
            break;
        case eCharacterType_Target:
        case eCharacterType_OptionalTarget:
            ++m_stats.lTargetsKilled;
            if (bRemoveHarmed)
                --m_stats.lTargetsWounded;
            break;
        }
    }
    ChangeToDeadIcon(pActor);
    if (pActor->flags2.bits.m_bInContainer && pActor->m_eCharacterType != eCharacterType_OptionalTarget && pActor->m_eCharacterType != eCharacterType_Target && GetHM3GameData()->GetLevelControl())
        ++m_stats.lBodiesHidden;
    SCharacterKilled msg;
    msg.rActor = rCharacter;
    ZGEOM *pGeom = GetBaseGeom();
    pGeom->SendCommand(pGeom, g_pEngineData->RegisterZMsg("CharacterKilled", 0, 0, 0), &msg);
}

// 0x003dcddc: ZHM3LevelControl::CharacterHarmed (264 bytes)
void ZHM3LevelControl::CharacterHarmed(REF rCharacter) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rCharacter));
    if (pActor->flags.bits.m_bLastDamageWeaponOwnerIsHitman) {
        if (!m_HarmedCharacters.Exists(rCharacter)) {
            m_HarmedCharacters.Add(rCharacter);
            switch (pActor->m_eCharacterType) {
            case eCharacterType_Civilian:
                ++m_stats.lInnocentsWounded;
                break;
            case eCharacterType_Enemy:
                ++m_stats.lEnemiesWounded;
                break;
            case eCharacterType_VIP:
                ++m_stats.lVIPsWounded;
                break;
            case eCharacterType_Policeman:
                ++m_stats.lPoliceMenWounded;
                break;
            case eCharacterType_Target:
            case eCharacterType_OptionalTarget:
                ++m_stats.lTargetsWounded;
                break;
            }
        }
    }
}

// 0x003dcee4: ZHM3LevelControl::MissionFailed (228 bytes)
OBM_FN void ZHM3LevelControl::MissionFailed(const char *pszReason) {
    m_fHitmanDiedAt = 0.0f;
    GetHM3GameData()->GetEventCamera()->Remove_Existing_EventCam();
    ZHitman3 *hitman = GetHM3GameData()->GetHitman();
    if (hitman)
        hitman->StopAudioEffects();
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(true, true);
    ZGeneralTextBlock *reason = static_cast<ZGeneralTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("MissionFailedReason"));
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("", pszReason);
    reason->SetText(pszLocale);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("MissionFailedMenu", true);
}

// 0x003dcfc8: ZHM3LevelControl::TerminateScene (8 bytes)
void ZHM3LevelControl::TerminateScene() {}

// 0x003dcfd0: ZHM3LevelControl::HitmanPickupItem (8 bytes)
void ZHM3LevelControl::HitmanPickupItem(ZItem *pItem) {}

// 0x003dcfd8: ZHM3LevelControl::HitmanDropItem (8 bytes)
void ZHM3LevelControl::HitmanDropItem(ZItem *pItem) {}

// 0x003dcfe0: ZHM3LevelControl::HitmanThrowItem (8 bytes)
void ZHM3LevelControl::HitmanThrowItem(ZItem *pItem) {}

// 0x003dcfe8: ZHM3LevelControl::CompleteObjective (36 bytes)
void ZHM3LevelControl::CompleteObjective(int32 iObjective, bool bTickoffMark) {
    GetHM3GameData()->GetBriefingControl()->CompleteObjective(iObjective, bTickoffMark);
}

// 0x003dd00c: ZHM3LevelControl::UnCompleteObjective (32 bytes)
void ZHM3LevelControl::UnCompleteObjective(int32 iObjective) {
    GetHM3GameData()->GetBriefingControl()->UnCompleteObjective(iObjective);
}

// 0x003dd02c: ZHM3LevelControl::HideObjective (32 bytes)
void ZHM3LevelControl::HideObjective(int32 iObjective) {
    GetHM3GameData()->GetBriefingControl()->HideObjective(iObjective);
}

// 0x003dd04c: ZHM3LevelControl::UnHideObjective (32 bytes)
void ZHM3LevelControl::UnHideObjective(int32 iObjective) {
    GetHM3GameData()->GetBriefingControl()->UnHideObjective(iObjective);
}

// 0x003dd06c: ZHM3LevelControl::ChangeObjectiveText (32 bytes)
void ZHM3LevelControl::ChangeObjectiveText(int32 iObjective, const char *pText) {
    GetHM3GameData()->GetBriefingControl()->ChangeObjectiveText(iObjective, pText);
}

// 0x003dd08c: ZHM3LevelControl::ClearChangedObjectiveText (32 bytes)
void ZHM3LevelControl::ClearChangedObjectiveText(int32 iObjective) {
    GetHM3GameData()->GetBriefingControl()->ClearChangedObjectiveText(iObjective);
}

// 0x003dd0ac: ZHM3LevelControl::ChangeObjectivePath (32 bytes)
void ZHM3LevelControl::ChangeObjectivePath(int32 iObjective, const char *pText) {
    GetHM3GameData()->GetBriefingControl()->ChangeObjectivePath(iObjective, pText);
}

// 0x003dd0cc: ZHM3LevelControl::ClearChangedObjectivePath (32 bytes)
void ZHM3LevelControl::ClearChangedObjectivePath(int32 iObjective) {
    GetHM3GameData()->GetBriefingControl()->ClearChangedObjectivePath(iObjective);
}

// 0x003dd0ec: ZHM3LevelControl::HitmanUseItem (8 bytes)
void ZHM3LevelControl::HitmanUseItem(ZItem *pItem) {}

// 0x003dd0f4: ZHM3LevelControl::HitmanGetCurrentUBAnim (8 bytes)
Animation::Header *ZHM3LevelControl::HitmanGetCurrentUBAnim(uint32 *pFrameControl) { return 0; }

// 0x003dd0fc: ZHM3LevelControl::HitmanNearDeath (8 bytes)
void ZHM3LevelControl::HitmanNearDeath() {}

// 0x003dd104: ZHM3LevelControl::HitmanDied (156 bytes)
void ZHM3LevelControl::HitmanDied() {
    ZLIST *pActorList = ZLIST::m_TrackLinkObjectsInstance;
    if (pActorList && pActorList->m_pZList) {
        RefRun RRun;
        pActorList->m_pZList->RunInitNxtRef(&RRun);
        REF ref = pActorList->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
            if (pGeom)
                ScriptSendCommand(pGeom, ZMSG_HitmanDied, 0);
            ref = pActorList->m_pZList->RunNxtRef(&RRun);
        }
    }
}

// 0x003dd1a0: ZHM3LevelControl::OnHitmanChangeClothes (220 bytes)
void ZHM3LevelControl::OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom) {
    if (&m_rHitmanChangeClothesSubscribers) {
        RefRun RRun;
        static_cast<REFTAB *>(&m_rHitmanChangeClothesSubscribers)->RunInitNxtRef(&RRun);
        REF rGeom = static_cast<REFTAB *>(&m_rHitmanChangeClothesSubscribers)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (rGeom) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                zmsg_hitmanchangeclothes data;
                data.rhmas = pClothes->GetRef();
                pGeom->SendCommand(ZMSG_HitmanChangeClothes, &data, 0);
            }
            rGeom = static_cast<REFTAB *>(&m_rHitmanChangeClothesSubscribers)->RunNxtRef(&RRun);
        }
    }
}

// 0x003dd27c: ZHM3LevelControl::SubscribeHitmanChangeClothes (84 bytes)
void ZHM3LevelControl::SubscribeHitmanChangeClothes(REF rSubscriber) {
    if (!m_rHitmanChangeClothesSubscribers.Exists(rSubscriber)) {
        m_rHitmanChangeClothesSubscribers.Add(rSubscriber);
    }
}

// 0x003dd2d0: ZHM3LevelControl::IsHitmanAllowed (192 bytes)
bool ZHM3LevelControl::IsHitmanAllowed() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman) {
        ESecurityZone eZone = pHitman->GetCurrentZone();
        ZHM3HmAs *pCurrentSuit = pHitman->m_pCurrentSuit;
        ZGEOM *pHeadWear = pHitman->m_pHeadWear;
        ZItem *pItemLeft = pHitman->GetLHandItem();
        ZItem *pItemRight = pHitman->GetRHandItem();
        return IsHitmanAllowedHere(eZone, pCurrentSuit, pHeadWear, pItemLeft, pItemRight);
    }
    return true;
}

// 0x003dd390: ZHM3LevelControl::StartEventMusic (96 bytes)
int32 ZHM3LevelControl::StartEventMusic(int32 lSoundDefEntry) {
    ZMusicController::SPlayListEntry *entry = m_pMusicController->EventMusic(static_cast<EType>(lSoundDefEntry), 0);
    if (lSoundDefEntry == eTosca || lSoundDefEntry == eOperaPlayBackLong) {
        entry->m_lFlags |= ZMusicController::PLF_NoPreemptInLocation | ZMusicController::PLF_PreemptAlways;
    }
    return m_pMusicController->m_rMusic;
}

// 0x003dd3f0: ZHM3LevelControl::MusicInit (736 bytes)
void ZHM3LevelControl::MusicInit() {
    m_pMusicController->Initialize(m_Music, GetHM3GameData()->GetHitman());
    m_pMusicController->m_rNotifyTarget = m_pBaseGeom->GetRef();
    for (int i = 0; i < 63; i++) {
        m_pMusicController->AddMusic(m_Music, static_cast<EType>(i));
    }
    m_pMusicController->AddMusicStartOffSet(0, 5.944f, eAction2);
    m_pMusicController->AddMusicStartOffSet(1, 11.981f, eAction2);
    m_pMusicController->AddMusicStartOffSet(2, 23.173f, eAction2);
    m_pMusicController->AddMusicStartOffSet(3, 40.356f, eAction2);
    m_pMusicController->AddMusicStartOffSet(4, 57.553f, eAction2);
    m_pMusicController->AddMusicStartOffSet(0, 15.525f, eAction3);
    m_pMusicController->AddMusicStartOffSet(1, 19.596f, eAction3);
    m_pMusicController->AddMusicStartOffSet(2, 28.438f, eAction3);
    m_pMusicController->AddMusicStartOffSet(0, 24.017f, eAction4);
    m_pMusicController->AddMusicStartOffSet(1, 39.479f, eAction4);
    m_pMusicController->AddMusicStartOffSet(2, 47.741f, eAction4);
    m_pMusicController->AddMusicStartOffSet(3, 83.731f, eAction4);
    m_pMusicController->AddMusicStartOffSet(4, 95.747f, eAction4);
    m_pMusicController->AddMusicStartOffSet(0, 7.244f, eAction5);
    m_pMusicController->AddMusicStartOffSet(1, 23.312f, eAction5);
    m_pMusicController->AddMusicStartOffSet(2, 55.913f, eAction5);
    m_pMusicController->AddMusicStartOffSet(3, 89.489f, eAction5);
    m_pMusicController->AddMusicStartOffSet(4, 135.489f, eAction5);
    m_pMusicController->AddMusicStartOffSet(5, 171.084f, eAction5);
    m_pMusicController->ResetActionList();
    m_pMusicController->ClearPlayList(ZMC_LOCATION);
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction1, 0, 0.0f, 2.0f, 0.0f)->m_lFlags |= ZMusicController::PLF_Loop;
}

// 0x003dd6d0: ZHM3LevelControl::AddWitness (96 bytes)
void ZHM3LevelControl::AddWitness(REF rWitness) {
    char szDebugText[128];
    if (!m_rtWitnesses.REFTAB::Exists(rWitness)) {
        if (g_lNotifyWitnessAdded) {
            ZGEOM::RefToPtr(rWitness);
        }
        m_rtWitnesses.REFTAB::Add(rWitness);
    }
}

// 0x003dd730: ZHM3LevelControl::WeaponUsed (268 bytes)
OBM_FN void ZHM3LevelControl::WeaponUsed(REF rWeapon, REF rVictim) {
    TargetKilledWith(rVictim, rWeapon);
    ZGEOM *weapon = ZGEOM::RefToPtr(rWeapon);
    if (!weapon)
        return;
    ZHM3ItemTemplateWeapon *weaponTemplate;
    if (IsGeomType<ZHM3ItemTemplateWeapon>(weapon))
        weaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(weapon);
    else if (IsGeomType<ZHM3ItemWeapon>(weapon))
        weaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(static_cast<ZHM3ItemWeapon *>(weapon)->GetItemTemplate());
    else
        return;
    REF templateRef = weaponTemplate->GetRef();
    if (uint32 *kills = m_WeaponsUsedToKill.Get(templateRef))
        ++*kills;
    else
        m_WeaponsUsedToKill.Put(templateRef, 1, true);
}

// 0x003dd83c: ZHM3LevelControl::IncShotCount (208 bytes)
void ZHM3LevelControl::IncShotCount(ZHM3ItemWeapon *pWeapon) {
    ZItemTemplateWeapon *weaponTemplate = static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate());
    REF templateRef = weaponTemplate->GetRef();
    if (uint32 *shots = m_WeaponsFired.Get(templateRef))
        ++*shots;
    else
        m_WeaponsFired.Put(templateRef, 1, true);
    m_stats.lShotsFired += weaponTemplate->GetAmmoTemplate(0)->GetProjectilesPerShot();
}

// 0x003dd90c: ZHM3LevelControl::IncCleanKills (72 bytes)
void ZHM3LevelControl::IncCleanKills(REF rTarget) {
    if (GetTargetNum(rTarget) != -1) {
        ++m_stats.lTargetCleanKills;
    } else {
        ++m_stats.lCleanKills;
    }
}

// 0x003dd954: ZHM3LevelControl::TargetKilledWith (68 bytes)
void ZHM3LevelControl::TargetKilledWith(REF rTarget, REF rWeapon) {
    int32 iTarget = GetTargetNum(rTarget);
    if (iTarget != -1) {
        m_arTargetsKilledWith[iTarget] = rWeapon;
    }
}

// 0x003dd998: ZHM3LevelControl::SetTargetNum (20 bytes)
void ZHM3LevelControl::SetTargetNum(REF rTarget, int32 iTargetNum) {
    uint32 iTarget = iTargetNum - 1;
    m_arTargets[iTarget] = rTarget;
}

// 0x003dd9ac: ZHM3LevelControl::GetTargetNum (52 bytes)
int32 ZHM3LevelControl::GetTargetNum(REF rTarget) {
    for (int32 iTarget = 0; iTarget < 6; ++iTarget) {
        if (m_arTargets[iTarget] == rTarget) {
            return iTarget;
        }
    }
    return -1;
}

// 0x003dd9e0: ZHM3LevelControl::GetMostUsedWeapon (152 bytes)
ZHM3ItemTemplateWeapon *ZHM3LevelControl::GetMostUsedWeapon() {
    uint32 mostKills = 0;
    REF mostUsedWeapon = 0;
    const int32 *weaponRef;
    const uint32 *kills;
    for (int32 index = m_WeaponsUsedToKill.First(&weaponRef, &kills); index;
        index = m_WeaponsUsedToKill.Next(index, &weaponRef, &kills)) {
        if (mostKills < *kills) {
            mostKills = *kills;
            mostUsedWeapon = *weaponRef;
        }
    }
    return static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(mostUsedWeapon));
}

// 0x003dda78: ZHM3LevelControl::GetNoisyShots (164 bytes)
int32 ZHM3LevelControl::GetNoisyShots() {
    const int32 *weaponRef;
    const uint32 *shots;
    int32 noisyShots = 0;
    for (uint32 index = m_WeaponsFired.First(&weaponRef, &shots); index;
        index = m_WeaponsFired.Next(index, &weaponRef, &shots)) {
        ZHM3ItemTemplateWeapon *weapon = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(*weaponRef));
        if (weapon && weapon->GetSilencerType() == ZHM3ItemTemplateWeapon::eNotSilent)
            noisyShots += *shots;
    }
    return noisyShots;
}

// 0x003ddb1c: ZHM3LevelControl::GetWeaponKills (184 bytes)
uint32 ZHM3LevelControl::GetWeaponKills(EHM3ItemType eItemType) {
    uint32 weaponKills = 0;
    const int32 *weaponRef;
    const uint32 *kills;
    for (int32 index = m_WeaponsUsedToKill.First(&weaponRef, &kills); index;
        index = m_WeaponsUsedToKill.Next(index, &weaponRef, &kills)) {
        ZHM3ItemTemplateWeapon *weapon = ref_cast<ZHM3ItemTemplateWeapon>(*weaponRef);
        if (weapon && weapon->GetHM3ItemType() == eItemType)
            weaponKills = *kills;
    }
    return weaponKills;
}

// 0x003ddbd4: ZHM3LevelControl::DisguiseUsed (248 bytes)
void ZHM3LevelControl::DisguiseUsed(REF rDisguise) {
    ZHM3HmAs *pCurrHMAs = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rDisguise));
    if (pCurrHMAs->GetDisguiseGroup() == -1)
        strcmp(BaseGeomName(pCurrHMAs->m_pBaseGeom), "HitmanTemplate");
    if (pCurrHMAs == GetHM3GameData()->GetHitman()->m_pHMAsHM)
        return;
    for (int i = 0; i < m_iNumDisguisesUsed; i++) {
        ZHM3HmAs *pDisguise = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(m_pDisguisesUsed[i]));
        if (pDisguise->GetDisguiseGroup() == pCurrHMAs->GetDisguiseGroup())
            return;
        if (pDisguise == pCurrHMAs)
            return;
    }
    if (m_iNumDisguisesUsed < 0x3f)
        m_pDisguisesUsed[m_iNumDisguisesUsed++] = rDisguise;
}

// 0x003ddccc: ZHM3LevelControl::AudioAddPauseObject (24 bytes)
void ZHM3LevelControl::AudioAddPauseObject(REF rSource) {
    m_rtAudioPauseObjects.Add(rSource);
}

static inline void vnormal(float *vNormal, const float *v0, const float *v1, const float *v2) {
    float vA[3];
    float vB[3];
    vsub(vA, v2, v0);
    vsub(vB, v1, v0);
    vcross(vNormal, vA, vB);
    vnorm(vNormal);
}

// 0x003ddce4: ZHM3LevelControl::SetShootIntoGroundData (332 bytes)
void ZHM3LevelControl::SetShootIntoGroundData(SExtendedImpactInfo *pImpact) {
    ZBaseGeom *pGeom = pImpact->pBaseGeom;
    pGeom->GetRootPoint(pImpact->vP1);
    pGeom->GetRootPoint(pImpact->vP2);
    pGeom->GetRootPoint(pImpact->vP3);
    vnormal(m_vN, pImpact->vP1, pImpact->vP2, pImpact->vP3);
    v3copy(m_vP1, pImpact->vP1);
    v3copy(m_vP2, pImpact->vP2);
    v3copy(m_vP3, pImpact->vP3);
}

// 0x003dde30: ZHM3LevelControl::GetShootIntoGroundData (116 bytes)
void ZHM3LevelControl::GetShootIntoGroundData(float *p1, float *p2, float *p3, float *n) {
    const float *point1 = m_vP1;
    const float *point2 = m_vP2;
    const float *point3 = m_vP3;
    const float *normal = m_vN;
    float p1X = point1[0], p1Y = point1[1], p1Z = point1[2];
    p1[0] = p1X;
    p1[1] = p1Y;
    p1[2] = p1Z;
    float p2X = point2[0], p2Y = point2[1], p2Z = point2[2];
    p2[0] = p2X;
    p2[1] = p2Y;
    p2[2] = p2Z;
    float p3X = point3[0], p3Y = point3[1], p3Z = point3[2];
    p3[0] = p3X;
    p3[1] = p3Y;
    p3[2] = p3Z;
    float nX = normal[0], nY = normal[1], nZ = normal[2];
    n[0] = nX;
    n[1] = nY;
    n[2] = nZ;
}

// 0x003ddea4: ZHM3LevelControl::ChangeToDeadIcon (188 bytes)
void ZHM3LevelControl::ChangeToDeadIcon(ZHM3Actor *pActor) {
    uint32 idx = pActor->GetDeadIcon();
    REF rActor = pActor->GetRef();
    if (GetHM3GameData()->GetIngameMap()) {
        SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(rActor);
        if (!pIcon)
            return;
        GetHM3GameData()->GetIngameMap()->RemoveIcon(pIcon);
        SIconInstance newIcon;
        newIcon.bVisible = true;
        newIcon.iIconIndex = idx;
        newIcon.rGeomObj = rActor;
        GetHM3GameData()->GetIngameMap()->AddIcon(&newIcon, false);
    }
}

// 0x003ddf60: ZHM3LevelControl::SetHitmanWeaponStorage (28 bytes)
void ZHM3LevelControl::SetHitmanWeaponStorage(ZHitmanWeaponStorage *pStorage) {
    if (pStorage->IsNormalStorage()) {
        m_pNormalWeaponStorage = pStorage;
    } else {
        m_pSmuggleWeaponStorage = pStorage;
    }
}

// 0x003ddf7c: ZHM3LevelControl::HitmanWeaponStorageExists (24 bytes)
bool ZHM3LevelControl::HitmanWeaponStorageExists(bool bNormal) {
    if (bNormal) {
        return m_pNormalWeaponStorage != 0;
    }
    return m_pSmuggleWeaponStorage != 0;
}

// 0x003ddf94: ZHM3LevelControl::AllocBreathEmitter (212 bytes)
ZParticleEmitter *ZHM3LevelControl::AllocBreathEmitter(ZGROUP *pDest) {
    ZAllocMany *pAllocMany = geom_cast<ZAllocMany>(ZGEOM::RefToPtr(m_rBreathEmitter));
    if (!pAllocMany->GetNumFree())
        return 0;
    ZGROUP *pGroup = geom_cast<ZGROUP>(pAllocMany->Duplicate(pDest, "blabla", false));
    if (pGroup) {
        for (ZBaseGeom *m_pBaseGeom = pGroup->m_pGroupFirst; m_pBaseGeom; m_pBaseGeom = m_pBaseGeom->Next()) {
            ZGEOM *pGeom = m_pBaseGeom->m_pExtraGeom;
            if (pGeom && IsGeomType<ZParticleEmitter>(pGeom))
                return static_cast<ZParticleEmitter *>(pGeom);
        }
    }
    ZDebugBreak();
    return 0;
}

// 0x003de068: ZHM3LevelControl::AddWeaponToHitmanWeaponStorage (36 bytes)
void ZHM3LevelControl::AddWeaponToHitmanWeaponStorage(ZHM3ItemWeapon *pWeapon, bool bNormal) {
    ZHitmanWeaponStorage *storage = bNormal ? m_pNormalWeaponStorage : m_pSmuggleWeaponStorage;
    storage->PlaceWeaponInStorage(pWeapon);
}

// 0x003de08c: ZHM3LevelControl::CanHitmanUseSyringe (92 bytes)
bool ZHM3LevelControl::CanHitmanUseSyringe(EHM3ItemType eWeaponType) const {
    if (g_pEngineData->m_bInfAmmo) {
        return true;
    }
    switch (eWeaponType) {
    case eHM3CC_Syringe_HeartAttack_01:
        return m_iSyringeUsed_HeartAttack > 0;
    case eHM3CC_Syringe_Anastetic_01:
        return m_iSyringeUsed_Anastetic > 0;
    case eHM3CC_Syringe_Poison_01:
        return m_iSyringeUsed_Poison > 0;
    default:
        return true;
    }
}

// 0x003de0e8: ZHM3LevelControl::OnHitmanUseSyringe (212 bytes)
void ZHM3LevelControl::OnHitmanUseSyringe(EHM3ItemType eWeaponType) {
    switch (eWeaponType) {
    case eHM3CC_Syringe_Anastetic_01:
        if (m_iSyringeUsed_Anastetic > 0)
            --m_iSyringeUsed_Anastetic;
        break;
    case eHM3CC_Syringe_HeartAttack_01:
        if (m_iSyringeUsed_HeartAttack > 0)
            --m_iSyringeUsed_HeartAttack;
        break;
    case eHM3CC_Syringe_Poison_01:
        if (m_iSyringeUsed_Poison > 0)
            --m_iSyringeUsed_Poison;
        break;
    default:
        return;
    }
    GetHM3GameData()->GetOSD()->GetWeaponDisplay()->UpdateWeaponBullets(GetSyringeUsed(eWeaponType), 0);
}

// 0x003de1bc: ZHM3LevelControl::GetSyringeUsed (96 bytes)
int ZHM3LevelControl::GetSyringeUsed(EHM3ItemType eWeaponType) const {
    if (g_pEngineData->m_bInfAmmo) {
        return 999;
    }
    switch (eWeaponType) {
    case eHM3CC_Syringe_HeartAttack_01:
        return m_iSyringeUsed_HeartAttack;
    case eHM3CC_Syringe_Anastetic_01:
        return m_iSyringeUsed_Anastetic;
    case eHM3CC_Syringe_Poison_01:
        return m_iSyringeUsed_Poison;
    default:
        return 0;
    }
}

// 0x003de21c: ZHM3LevelControl::CreateSecurityDeviceFromTemplate (104 bytes)
REF ZHM3LevelControl::CreateSecurityDeviceFromTemplate() {
    if (!m_rSecurityDevice)
        return 0;
    ZItemTemplate *pTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rSecurityDevice));
    ZItem *pItem = pTemplate->CreateItem(g_pEngineData->m_pRoot, 'ITEM', false, false);
    return pItem->GetRef();
}

// 0x003de284: ZHM3LevelControl::GetCustomWeaponsInventoryCount (404 bytes)
uint32 ZHM3LevelControl::GetCustomWeaponsInventoryCount() {
    uint32 iCustomWeaponCount = 0;
    REFTAB *pInventory = GetHM3GameData()->GetHitman()->m_pInventory;
    if (pInventory) {
        RefRun RRun;
        pInventory->RunInitNxtRef(&RRun);
        REF rItem = pInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = ref_cast<ZItem>(rItem);
            if (pItem) {
                if (IsGeomType<ZHM3ItemWeaponCustom>(pItem)) {
                    ++iCustomWeaponCount;
                } else if (IsGeomType<ZHM3ItemContainer>(pItem)) {
                    ZHM3ItemContainer *pContainer = geom_cast<ZHM3ItemContainer>(pItem);
                    const REFTAB *pContainerItems = pContainer->GetContainedItems();
                    if (pContainerItems) {
                        RefRun RRun;
                        pContainerItems->RunInitNxtRef(&RRun);
                        REF rContainerItem = pContainerItems->RunNxtRef(&RRun);
                        while (RRun._RunPtr) {
                            ZItem *pContainerItem = ref_cast<ZItem>(rContainerItem);
                            if (pContainerItem && IsGeomType<ZHM3ItemWeaponCustom>(pContainerItem))
                                ++iCustomWeaponCount;
                            rContainerItem = pContainerItems->RunNxtRef(&RRun);
                        }
                    }
                }
            }
            rItem = pInventory->RunNxtRef(&RRun);
        }
    }
    return iCustomWeaponCount;
}

// 0x003de418: ZHM3LevelControl::CalcActorCount (236 bytes)
uint32 ZHM3LevelControl::CalcActorCount() {
    uint32 iActorCount = 0;
    ZLIST *pActorList = ZLIST::m_TrackLinkObjectsInstance;
    if (pActorList->m_pZList) {
        RefRun RRun;
        pActorList->m_pZList->RunInitNxtRef(&RRun);
        REF Ref = pActorList->m_pZList->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ref_cast<ZGEOM>(Ref);
            if (pGeom && IsGeomType<ZActor>(pGeom)) {
                if (geom_cast<ZHM3Actor>(pGeom)->m_eActorSpecies == eHuman)
                    ++iActorCount;
            }
            Ref = pActorList->m_pZList->RunNxtRef(&RRun);
        }
    }
    return iActorCount;
}

// 0x003de504: ZHM3LevelControl::EmptyHMInventory (516 bytes)
void ZHM3LevelControl::EmptyHMInventory() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    REFTAB *pInventory = GetHM3GameData()->GetHitman()->m_pInventory;
    if (pInventory) {
        RefRun RRun;
        pInventory->RunInitNxtRef(&RRun);
        REF rItem = pInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = ref_cast<ZItem>(rItem);
            if (pItem) {
                if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
                    if (pLevelLinking->IsItemAllowedAvailable(ZHM3ItemTool::GetHM3Type(pItem)))
                        pLevelLinking->AddAvailableItem(pItem, true);
                } else if (IsGeomType<ZHM3ItemContainer>(pItem)) {
                    const REFTAB *pContainedItems = static_cast<ZItemContainer *>(pItem)->GetContainedItems();
                    if (pContainedItems) {
                        RefRun RRun;
                        pContainedItems->RunInitNxtRef(&RRun);
                        REF rContainedItem = pContainedItems->RunNxtRef(&RRun);
                        while (RRun._RunPtr) {
                            ZItem *pContainedItem = ref_cast<ZItem>(rContainedItem);
                            if (pContainedItem && IsGeomType<ZHM3ItemWeapon>(pContainedItem)) {
                                if (pLevelLinking->IsItemAllowedAvailable(ZHM3ItemTool::GetHM3Type(pContainedItem)))
                                    pLevelLinking->AddAvailableItem(pContainedItem, true);
                            }
                            rContainedItem = pContainedItems->RunNxtRef(&RRun);
                        }
                    }
                }
            }
            rItem = pInventory->RunNxtRef(&RRun);
        }
    }
}

// 0x003de708: ZHM3LevelControl::HitmanHideWeapon (8 bytes)
bool ZHM3LevelControl::HitmanHideWeapon() { return true; }

// 0x003de710: ZHM3LevelControl::IncAccidentKills (104 bytes)
void ZHM3LevelControl::IncAccidentKills(ZHM3Actor *pActor, bool bIgnoreDamage) {
    char szDebugText[128];
    if (!pActor)
        return;
    if (pActor->IsAccidentKilled())
        return;
    if (!bIgnoreDamage && pActor->m_pLastDamageFromWeapon)
        return;
    ++m_stats.lAccidentKills;
    pActor->SetAccidentKilled(true);
}

// 0x003de778: ZHM3LevelControl::IncBodiesFound (96 bytes)
OBM_FN void ZHM3LevelControl::IncBodiesFound(ZHM3Actor *pActor) {
    if (!(pActor))
        return;
    if (pActor->IsAccidentKilled())
        return;
    uint32 iType = pActor->m_eCharacterType;
    if (iType == 3u || iType == 6u)
        m_stats.lTargetBodiesFound++;
    else
        m_stats.lBodiesFound++;
}

// 0x003de7d8: ZHM3LevelControl::SetupPostFilters (472 bytes)
void ZHM3LevelControl::SetupPostFilters() {
    REF rInventoryCollection = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFCollection");
    m_pPFCollection = static_cast<ZPostFilterCollectionEvent *>(ZGEOM::RefToPtr(rInventoryCollection)->FindEvent("PostFilterCollection"));
    m_pPF = static_cast<ZPostFilterEvent *>(GetHM3GameData()->GetHitman()->m_pCameraControl->GetCameraGeom()->FindEvent("PostFilter"));
    REF rInventorySet = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFSet");
    m_pPFSet = static_cast<ZPostFilterSetEvent *>(ZGEOM::RefToPtr(rInventorySet)->FindEvent("PostFilterSet"));
    if (!g_pEngineData->m_LoadingGame) {
        if (m_pPFSet) {
            ZPostFilterPriority ePriority = CAMERAEFFECT;
            m_pPFSet->SetPriority(ePriority);
        }
        if (strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00") == 0) {
            m_fPFBlend = 0.0f;
            m_PFFadeDir = 0;
            int32 iPrim = 0;
            m_pPFSet->SetiPrim(iPrim);
        } else {
            m_fPFBlend = 1.0f;
            m_PFFadeDir = 1;
            if (m_pPFSet) {
                int32 iIndex = m_pPFCollection->GetPostfilterIndex(3);
                m_pPFSet->SetiPrim(iIndex);
                m_pPFSet->SetfPriorityBlend(m_fPFBlend);
            }
            GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
        }
        return;
    }
    m_fPFBlend = 0.0f;
    m_PFFadeDir = 0;
}

// 0x003de9b0: ZNotorietyPapers::PostInit2 (264 bytes)
void ZNotorietyPapers::PostInit2() {
    if (IsGeomType<ZGROUP>(GetBaseGeom())) {
        ZHM3GameData *pGameData = GetHM3GameData();
        ZGROUP *pGroup = static_cast<ZGROUP *>(GetBaseGeom());
        if (pGroup) {
            int32 iNumPapers = pGameData->GetLevelLinking()->GetNotoriety() / 10;
            int32 iVisible = iNumPapers;
            if (iVisible > 9)
                iVisible = 9;
            iVisible--;
            int32 j = 0;
            for (ZBaseGeom *pGeom = pGroup->m_pGroupFirst; pGeom; pGeom = pGeom->Next()) {
                if (j != iVisible)
                    pGeom->HideRecursive(true);
                else
                    pGeom->HideRecursive(false);
                j++;
            }
        }
    }
    Remove();
}

// 0x003deab8: ZPostMissionPF::PostInit (528 bytes)
void ZPostMissionPF::PostInit() {
    ZGEOM *pGeom = GetBaseGeom();
    if (!pGeom)
        return;
    if (!IsGeomType<ZCAMERA>(pGeom))
        return;
    static_cast<ZCAMERA *>(pGeom)->CameraCon |= CAMERA_HM3_CLASS;
    m_RatingScore = 0;
    sStatStruct stats;
    uint32 lRatingScore;
    if (GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->lLastCompletedLevel != -1) {
        GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);
        lRatingScore = stats.lRatingScore;
    } else {
        lRatingScore = 9000;
    }
    m_RatingScore = lRatingScore;
    REF rCollection = CComRead(g_pEngineData->GetSceneCom(), "PostMissionPFCollection");
    m_pPFCollection = static_cast<ZPostFilterCollectionEvent *>(ZGEOM::RefToPtr(rCollection)->FindEvent("PostFilterCollection"));
    m_pPF = static_cast<ZPostFilterEvent *>(pGeom->FindEvent("PostFilter"));
    REF rSet = CComRead(g_pEngineData->GetSceneCom(), "PostMissionPFSet");
    m_pPFSet = static_cast<ZPostFilterSetEvent *>(ZGEOM::RefToPtr(rSet)->FindEvent("PostFilterSet"));
    m_fPFBlend = 0.0f;
    m_PFFadeDir = 1;
    m_fPFBlendDst = 0.0f;
    if (m_RatingScore > 4000 && m_RatingScore < 6000) {
        if (!m_pPFSet)
            return;
        m_pPFSet->SetiPrim(m_pPFCollection->GetPostfilterIndex(2));
        m_fPFBlendDst = 1.0f;
    } else {
        if (m_pPFSet) {
            m_pPFSet->SetfPriorityBlend(m_fPFBlend);
            m_pPFSet->SetPriority(CAMERAEFFECT);
        }
    }
}

// 0x003decc8: ZPostMissionPF::FrameUpdate (476 bytes)
void ZPostMissionPF::FrameUpdate() {
    if (!m_pPF || !m_pPFSet || !m_pPFCollection)
        return;
    if (m_PFFadeDir == 1) {
        m_fPFBlend += g_pSysInterface->DeltaFrameTime * 0.5f;
        if (m_fPFBlend >= 1.0f) {
            m_fPFBlend = 0.0f;
            m_PFFadeDir = 2;
            m_pPF->SetiPrim(m_pPFCollection->GetPostfilterIndex(2));
            if (m_RatingScore < 4000) {
                m_pPFSet->SetiPrim(m_pPFCollection->GetPostfilterIndex(1));
                m_fPFBlendDst = 1.0f - static_cast<float>(m_RatingScore) / 4000.0f;
            } else {
                m_RatingScore -= 6000;
                m_pPFSet->SetiPrim(m_pPFCollection->GetPostfilterIndex(0));
                m_fPFBlendDst = static_cast<float>(m_RatingScore) / 4000.0f;
            }
        }
    } else if (m_PFFadeDir == 2) {
        m_fPFBlend += g_pSysInterface->DeltaFrameTime * 0.5f;
        if (m_fPFBlend >= m_fPFBlendDst) {
            m_fPFBlend = m_fPFBlendDst;
            m_PFFadeDir = 0;
        }
    } else {
        return;
    }
    m_pPFSet->SetfPriorityBlend(m_fPFBlend);
}

// 0x003deea4: __static_initialization_and_destruction_0 (1340 bytes)

// 0x003df3e0: global constructors keyed to ZHM3LevelControl::m_stats (28 bytes)

// 0x003df3fc: global destructors keyed to ZHM3LevelControl::m_stats (28 bytes)

// 0x00475538: ZHash<int, unsigned int>::Get (40 bytes)
template uint32 *ZHash<int32, uint32>::Get(const int32 &) const;

// 0x00475560: ZHash<int, unsigned int>::ZHash (60 bytes)
template ZHash<int32, uint32>::ZHash(uint32);

// 0x0047559c: ZHash<int, unsigned int>::Clear (184 bytes)
template void ZHash<int32, uint32>::Clear();

// 0x00475654: ZHash<int, unsigned int>::Put (564 bytes)
template bool ZHash<int32, uint32>::Put(const int32 &, uint32, bool);

// 0x00475888: ZHash<int, unsigned int>::First (32 bytes)
template uint32 ZHash<int32, uint32>::First(const int32 **, const uint32 **) const;

// 0x004758a8: ZHash<int, unsigned int>::Next (88 bytes)
template uint32 ZHash<int32, uint32>::Next(uint32, const int32 **, const uint32 **) const;

template <> ZHM3ItemTemplateWeapon *geom_cast<ZHM3ItemTemplateWeapon>(ZGEOM *pObj);

// 0x00475900: ref_cast<ZHM3ItemTemplateWeapon> (32 bytes)
template <> ZHM3ItemTemplateWeapon *ref_cast<ZHM3ItemTemplateWeapon>(REF ref) {
    return geom_cast<ZHM3ItemTemplateWeapon>(ZGEOM::RefToPtr(ref));
}

// 0x00475920: ZHash<int, unsigned int>::Find (388 bytes)
template _SHashNode<int32, uint32> *ZHash<int32, uint32>::Find(const int32 &) const;

// 0x00475aa4: ZHash<int, unsigned int>::Next (104 bytes)
template _SHashNode<int32, uint32> *ZHash<int32, uint32>::Next(uint32 &) const;

// 0x00475b0c: geom_cast<ZHM3ItemTemplateWeapon> (88 bytes)
template <> ZHM3ItemTemplateWeapon *geom_cast<ZHM3ItemTemplateWeapon>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3ItemTemplateWeapon>(pObj))
        return static_cast<ZHM3ItemTemplateWeapon *>(pObj);
    return 0;
}

// 0x00475cc4: ZNotorietyPapers::~ZNotorietyPapers (36 bytes)
ZNotorietyPapers::~ZNotorietyPapers() {}

// 0x00475ce8: ZNotorietyPapers::~ZNotorietyPapers (64 bytes)

// 0x00475d28: ZPostMissionPF::~ZPostMissionPF (36 bytes)
ZPostMissionPF::~ZPostMissionPF() {}

// 0x00475d4c: ZPostMissionPF::~ZPostMissionPF (64 bytes)

// 0x00475d8c: ZIntHash<unsigned int>::~ZIntHash (52 bytes)
template ZIntHash<uint32>::~ZIntHash();

// 0x00475dc0: ZIntHash<unsigned int>::~ZIntHash (36 bytes)

// 0x00475de4: ZHM3LevelControl::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControl::GetProperties() const {
    return Info;
}

// 0x00475df0: ZHM3LevelControl::GetEventPriority (8 bytes)
EEventPriority ZHM3LevelControl::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x00475df8: ZHM3LevelControl::HitmanDragBody (8 bytes)
void ZHM3LevelControl::HitmanDragBody(ZGEOM *pDragTarget) {}

// 0x00475e00: ZHM3LevelControl::HitmanDropDeadBody (8 bytes)
void ZHM3LevelControl::HitmanDropDeadBody(REF rBody, int iType) {}

// 0x00475e08: ZHM3LevelControl::OnHitmanMayAttackCloseCombat (8 bytes)
bool ZHM3LevelControl::OnHitmanMayAttackCloseCombat(ZHM3ItemWeapon *pWeapon, ZHM3Actor *pActor) {
    return true;
}

// 0x00475e10: ZHM3LevelControl::OnHitmanMayStrangulateTarget (8 bytes)
bool ZHM3LevelControl::OnHitmanMayStrangulateTarget(ZHM3Actor *pActor) {
    return true;
}

// 0x00475e18: ZHM3LevelControl::OnHitmanMayDisarmTarget (8 bytes)
bool ZHM3LevelControl::OnHitmanMayDisarmTarget(ZHM3Actor *pActor) {
    return true;
}

// 0x00475e20: ZHM3LevelControl::OnHitmanTakeHumanShield (8 bytes)
void ZHM3LevelControl::OnHitmanTakeHumanShield(ZHM3Actor *m_pTarget) {}

// 0x00475e28: ZHM3LevelControl::OnHitmanUnpackSniper (8 bytes)
void ZHM3LevelControl::OnHitmanUnpackSniper() {}

// 0x00475e30: ZHM3LevelControl::OnHitmanCloseInventory (8 bytes)
void ZHM3LevelControl::OnHitmanCloseInventory() {}

// 0x00475e38: ZHM3LevelControl::OnDropHitmanClothBundle (8 bytes)
void ZHM3LevelControl::OnDropHitmanClothBundle(ZHM3ClothBundle *pNewBundle) {}

// 0x00475e40: ZHM3LevelControl::BombExploded (8 bytes)
void ZHM3LevelControl::BombExploded(ZHM3ItemBomb *bomb) {}

// 0x00475e48: ZHM3LevelControl::OnBombPlaced (8 bytes)
void ZHM3LevelControl::OnBombPlaced(ZHM3ItemBomb *pBomb) {}

// 0x00475e50: ZHM3LevelControl::BombAddedToHitman (8 bytes)
void ZHM3LevelControl::BombAddedToHitman(ZItem *pBomb) {}

// 0x00475e58: ZHM3LevelControl::IsHitmanAllowedHere (8 bytes)
bool ZHM3LevelControl::IsHitmanAllowedHere(ESecurityZone eZone, ZHM3HmAs *pCurrentSuit, ZGEOM *pHeadWear, ZItem *pItemLeft, ZItem *pItemRight) {
    return true;
}

// 0x00475e60: ZHM3LevelControl::IsIgnoredWeapon (8 bytes)
bool ZHM3LevelControl::IsIgnoredWeapon(ZItemWeapon *pWeapon) {
    return false;
}

// 0x00475e68: ZHM3LevelControl::IsWeaponFoundAtHitman (12 bytes)
bool ZHM3LevelControl::IsWeaponFoundAtHitman(bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x00475e74: ZHM3LevelControl::TransferHitmanWeaponsToActor (8 bytes)
void ZHM3LevelControl::TransferHitmanWeaponsToActor(REF rActor, bool &bHandled) {
    bHandled = false;
}

// 0x00475e7c: ZHM3LevelControl::CanHMSyringeTarget (8 bytes)
bool ZHM3LevelControl::CanHMSyringeTarget(ZHM3Actor *pTarget, ZHM3ItemWeapon *pSyringe) const {
    return true;
}

// 0x00475e84: ZHM3LevelControl::CanHMSyringeItem (8 bytes)
bool ZHM3LevelControl::CanHMSyringeItem(ZHM3Item *pItem, ZHM3ItemWeapon *pSyringe) const {
    return true;
}

// 0x00475e8c: ZHM3LevelControl::CanHitmanFiberWireTarget (8 bytes)
bool ZHM3LevelControl::CanHitmanFiberWireTarget(ZHM3Actor *pTarget) const {
    return true;
}

// 0x00475e94: ZHM3LevelControl::CanHMPutItemIntoElevator (8 bytes)
bool ZHM3LevelControl::CanHMPutItemIntoElevator(ZGEOM *pElevator) const {
    return false;
}

// 0x00475e9c: ZHM3LevelControl::OnObjectExplode (8 bytes)
void ZHM3LevelControl::OnObjectExplode(ZGEOM *pObject) {}

// 0x00475ea4: ZHM3LevelControl::CanHMOperateElevatorButton (12 bytes)
bool ZHM3LevelControl::CanHMOperateElevatorButton(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x00475eb0: ZHM3LevelControl::OnActorDropItemsInHand (8 bytes)
void ZHM3LevelControl::OnActorDropItemsInHand(ZHM3Actor *pActor) {}

// 0x00475eb8: ZHM3LevelControl::CanHMPlaceItemToContainer (12 bytes)
bool ZHM3LevelControl::CanHMPlaceItemToContainer(ZItemContainer *pItemContainer, bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x00475ec4: ZHM3LevelControl::CanHMRetrieveItemFromContainer (12 bytes)
bool ZHM3LevelControl::CanHMRetrieveItemFromContainer(ZItemContainer *pItemContainer, bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x00475ed0: ZHM3LevelControl::PlaceItemToContainer (8 bytes)
bool ZHM3LevelControl::PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    return false;
}

// 0x00475ed8: ZHM3LevelControl::RetrieveItemFromContainer (8 bytes)
bool ZHM3LevelControl::RetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    return false;
}

// 0x00475ee0: ZHM3LevelControl::OnHitmanPlaceItemToContainer (8 bytes)
void ZHM3LevelControl::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {}

// 0x00475ee8: ZHM3LevelControl::OnHitmanRetrieveItemFromContainer (8 bytes)
void ZHM3LevelControl::OnHitmanRetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem) {}

// 0x00475ef0: ZHM3LevelControl::CanHitmanOperateGenericAction (12 bytes)
bool ZHM3LevelControl::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x00475efc: ZHM3LevelControl::OnHitmanBreakUtilBox (8 bytes)
void ZHM3LevelControl::OnHitmanBreakUtilBox(ZGEOM *pObject) {}

// 0x00475f04: ZHM3LevelControl::OnUtilBoxRepaired (8 bytes)
void ZHM3LevelControl::OnUtilBoxRepaired(ZGEOM *pObject) {}

// 0x00475f0c: ZHM3LevelControl::OnPickLockOpenDoor (8 bytes)
void ZHM3LevelControl::OnPickLockOpenDoor(ZGEOM *pDoor) {}

// 0x00475f14: ZHM3LevelControl::OnOpenedDoorWithKeycard (8 bytes)
void ZHM3LevelControl::OnOpenedDoorWithKeycard(ZGEOM *pDoor) {}

// 0x00475f1c: ZHM3LevelControl::OnHitmanReloadWeapon (8 bytes)
void ZHM3LevelControl::OnHitmanReloadWeapon(ZItem *pWeapon) {}

// 0x00475f24: ZHM3LevelControl::OnHitmanPickupWeapon (8 bytes)
void ZHM3LevelControl::OnHitmanPickupWeapon(ZItem *pPickupItem) {}

// 0x00475f2c: ZHM3LevelControl::OnHitmanPickupItem (8 bytes)
void ZHM3LevelControl::OnHitmanPickupItem(ZItem *pPickupItem) {}

// 0x00475f34: ZHM3LevelControl::OnHitmanDisarmNPC (8 bytes)
void ZHM3LevelControl::OnHitmanDisarmNPC(ZHM3Actor *m_pTarget) {}

// 0x00475f3c: ZHM3LevelControl::OnHitmanPutWeaponRightHandItem (8 bytes)
void ZHM3LevelControl::OnHitmanPutWeaponRightHandItem(ZItem *pItem) {}

// 0x00475f44: ZHM3LevelControl::OnHitmanPlacedBomb (8 bytes)
void ZHM3LevelControl::OnHitmanPlacedBomb() {}

// 0x00475f4c: ZHM3LevelControl::OnHitmanUseSyringeOnItem (8 bytes)
void ZHM3LevelControl::OnHitmanUseSyringeOnItem(ZHM3Item *pItem) {}

// 0x00475f54: ZHM3LevelControl::OnHitmanHideInCloset (8 bytes)
void ZHM3LevelControl::OnHitmanHideInCloset(ZGEOM *pDoor) {}

// 0x00475f5c: ZNotorietyPapers::GetProperties (12 bytes)
const ZPropertyInfo &ZNotorietyPapers::GetProperties() const {
    return Info;
}

// 0x00475f68: ZNotorietyPapers::CopyData (8 bytes)
void ZNotorietyPapers::CopyData(ZEventBase *pSource) {}

// 0x00475f70: ZPostMissionPF::GetProperties (12 bytes)
const ZPropertyInfo &ZPostMissionPF::GetProperties() const {
    return Info;
}

// 0x00475f7c: ZPostMissionPF::CopyData (8 bytes)
void ZPostMissionPF::CopyData(ZEventBase *pSource) {}

// 0x00475f84: ZHash<int, unsigned int>::~ZHash (72 bytes)
template ZHash<int32, uint32>::~ZHash();

// 0x00475fcc: ZHash<int, unsigned int>::~ZHash (72 bytes)

// 0x00476014: ZHash<int, unsigned int>::~ZHash (76 bytes)

// 0x00476060: ZHash<int, unsigned int>::Equals (20 bytes)
template bool ZHash<int32, uint32>::Equals(const int32 &, const int32 &) const;

// 0x00476074: ZHash<int, unsigned int>::SetSize (352 bytes)
template void ZHash<int32, uint32>::SetSize(uint32);

// 0x004761d4: ZHash<int, unsigned int>::GetArray (8 bytes)
template const void *ZHash<int32, uint32>::GetArray() const;

// 0x004761dc: ZHash<int, unsigned int>::NodeSize (8 bytes)
template uint32 ZHash<int32, uint32>::NodeSize();

// 0x004761e4: ZIntHash<unsigned int>::IntValue (16 bytes)
template void ZIntHash<uint32>::IntValue(const int32 &, uint32 &, uint32 &) const;

// 0x004761f4: ZFactoryProducer<ZNotorietyPapers>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZNotorietyPapers>::Create(ZROUTCLASSINFO &);

// 0x00476258: ZFactoryProducer<ZPostMissionPF>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostMissionPF>::Create(ZROUTCLASSINFO &);
