#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM11_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM11_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZHM3Actor;
class ZHM3Item;

enum M11_Music {
    MUSIC_HELL = 0,
    MUSIC_HEAVEN = 1,
    MUSIC_KARAOKE = 2,
    MUSIC_KARAOKE_SINGING = 3,
    MUSIC_MAX = 4
};

class ZHM3LevelControlM11 : public ZHM3LevelControl {
    friend struct cProperties;
public:
    ZHM3LevelControlM11();
    virtual ~ZHM3LevelControlM11();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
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
    bool OnHitmanMayDisarmTarget(ZHM3Actor *pActor);
    void CompleteObjective(int32 iObjective, bool bTickoffMark);
    bool CanHMPutItemIntoElevator(ZGEOM *pElevator) const;
    void OnActorDropItemsInHand(ZHM3Actor *pActor);
    void DisguiseUsed(REF rDisguise);
    bool CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgKaraokeStarted;
    static ZMessageResolver m_msgDeathCutM11;
    static bool s_Music_PlayKaraoke;
    void AddItemForColiCheck(ZHM3Item *pItem, ZHM3Actor *pActor, float fLength);
    void RemoveItemForColiCheck(ZHM3Item *pItem);
    void ActivateColiForActor(ZHM3Actor *pActor);
    void DeActivateColiForActor(ZHM3Actor *pActor);
    void StartProjector(bool bStartProjector);
    float KarokeTimePlayed();
    uint32 GetArrangerBurnBones(uint8 i);
    void ThrowKnife(REF rKnife);
    void RemoveFromWaterBox(REF rActor);
    void DisableCrowdFrameupdate(bool bDisable);
    void SetArranger(ZHM3Actor *pActor) { m_pArranger = pActor; }
    void SetAngel(ZHM3Actor *pActor) { m_pAngel = pActor; }
    void SetSpittingPerson(REF rPerson) { m_rSpittingPerson = rPerson; }
    void StopKaraoke();
private:
    void ColiCheckForItems();
    void DoColiCheck(ZHM3Item *pItem, ZHM3Actor *pActor, float fLength);
    void DamageHitman(ZHM3Item *pItem, ZHM3Actor *pActor, float *vPosHitRoot);
    void SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId);
    void BurnArranger();
    void ProjectorFrameupdate();
    void PollWaterBox();
    void PlayKaraokeMusic();
private:
    REFTAB m_lNoDisarm;                               // 0x5d8
    REF m_rBarfingGuy;                                // 0x5f4
    REF m_rPartyGirlArranger;                         // 0x5f8
    REF m_rArrangerSword1;                            // 0x5fc
    REF m_rArrangerSword3;                            // 0x600
    REFTAB m_lPuke;                                   // 0x604
    REFTAB m_lBurn;                                   // 0x620
    REF m_rSpitDrink;                                 // 0x63c
    REF m_rProjectorFilmRollTop;                      // 0x640
    REF m_rProjectorFilmRollBottom;                   // 0x644
    REF m_rEatingShark;                               // 0x648
    REF m_rWaterBox;                                  // 0x64c
    REF m_rHeavenMusic;                               // 0x650
    REF m_rHellMusic;                                 // 0x654
    REF m_rKaraokeMusic;                              // 0x658
    REF m_rKaraokeVoice;                              // 0x65c
    REF m_rHackValidHitmanPos;                        // 0x660
    bool m_bKaraokeMusicPlaying;                      // 0x664
    bool m_bKaraokeVoicePlaying;                      // 0x665
    bool m_bColiCheckArranger;                        // 0x666
    bool m_bColiCheckAngel;                           // 0x667
    ZHM3Actor *m_pArranger;                          // 0x668
    ZHM3Actor *m_pAngel;                             // 0x66c
    ZHM3Item *m_pColiCheckItem[3];                   // 0x670
    ZHM3Actor *m_pColiCheckActor[3];                 // 0x67c
    float m_fColiCheckLength[3];                      // 0x688
    float m_fTimeNoDamage;                            // 0x694
    float m_fWaterBoxSendTime;                        // 0x698
    bool m_bBurnArranger;                             // 0x69c
    unsigned char unknown_69d[0x3];
    float m_fTimeBurnArranger;                        // 0x6a0
    REF m_rSpittingPerson;                            // 0x6a4
    bool m_bProjectorRunning;                         // 0x6a8
    unsigned char unknown_6a9[0x3];
    SREF m_rKaraokeVocals;                            // 0x6ac
    REF m_rKaraokeSinger;                             // 0x6b0
    float m_TimeKaraokeStarted;                       // 0x6b4
    REF m_rCrowdController;                           // 0x6b8
    ZMSG m_msg_evM11_EscapeCutEnd;                    // 0x6bc
    unsigned char unknown_6be[0x2];
};

typedef char check_zhm3levelcontrolm11_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM11) == 0x6c0)) ? 1 : -1];

eEventCallBack MusicCallBackEvent11(ZMusicController &Control, ZMusicController::SPlayListEntry &Entry, int32 lLocation);
eActionCallBack MusicCallBackAction11(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry);

eLocationCallBack MusicCallBackLocation11(ZMusicController &Control, int32 lLocation);
eStoppedCallBack Music3dCallBackStopped11(ZMusicController &Control, int iMusic);
eStoppedCallBack MusicCallBackStopped11(ZMusicController &Control, EType lMusicID);

#endif
