#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLBASE_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLBASE_H

class ZHM3ItemBomb;

class ZGEOM;
class ZHM3ItemTemplateWeapon;
class ZHitman3;
class ZHitmanWeaponStorage;
class ZMusicController;
class ZPostFilterCollectionEvent;
class ZPostFilterEvent;
class ZPostFilterSetEvent;
class ZOSD;
class ZGui;
class CIngameMap;
class ZWINDOWS;
class ZHM3WeaponUpgradeControl;
class ZHM3CameraEventCameraClass;
class ZHM3CameraClass;
class ZHM3ActorMovesets;
class ZHM3DifficultySettings;
class ZMoneySystem;
class ZNotorietySystem;
class ZRatingSystem;
class ZClothTracker;
class ZHM3DialogControl;
class ZWeaponUpgradeUtils;
class ZGROUP;
class ZTrailControl;
class ZParticleEmitter;
class ZHM3LevelControl;
class ZEventBase;
class ZAction;
class ZItemWeapon;
#include "engine/zstdlib/zhash.h"
#include "openblood/engine_types.h"
#include "engine/audio/sounddefowner.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zprimitive.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/camera/basecamera.h"
#include "engine/zstdlib/reftab.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/animation/animation.h"
#include "hitman3/levelcontrol/briefingcontrol.h"

inline const char *BaseGeomName(const ZBaseGeom *pBaseGeom) {
    const char *pName = pBaseGeom->m_Name;
    if (pName)
        return pName;
    return "<NONAME>";
}

#include "hitman3/interfaces/friskop.h"

struct SCharacterKilled {
    REF rActor;
};

struct _sDifficultySettings {
    float fstanddowntime;
    float ffollowtrailtime;
    float fhunttargettracktime;
    float fseethroughdisguisedistance;
    float fseethroughdisguisespeed;
    float fforgetdisguisespeed;
    float frunsuspiciousrange;
    float faccuracymodifier;
    float fburstlength;
    float frofmultiplier;
    float faimspeed;
    float fdrawspeedmultiplier;
    float fshothearingrange;
    float fscreamhearingrange;
    float fcheckfootstepsbehindrange;
    float factorrelaxedvisionrange;
    float factorrelaxedfov;
    float factoralertvisionrange;
    float factoralertfov;
    float ffallingdamagemultiplier;
    float fusecoverpercentage;
    float fbleedtodeathtime;
    float fciviliansattackhmpercentage;
    float fcivilianhidetime;
    float flockpicktimemultiplier;
    float ffriskintrusiondecaytime;
    float fsmallweaponvisiblemultiplierciv;
    float fsmallweaponvisiblemultipliergrd;
    int ihitmanhitpoints;
    int iguardhitpoints;
    int icivilianhitpoints;
    int itargethitpoints;
    unsigned char bautoaim;
    unsigned char bheadshotsagainsthitman;
    float fmoneymultiplier;
    float fmaxmoneymultiplier;
    float fcleanupprice;
    float finnocentbribeprice;
    float fpolicebribeprice;
    float fnewidentityprice;
    float fweaponupgradeprice;
    float fweaponretrieveprice;
};

typedef _sDifficultySettings sDifficultySettings;

class ZSaveGame;
class ZLoadGame;

class ZHM3GameData : public ZGameData {
    friend class ZItemUpgrades;
    friend struct ZHM3GameDataLayoutCheck;
    friend class ZHM3CameraClass;
    friend class ZHM3CameraEventCameraClass;
    friend class ZHM3LevelControlM00;
public:
    ZHM3GameData();
    virtual ~ZHM3GameData();
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);
    virtual void Init();
    virtual void OnLevelChangeBegin();
    virtual void OnLevelChangeLoadDone() const;
    virtual void PreFrameUpdate();
    virtual void PostFrameUpdate();
    virtual TEnumID GetAmmoEnumId(const char *pName);
    virtual bool IsFrontEnd() const;
    virtual ZGameStats &GetStats();
    virtual void InitWeaponHandles(uint32 *pData);
    virtual uint32 GetTotalWeaponPrimsCount() const;
    virtual uint32 *GetTotalWeaponPrims() const;
    virtual uint32 GetUsedWeaponPrimsCount() const;
    virtual uint32 *GetUsedWeaponPrims() const;
    virtual uint32 GetBigWeaponPrimsCount() const;
    virtual uint32 *GetBigWeaponPrims() const;
    virtual void GetSuitcaseWeaponPrims(int &Count, uint32 *pPrims) const;
    void GetAllPrims(ZGROUP *pItemGroup, int &iHashWordCount, uint32 *pHashWords) const;
    void GiveDefaultWeapons();
    virtual bool IsInCutsequence();
    virtual const char *LoadGameFailureScene();
    virtual void Save(ZSaveGame *pSaveGame);
    virtual void Load(ZLoadGame *pLoadGame);
    virtual void OnDecalRemoval(uint32 index);
    ZHM3BriefingControl *GetBriefingControl() { return &m_briefingControl; }
    ZHitman3 *GetHitman() { return m_pHitman; }
    void SetHitman(ZHitman3 *pHitman) {
        m_pHitman = pHitman;
        m_rHitman = pHitman->GetRef();
        SetPlayer(m_pHitman, 0);
    }
    void SetHitmanCameraToggleAllowed(bool bOnOff);
    REF GetHitmanRef() { return m_rHitman; }
    ZHM3LevelControl *GetLevelControl() { return m_pLevelControl; }
    void SetLevelControl(ZHM3LevelControl *pLevelControl) { m_pLevelControl = pLevelControl; }
    ZHM3CameraEventCameraClass *GetEventCamera() { return m_pEventCamera; }
    ZHM3CameraClass *GetMainCamera() { return m_pMainCamera; }
    ZOSD *GetOSD() { return m_pOSD; }
    void SetOSD(ZOSD *pOSD) { m_pOSD = pOSD; }
    void SetHeartBeatAmplitudeMultiplier(float multiplier) { m_fHeartBeatAmplitudeMultiplier = multiplier; }
    void SetTension(float fTension, float fOldTension);
    REF IsItemInElevator(ZGEOM *pGeom);
    ZGui *GetGUI() { return m_pGUI; }
    void SetGUI(ZGui *pGUI) { m_pGUI = pGUI; }
    ZWINDOWS *GetZWindows();
    CIngameMap *GetIngameMap() { return m_pIngameMap; }
    void SetIngameMap(CIngameMap *pIngameMap) { m_pIngameMap = pIngameMap; }
    ZHM3WeaponUpgradeControl *GetWeaponUpgradeControl() { return m_pWeaponUgradeControl; }
    void SetWeaponUpgradeControl(ZHM3WeaponUpgradeControl *pControl) { m_pWeaponUgradeControl = pControl; }
    float GetTension() const { return m_fTension; }
    int32 GetNumItemTemplates() const { return (&m_rItemTemplates)->Count(); }
    ZGEOM *GetItemTemplate(int32 iIndex) const { return ZGEOM::RefToPtr(m_rItemTemplates[iIndex]); }
    int GetPFBodyBagBoxTypeId() const { return m_iPFBodyBagBoxTypeId; }
    REF GetActorCommunication() const { return m_rActorCommunication; }
    void SetActorCommunication(REF rActorCommunication) { m_rActorCommunication = rActorCommunication; }
    REF GetFightController() const { return m_rFightController; }
    void SetFightController(REF rFightController) { m_rFightController = rFightController; }
    ZHM3DialogControl *GetDialogControl() { return m_pDialogControl; }
    ZTrailControl *GetTrailControl() { return m_pTrailControl; }
    ZGROUP *GetBodyBagGroup() { return m_pBodyBagGroup; }
    ZClothTracker *GetClothTracker() { return m_pClothTracker; }
    void SetClothTracker(ZClothTracker *pClothTracker) { m_pClothTracker = pClothTracker; }
    void SetDialogControl(ZHM3DialogControl *pDialogControl) { m_pDialogControl = pDialogControl; }
    int32 GetDifficulty();
    bool IsLoadErrorM00() const { return m_bLoadErrorM00; }
    void SetForceBriefingM00(bool bForce) { m_bForceBriefingM00 = bForce; }
    ZLevelLinking *GetLevelLinking() { return &m_levelLinking; }
    ZLevelLinking *GetLevelLinking() const { return const_cast<ZLevelLinking *>(&m_levelLinking); }
    // The debug line record places this accessor in hm3gamedata.h next to the
    // other member getters; the member name carries IOI's original typo.
    ZWeaponUpgradeUtils *GetWeaponUpgradeUtils() { return m_pWeaponUgradeUtils; }
    ZNotorietySystem *GetNotorietySystem() { return m_pNotorietySystem; }
    ZMoneySystem *GetMoneySystem() { return m_pMoneySystem; }
    ZRatingSystem *GetRatingSystem() { return m_pRatingSystem; }
    REFTAB &GetItemTemplates() { return m_rItemTemplates; }
    REF GetGuardsFriskBox(REF rActor);
    void RegisterFriskGuard(REF rActor, REF rFriskBox);
    void DeRegisterFriskGuard(REF rActor);
    void UpdateHeartBeat();
    REFTAB *GetElevators() { return &m_rElevators; }
    void AddElevator(REF rButton) { m_rElevators.Add(rButton); }
    void AddWantedPoster(REF rPoster);
    sDifficultySettings GetDifficultySettings();
    void GetClosestPoster(REF rActor, REF &rPoster, float *pos);
    REF FindClosestElevator(REF rGeom, float fMaxDist);
private:
    ZHitman3 *m_pHitman;                            // 0x0a40
public:
    REF m_rHitman;                                  // 0x0a44
private:
    ZHM3LevelControl *m_pLevelControl;              // 0x0a48
    ZOSD *m_pOSD;                                   // 0x0a4c
    ZGui *m_pGUI;                                   // 0x0a50
    CIngameMap *m_pIngameMap;                       // 0x0a54
    ZLevelLinking m_levelLinking;                   // 0x0a58
    ZHM3BriefingControl m_briefingControl;          // 0x6878
    ZWINDOWS *m_pZWindow;                           // 0x68ec
    ZHM3WeaponUpgradeControl *m_pWeaponUgradeControl; // 0x68f0
    ZHM3CameraEventCameraClass *m_pEventCamera;     // 0x68f4
    ZHM3CameraClass *m_pMainCamera;                 // 0x68f8
    ZHM3ActorMovesets *m_pActorMovesets;            // 0x68fc
    ZHM3DifficultySettings *m_pDifficultySettings;  // 0x6900
    ZMoneySystem *m_pMoneySystem;                   // 0x6904
    ZNotorietySystem *m_pNotorietySystem;           // 0x6908
    ZRatingSystem *m_pRatingSystem;                 // 0x690c
    REF m_rActorCommunication;                      // 0x6910
    REF m_rFightController;                         // 0x6914
public:
    REF m_rCoverList;                               // 0x6918
private:
    ZClothTracker *m_pClothTracker;                 // 0x691c
public:
    REF m_rActorFriskingHM;                         // 0x6920
    eFriskOp m_eFriskOperation;                     // 0x6924
private:
    ZHM3DialogControl *m_pDialogControl;            // 0x6928
    REFTAB m_rElevators;                            // 0x692c
    ZWeaponUpgradeUtils *m_pWeaponUgradeUtils;      // 0x6948
    REFTAB m_rFriskGuards;                          // 0x694c
    REFTAB m_rItemTemplates;                        // 0x6968
    float m_fTension;                               // 0x6984
    float m_fTensionDelta;                          // 0x6988
    ZGROUP *m_pBodyBagGroup;                        // 0x698c
    SWeaponPrimRecord *m_pTotalWeaponPrims;                    // 0x6990
    uint32 m_lTotalWeaponPrimsCount;                // 0x6994
    SWeaponPrimRecord *m_pUsedWeaponPrims;                     // 0x6998
    uint32 m_lUsedWeaponPrimsCount;                 // 0x699c
    SWeaponPrimRecord *m_pBigWeaponPrims;                      // 0x69a0
    uint32 m_lBigWeaponPrimsCount;                  // 0x69a4
    ZTrailControl *m_pTrailControl;                 // 0x69a8
    int m_iPFBodyBagBoxTypeId;                      // 0x69ac
    REFTAB m_rWantedPosters;                        // 0x69b0
    bool m_bLoadError;                              // 0x69cc
    bool m_bLoadErrorM00;                           // 0x69cd
    bool m_bForceBriefingM00;                       // 0x69ce
    unsigned char unknown_69cf[0x1];
    float m_fHeartBeatTimer;                        // 0x69d0
    float m_fHeartBeatAmplitude;                    // 0x69d4
    float m_fHeartBeatAmplitudeMultiplier;          // 0x69d8
    unsigned char unknown_69dc[0x4];
};

extern ZGameData *g_pGameData;

#define GetHM3GameData() (static_cast<ZHM3GameData *>(g_pGameData))

#if !defined(OPENBLOOD_HOST_TEST)
typedef char check_zhm3gamedata_size[(sizeof(void *) != 4 || (sizeof(ZHM3GameData) == 0x69e0)) ? 1 : -1];
typedef char check_zhm3gamedata_align[(__alignof__(ZHM3GameData) == 8) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZHM3BriefingControlLayoutCheck {
};
inline void ZHM3GameData::SetHitmanCameraToggleAllowed(bool bOnOff) {
    m_pHitman->m_bCameraToggleAllowed = bOnOff;
}

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3GameDataLayoutCheck {
    typedef char check_zhm3gamedata_hitman_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_pHitman) == 0xa40) ? 1 : -1];
    typedef char check_zhm3gamedata_levelcontrol_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_pLevelControl) == 0xa48) ? 1 : -1];
    typedef char check_zhm3gamedata_briefingcontrol_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_briefingControl) == 0x6878) ? 1 : -1];
    typedef char check_zhm3gamedata_eventcamera_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_pEventCamera) == 0x68f4) ? 1 : -1];
    typedef char check_zhm3gamedata_elevators_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_rElevators) == 0x692c) ? 1 : -1];
    typedef char check_zhm3gamedata_tension_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_fTension) == 0x6984) ? 1 : -1];
    typedef char check_zhm3gamedata_wantedposters_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_rWantedPosters) == 0x69b0) ? 1 : -1];
    typedef char check_zhm3gamedata_loaderror_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_bLoadError) == 0x69cc) ? 1 : -1];
    typedef char check_zhm3gamedata_heartbeat_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_fHeartBeatAmplitudeMultiplier) == 0x69d8) ? 1 : -1];
    typedef char check_zhm3gamedata_coverlist_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_rCoverList) == 0x6918) ? 1 : -1];
    typedef char check_zhm3gamedata_actorfrisking_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_rActorFriskingHM) == 0x6920) ? 1 : -1];
    typedef char check_zhm3gamedata_friskoperation_offset[(OPENBLOOD_MEMBER_OFFSET(ZHM3GameData, m_eFriskOperation) == 0x6924) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET
#endif

class ZItem;
class ZHM3Actor;
class ZHM3ClothBundle;
class ZItemContainer;
class ZHM3Item;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZHM3ItemWeapon;
struct SExtendedImpactInfo;
class ZHM3LevelControl : public CBaseEvent<ZBoxPrimitive> {
    friend struct cProperties;
public:
    ZHM3LevelControl();
    void AddWitness(REF rWitness);
    uint32 GetWeaponKills(EHM3ItemType eItemType);
    ZHM3ItemTemplateWeapon *GetMostUsedWeapon();
    int32 GetNoisyShots();
    uint32 CalcActorCount();
    uint32 GetCustomWeaponsInventoryCount();
    void EmptyHMInventory();
    uint32 GetActorCount() const { return m_iActorCount; }
    virtual ~ZHM3LevelControl() {}
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    ZParticleEmitter *AllocBreathEmitter(ZGROUP *pDest);
    REF GetBreathEmitter() const { return m_rBreathEmitter; }
    void Init();
    void Init2();
    void PostInit2();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    virtual void MusicInit();
    virtual void CharacterKilled(REF rCharacter);
    virtual void CharacterHarmed(REF rCharacter);
    virtual bool HitmanHideWeapon();
    virtual void HitmanDragBody(ZGEOM *pDragTarget);
    virtual void HitmanDropDeadBody(REF rBody, int iType);
    virtual void HitmanPickupItem(ZItem *pItem);
    virtual void HitmanDropItem(ZItem *pItem);
    virtual void HitmanUseItem(ZItem *pItem);
    virtual void HitmanThrowItem(ZItem *pItem);
    virtual Animation::Header *HitmanGetCurrentUBAnim(uint32 *pFrameControl);
    virtual void HitmanDied();
    virtual void HitmanNearDeath();
    virtual bool OnHitmanMayAttackCloseCombat(ZHM3ItemWeapon *pWeapon, ZHM3Actor *pActor);
    virtual bool OnHitmanMayStrangulateTarget(ZHM3Actor *pActor);
    virtual bool OnHitmanMayDisarmTarget(ZHM3Actor *pActor);
    virtual void OnHitmanTakeHumanShield(ZHM3Actor *m_pTarget);
    virtual void OnHitmanUnpackSniper();
    virtual void OnHitmanCloseInventory();
    virtual void OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom);
    virtual void OnDropHitmanClothBundle(ZHM3ClothBundle *pNewBundle);
    virtual void BombExploded(ZHM3ItemBomb *bomb);
    virtual void OnBombPlaced(ZHM3ItemBomb *pBomb);
    virtual void BombAddedToHitman(ZItem *pBomb);
    virtual void MissionFailed(const char *pszReason);
    virtual void CalculateExtraStats();
    virtual void MissionCompleted();
    virtual void MissionCompleted2();
    virtual void TerminateScene();
    virtual void CompleteObjective(int32 iObjective, bool bTickoffMark);
    virtual void UnCompleteObjective(int32 iObjective);
    virtual void HideObjective(int32 iObjective);
    virtual void UnHideObjective(int32 iObjective);
    virtual bool IsHitmanAllowedHere(ESecurityZone eZone, ZHM3HmAs *pCurrentSuit, ZGEOM *pHeadWear, ZItem *pItemLeft, ZItem *pItemRight);
    virtual bool IsIgnoredWeapon(ZItemWeapon *pWeapon);
    virtual bool IsWeaponFoundAtHitman(bool &bHandled);
    virtual void TransferHitmanWeaponsToActor(REF rActor, bool &bHandled);
    virtual bool CanHMSyringeTarget(ZHM3Actor *pTarget, ZHM3ItemWeapon *pSyringe) const;
    virtual bool CanHMSyringeItem(ZHM3Item *pItem, ZHM3ItemWeapon *pSyringe) const;
    virtual bool CanHitmanFiberWireTarget(ZHM3Actor *pTarget) const;
    virtual bool CanHMPutItemIntoElevator(ZGEOM *pElevator) const;
    virtual void OnObjectExplode(ZGEOM *pObject);
    virtual bool CanHMOperateElevatorButton(ZAction *pAction, bool &bHandled);
    virtual void OnActorDropItemsInHand(ZHM3Actor *pActor);
    virtual void DisguiseUsed(REF rDisguise);
    virtual bool CanHMPlaceItemToContainer(ZItemContainer *pItemContainer, bool &bHandled);
    virtual bool CanHMRetrieveItemFromContainer(ZItemContainer *pItemContainer, bool &bHandled);
    virtual bool PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    virtual bool RetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    virtual void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    virtual void OnHitmanRetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    virtual bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    virtual void OnHitmanBreakUtilBox(ZGEOM *pObject);
    virtual void OnUtilBoxRepaired(ZGEOM *pObject);
    virtual void OnPickLockOpenDoor(ZGEOM *pDoor);
    virtual void OnOpenedDoorWithKeycard(ZGEOM *pDoor);
    virtual void OnHitmanReloadWeapon(ZItem *pWeapon);
    virtual void OnHitmanPickupWeapon(ZItem *pPickupItem);
    virtual void OnHitmanPickupItem(ZItem *pPickupItem);
    virtual void OnHitmanDisarmNPC(ZHM3Actor *m_pTarget);
    virtual void OnHitmanPutWeaponRightHandItem(ZItem *pItem);
    virtual void OnHitmanPlacedBomb();
    virtual void OnHitmanUseSyringeOnItem(ZHM3Item *pItem);
    virtual void OnHitmanUseSyringe(EHM3ItemType eWeaponType);
    virtual void OnHitmanHideInCloset(ZGEOM *pDoor);
    static ZPropertyInfo Info;
    REF GetWaterSplashParticlesystem();
    bool ObjectiveExists(int32 iObjective, bool bIncludeHidden);
    bool IsObjectiveCompleted(int32 iObjective);
    void ChangeObjectiveText(int32 iObjective, const char *pText);
    void ClearChangedObjectiveText(int32 iObjective);
    void ChangeObjectivePath(int32 iObjective, const char *pText);
    void ClearChangedObjectivePath(int32 iObjective);
    bool IsContainerAllowedHere(REF rItem);
    bool IsHitmanAllowed();
    void SubscribeHitmanChangeClothes(REF rSubscriber);
    void WeaponUsed(REF rWeapon, REF rVictim);
    void IncShotCount(ZHM3ItemWeapon *pWeapon);
    void SetTargetNum(REF rTarget, int32 iTargetNum);
    int32 GetTargetNum(REF rTarget);
    void TargetKilledWith(REF rTarget, REF rWeapon);
    void IncCleanKills(REF rTarget);
    void AudioAddPauseObject(REF rSource);
    void AddWeaponToHitmanWeaponStorage(ZHM3ItemWeapon *pWeapon, bool bNormal);
    int32 StartEventMusic(int32 lSoundDefEntry);
    bool CanHitmanUseSyringe(EHM3ItemType eWeaponType) const;
    int GetSyringeUsed(EHM3ItemType eWeaponType) const;
    REF CreateSecurityDeviceFromTemplate();
    void DebugDumpStatistics();
    void IncBodiesFound(ZHM3Actor *pActor);
    void IncAccidentKills(ZHM3Actor *pActor, bool bIgnoreDamage);
    bool HitmanWeaponStorageExists(bool bNormal);
    void SetHitmanWeaponStorage(ZHitmanWeaponStorage *pStorage);
    void ChangeToDeadIcon(ZHM3Actor *pActor);
    void GetShootIntoGroundData(float *p1, float *p2, float *p3, float *n);
    void SetShootIntoGroundData(SExtendedImpactInfo *pImpact);
    void PostFilterFade();
    void SetupPostFilters();
    static sStatStruct m_stats;
    static ZMessageResolver s_msgStealTape;
    ZMusicController *GetMusicController() { return m_pMusicController; }
    ZMusicController &MusicControl() { return *m_pMusicController; }
protected:
    friend struct ZHM3LevelControlLayoutCheck;
    friend class ZHM3LevelControlM13;
    friend class ZAudio_Set3DMusic;
    friend class ZHitman3;
    float m_fHitmanDiedAt;                                  // 0x030
    ZMusicController *m_pMusicController;                   // 0x034
    ZSDOwner m_Music;                                       // 0x038
    uint32 m_iMusicDefinition;                              // 0x048
    REFTAB m_rHitmanChangeClothesSubscribers;               // 0x04c
    ZIntHash<uint32> m_WeaponsUsedToKill;
    ZIntHash<uint32> m_WeaponsFired;
    int m_iNumWeaponsUsed;                                  // 0x0a8
    REF m_pDisguisesUsed[64];                               // 0x0ac
    int m_iNumDisguisesUsed;                                // 0x1ac
public:
    bool m_bTapeStolen;                                     // 0x1b0
private:
    unsigned char unknown_1b1[0x3];
    uint32 m_iCustomWeaponsStart;                           // 0x1b4
    uint32 m_iActorCount;                                   // 0x1b8
    REF m_arTargets[6];                                     // 0x1bc
    REF m_arTargetsKilledWith[6];                           // 0x1d4
    REFTAB m_HarmedCharacters;                              // 0x1ec
    REFTAB32 m_rtAudioPauseObjects;                         // 0x208
    TIMETYPE m_fTimeSinceLastOneliner;                      // 0x2b4
    int32 m_lObjectiveHiddenFlags;                          // 0x2b8
    int32 m_lObjectiveCompletedFlags;                       // 0x2bc
    bool m_bShowNotoriety;                                  // 0x2c0
    unsigned char unknown_2c1[0x3];
    ZHitmanWeaponStorage *m_pNormalWeaponStorage;           // 0x2c4
    ZHitmanWeaponStorage *m_pSmuggleWeaponStorage;          // 0x2c8
    V3 m_vP1;                                               // 0x2cc
    V3 m_vP2;                                               // 0x2d8
    V3 m_vP3;                                               // 0x2e4
    V3 m_vN;                                                // 0x2f0
    int32 m_iSyringeUsed_HeartAttack;                       // 0x2fc
    int32 m_iSyringeUsed_Poison;                            // 0x300
    int32 m_iSyringeUsed_Anastetic;                         // 0x304
    ZPostFilterCollectionEvent *m_pPFCollection;            // 0x308
    ZPostFilterEvent *m_pPF;                                // 0x30c
    ZPostFilterSetEvent *m_pPFSet;                          // 0x310
    float m_fPFBlend;                                       // 0x314
    int m_PFFadeDir;                                        // 0x318
    REFTAB32 m_BeginningItems;                              // 0x31c
    REFTAB32 m_rtClothlist;                                 // 0x3c8
    REFTAB32 m_rtWitnesses;                                 // 0x474
    REF m_rSecurityDevice;                                  // 0x520
    REFTAB32 m_rtSuitcaseBoxes;                             // 0x524
    REF m_rBreathEmitter;                                   // 0x5d0
    REF m_rWaterSplashParticleSystem;                       // 0x5d4
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zhm3levelcontrol_size[(sizeof(ZHM3LevelControl) == 0x5d8) ? 1 : -1];
typedef char check_sdifficultysettings_size[(sizeof(sDifficultySettings) == 0xa4) ? 1 : -1];
typedef char check_sstatstruct_size[(sizeof(sStatStruct) == 0x10c) ? 1 : -1];
#define OPENBLOOD_LC_OFFSET(member) ((unsigned int)&(((ZHM3LevelControl *)0)->member))
struct ZHM3LevelControlLayoutCheck {
    typedef char check_weapons_used[(OPENBLOOD_LC_OFFSET(m_WeaponsUsedToKill) == 0x68) ? 1 : -1];
    typedef char check_weapons_fired[(OPENBLOOD_LC_OFFSET(m_WeaponsFired) == 0x88) ? 1 : -1];
    typedef char check_hitmandiedat[(OPENBLOOD_LC_OFFSET(m_fHitmanDiedAt) == 0x30) ? 1 : -1];
    typedef char check_tapestolen[(OPENBLOOD_LC_OFFSET(m_bTapeStolen) == 0x1b0) ? 1 : -1];
    typedef char check_targets[(OPENBLOOD_LC_OFFSET(m_arTargets) == 0x1bc) ? 1 : -1];
    typedef char check_targetskilledwith[(OPENBLOOD_LC_OFFSET(m_arTargetsKilledWith) == 0x1d4) ? 1 : -1];
    typedef char check_weaponstorage[(OPENBLOOD_LC_OFFSET(m_pNormalWeaponStorage) == 0x2c4) ? 1 : -1];
    typedef char check_p1[(OPENBLOOD_LC_OFFSET(m_vP1) == 0x2cc) ? 1 : -1];
    typedef char check_n[(OPENBLOOD_LC_OFFSET(m_vN) == 0x2f0) ? 1 : -1];
    typedef char check_syringe[(OPENBLOOD_LC_OFFSET(m_iSyringeUsed_HeartAttack) == 0x2fc) ? 1 : -1];
    typedef char check_fadedir[(OPENBLOOD_LC_OFFSET(m_PFFadeDir) == 0x318) ? 1 : -1];
    typedef char check_securitydevice[(OPENBLOOD_LC_OFFSET(m_rSecurityDevice) == 0x520) ? 1 : -1];
    typedef char check_audiopause[(OPENBLOOD_LC_OFFSET(m_rtAudioPauseObjects) == 0x208) ? 1 : -1];
    typedef char check_witnesses[(OPENBLOOD_LC_OFFSET(m_rtWitnesses) == 0x474) ? 1 : -1];
    typedef char check_watersplash[(OPENBLOOD_LC_OFFSET(m_rWaterSplashParticleSystem) == 0x5d4) ? 1 : -1];
};
#undef OPENBLOOD_LC_OFFSET
#endif

class ZNotorietyPapers : public CBaseEvent<ZGEOM> {
    friend struct ZNotorietyPapersLayoutCheck;
public:
    virtual ~ZNotorietyPapers();
    virtual void PostInit2();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
};

class ZPostMissionPF : public CBaseEvent<ZGEOM> {
    friend struct ZPostMissionPFLayoutCheck;
public:
    virtual ~ZPostMissionPF();
    virtual void PostInit();
    virtual void FrameUpdate();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
private:
    ZPostFilterCollectionEvent *m_pPFCollection;            // 0x030
    ZPostFilterEvent *m_pPF;                                // 0x034
    ZPostFilterSetEvent *m_pPFSet;                          // 0x038
    float m_fPFBlend;                                       // 0x03c
    float m_fPFBlendDst;                                    // 0x040
    int m_PFFadeDir;                                        // 0x044
    uint32 m_RatingScore;                                   // 0x048
};

typedef char check_znotorietypapers_size[(sizeof(void *) != 4 || (sizeof(ZNotorietyPapers) == 0x30)) ? 1 : -1];
typedef char check_zpostmissionpf_size[(sizeof(void *) != 4 || (sizeof(ZPostMissionPF) == 0x4c)) ? 1 : -1];

#endif
