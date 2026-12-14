#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM12_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM12_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGEOM;

eLocationCallBack MusicCallBackLocation12(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped12(ZMusicController &Control, EType lMusicID);
eIdleCallBack MusicCallBackIdle12(ZMusicController &Control);

class ZHM3LevelControlM12 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    virtual ~ZHM3LevelControlM12();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void HitmanThrowItem(ZItem *pItem);
    bool OnHitmanMayDisarmTarget(ZHM3Actor *pActor);
    void BombExploded(ZHM3ItemBomb *bomb);
    void DisguiseUsed(REF rDisguise);
    void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    void OnHighNoon();
    void SetTrackObject(ZGEOM *pGeom, ZItem *pItem);
    void AfterHighNoon();
    void DisplayBombHint();
    void MoveObject(REF rObject, REF rFrom, REF rTo, float fTime, float fPause);
    bool IsWeaponRemoteBomb(REF rWeapon);
    bool HighNoonActive();
    bool HighNoonSilenced();
    bool MoveObjectReady();
    void MoveObject_frameupdate();
    void FlashMove_frameupdate();
    void AddRelayMessageController(REF rGeom, REF rRelayMessageReceiver);
private:
    REF m_rMrX;                                             // 0x5d8
    REF m_rAlbino;                                          // 0x5dc
    REF m_rAlbinoVictim;                                    // 0x5e0
    REF m_rMontre;                                          // 0x5e4
    REF m_rMontreAlarm;                                     // 0x5e8
    REF m_rCheckInsideMontre;                               // 0x5ec
    REF m_rCheckInsideEntrance;                             // 0x5f0
    REF m_rCheckInsideEntranceTop;                          // 0x5f4
    REF m_rMoveObject;                                      // 0x5f8
    V3 m_vMoveTo;                                           // 0x5fc
    V3 m_vMoveFrom;                                         // 0x608
    float m_fMoveTime;                                      // 0x614
    float m_fMoveStartTime;                                 // 0x618
    float m_fXrayYOffset;                                   // 0x61c
    bool m_bHighNoonActive;                                 // 0x620
    bool m_bHighNoonSilenced;                               // 0x621
    unsigned char unknown_622[0x2];
    ZGEOM *m_pCamera;                                       // 0x624
    ZGEOM *m_pCameraFlash;                                  // 0x628
};

typedef char check_zhm3levelcontrolm12_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM12) == 0x62c)) ? 1 : -1];

#endif
