#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/hitman3/hm3difficultysettings.h"
#include "hitman3/background/trailcontrol.h"
#include "engine/zwindows/winsys.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zstring.h"
#include "hitman3/hitman3/hm3gamestats.h"
#include "hitman3/levelcontrol/money.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/levelcontrol/rating.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysinput.h"
#include "engine/drawing/renderbase.h"
#include "engine/globals/globals.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/background/wantedposter.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3actormovesets.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/pathfinder4/pf4interface.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

// 0x003d8dbc: ZHM3GameData::ZHM3GameData (416 bytes)
ZHM3GameData::ZHM3GameData()
    : m_rElevators(2, 0), m_rFriskGuards(2, 1), m_rItemTemplates(0x20, 0), m_rWantedPosters(10, 0) {
    m_pHitman = 0;
    m_pLevelControl = 0;
    m_pOSD = 0;
    m_rHitman = 0;
    m_pWeaponUgradeControl = 0;
    m_pZWindow = 0;
    m_pClothTracker = 0;
    m_pEventCamera = 0;
    m_pGUI = 0;
    m_pIngameMap = 0;
    g_pGameData = this;
    m_pMenuElements = new ZHM3MenuElements;
    m_pDifficultySettings = new ZHM3DifficultySettings;
    m_pMoneySystem = new ZMoneySystem;
    m_pNotorietySystem = new ZNotorietySystem;
    m_pRatingSystem = new ZRatingSystem;
    m_rActorCommunication = 0;
    m_rFightController = 0;
    m_rCoverList = 0;
    m_rActorFriskingHM = 0;
    m_eFriskOperation = eFriskOp_FO_TakeWeapons;
    m_pWeaponUgradeUtils = new ZWeaponUpgradeUtils;
    m_pBodyBagGroup = 0;
    m_fTension = 0.0f;
    m_fTensionDelta = 0.0f;
    m_pUsedWeaponPrims = 0;
    m_pTotalWeaponPrims = 0;
    m_lUsedWeaponPrimsCount = 0;
    m_lBigWeaponPrimsCount = 0;
    m_pTrailControl = new ZTrailControl;
    m_fHeartBeatTimer = 0.0f;
    m_fHeartBeatAmplitude = 0.0f;
    m_fHeartBeatAmplitudeMultiplier = 0.0f;
}

// 0x003d8f5c: ZHM3GameData::~ZHM3GameData (244 bytes)
ZHM3GameData::~ZHM3GameData() {
    delete m_pDifficultySettings;
    delete m_pMoneySystem;
    delete m_pNotorietySystem;
    delete m_pRatingSystem;
    delete GetMenuElements();
    delete m_pWeaponUgradeUtils;
    delete m_pTrailControl;
    if (m_pUsedWeaponPrims) {
        delete[] m_pUsedWeaponPrims;
    }
    if (m_pTotalWeaponPrims) {
        delete[] m_pTotalWeaponPrims;
    }
}

// 0x003d9148: ZHM3GameData::OnLevelChangeBegin (104 bytes)
void ZHM3GameData::OnLevelChangeBegin() {
    ZGameData::OnLevelChangeBegin();
    if (m_pDifficultySettings) {
        m_pDifficultySettings->LoadSettings();
    }
    if (m_pMoneySystem) {
        m_pMoneySystem->LoadSettings();
    }
    if (m_pNotorietySystem) {
        m_pNotorietySystem->LoadSettings();
    }
}

// 0x003d91b0: ZHM3GameData::Init (304 bytes)
void ZHM3GameData::Init() {
    ZGameData::Init();
    m_pActorMovesets = new ZHM3ActorMovesets;
    m_pBodyBagGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(
        CComRead(g_pEngineData->GetSceneCom(), "BodyBag")));
    if (g_pEngineData->m_pPathfinder4Data) {
        m_iPFBodyBagBoxTypeId = g_pEngineData->m_pPathfinder4Data->GetMetaId();
    } else {
        m_iPFBodyBagBoxTypeId = -1;
    }
    ZHM3Actor::StaticReset();
    ZHM3Actor::ResolveStaticResourceRefs();
    m_bLoadError = CComRead(g_pEngineData->GetGlobalCom(), "bLoadGameFailed");
    g_pEngineData->GetGlobalCom()->SetVal("bLoadGameFailed", false, CCOM_TYPE_BOOL);
    m_bLoadErrorM00 = false;
    m_bForceBriefingM00 = false;
}

// 0x003d92e0: ZHM3GameData::PreFrameUpdate (248 bytes)
void ZHM3GameData::PreFrameUpdate() {
    ZGameData::PreFrameUpdate();
    if (m_pMenuElements && m_pMenuElements->GetXMLGUISystem()
        && !m_pMenuElements->GetXMLGUISystem()->IsTRCWindowOpen()) {
        if (m_bGameJustLoaded) {
            GetGUI()->MenuOpened(true, ZGui::eHM3LoadSuccessMenu);
            m_pMenuElements->GetXMLGUISystem()->ActivateMenu("LoadSuccessMenu", true);
            m_bGameJustLoaded = false;
        }
        if (m_bLoadError) {
            GetGUI()->ResetPostfilter();
            GetGUI()->MenuOpened(true, ZGui::eHM3LoadSuccessMenu);
            m_pMenuElements->GetXMLGUISystem()->ActivateMenu("LoadErrorMenu", true);
            if (GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M00) {
                m_bLoadErrorM00 = true;
            }
            m_bLoadError = false;
        }
    }
    m_briefingControl.Update();
    UpdateHeartBeat();
}

// 0x003d93d8: ZHM3GameData::PostFrameUpdate (8 bytes)
void ZHM3GameData::PostFrameUpdate() {}

// 0x003d93e0: ZHM3GameData::GetDifficulty (8 bytes)
int32 ZHM3GameData::GetDifficulty() {
    return m_levelLinking.GetDifficulty();
}

// 0x003d93e8: ZHM3GameData::Save (8 bytes)
void ZHM3GameData::Save(ZSaveGame *pSaveGame) {}

// 0x003d93f0: ZHM3GameData::Load (8 bytes)
void ZHM3GameData::Load(ZLoadGame *pLoadGame) {}

// 0x003d93f8: ZHM3GameData::LoadSave (88 bytes)
void ZHM3GameData::LoadSave(ISerializerStream &stream, bool isSaving) {
    ZGameData::LoadSave(stream, isSaving);
    m_pTrailControl->LoadSave(stream, isSaving);
}

// 0x003d9450: ZHM3GameData::GetZWindows (80 bytes)
ZWINDOWS *ZHM3GameData::GetZWindows() {
    REF rWindows = CComRead(g_pEngineData->GetSceneCom(), "rWindows");
    return static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rWindows));
}

// 0x003d94a0: ZHM3GameData::OnLevelChangeLoadDone (8 bytes)
void ZHM3GameData::OnLevelChangeLoadDone() const {}

// 0x003d94a8: ZHM3GameData::GetAmmoEnumId (44 bytes)
TEnumID ZHM3GameData::GetAmmoEnumId(const char *pName) {
    return BS_Runtime::ZMaterialDescriptionDB::Instance().GetEnumId(
        "scene:AllLevels/Weapons#/Engine/Objects/Weapons/Ammo", pName);
}

// 0x003d94d4: ZHM3GameData::GetDifficultySettings (116 bytes)
sDifficultySettings ZHM3GameData::GetDifficultySettings() {
    return m_pDifficultySettings->GetDifficultySettings(m_levelLinking.GetDifficulty());
}

// 0x003d9548: ZHM3GameData::GetStats (100 bytes)
ZGameStats &ZHM3GameData::GetStats() {
    if (!m_pStats) {
        m_pStats = new ZHM3GameStats;
    }
    return *m_pStats;
}

// 0x003d95ac: ZHM3GameData::FindClosestElevator (360 bytes)
REF ZHM3GameData::FindClosestElevator(REF rGeom, float fMaxDist) {
    REF rClosest = 0;
    M33 mRootTM1;
    M33 mRootTM2;
    V3 vPos1;
    V3 vPos2;
    V3 vDist;
    if (fMaxDist < 1000.0f) {
        fMaxDist = 1000.0f;
    }
    if (m_rElevators.Count() == 0) {
        return 0;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
    if (!pGeom) {
        return 0;
    }
    fMaxDist *= fMaxDist;
    pGeom->GetRootTM(mRootTM1, vPos1);
    if (&m_rElevators) {
        RefRun RRun;
        GetElevators()->RunInitNxtRef(&RRun);
        REF rEH = GetElevators()->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pElevator = ZGEOM::RefToPtr(rEH);
            if (pElevator) {
                pElevator->GetRootTM(mRootTM2, vPos2);
                vPos2[1] = vPos1[1];
                vDist[0] = vPos1[0] - vPos2[0];
                vDist[1] = 0.0f;
                vDist[2] = vPos1[2] - vPos2[2];
                float fDist = vlen2(vDist);
                if (fDist < fMaxDist) {
                    fMaxDist = fDist;
                    rClosest = rEH;
                }
            }
            rEH = GetElevators()->RunNxtRef(&RRun);
        }
    }
    return rClosest;
}

// 0x003d9714: ZHM3GameData::IsItemInElevator (264 bytes)
REF ZHM3GameData::IsItemInElevator(ZGEOM *pGeom) {
    REF rParent;
    REF rEH;
    RefRun RRun;
    if (!pGeom) {
        return 0;
    }
    if (!pGeom->Parent() || !IsGeomType<ZGROUP>(pGeom->Parent()) || !(pGeom->Parent()->m_pBaseGeom->m_lControl & BASEGEOM_Dynamic)) {
        return 0;
    }
    rParent = pGeom->Parent()->GetRef();
    if (&m_rElevators) {
        GetElevators()->RunInitNxtRef(&RRun);
        rEH = GetElevators()->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (rEH == rParent) {
                return rEH;
            }
            rEH = GetElevators()->RunNxtRef(&RRun);
        }
        return 0;
    }
    return 0;
}

// 0x003d981c: ZHM3GameData::RegisterFriskGuard (100 bytes)
void ZHM3GameData::RegisterFriskGuard(REF rActor, REF rFriskBox) {
    REF *pRef;
    if (m_rFriskGuards.Exists(rActor)) {
        ZGEOM::RefToPtr(rActor);
        pRef = 0;
    } else {
        pRef = m_rFriskGuards.Add(rActor);
        *pRef = rFriskBox;
    }
}

// 0x003d9880: ZHM3GameData::DeRegisterFriskGuard (84 bytes)
void ZHM3GameData::DeRegisterFriskGuard(REF rActor) {
    if (m_rFriskGuards.Exists(rActor)) {
        m_rFriskGuards.Remove(rActor);
    }
}

// 0x003d98d4: ZHM3GameData::GetGuardsFriskBox (84 bytes)
REF ZHM3GameData::GetGuardsFriskBox(REF rActor) {
    if (m_rFriskGuards.Exists(rActor)) {
        return m_rFriskGuards.Find(rActor)[1];
    }
    return 0;
}

// 0x003d9928: ZHM3GameData::InitWeaponHandles (252 bytes)
void ZHM3GameData::InitWeaponHandles(uint32 *pData) {
    m_lTotalWeaponPrimsCount = *pData++;
    m_pTotalWeaponPrims = m_lTotalWeaponPrimsCount ? new SWeaponPrimRecord[m_lTotalWeaponPrimsCount] : 0;
    memcpy(m_pTotalWeaponPrims, pData, m_lTotalWeaponPrimsCount * sizeof(SWeaponPrimRecord));
    pData += m_lTotalWeaponPrimsCount * (sizeof(SWeaponPrimRecord) / sizeof(uint32));
    m_lUsedWeaponPrimsCount = *pData++;
    m_pUsedWeaponPrims = m_lUsedWeaponPrimsCount ? new SWeaponPrimRecord[m_lUsedWeaponPrimsCount] : 0;
    memcpy(m_pUsedWeaponPrims, pData, m_lUsedWeaponPrimsCount * sizeof(SWeaponPrimRecord));
    pData += m_lUsedWeaponPrimsCount * (sizeof(SWeaponPrimRecord) / sizeof(uint32));
    m_lBigWeaponPrimsCount = *pData++;
    m_pBigWeaponPrims = m_lBigWeaponPrimsCount ? new SWeaponPrimRecord[m_lBigWeaponPrimsCount] : 0;
    memcpy(m_pBigWeaponPrims, pData, m_lBigWeaponPrimsCount * sizeof(SWeaponPrimRecord));
}

// 0x003d9a24: ZHM3GameData::GetSuitcaseWeaponPrims (440 bytes)
void ZHM3GameData::GetSuitcaseWeaponPrims(int &Count, uint32 *pPrims) const {
    Count = 0;
    ZGROUP *pItemsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(
        CComRead(g_pEngineData->GetSceneCom(), "WeaponsGroup")));
    ZLevelLinking *pLevelLinking = GetLevelLinking();
    sSuitcaseItem suitcaseItem;
    pLevelLinking->GetSuitcaseItemReset();
    while (pLevelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
        if (!pItemsGroup) {
            continue;
        }
        const ZBaseGeom *pBase = pItemsGroup->m_pBaseGeom;
        while (pBase) {
            if (IsGeomType<ZItemTemplateWeapon>(pBase)
                && suitcaseItem.ItemType == ZHM3ItemTool::GetHM3Type(pBase->Name())) {
                ZItemTemplateWeapon *pWeaponTemplate = static_cast<ZItemTemplateWeapon *>(pBase->m_pExtraGeom);
                GetAllPrims(static_cast<ZGROUP *>(pWeaponTemplate), Count, pPrims);
                ZItemTemplateAmmo *pAmmoTemplate = pWeaponTemplate->GetAmmoTemplate(0);
                if (pAmmoTemplate) {
                    GetAllPrims(static_cast<ZGROUP *>(pAmmoTemplate), Count, pPrims);
                }
            }
            pItemsGroup->RecurGetNext(&pBase);
        }
    }
}

// 0x003d9bdc: ZHM3GameData::GetAllPrims (408 bytes)
void ZHM3GameData::GetAllPrims(ZGROUP *pItemGroup, int &iHashWordCount, uint32 *pHashWords) const {
    const ZBaseGeom *pItem = pItemGroup->m_pBaseGeom;
    while (pItem) {
        if (pItem->GetPrimHandle()) {
            zstring sFullPath(pItem->CalcTotalName(true).AsChar());
            for (char *p = sFullPath.begin(); p != sFullPath.end(); p++) {
                if (*p == '/') {
                    *p = '\\';
                }
            }
            char *pArchiveStart = stristr(sFullPath.c_str(), "weapons.zip");
            int iArchiveStart = pArchiveStart - sFullPath.begin();
            zstring sArchivePath = zstring(sFullPath, iArchiveStart, sFullPath.size() - iArchiveStart);
            uint32 lPathHashLow;
            uint32 lPathHashHigh;
            StrToI64(sArchivePath.c_str(), lPathHashLow, lPathHashHigh);
            pHashWords[iHashWordCount++] = lPathHashLow;
            pHashWords[iHashWordCount++] = lPathHashHigh;
        }
        pItemGroup->RecurGetNext(&pItem);
    }
}

// 0x003d9d74: ZHM3GameData::OnDecalRemoval (24 bytes)
void ZHM3GameData::OnDecalRemoval(uint32 index) {
    m_pTrailControl->OnDecalRemoval(index);
}

// 0x003d9d8c: ZHM3GameData::GiveDefaultWeapons (796 bytes)
OBM_FN void ZHM3GameData::GiveDefaultWeapons() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    bool bIsHideout = !striwcmp(g_pEngineData->GetSceneName(), "*Hideout*");
    int iLevelNum = pLevelLinking->GetCurrentLevelNum();
    EHM3ItemType aStandardDefaultWeapons[8];
    int iNumOfStandardDefaultWeapons;
    int i;
    if (iLevelNum == LEVEL_M13 && !bIsHideout) {
        return;
    }
    if (iLevelNum == LEVEL_M00 && !bIsHideout) {
        aStandardDefaultWeapons[0] = eHM3CC_FiberWire_01;
        aStandardDefaultWeapons[1] = eHM3Binoculars;
        aStandardDefaultWeapons[2] = eHM3ItemCoin;
        iNumOfStandardDefaultWeapons = 3;
    } else {
        aStandardDefaultWeapons[0] = eHM3CC_FiberWire_01;
        aStandardDefaultWeapons[1] = eHM3Binoculars;
        aStandardDefaultWeapons[2] = eHM3ItemCoin;
        aStandardDefaultWeapons[3] = eHM3CC_Syringe_Anastetic_01;
        aStandardDefaultWeapons[4] = eHM3CC_Syringe_Poison_01;
        aStandardDefaultWeapons[5] = eHM3RemoteBomb;
        aStandardDefaultWeapons[6] = eHM3RemoteControl;
        iNumOfStandardDefaultWeapons = 7;
    }
    for (i = 0; i < iNumOfStandardDefaultWeapons; i++) {
        sSuitcaseItem availableSuitcaseItem;
        int32 iReturn = pLevelLinking->GetAvailableItem(aStandardDefaultWeapons[i], availableSuitcaseItem);
        if (iReturn < 0) {
            continue;
        }
        pLevelLinking->PutItemInSuitcase(aStandardDefaultWeapons[i]);
    }
    SAdditionalWeapons aAdditionalWeapon[3] = {
        { eHM3PainKillers, 1 << IU_PAINKILLERS },
        { eHM3Adrenaline, 1 << IU_ADRENALINE },
        { eHM3ItemVestKevlar, (1 << IU_KEVLARVEST) | (1 << IU_FLAK_VEST) | (1 << IU_FLEXIBLE_FLAK_VEST) }
    };
    for (i = 0; i < 3; i++) {
        sSuitcaseItem availableSuitcaseItem;
        int32 iReturn = pLevelLinking->GetAvailableItem(aAdditionalWeapon[i].eItemType, availableSuitcaseItem);
        if (iReturn < 0 || (availableSuitcaseItem.lUpgradeMask & aAdditionalWeapon[i].iBitField) == 0) {
            continue;
        }
        pLevelLinking->PutItemInSuitcase(aAdditionalWeapon[i].eItemType);
    }
    char *pszBuildTag = 0;
    g_pSysInterface->GetOption("BuildTag", &pszBuildTag);
    if (pszBuildTag && strcasecmp(pszBuildTag, "Demo") == 0) {
        if (iLevelNum == LEVEL_M00) {
            sSuitcaseItem availableSuitcaseItem;
            pLevelLinking->GetAvailableItem(eHM3Binoculars, availableSuitcaseItem);
            availableSuitcaseItem.lUpgradeMask |= 1 << IU_IMPROVED_BINOCULAR_OPTICS;
            availableSuitcaseItem.lUpgradesAvailable |= 1 << IU_IMPROVED_BINOCULAR_OPTICS;
            pLevelLinking->AddAvailableItem(availableSuitcaseItem, true);
        }
    }
    if (iLevelNum == -1) {
        return;
    }
    EHM3ItemType aCustomWeapons[5] = {
        eHM3CustomHardballer, eHM3CustomSniper, eHM3CustomSMG, eHM3CustomMG, eHM3CustomSG
    };
    sStatStruct &Stats = pLevelLinking->GetProfileHeader()->aHeaders[pLevelLinking->GetDifficulty()].aStats[iLevelNum];
    for (i = 0; i < 5; i++) {
        sSuitcaseItem suitcaseItem;
        pLevelLinking->GetSuitcaseItem(aCustomWeapons[i], suitcaseItem);
        uint32 iSilenced = (suitcaseItem.lUpgradeMask & ((static_cast<uint64>(1) << UT_Silencer1) | (static_cast<uint64>(1) << UT_Silencer2))) != 0;
        switch (aCustomWeapons[i]) {
        case eHM3CustomHardballer:
            Stats.lCustomHardballerSilenced = iSilenced;
            break;
        case eHM3CustomSniper:
            Stats.lCustomSniperSilenced = iSilenced;
            break;
        case eHM3CustomSMG:
            Stats.lCustomSMGSilenced = iSilenced;
            break;
        case eHM3CustomMG:
        case eHM3CustomSG:
            Stats.lCustomMGSilenced = iSilenced;
            break;
        }
    }
}

// 0x003da0a8: ZHM3GameData::GetClosestPoster (352 bytes)
void ZHM3GameData::GetClosestPoster(REF rActor, REF &rPoster, float *pos) {
    V3 vActorPos;
    REF r;
    RefRun RRun;
    float fBestDist = 1.0e38f;
    ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
    rPoster = 0;
    if (!pActor) {
        return;
    }
    pActor->GetWorldPosition(vActorPos);
    if (&m_rWantedPosters) {
        (&m_rWantedPosters)->RunInitNxtRef(&RRun);
        r = (&m_rWantedPosters)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            PF4::ZLocation loc = static_cast<ZWantedPoster *>(ZGEOM::RefToPtr(r))->GetLocation();
            float d = vdist(loc.m_vPos, vActorPos);
            if (d < fBestDist) {
                rPoster = r;
                fBestDist = d;
                v3copy(pos, loc.m_vPos);
            }
            r = (&m_rWantedPosters)->RunNxtRef(&RRun);
        }
    }
}

// 0x003da208: ZHM3GameData::IsFrontEnd (64 bytes)
bool ZHM3GameData::IsFrontEnd() const {
    return stristr(g_pEngineData->GetSceneName(), "hitmanbloodmoney") != 0;
}

// 0x003da248: ZHM3GameData::IsInCutsequence (168 bytes)
bool ZHM3GameData::IsInCutsequence() {
    bool bIsInCutSequence;
    if (m_pMenuElements && m_pMenuElements->GetXMLGUISystem()
        && m_pMenuElements->GetXMLGUISystem()->GetNumOfWindows() != 0) {
        return false;
    }
    if (m_pHitman) {
        bIsInCutSequence = m_pHitman->IsInCutsequence();
        if (m_pHitman->CurrentLnkActionId() == HITMANACTION_PackUnpackSuitcase) {
            bIsInCutSequence = false;
        }
        return bIsInCutSequence;
    }
    return g_pSysInterface->WindowFirst->m_lInCutSequence != 0;
}

// 0x003da2f0: ZHM3GameData::LoadGameFailureScene (12 bytes)
const char *ZHM3GameData::LoadGameFailureScene() {
    return "hitmanbloodmoney";
}

// 0x003da2fc: ZHM3GameData::UpdateHeartBeat (456 bytes)
void ZHM3GameData::UpdateHeartBeat() {
    static const float fBeatAmp[2] = { 0.5f, 0.7f };
    static const float f2ndBeatTime = 0.2f;
    static const float fBeatRange = 0.075f;
    if (m_fTensionDelta > 10.0f) {
        m_fHeartBeatAmplitude = 1.0f;
    }
    float fAmpMul = m_fHeartBeatAmplitude;
    if (fAmpMul < m_fHeartBeatAmplitudeMultiplier) {
        fAmpMul = m_fHeartBeatAmplitudeMultiplier;
    }
    if (fAmpMul > 1.0f) {
        fAmpMul = 1.0f;
    }
    float fResult = 0.0f;
    if (fAmpMul > 0.0f) {
        if (m_fHeartBeatTimer <= fBeatRange)
            fResult = fBeatAmp[0];
        else if (m_fHeartBeatTimer >= f2ndBeatTime && m_fHeartBeatTimer <= f2ndBeatTime + fBeatRange)
            fResult = fBeatAmp[1];
        else
            fResult = 0.0f;
        fResult *= fAmpMul;
    }
    SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE,
                          SysInput::instance->m_iActiveController)
        ->SetRumbleBGPitch(fResult,
            m_fTensionDelta > 10.0f ? 1.0f : 0.0f);
    m_fHeartBeatTimer += g_pSysInterface->GetRealTimeDelta();
    if (2.0f / (m_fTension * 0.02f + 1.0f) < m_fHeartBeatTimer) {
        m_fHeartBeatTimer = 0.0f;
    }
    if (m_fHeartBeatAmplitude > 0.0f) {
        m_fHeartBeatAmplitude -= g_pSysInterface->GetRealTimeDelta() * 0.03f;
        if (m_fHeartBeatAmplitude < 0.0f) {
            m_fHeartBeatAmplitude = 0.0f;
        }
    }
    m_fHeartBeatAmplitudeMultiplier = 0.0f;
}

// 0x0046c200: ZHM3GameData::GetTotalWeaponPrimsCount (8 bytes)
uint32 ZHM3GameData::GetTotalWeaponPrimsCount() const {
    return m_lTotalWeaponPrimsCount;
}

// 0x0046c208: ZHM3GameData::GetTotalWeaponPrims (8 bytes)
uint32 *ZHM3GameData::GetTotalWeaponPrims() const {
    return reinterpret_cast<uint32 *>(m_pTotalWeaponPrims);
}

// 0x0046c210: ZHM3GameData::GetUsedWeaponPrimsCount (8 bytes)
uint32 ZHM3GameData::GetUsedWeaponPrimsCount() const {
    return m_lUsedWeaponPrimsCount;
}

// 0x0046c218: ZHM3GameData::GetUsedWeaponPrims (8 bytes)
uint32 *ZHM3GameData::GetUsedWeaponPrims() const {
    return reinterpret_cast<uint32 *>(m_pUsedWeaponPrims);
}

// 0x0046c220: ZHM3GameData::GetBigWeaponPrimsCount (8 bytes)
uint32 ZHM3GameData::GetBigWeaponPrimsCount() const {
    return m_lBigWeaponPrimsCount;
}

// 0x0046c228: ZHM3GameData::GetBigWeaponPrims (8 bytes)
uint32 *ZHM3GameData::GetBigWeaponPrims() const {
    return reinterpret_cast<uint32 *>(m_pBigWeaponPrims);
}

