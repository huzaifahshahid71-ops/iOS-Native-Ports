#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM10_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM10_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZAction;
class ZGEOM;

class ZHM3LevelControlM10 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    virtual ~ZHM3LevelControlM10();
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
    void BombExploded(ZHM3ItemBomb *bomb);
    bool CanHMOperateElevatorButton(ZAction *pAction, bool &bHandled);
    void OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivateDelayed;
    static ZMessageResolver s_msgDeactivateDelayed;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgActivateForGood;
    static bool s_Music_FirstTimeOn7thFloor;
    static bool s_Music_HasGotKeycard;
    static bool s_Music_InElevator;
    static bool s_Music_OnTopOfElevator;
    static bool s_Music_LobbyMusicStartetOnce;
    static bool s_Music_HasBeenInLobby;
    static bool s_Music_FadeBackVegas;
    static bool s_Music_FadeBackAmbZone;
    static bool s_Music_SaveZone;
    static bool s_Music_AfrikaanerKilled;
    static bool s_Music_ScientistKilled;
    static bool s_Music_SheikKilled;
    static bool s_Music_FakeCall;
    static bool s_Music_InAfrikaanersRoom;
    static bool s_Music_InSheiksRoom;
    static bool s_Music_AfrikaanerInRoom;
    static bool s_Music_ScientistInRoom;
    static bool s_Music_FirstTimeInElevator;
    static bool s_Music_FirstItemPlaced;
    static bool s_Music_MeetingWithSheik;
    static int s_Music_Zone5_Counter;
    static int s_Music_Zone6_Counter;
    static int s_Music_BehindToilet;
    static int s_Music_SuitcaseDNA;
    static int s_Music_SuitcaseDiamonds;
    static TIMETYPE s_Music_HasGotKeycardTimeOut;
    static TIMETYPE s_Music_AmbZoneStartet;
private:
    REF m_r7thFloorBox;                               // 0x5d8
    REF m_r8thFloorBox;                               // 0x5dc
    REF m_r7thFloorEmergencySwitch;                   // 0x5e0
    REF m_r8thFloorEmergencySwitch;                   // 0x5e4
    REF m_r7thFloorFireAlarm;                         // 0x5e8
    REF m_r8thFloorFireAlarm;                         // 0x5ec
    REF m_rSuitcase_Diamonds;                         // 0x5f0
    ZMSG m_M10_MissionComplete;                       // 0x5f4
    ZMSG m_M10_HMPutDownSuitcase;                     // 0x5f6
    ZGEOM *m_pCamera;                                // 0x5f8
    ZGEOM *m_pCameraFlash;                           // 0x5fc
    ZAction *m_pExitAction;                          // 0x600
};

bool Check7thFloorKeycards();
bool Check8thFloorKeycards();
eLocationCallBack MusicCallBackLocation10(ZMusicController &Control, int32 lLocation);
eStoppedCallBack MusicCallBackStopped10(ZMusicController &Control, EType lMusicID);

typedef char check_zhm3levelcontrolm10_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM10) == 0x604)) ? 1 : -1];

#endif
