#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM06_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM06_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGEOM;
class ZHM3Actor;
class ZMardiGrassFloat;
class ZROOM;

struct _zmsg_m06_playwalkiespeech {
    REF rcharacter;
    REF rcharacterwalkie;
    REF rwalkielist;
    char *slocaleid;
};
typedef _zmsg_m06_playwalkiespeech zmsg_m06_playwalkiespeech;
typedef char check_zmsg_m06_playwalkiespeech_size[(sizeof(void *) != 4 || sizeof(zmsg_m06_playwalkiespeech) == 0x10) ? 1 : -1];

struct _zmsg_m06_raymondpos {
    int32 lposenum;
    REF rraymond;
};
typedef _zmsg_m06_raymondpos zmsg_m06_raymondpos;
typedef char check_zmsg_m06_raymondpos_size[(sizeof(void *) != 4 || sizeof(zmsg_m06_raymondpos) == 0x8) ? 1 : -1];

class ZHM3LevelControlM06 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    friend eLocationCallBack MusicCallBackLocation06(ZMusicController &Control, int32 lLocation);
    ZHM3LevelControlM06();
    virtual ~ZHM3LevelControlM06();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void PostInit2();
    void TimeUpdate();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void HitmanPickupItem(ZItem *pItem);
    void HitmanDropItem(ZItem *pItem);
    void OnHitmanChangeClothes(ZHM3HmAs *pClothes, ZGEOM *pSourceGeom);
    virtual void CompleteObjective(int32 iObjective);
    int32 GetClubMusic(bool bRadio);
    void SetupClubMusic(int32 lPosEnum);
    SREF PlayWalkieSpeech(REF rCharacter, REF rCharacterWalkie, char *sLocaleId, REF rWalkieList);
    void SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgNotifyStopped;
private:
    bool m_bSniperRifleInCurrentRoom;                 // 0x5d8
    bool m_bTargetInSight;                            // 0x5d9
    bool m_bAssassinInMeeting;                        // 0x5da
    unsigned char unknown_5db[0x1];
    REF m_rLeader;                                    // 0x5dc
    REF m_rRaymond;                                   // 0x5e0
    REF m_rAngelina;                                  // 0x5e4
    REF m_rBarfingGuy;                                // 0x5e8
    REFTAB m_lPuke;                                   // 0x5ec
    AUDIOREF m_lWalkieStaticResource;                 // 0x608
    REF m_rFloatPolitician;                           // 0x60c
    REFTAB32 m_rtFloatActors;                         // 0x610
    REFTAB32 m_rtFloatActorsPos;                      // 0x6bc
    REF m_rRaymondRifle;                              // 0x768
    REF m_rBluesRoom;                                 // 0x76c
    REF m_rRockRoom;                                  // 0x770
    REF m_rRockRoom2;                                 // 0x774
    REF m_rSalsaRoom;                                 // 0x778
    ZHM3Actor *m_apFloatActors[5];                   // 0x77c
    ZGEOM *m_apFloatActorsPos[5];                    // 0x790
    ZGEOM *m_pLeader;                                // 0x7a4
    ZGEOM *m_pRaymond;                               // 0x7a8
    ZGEOM *m_pAngelina;                              // 0x7ac
    ZGEOM *m_pRaymondRifle;                          // 0x7b0
    ZMardiGrassFloat *m_pFloat;                      // 0x7b4
    TIMETYPE m_ttLastMoveTime;                        // 0x7b8
    Animation::Header *m_pAnimBlues;                            // 0x7bc
    Animation::Header *m_pAnimRock;                             // 0x7c0
    Animation::Header *m_pAnimSalsa;                            // 0x7c4
    bool m_bDancing;                                  // 0x7c8
    bool m_bFloatsMoving;                             // 0x7c9
    unsigned char unknown_7ca[0x2];
    SREF m_rClubMusic;                                // 0x7cc
    SREF m_rRaymondInWalkie;                          // 0x7d0
    REFTAB32 m_rtRadioMusicSources;                   // 0x7d4
    int32 m_lPosEnum;                                 // 0x880
    int32 m_lClubMusicId;                             // 0x884
    ZROOM *m_pOldHitmanRoom;                         // 0x888
};

typedef char check_zhm3levelcontrolm06_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM06) == 0x88c)) ? 1 : -1];

eLocationCallBack MusicCallBackLocation06(ZMusicController &Control, int32 lLocation);

#endif
