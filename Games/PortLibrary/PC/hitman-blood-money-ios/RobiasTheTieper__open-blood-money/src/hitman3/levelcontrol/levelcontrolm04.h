#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM04_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM04_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/levelcontrol/musiccontroller.h"

class ZItem;
class ZItemContainer;
namespace PF4 { class ZDynamicObstacle; }

enum eAgentSmithState {
    eANormal = 0,
    eAFakeDeath = 1,
    eAInTheMorgue = 2,
    eARevived = 3,
    eADead = 4
};

enum eGlobeLidState {
    eClosed = 0,
    eOpened = 1,
    eOpening = 2,
    eClosing = 3
};

class ZHM3LevelControlM04 : public ZHM3LevelControl {
    friend struct cProperties;
    friend class ZHM3WardenRemovesCIAAgent;
public:
    ZHM3LevelControlM04();
    virtual ~ZHM3LevelControlM04();
    void LoadSave(ISerializerStream &stream, const bool saving);
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit2();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void HitmanUseItem(ZItem *pItem);
    void HitmanDied();
    void CalculateExtraStats();
    bool CanHMSyringeTarget(ZHM3Actor *pTarget, ZHM3ItemWeapon *pSyringe) const;
    bool CanHMSyringeItem(ZHM3Item *pItem, ZHM3ItemWeapon *pSyringe) const;
    void OnObjectExplode(ZGEOM *pObject);
    void DisguiseUsed(REF rDisguise);
    bool CanHMPlaceItemToContainer(ZItemContainer *pItemContainer, bool &bHandled);
    bool PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnPickLockOpenDoor(ZGEOM *pDoor);
    void OnOpenedDoorWithKeycard(ZGEOM *pDoor);
    void UpdateTargetMapicon(REF rTarget);
    void UpdateOptionalTargetMapicon(REF rTarget);
    static ZPropertyInfo Info;
    int GetMainTargetNumber() const;
    bool IsGlobeOpen();
    void HMSayNoToSyringe() const;
    void MusicTargetKilled();
    bool CheckDistanceOfAction(ZAction *pAction, float fDist);
    void UpdateDynObstacle();
    void UpdateMainTargetBriefing();
    bool IsInFrontOfAction(ZAction *pAction, float fAngle);
    bool CheckFacingOfAction(ZAction *pAction, float fAngle);
    void UpdateOptionalTargetBriefing();
    void OpenGlobe();
    void CloseGlobe();
    void InitCamPosBoxes();
    void MoveBed();
private:
    REFTAB m_rTargets;                                      // 0x5d8
    REF m_rReceptionNurse;                                  // 0x5f4
    REF m_rMetalDoorGuard;                                  // 0x5f8
    REF m_rAgentSmith;                                      // 0x5fc
    REFTAB m_rTargetPhotos;                                 // 0x600
    REF m_rSpecWarden;                                      // 0x61c
    REF m_rHospitalBed;                                     // 0x620
    REF m_rCellDoor;                                        // 0x624
    REF m_rElevDoor;                                        // 0x628
    REF m_rPathToMorgueSpline;                              // 0x62c
    REF m_rGlobe;                                           // 0x630
    unsigned int m_rGlobeOpenSound;                         // 0x634, AUDIOREF
    unsigned int m_rGlobeCloseSound;                        // 0x638, AUDIOREF
    REF m_rDumbBell;                                        // 0x63c
    REF m_rActionEscape;                                    // 0x640
    REF m_rLockerBox;                                       // 0x644
    REF m_rGasTank;                                         // 0x648
    REF m_rBalconyGuy;                                      // 0x64c
    REF m_rMobilePhone;                                     // 0x650
    REF m_rsGasTankSound;                                   // 0x654
    ZMSG m_M04_MissionComplete;                             // 0x658
    ZMSG m_msgEnterBoxEnter;                                // 0x65a
    ZMSG m_msgExitBoxEnter;                                 // 0x65c
    ZMSG m_msgStartSplineMoving;                            // 0x65e
    REFTAB m_bHMasBodyguardClothes;                         // 0x660
    REFTAB m_bHMasPatientClothes;                           // 0x67c
    REFTAB m_bHMasGuardClothes;                             // 0x698
    REFTAB m_bHMasWardenClothes;                            // 0x6b4
    REFTAB m_bHMasTherapistClothes;                         // 0x6d0
    REF m_rFinalTargetRef;                                  // 0x6ec
    REF m_rFinalTargetPhoto;                                // 0x6f0
    REF m_rOptTarget1;                                      // 0x6f4
    REF m_rOptTarget2;                                      // 0x6f8
    eAgentSmithState m_eAgentState;                         // 0x6fc
    ZGEOM *m_pEvCamPos1;                                    // 0x700
    ZGEOM *m_pEvCamPos2;                                    // 0x704
    REF m_rAgentAction;                                     // 0x708
    ZGEOM *m_pGlobeLid;                                     // 0x70c
    eGlobeLidState m_eGlobeLidState;                        // 0x710
    float m_fAnimLength;                                    // 0x714
    REF m_rGlobeAction;                                     // 0x718
    REF m_rGasAction;                                       // 0x71c
    REF m_rDumbBellAction;                                  // 0x720
    int m_iHitmanInMedWing;                                 // 0x724
    struct StatusFlags {
        bool m_bMainTargetDead : 1;
        bool m_bHMInDropWeightBox : 1;
        bool m_bExitBoxShown : 1;
        bool m_bHMInLocker : 1;
        bool m_bOptTarget1Dead : 1;
        bool m_bOptTarget2Dead : 1;
        bool m_HMTalkedToAgent : 1;
        bool m_bMoveBed : 1;
    } m_status;                                             // 0x728
    unsigned char unknown_729[0x3];
    PF4::ZDynamicObstacle *m_pDynObstacle;                  // 0x72c
    SSplineMover m_sSplineMover;                             // 0x730
public:
    bool IsHMAsHitman() { return m_disguise.m_bHMasHitman; }
    bool DidHMTalkToAgent() { return m_status.m_HMTalkedToAgent; }
    bool IsHMasBodyguard() { return m_disguise.m_bHMasBodyguard; }
    bool IsHMasPatient() { return m_disguise.m_bHMasPatient; }
    bool IsHMasGuard() { return m_disguise.m_bHMasGuard; }
    bool IsHMasWarden() { return m_disguise.m_bHMasWarden; }
    bool IsHMasTherapist() { return m_disguise.m_bHMasTherapist; }
    struct DisguiseFlags {
        bool m_bHMasHitman : 1;
        bool m_bHMasBodyguard : 1;
        bool m_bHMasPatient : 1;
        bool m_bHMasGuard : 1;
        bool m_bHMasWarden : 1;
        bool m_bHMasTherapist : 1;
    } m_disguise;                                           // 0x778, disguise flags
    unsigned char unknown_779[0x77c - 0x779];
};

eLocationCallBack MusicCallBackLocation04(ZMusicController &Control, int32 lLocation);
eIdleCallBack MusicCallBackIdle04(ZMusicController &Control);
eStoppedCallBack MusicCallBackStopped04(ZMusicController &Control, EType lMusicID);

typedef char check_zhm3levelcontrolm04_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM04) == 0x77c)) ? 1 : -1];

#endif
