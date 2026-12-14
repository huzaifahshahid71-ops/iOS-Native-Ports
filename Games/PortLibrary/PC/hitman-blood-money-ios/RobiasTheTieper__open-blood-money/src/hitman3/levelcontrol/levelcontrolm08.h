#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM08_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM08_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZItem;
class ZLIST;

class ZHM3LevelControlM08 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM08();
    virtual ~ZHM3LevelControlM08() {}
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnUtilBoxRepaired(ZGEOM *pObject);
    void OnPickLockOpenDoor(ZGEOM *pDoor);
    void MoveRiverbanks();
    virtual void CompleteObjective(int32 iObjective);
    static ZPropertyInfo Info;
private:
    ZLIST *m_pRiverBanksList;                        // 0x5d8
    REF m_rPowerboxGuard;                             // 0x5dc
    REF m_rRightSidePiston;                           // 0x5e0
    REF m_rRightSidePlejelstang;                      // 0x5e4
    REF m_rRightSideValveStick;                       // 0x5e8
    REFTAB m_pRightSidePropellarObjects;              // 0x5ec
    REF m_rDeathBox1;                                 // 0x608
    REF m_rDeathBox2;                                 // 0x60c
    REF m_rLeftSidePiston;                            // 0x610
    REF m_rLeftSidePlejelstang;                       // 0x614
    REF m_rLeftSideValveStick;                        // 0x618
    REFTAB m_pLeftSidePropellarObjects;               // 0x61c
    REF m_rLeftPartitlesystem1;                       // 0x638
    REF m_rCake;                                      // 0x63c
    REF m_rCakeHack;                                  // 0x640
    REF m_rUtilBoxControlledThings;                   // 0x644
    REF m_rFoodCycleController;                       // 0x648
    REF m_rBuffetOne;                                 // 0x64c
    REF m_rBuffetTwo;                                 // 0x650
    REF m_rCakeGoesHere;                              // 0x654
    REF m_rBoss;                                      // 0x658
    ZItem *m_pCake;                                  // 0x65c
    ZItem *m_pCakeHack;                              // 0x660
};

typedef char check_zhm3levelcontrolm08_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM08) == 0x664)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation08(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped08(ZMusicController &Control, EType lMusicID);
eEventCallBack MusicCallBackEvent08(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event);
eActionCallBack MusicCallBackAction08(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry);

#endif
