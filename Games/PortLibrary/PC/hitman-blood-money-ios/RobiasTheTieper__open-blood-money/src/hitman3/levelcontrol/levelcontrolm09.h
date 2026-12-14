#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM09_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM09_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZHM3LevelControlM09 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM09();
    virtual ~ZHM3LevelControlM09();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void PostInit2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void MusicInit();
    void HitmanPickupItem(ZItem *pItem);
    void HitmanUseItem(ZItem *pItem);
    void OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom);
    void OnBombPlaced(ZHM3ItemBomb *pBomb);
    void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    virtual void CompleteObjective(int32 iObjective);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgWeddingbellActivated;
    static ZMessageResolver s_msgWeddingbellDeactivated;
    static ZMessageResolver s_msgFatness;
    bool IsGroomOnBandstand() const;
private:
    void PollWaterBox();
    Animation::Header *m_pAnimSquareDance;                      // 0x5d8
    REF m_rFuseBox01;                                 // 0x5dc
    REF m_rFuseBoxGuard01;                            // 0x5e0
    REFTAB m_rtAlligators;                            // 0x5e4
    REF m_rWaterBox;                                  // 0x600
    bool m_bIsGroomOnBandstand;                       // 0x604
    unsigned char unknown_605[0x3];
    float m_fWaterBoxSendTime;                        // 0x608
    REFTAB m_rtNoobs;                                 // 0x60c
    bool m_bNoobsDone;                                // 0x628
    unsigned char unknown_629[0x3];
    AUDIOREF m_rSoundBoatArrive;                      // 0x62c
    bool m_bBoatArriveDone;                           // 0x630
    unsigned char unknown_631[0x3];
    REFTAB m_rtFemaleDancers;                         // 0x634
    bool m_bCanHitmanDance;                           // 0x650
    bool m_bDancing;                                  // 0x651
    unsigned char unknown_652[0x2];
    float m_fDanceWaitTimer;                          // 0x654
    REF m_rDancePartner;                              // 0x658
};

typedef char check_zhm3levelcontrolm09_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM09) == 0x65c)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation09(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped09(ZMusicController &Control, EType lMusicID);
eEventCallBack MusicCallBackEvent09(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event);
eActionCallBack MusicCallBackAction09(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry);

#endif
