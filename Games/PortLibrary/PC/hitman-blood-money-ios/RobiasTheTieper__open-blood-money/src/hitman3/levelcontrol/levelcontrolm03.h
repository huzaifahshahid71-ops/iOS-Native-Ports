#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM03_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM03_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGEOM;

struct _zmsg_m03_operastart {
    bool bplayback;
    REF rsinger;
    REF rreceiver;
};
typedef _zmsg_m03_operastart zmsg_m03_operastart;
typedef char check_zmsg_m03_operastart_size[(sizeof(void *) != 4 || sizeof(zmsg_m03_operastart) == 0xc) ? 1 : -1];

class ZHM3LevelControlM03 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM03();
    virtual ~ZHM3LevelControlM03();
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
    bool HitmanHideWeapon();
    void BombAddedToHitman(ZItem *pBomb);
    bool IsIgnoredWeapon(ZItemWeapon *pWeapon);
    void MakeEasterDynamicHelper(REF rObject, bool bDynamic);
    void MakeEasterDynamic(bool bDynamic);
    void Easter();
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgOperaAboutToStart;
    static bool s_Music_OperaSingerKilled;
    static bool s_Music_AmbassadorKilled;
    static bool s_Music_AmbZoneStarted;
    static bool s_Music_ApocalypseStarted;
private:
    REF m_rChandelierDebris;                          // 0x5d8
    REF m_rMauserClothes;                             // 0x5dc
    REF m_rBoxHitmanBomb1;                            // 0x5e0
    REF m_rBoxHitmanBomb2;                            // 0x5e4
    REFTAB m_rtFightRats;                             // 0x5e8
    REFTAB m_rtFightRatsGloves;                       // 0x604
    REFTAB m_rtPokerRats;                             // 0x620
    REFTAB m_rtPokerRatsCards;                        // 0x63c
    REFTAB m_rtPokerRatsHats;                         // 0x658
    REFTAB m_rtPokerRatsCigars;                       // 0x674
    REFTAB m_rtWaitressRats;                          // 0x690
    REFTAB m_rtWaitressRatsTrays;                     // 0x6ac
    REF m_rOperaSinger;                               // 0x6c8
    REF m_rAmbassador;                                // 0x6cc
    ZGEOM *m_pCamera;                                // 0x6d0
    ZGEOM *m_pCameraFlash;                           // 0x6d4
    bool m_bIgnoreWeapons;                            // 0x6d8
    bool m_bHitmanInRatRoom;                          // 0x6d9
    int8 m_iBombAddedToHitmanGeomNumber;              // 0x6da
    unsigned char unknown_6db[0x1];
    ZMSG m_msg_evM03_EscapeCutEnd;                    // 0x6dc
    unsigned char unknown_6de[0x2];
};

typedef char check_zhm3levelcontrolm03_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM03) == 0x6e0)) ? 1 : -1];

eEventCallBack MusicCallBackEvent03(ZMusicController &Control, ZMusicController::SPlayListEntry &Entry, int32 lLocation);
eLocationCallBack MusicCallBackLocation03(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped03(ZMusicController &Control, EType lMusicID);

#endif
