#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM13_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM13_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
class ZItem;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOM;
class ZGROUP;
class ZHM3LevelControlM13;
class ZPostFilterCollectionEvent;
class ZPostFilterEvent;
class ZPostFilterSetEvent;

struct ZPodiumController {
    ZPodiumController() : m_fMoveEndTime(0) {}
    void Setup(ZHM3LevelControlM13 *pLC, REF rPodium, REF rTrapDoor);
    bool IsMoving() const { return m_bMoving; }
    void SetHitmanOnTable(bool bOnTable) { m_bHitmanOnTable = bOnTable; }
    void FrameUpdate();
    void MovePodium(float startFrame, float endFrame);
    void CloseTrapDoor();
    void LowerPodium();
    void PodiumIntoOven();
    void LoadSave(ISerializerStream &stream);

    ZGEOM *m_pPodium;                                 // 0x00
    ZHM3LevelControlM13 *m_pLevelControl;             // 0x04
    bool m_bMoving;                                   // 0x08
    bool m_bHitmanOnTable;                            // 0x09
    TIMETYPE m_fMoveEndTime;                          // 0x0c
    ZGROUP *m_pTrapDoor;                              // 0x10
    bool m_bTrapDoorClosed;                           // 0x14
    V3 m_vCameraTargetPos;                            // 0x18
    V3 m_vCameraFocusPos;                             // 0x24
};

class ZHM3LevelControlM13 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM13();
    virtual ~ZHM3LevelControlM13();
    void PostSave(ISerializerStream &stream);
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void SetupPostFilters();
    void PostInit2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanDropDeadBody(REF rBody, int iType);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void MissionCompleted2();
    bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    void TableMoving(bool b);
    void TriggerHeartBeat(float time, float maxHP, float hp);
    void SetBlackPostFilter();
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgHitmanGetUp;
    static ZMessageResolver m_msgTriggerHumanShield;
    static ZMessageResolver m_msgCutSequenceEnd;
    static ZMessageResolver m_msgCutSceneEnd;
private:
    bool m_bMissionComplete;                          // 0x5d8
    unsigned char unknown_5d9[0x3];
    REF m_rTable;                                     // 0x5dc
    REF m_rTrapDoor;                                  // 0x5e0
    bool m_bFirstFrame;                               // 0x5e4
    bool m_bHitmanRevived;                            // 0x5e5
    bool m_bHitmanLeftTable;                          // 0x5e6
    unsigned char unknown_5e7[0x1];
    float m_fLeftTableTime;                           // 0x5e8
    float m_fLastHeartBeat;                           // 0x5ec
    AUDIOREF m_sndHeartBeat;                          // 0x5f0
    float m_fHeartBeatBoost;                          // 0x5f4
    V3 m_vOldDir;                                     // 0x5f8
    REF m_rWheelChairGuy;                             // 0x604
    REF m_rJournalist;                                // 0x608
    REF m_rLimoDriver;                                // 0x60c
    REF m_rPriest;                                    // 0x610
    REF m_rEndCut;                                    // 0x614
    REF m_rOutroMovie;                                // 0x618
    bool m_bTriggerHumanShield;                       // 0x61c
    unsigned char unknown_61d[0x3];
    int m_iDeathToll;                                 // 0x620
    float m_fLevelCompleteTime;                       // 0x624
    bool m_bTableMoving;                              // 0x628
    unsigned char unknown_629[0x3];
    ZPostFilterCollectionEvent *m_pPFCollection;     // 0x62c
    ZPostFilterEvent *m_pPF;                         // 0x630
    ZPostFilterSetEvent *m_pPFSet;                   // 0x634
    ZPodiumController m_PodiumController;             // 0x638
};

eLocationCallBack MusicCallBackLocation13(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped13(ZMusicController &Control, EType lMusicID);

#endif
