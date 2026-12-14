#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM00_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM00_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/gui/infodisplay.h"
class ZHM3ClothBundle;
class ZGEOM;
class ZItem;
class ZHM3Item;
class ZItemContainer;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }

struct zmsg_m00_itemwatch {
    REF ritem;
    int32 itype;
};

struct M00Data {
    M00Data() : m_tBriefingFirstTime(0) {}

    ZMSG m_msgShowTutorial;                         // 0x00
    ZMSG m_msgShowHint;                             // 0x02
    ZMSG m_msgKnockKnock;                           // 0x04
    ZMSG m_msgTesterOverRail;                       // 0x06
    ZMSG m_msgGateCutFinished;                      // 0x08
    ZMSG m_msgIntroCutFinished;                     // 0x0a
    int m_bFirstFrame;                              // 0x0c
    bool m_bTargetStillAliveHintShown;              // 0x10
    float m_fRespawnCountdown;                      // 0x14
    REF m_rCheckPoint;                              // 0x18
    int32 m_iTestersKilled;                         // 0x1c
    int32 m_iTestersHidden;                         // 0x20
    int32 m_iGuadsForSnipingKilled;                 // 0x24
    bool m_bBombPickedup;                           // 0x28
    bool m_bBombRemotePickedup;                     // 0x29
    bool m_bAtGate;                                 // 0x2a
    TIMETYPE m_tBriefingFirstTime;                  // 0x2c
    bool m_bPsychoBobHasGun;                        // 0x30
    bool m_bPsychoBobDead;                          // 0x31
    bool m_bShowHolsterGunHint;                     // 0x32
    bool s_Music_M00_ChemistDead;                   // 0x33
    bool m_bAddExtraAmmoToShotgun;                  // 0x34
    bool m_bAddExtraAmmoToTmp;                      // 0x35
    bool m_bAddExtraAmmoToSecretTmp;                // 0x36
};

typedef char check_m00data_size[(sizeof(void *) != 4 || (sizeof(M00Data) == 0x38)) ? 1 : -1];

class ZHM3LevelControlM00 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM00();
    virtual ~ZHM3LevelControlM00();
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanDragBody(ZGEOM *pDragTarget);
    void HitmanDropDeadBody(REF rBody, int iType);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDied();
    void HitmanNearDeath();
    void OnHitmanTakeHumanShield(ZHM3Actor *m_pTarget);
    void OnHitmanUnpackSniper();
    void OnHitmanCloseInventory();
    void OnHitmanChangeClothes(ZHM3HmAs *pNewClothes, ZGEOM *pSourceGeom);
    void OnDropHitmanClothBundle(ZHM3ClothBundle *pNewBundle);
    void MissionCompleted();
    bool CanHitmanFiberWireTarget(ZHM3Actor *pTarget) const;
    void DisguiseUsed(REF rDisguise);
    void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    void OnHitmanRetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnUtilBoxRepaired(ZGEOM *pObject);
    void OnHitmanPickupWeapon(ZItem *pPickupItem);
    void OnHitmanPickupItem(ZItem *pPickupItem);
    void OnHitmanDisarmNPC(ZHM3Actor *m_pTarget);
    void OnHitmanPutWeaponRightHandItem(ZItem *pItem);
    void OnHitmanPlacedBomb();
    void OnHitmanUseSyringeOnItem(ZHM3Item *pItem);
    void OnHitmanHideInCloset(ZGEOM *pDoor);
    static ZPropertyInfo Info;
    static ZHM3LevelControlM00 *s_pLevelControl;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
    void DisplayTutorial(const char *szTutorialPath, bool bTutorial, bool bSilent);
    void CaseFirstBriefing();
    void MoveGasolineEmitter();
    void ResetGasolineAndBurnEmitters();
    void AddSomeAmmo(ZItem *pItem, uint32 iNumProjectiles);
    void SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId);
    void BurnLawyer();
    void GetLocalisedText(zstring &sDest, const char *szLocalePath);
    void AddSplash(const char *pLocaleKey, bool bAddToQueue, bool bForceBriefing, OSD_ELEMENT eOsdElement);
    void CasePickup(bool bCatchUp);
    void CaseClimb(bool bCatchUp);
    void CaseHideBodies(bool bCatchUp);
    uint32 GetLawyerBurnBones(uint8 i);
    void CaseHolster(bool bCatchUp);
    void CaseHideCloset(bool bCatchUp);
    void CheckForHiddenBody();
    void CaseKillChemest(bool bCatchUp);
private:
    ZPStrHash<int> m_TutorialsHintsShown;           // 0x5d8
    bool m_bSwingKingDead;                          // 0x5f8
    bool m_bScoopDead;                              // 0x5f9
    unsigned char unknown_5fa[0x2];
    REFTAB m_lBurn;                                 // 0x5fc
    REFTAB m_lBurnFireEmitters;                     // 0x618
    REFTAB m_lBurnSmokeEmitters;                    // 0x634
    REF m_rGasolineEmitter;                         // 0x650
    REF m_rGasolineCan;                             // 0x654
    ZGEOM *m_pGasolineEmitter;                      // 0x658
    ZItem *m_pGasolineCan;                          // 0x65c
    ZItemContainer *m_pCrateBakingSoda;             // 0x660
    bool m_bBurnLawyer;                             // 0x664
    bool m_bWaitForForcedBriefingClosed;            // 0x665
    unsigned char unknown_666[0x2];
    float m_fTimeEmitBurnLawyer;                    // 0x668
    float m_fTimeBurnLawyer;                        // 0x66c
    float m_fNewEmitTime;                           // 0x670
    float m_fTimeSmokeLawyer;                       // 0x674
    REF m_rLawyer;                                  // 0x678
    REF m_rLawyerBurnedModel;                       // 0x67c
    REF m_rActionEscape;                            // 0x680
    bool m_bExitBoxShown;                           // 0x684
    unsigned char unknown_685[0x3];
    REF m_rElephant;                                // 0x688
    REF m_rElephantBurned;                          // 0x68c
    M00Data *_p;                                    // 0x690
    M00Data *_StoredData;                           // 0x694
    bool m_bMoveGasolineEmitter;                    // 0x698
    bool m_bSwapLawyerModel;                        // 0x699
    bool m_bChemistClothesOn;                       // 0x69a
    bool m_bChemistKeycardPickedUp;                 // 0x69b
    bool m_bShowDropCrateTip;                       // 0x69c
    bool m_bCokeGuard1Down;                         // 0x69d
    bool m_bCokeGuard2Down;                         // 0x69e
    unsigned char unknown_69f[0x1];
    REF m_rChemist;                                 // 0x6a0
    REF m_rFactoryRoom;                             // 0x6a4
    REF m_rCrateBakingSoda;                         // 0x6a8
    REF m_rTestingRoomDoor1;                        // 0x6ac
    REF m_rTestingRoomDoor2;                        // 0x6b0
    REF m_rHMPositionAfterGateCut;                  // 0x6b4
};

typedef char check_zhm3levelcontrolm00_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM00) == 0x6b8)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation00(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped00(ZMusicController &Control, EType lMusicID);

#endif
