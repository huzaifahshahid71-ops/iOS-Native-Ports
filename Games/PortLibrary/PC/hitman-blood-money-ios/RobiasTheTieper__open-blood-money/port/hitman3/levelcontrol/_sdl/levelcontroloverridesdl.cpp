// The level control's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the Lua mods hear of kills and
// may take over the mission outcome, the port reads the rating counters
// while a mission runs (the debug overlay, obm.rating.live), and a Quick
// Play mission starts at the launcher's notoriety.
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/_sdl/levelcontrolportsdl.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/actions_new.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zprimitive.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/levelcontrol/rating.h"
#include "hitman3/levelcontrol/money.h"
#include "engine/system/sysinput.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/gui/hm3savebase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "hitman3/hitman3/hm3audioevents.h"
#include "engine/drawing/renderbase.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/serializerlib/serializerstream.h"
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
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"

// Port copy of 0x003db340: ZHM3LevelControl::MissionCompleted (244 bytes) (src/hitman3/levelcontrol/levelcontrolbase.cpp)
void ZHM3LevelControl::MissionCompleted()
{
    // Port: a game mode with mission rules of its own (obm.mission) decides the outcome.
    if (PortModSuppressMissionOutcome(false, ""))
        return;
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

// Port copy of 0x003dcee4: ZHM3LevelControl::MissionFailed (228 bytes) (src/hitman3/levelcontrol/levelcontrolbase.cpp)
void ZHM3LevelControl::MissionFailed(const char *pszReason)
{
    // Port: a game mode with mission rules of its own (obm.mission) decides the outcome.
    if (PortModSuppressMissionOutcome(true, pszReason))
        return;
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

// Port copy of 0x003dcbbc: ZHM3LevelControl::CharacterKilled (544 bytes) (src/hitman3/levelcontrol/levelcontrolbase.cpp)
void ZHM3LevelControl::CharacterKilled(REF rCharacter)
{
    ZHM3Actor *pActor = ref_cast<ZHM3Actor>(rCharacter);
    // Port: the Lua mods can change who the kill counts against (obm.intercept "kill").
    const int32 eCredit = pActor->IsAccidentKilled()          ? MOD_KILL_ACCIDENT
        : pActor->flags.bits.m_bLastDamageWeaponOwnerIsHitman ? MOD_KILL_PLAYER
                                                              : MOD_KILL_OTHER;
    const int32 eNewCredit = PortModInterceptKill(rCharacter, eCredit);
    if (eNewCredit != eCredit) {
        if (eCredit == MOD_KILL_ACCIDENT) {
            pActor->SetAccidentKilled(false);
            if (m_stats.lAccidentKills > 0)
                --m_stats.lAccidentKills;
        }
        if (eNewCredit == MOD_KILL_ACCIDENT)
            IncAccidentKills(pActor, true);
        pActor->flags.bits.m_bLastDamageWeaponOwnerIsHitman = eNewCredit == MOD_KILL_PLAYER;
    }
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
        default:
            break;
        }
    }
    ChangeToDeadIcon(pActor);
    if (pActor->flags2.bits.m_bInContainer && pActor->m_eCharacterType != eCharacterType_OptionalTarget &&
        pActor->m_eCharacterType != eCharacterType_Target &&
        GetHM3GameData()->GetLevelControl())
        ++m_stats.lBodiesHidden;
    SCharacterKilled msg;
    msg.rActor = rCharacter;
    ZGEOM *pGeom = GetBaseGeom();
    pGeom->SendCommand(pGeom, g_pEngineData->RegisterZMsg("CharacterKilled", 0, 0, 0), &msg);
    // Port: the Lua mods hear of the kill.
    PortModOnActorKilled(rCharacter);
}

// Port copy of 0x003dd730: ZHM3LevelControl::WeaponUsed (268 bytes) (src/hitman3/levelcontrol/levelcontrolbase.cpp)
void ZHM3LevelControl::WeaponUsed(REF rWeapon, REF rVictim)
{
    // Port: the Lua mods learn which weapon a death is credited to (actor_killed).
    PortModOnWeaponUsed(rWeapon, rVictim);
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

OBM_PRIVATE_MEMBER(LevelControlDisguisesUsed, ZHM3LevelControl, int, m_iNumDisguisesUsed);
OBM_PRIVATE_MEMBER(LevelControlWitnesses, ZHM3LevelControl, REFTAB32, m_rtWitnesses);
OBM_PRIVATE_MEMBER(LevelControlCustomWeaponsStart, ZHM3LevelControl, uint32, m_iCustomWeaponsStart);
OBM_PRIVATE_MEMBER(LevelControlNormalStorage, ZHM3LevelControl, ZHitmanWeaponStorage *, m_pNormalWeaponStorage);
OBM_PRIVATE_MEMBER(LevelControlSmuggleStorage, ZHM3LevelControl, ZHitmanWeaponStorage *, m_pSmuggleWeaponStorage);
OBM_PRIVATE_MEMBER(LevelControlWeaponsUsedToKill, ZHM3LevelControl, ZIntHash<uint32>, m_WeaponsUsedToKill);

bool PortPlayerUsedDisguise(ZHM3LevelControl *level)
{
    return (level->*OBM_PRIVATE(LevelControlDisguisesUsed)) != 0;
}

bool PortPlayerCaughtOnTape()
{
    return ZHM3LevelControl::m_stats.lCaughtOnTape != 0;
}

// The end-of-mission counters as they stand now, without emptying the inventory
// or the weapon storage as the game does when the mission ends.
void PortLiveRatingStats(ZHM3LevelControl *pLevelControl, sStatStruct &stats)
{
    stats = ZHM3LevelControl::m_stats;
    stats.lDisguisesUsed = pLevelControl->*OBM_PRIVATE(LevelControlDisguisesUsed);
    stats.lWitnesses = 0;
    REFTAB32 &rtWitnesses = pLevelControl->*OBM_PRIVATE(LevelControlWitnesses);
    RefRun run;
    rtWitnesses.RunInitNxtRef(&run);
    for (REF ref = rtWitnesses.RunNxtRef(&run); run._RunPtr; ref = rtWitnesses.RunNxtRef(&run)) {
        ZHM3Actor *witness = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(ref));
        if (witness && !witness->IsDead())
            ++stats.lWitnesses;
    }
    // The debug overlay and obm.rating.live may ask while a scene loads, before
    // 47 exists.
    ZHitman3 *hitman = GetHM3GameData()->GetHitman();
    if (hitman)
        stats.lSuitLeftOnLevel = hitman->GetCurrentSuit() != hitman->GetHMAsHM();
    uint32 weapons = pLevelControl->GetCustomWeaponsInventoryCount();
    if (ZHitmanWeaponStorage *pStorage = pLevelControl->*OBM_PRIVATE(LevelControlNormalStorage))
        weapons += pStorage->NrOfCustomWeaponsInStorage();
    if (ZHitmanWeaponStorage *pStorage = pLevelControl->*OBM_PRIVATE(LevelControlSmuggleStorage))
        weapons += pStorage->NrOfCustomWeaponsInStorage();
    const uint32 lStart = pLevelControl->*OBM_PRIVATE(LevelControlCustomWeaponsStart);
    stats.lCustomWeaponsLeftOnLevel = weapons < lStart ? lStart - weapons : 0;
    if (ZHM3ItemTemplateWeapon *weapon = pLevelControl->GetMostUsedWeapon()) {
        stats.ePreferredWeapon = weapon->GetHM3ItemType();
        // As the game's (ZHM3LevelControl::MissionCompleted2): a weapon with no kill
        // has no entry.
        if (uint32 *piKills = (pLevelControl->*OBM_PRIVATE(LevelControlWeaponsUsedToKill)).Get(weapon->GetRef()))
            stats.lPreferredWeaponKills = *piKills;
    }
}

// Port copy of 0x003dbdb8: ZHM3LevelControl::PostInit2 (1112 bytes) (src/hitman3/levelcontrol/levelcontrolbase.cpp)
void ZHM3LevelControl::PostInit2()
{
    SetupPostFilters();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    bool bCompleted = pLevelLinking->IsCompleted(pLevelLinking->GetCurrentLevelNum());
    pLevelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore = bCompleted;
    if (!g_pEngineData->m_LoadingGame) {
        if (strcmp(pLevelLinking->GetCurrentLevelName(), "M00") != 0 && strcmp(pLevelLinking->GetCurrentLevelName(), "M13") != 0 &&
            pLevelLinking->GetDifficulty() > 0)
            m_bShowNotoriety = true;
        else
            m_bShowNotoriety = false;
        ZMSG msgRemItemFromInv = g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0);
        {
            RefRun RRun;
            bool bItemAttachedToHand = false;
            static_cast<REFTAB *>(&m_BeginningItems)->RunInitNxtRef(&RRun);
            REF rRef = static_cast<REFTAB *>(&m_BeginningItems)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pItem = ZGEOM::RefToPtr(rRef);
                GetHM3GameData()->GetHitman()->AddItemToInventory(rRef);
                if (pItem && IsGeomType<ZHM3ItemTemplateWeapon>(pItem) &&
                    static_cast<ZHM3ItemTemplateWeapon *>(pItem)->GetItemSize() == ITEMSIZE_LARGE) {
                    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(
                        GetHM3GameData()->GetHitman()->GetItemInInventory(static_cast<ZHM3ItemTemplateWeapon *>(pItem)->GetHM3ItemType()));
                    if (GetHM3GameData()->GetLevelControl()->HitmanWeaponStorageExists(true)) {
                        GetHM3GameData()->GetHitman()->SendCommand(msgRemItemFromInv, reinterpret_cast<void *>(pWeapon->GetRef()), 0);
                        pWeapon->SetItemOwner(0, 0, true, true);
                        pWeapon->SetState(IS_NORMAL, 0);
                        AddWeaponToHitmanWeaponStorage(pWeapon, true);
                    } else if (!bItemAttachedToHand) {
                        GetHM3GameData()->GetHitman()->AttachRHandItem(pWeapon->GetRef());
                        if (GetHM3GameData()->GetOSD())
                            GetHM3GameData()->GetOSD()->ActionGetItem(ZHM3ItemTool::GetHM3Type(pItem->Name()));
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
        // Port: a mission started from Quick Play has the notoriety chosen
        // there, as if the missions before it had earned it.
        const int32 lQuickNotoriety = LauncherQuickStartNotoriety(iCurrentLevel);
        if (lQuickNotoriety >= 0)
            pLevelLinking->SetNotoriety(static_cast<uint32>(lQuickNotoriety));
    }
}
