#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM01_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM01_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZItem;
class ZGEOM;

eLocationCallBack MusicCallBackLocation01(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped01(ZMusicController &Control, EType lMusicID);
eEventCallBack MusicCallBackEvent01(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry, int32 _event);
eActionCallBack MusicCallBackAction01(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry);

class ZHM3LevelControlM01 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    friend eLocationCallBack MusicCallBackLocation01(ZMusicController &Control, int32 lLocation);
    ZHM3LevelControlM01();
    virtual ~ZHM3LevelControlM01();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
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
    void OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom);
    void OnBombPlaced(ZHM3ItemBomb *pBomb);
    void OnHitmanBreakUtilBox(ZGEOM *pObject);
    void OnUtilBoxRepaired(ZGEOM *pObject);
    virtual void CompleteObjective(int32 iObjective);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivateDelayed;
    static ZMessageResolver s_msgDeactivateDelayed;
    static ZMessageResolver s_msgActivateForGood;
    static bool m_bDonSonKilled;
    static ZMessageResolver s_msgActivate;
    void PreventCelloFromPlaying(bool _state);
    void InitCelloMusic() const;
    bool IsCelloPlaying() const;
private:
    bool m_bDonKilled;                                      // 0x5d8
    bool m_bAllTargetsDead;                                 // 0x5d9
    unsigned char unknown_5da[0x2];
    REF m_rGuardHouseGuard;                                 // 0x5dc
    ZMSG m_M01_MissionComplete;                             // 0x5e0
    unsigned char unknown_5e2[0x2];
    ZGEOM *m_pCamera;                                       // 0x5e4
    ZGEOM *m_pCameraFlash;                                  // 0x5e8
};

typedef char check_zhm3levelcontrolm01_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM01) == 0x5ec)) ? 1 : -1];

#endif
