#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM02_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM02_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZDynamicObstacle;
class ZPostFilterCollectionEvent;
class ZPostFilterEvent;

class ZHM3LevelControlM02 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    virtual ~ZHM3LevelControlM02();
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    void AddJacuzziPathfinderCutout();
    void CheckForObjectives();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void HitmanUseItem(ZItem *pItem);
    void HitmanThrowItem(ZItem *pItem);
    void HitmanDied();
    void DisguiseUsed(REF rDisguise);
    bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnUtilBoxRepaired(ZGEOM *pObject);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgJumpBalcony;
    static ZMessageResolver s_msgM02_UseAphrodisiac;
    static ZMessageResolver s_msgM02_PourChampagne;
    static ZMessageResolver s_msgM02_Jacuzzicrash;
    static ZMessageResolver s_msgM02_ExitBoxHelipad;
    static ZMessageResolver s_msgM02_ExitBoxPier;
    static ZMessageResolver m_msgDeathCutM02;
    static ZMessageResolver m_msgCutSceneEnd;

    static bool s_Music_AlarmOn;
    static bool s_Music_FirstTimeInFilmRoom;
    static bool s_Music_PornBossKilled;
    static bool s_Music_GovenerSonKilled;
    static bool s_Music_JacuzziCrash;
    static bool s_Music_LaserBeamFront;
private:
    friend class ZM02_JacuzziShooter;

    REF m_rLaserBeamCheckInside;                      // 0x5d8
    REF m_rGovernorSon;                               // 0x5dc
    REF m_rSlapGirl;                                  // 0x5e0
    REF m_rGovSonDrink;                               // 0x5e4
    REF m_rAphrodisiac;                               // 0x5e8
    REF m_rlvlctrl2;                                  // 0x5ec
    REF m_rBottleChampagne;                           // 0x5f0
    REF m_rVIPDrink;                                  // 0x5f4
    REF m_rVIPGuest;                                  // 0x5f8
    REF m_rStaffFuseboxGuard;                         // 0x5fc
    REF m_rJacuzziGirl1;                              // 0x600
    REF m_rJacuzziGirl2;                              // 0x604
    REF m_rJacuzziGirl3;                              // 0x608
    REF m_rWaiter;                                    // 0x60c
    REF m_rExitBoxPier;                               // 0x610
    REF m_rExitBoxHelipad;                            // 0x614
    REF m_rPilot;                                     // 0x618
    REF m_rPianoBartender;                            // 0x61c
    REF m_rPornBoss;                                  // 0x620
    REF m_rPoisonGlassAction;                         // 0x624
    REF m_rJacuzziWaterBox;                           // 0x628
    REF m_rEscapeVideoPlayer;                         // 0x62c
    REF m_rJacuzziPathfinderCutout;                   // 0x630
    bool m_bPornBossDead;                             // 0x634
    bool m_bGovenorSonDead;                           // 0x635
    bool m_bVideoTapeRetrieved;                       // 0x636
    bool m_bHeliKeyRetrieved;                         // 0x637
    bool m_bAphroUsed;                                // 0x638
    bool m_JacuzziGoner;                              // 0x639
    ZMSG m_msgJumpBalcony;                            // 0x63a
    ZMSG msg_CheckInsideEnter;                        // 0x63c
    ZMSG msg_CheckInsideLeave;                        // 0x63e
    ZMSG msg_M02_UseAphrodisiac;                      // 0x640
    ZMSG msg_M02_UseAphrodisiacAlternative;           // 0x642
    ZMSG msg_M02_PourChampagne;                       // 0x644
    ZMSG msg_M02_Jacuzzicrash;                        // 0x646
    ZMSG msg_M02_ExitBoxHelipad;                      // 0x648
    ZMSG msg_M02_ExitBoxPier;                         // 0x64a
    ZMSG msg_M02_HeliKeyCheck;                        // 0x64c
    ZMSG msg_M02_CompleteLevelHelipad;                // 0x64e
    ZDynamicObstacle *m_pObstacle;                   // 0x650
    ZPostFilterCollectionEvent *m_pPFCollection;     // 0x654
    ZPostFilterEvent *m_pPF;                         // 0x658
    Animation::Header *m_pAniHMPoisonBottle;                    // 0x65c
    bool m_bCompletedAfterMovie;                      // 0x660
    unsigned char unknown_661[0x3];
};

typedef char check_zhm3levelcontrolm02_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM02) == 0x664)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation02(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped02(ZMusicController &Control, EType lMusicID);

#endif
