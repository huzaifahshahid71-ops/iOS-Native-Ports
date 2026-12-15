#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM05_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM05_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrunmatposanim.h"

class ZItem;

struct zmsg_m05_pourfluid {
    REF rbottle;
    REF robject;
};
typedef char check_zmsg_m05_pourfluid_size[(sizeof(void *) != 4 || sizeof(zmsg_m05_pourfluid) == 0x8) ? 1 : -1];

enum eGarageState {
    eGClosed = 0,
    eGOpened = 1,
    eGOpening = 2,
    eGClosing = 3
};

class ZHM3LevelControlM05 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM05();
    virtual ~ZHM3LevelControlM05();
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
    void HitmanDropDeadBody(REF rBody, int iType);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void HitmanUseItem(ZItem *pItem);
    void HitmanDied();
    void DisguiseUsed(REF rDisguise);
    bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnUtilBoxRepaired(ZGEOM *pObject);
    void OnHitmanReloadWeapon(ZItem *pWeapon);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
    static ZMessageResolver m_msgRemoveItemFromInventory;
    static ZMessageResolver m_msgActionHide;
    static ZMessageResolver m_msgActionShow;
    uint32 GetWifeBurnBones(uint8 i);
    void GetMoreGuards();
private:
    float Animate(float fTime, float *m0, float *v0);
    bool OpenGarage();
    bool CloseGarage();
    void BurnWife();
    void SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId);
    void ResetGasolineAndBurnEmitters();
    int m_iTargetsToKill;                           // 0x5d8
    REFTAB m_lBurn;                                 // 0x5dc
    REFTAB m_lBurnFireEmitters;                     // 0x5f8
    REFTAB m_lBurnSmokeEmitters;                    // 0x614
    REF m_rCameraGuard01;                           // 0x630
    REF m_rCameraGuard02;                           // 0x634
    REF m_rCaterer;                                 // 0x638
    REF m_rWitness;                                 // 0x63c
    REF m_rWitnessWife;                             // 0x640
    REF m_rWifeBurnedModel;                         // 0x644
    REF m_rBBQ;                                     // 0x648
    REF m_rGarageDoor;                              // 0x64c
    REF m_rGarageDoorActionArea;                    // 0x650
    REF m_rExitBox;                                 // 0x654
    REF m_rDonutCrate;                              // 0x658
    REF m_rDonutHack;                               // 0x65c
    REF m_rAirgun;                                  // 0x660
    REF m_rDarts;                                   // 0x664
    REF m_rGarageDoorSound;                         // 0x668
    REF m_rGaragePathfinderExitBox;                 // 0x66c
    ZItem *m_pDonutCrate;                           // 0x670
    ZItem *m_pDonutHack;                            // 0x674
    ZGEOM *m_pGarageGeom;                           // 0x678
    ZGEOM *m_pGarageDoorActionArea;                 // 0x67c
    ZRunMatPosAnim m_GarageAnim;                    // 0x680
    eGarageState m_eState;                          // 0x69c
    float m_fGarageAnimTime;                        // 0x6a0
    REF m_rGarageDoorAction;                        // 0x6a4
    V3 m_vGaragePathfinderLinksBoxMin;              // 0x6a8
    V3 m_vGaragePathfinderLinksBoxMax;              // 0x6b4
    V3 m_vGarageDoorOffset;                         // 0x6c0
    M33 m_mGarageDoorOffset;                        // 0x6cc
    bool m_bBurnWife;                               // 0x6f0
    float m_fTimeSmokeWife;                         // 0x6f4
    float m_fTimeBurnWife;                          // 0x6f8
    float m_fTimeEmitBurnWife;                      // 0x6fc
    float m_fNewEmitTime;                           // 0x700
    bool m_bNecklacePickedUp;                       // 0x704
    bool m_bSwapWifeModel;                          // 0x705
    bool m_bWifeBurned;                             // 0x706
    bool m_bGetMoreGuards;                          // 0x707
    ZMSG m_msgAddSuspiciousGuard;                   // 0x708
    ZMSG m_msgSubSuspiciousGuard;                   // 0x70a
    ZMSG m_msgAddThreateningGuard;                  // 0x70c
    ZMSG m_msgSubThreateningGuard;                  // 0x70e
    ZMSG m_msgAddDeadBodyFound;                     // 0x710
    ZMSG m_msgCallForBackup;                        // 0x712
    ZMSG m_msgImmediateBackup;                      // 0x714
    ZMSG m_LevelEnd;                                // 0x716
    int m_GuardSendTimer;                           // 0x718
    int m_KilledFBIGuards;                          // 0x71c
    int m_iLevelStartTime;                          // 0x720
    int m_iSuspiciousGuards;                        // 0x724
    int m_iThreateningGuards;                       // 0x728
    int m_iBodiesFound;                             // 0x72c
    int m_iAllowedSuspiciousGuards;                 // 0x730
    int m_iAllowedThreateningGuards;                // 0x734
    int m_iAllowedBodiesFound;                      // 0x738
};

typedef char check_zhm3levelcontrolm05_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM05) == 0x73c)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation05(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped05(ZMusicController &Control, EType lMusicID);
eIdleCallBack MusicCallBackIdle05(ZMusicController &Control);

#endif
