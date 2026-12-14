#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_MUSICCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_MUSICCONTROLLER_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"
#include "engine/audio/soundengine/musiccontrollerbase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"

extern ZSysInterface *g_pSysInterface;

class ZGEOM;
class ZSDOwner;
class ZSoundObject;
class ISerializerStream;

namespace Audio {
namespace Definitions {
namespace Project {
namespace Music {
enum EType {
    eSilence = 0,
    eC02_Lounge = 1,
    eExploration = 2,
    eAction3End = 3,
    eAmbZone = 4,
    eClubHeaven = 5,
    eClubHell = 6,
    eAmbientLight = 7,
    eAmbientDark = 8,
    eApocalypse = 9,
    eBeforeTheStorm = 10,
    eHunter = 11,
    eHunterIntro = 12,
    eScary = 13,
    eScaryIntro = 14,
    eScaryNoIntro = 15,
    eScaryShort1 = 16,
    eScaryShort2 = 17,
    eScaryShort3 = 18,
    eTosca = 19,
    eMainTheme = 20,
    eOperaPlayBackLong = 21,
    eOperaSingerLong = 22,
    eSecretInvasion = 23,
    eSalsaShort = 24,
    eM06PartySalsa = 25,
    eM06PartyBlues = 26,
    eM06PartyRock = 27,
    eAmbientBeats = 28,
    eSuspenseFast = 29,
    eSuspenseSlow = 30,
    eSniperSlow = 31,
    eSniperFast = 32,
    eHarpEnd = 33,
    eHarpLoop = 34,
    eHarpMixed = 35,
    eM09_BallRoom = 36,
    eM06PartySalsaRadio = 37,
    eM06PartyBluesRadio = 38,
    eM06PartyRockRadio = 39,
    eThemeInGame = 40,
    eTomorrowNeverDies_Mix = 41,
    eTomorrowNeverDies_Vocal = 42,
    eTomorrowNeverDies_Music = 43,
    eFuneral = 44,
    eEthnic_Mix2 = 45,
    eElevator_EQ = 46,
    eClubHeavenMaster44Mix = 47,
    eDeathSound = 48,
    eChoir5 = 49,
    eChoir3 = 50,
    eCello = 51,
    eAve_Maria = 52,
    eAction3endElectronics = 53,
    eAction5 = 54,
    eAction4 = 55,
    eAction3 = 56,
    eAction2 = 57,
    eAction1 = 58,
    e47MenuBounce = 59,
    eSecretInvasionSuspense = 60,
    eSecretInvasionSuspenseEnd = 61,
    eCredits = 62,
    LastEntry = 63
};
}
}
}
}

using Audio::Definitions::Project::Music::EType;

enum eExitCallBack {
    EC_Ok = 0
};

enum eActionCallBack {
    AC_Ok = 0
};

enum eEventCallBack {
    EV_Ok = 0
};

enum eIdleCallBack {
    IC_Ok = 0,
    IC_LoopCurrent = 1,
    IC_ResetIdleList = 2,
    IC_PlayLocationMusic = 3,
    IC_PlayLocationMusicThenIdle = 4
};

enum eStoppedCallBack {
    MU_Ok = 0
};

enum EMode {
    ZMC_LOCATION = 0,
    ZMC_ACTION = 1,
    ZMC_EVENT = 2,
    ZMC_IDLE = 3
};

class ZMusicController : public ZMusicControllerBase {
public:
    void Exchange(ISerializerStream &stream);
    enum eFadeState {
        FS_IN = 0,
        FS_OUT = 1,
        FS_NOFADE = 2
    };

    enum eLocationCallBack {
        LC_Ok = 0,
        LC_Ignore = 1,
        LC_NoMusicChange = 2,
        LC_NoBackupList = 3
    };

    enum eControllerState {
        CS_IDLE = 0,
        CS_PLAYING = 1,
        CS_SILENCE = 2
    };

    enum EPlayListFlag {
        PLF_Loop = 0x1,
        PLF_Bit1 = 0x2,
        PLF_Mix = 0x4,
        PLF_PreemptUnfinished = 0x8,
        PLF_PreemptAlways = 0x10,
        PLF_PreemptEvent = 0x20,
        PLF_NoPreempt = 0x40,
        PLF_NoPreemptBySameList = 0x80,
        PLF_EventYieldsToLocation = 0x100,
        PLF_NoPreemptInLocation = 0x200,
        PLF_Bit10 = 0x400,
        PLF_Bit11 = 0x800,
        PLF_GroupSources = 0x1000,
        PLF_AlienSource = 0x2000,
        PLF_KeepSource = 0x4000,
        PLF_NotifyStartReceiver = 0x8000,
        PLF_RestartOnLoad = 0x10000,
        PLF_ResumeOnLoad = 0x20000,
        PLF_Bit18 = 0x40000,
        PLF_ActionList = 0x10000000,
        PLF_EventList = 0x20000000,
        PLF_LocationList = 0x40000000,
        PLF_IdleList = 0x80000000,
        PLF_PreemptionMask = PLF_PreemptUnfinished | PLF_PreemptAlways | PLF_PreemptEvent | PLF_NoPreempt | PLF_NoPreemptBySameList | PLF_EventYieldsToLocation | PLF_NoPreemptInLocation | PLF_Bit10 | PLF_Bit11
    };

    struct SPlayListEntry {
        float m_fVolume;
        float m_fFadeIn;
        float m_fFadeOut;
        uint32 m_lFlags;
        float m_fPreemptTime;
        int32 m_lPlayTimes;
        float m_fMixTarget;
        float m_fMixTime;
        float m_fDelay;
        float m_fStartTime;
        float m_fSaveTime;
        float m_fPauseTime;
        uint16 m_lLoops;
        EType m_eMusic;
        char m_lPriority;

        SPlayListEntry();
        void Exchange(ISerializerStream &stream);
    };

    struct SMusic {
        int32 m_lWaveIdx;
        int32 m_lTimesPlayed;
        float m_fLastPlayed;
        float m_fLastPauseTime;
        EType m_eMusic;
        bool m_bPlaying;
        float m_fStartOffsets[10];

        void Exchange(ISerializerStream &stream);
    };

    struct SLocationTimeout {
        TIMETYPE m_fEnterTime;
        bool m_bActive;
        float m_fFadeInTime;
        float m_fFadeInVolume;
        float m_fThreshold;
        float m_fTimeout;
        int32 m_lEnterRoomId;
        int32 m_Music;

        SLocationTimeout() : m_fEnterTime(0) {}
        void Exchange(ISerializerStream &stream);
    };

    typedef eLocationCallBack (*LocationCallbackFn)(ZMusicController &Control, int32 lLocation);
    typedef eExitCallBack (*ExitLocationCallbackFn)(ZMusicController &Control, int32 lLocation);
    typedef eIdleCallBack (*IdleCallbackFn)(ZMusicController &Control);
    typedef eEventCallBack (*EventCallbackFn)(ZMusicController &Control, SPlayListEntry &Entry, int32 lEvent);
    typedef eStoppedCallBack (*StoppedCallbackFn)(ZMusicController &Control, EType lMusicID);
    typedef eStoppedCallBack (*Stopped3DCallbackFn)(ZMusicController &Control, int iMusicObj);
    typedef eActionCallBack (*ActionCallbackFn)(ZMusicController &Control, SPlayListEntry &Entry);

    ~ZMusicController();
    void SetState(eControllerState NewState);
    void Initialize(ZSDOwner &MusicDef, ZGEOM *pTrackObject);
    bool GetNextEntry();
    SPlayListEntry *PeekNextEntry();
    void ClearPlayList(EMode lType);
    void ClearPlayEntry(EMode lType, int32 lEntry);
    void ClearAllLists();
    void SetMode(EMode lMode);
    void EnterDialog(int32 lEnter);
    void EnterActionMode();
    bool ExitActionMode();
    void ExitActionModeAtOnce();
    void StopCurrentMusic(float fFadeTime);
    void StopAll();
    void StopMusic();
    void LocationSelect(uint32 lLocationId);
    void SetLocation(uint32 lLocationID, bool bInside);
    SPlayListEntry *AddToPlayList(EMode lType, EType Music, char PriorityOffset, float fFadeInTime, float fadeOutTime, float waitTime);
    bool Start3DMusic(float fadeinTime);
    bool Stop3DMusic(float fadeoutTime);
    eLocationCallBack AddGeneralLocationMusicToPlaylist(EType Music, char Priority, float fFadeInTime, float fFadeOutTime);
    SPlayListEntry *EventMusic(EType Music, char Priority);
    float Duration(EType Music);
    void AddSilenceToPlayList(EMode lType, float fDuration);
    void AddMusic(ZSDOwner &MusicDef, EType lDefEntry);
    void AddMusicStartOffSet(int32 lOffsetID, float fOffsetTime, EType lDefEntry);
    float GetMusicStartOffset(float fProbeTime, EType lDefEntry);
    EType FindMusicType(uint32 rSound);
    void ResetLocationList();
    void RestartIdleList();
    void ResetActionList();
    void PreventActionMode(bool bPrevent);
    bool SetupMix(float fMixValue, float fMixTime);
    bool SetupFade(float fTargetVolume, float fFadeInTime, float fFadeOutTime, float fVolume);
    float GetTimeLeft() const;
    float GetCurrentMusicTimeLeft();
    float GetCurrentMusicElapsedPercentage() const;
    void SetFadeOut(float fTime);
    void SetCutsequenceVolume(float fVolume);
    void FadeMusicTo(float fTargetVolume, float fFadeTime);
    EType GetCurrentMusic();
    void AddMusicStartReceiver(REF rReceiver);
    void SetMusicStartReceiver(REF rStartReceiver, ZMSG msgMusicStart) {
        m_rStartReceiver = rStartReceiver;
        m_msgMusicStart = msgMusicStart;
    }
    int32 TimesPlayed(EType Music);
    void Register3DMusicObject(REF _music, int iMusicObj);
    ZSoundObject *Start3DMusicObject(int iMusicObj, float fadeinTime, float delayTime, float startTime);
    bool Stop3DMusicObject(int iMusicObj, float fadeoutTime);
    void Begin3DMusicObject(int iMusicObj);
    void Update3DMusicObjects();
    void End3DMusicObject(int iMusicObj);
    bool Is3DMusicObjectOn(int iMusicObj);
    bool Is3DMusicObjectPlaying(int iMusicObj);
    bool IsAny3DMusicObjectPlaying();
    ZSoundObject *Get3DMusicZSoundObject(int iMusicObj);
    void Init3DMusicSoundObjects();
    bool GeneralLocationMusicHandler(eLocationCallBack &_state);
    void Command(ZMSG msg, void *pData);
    void SetLocationStall(float fTime);
    void SetActionTime(float fActionTime) {
        m_fActionTime = fActionTime;
        m_fAdditionalActionTime = 0.0f;
    }
    void EnableIdlePlayList(bool bEnable, float fMaxIdleTime) {
        m_bIdleListEnabled = bEnable;
        m_fMaxIdleTime = fMaxIdleTime;
    }
    SPlayListEntry GetCurrentEntry() const { return m_CurrentMusic; }
    void SetCurrentMusicStartTime(TIMETYPE time) { m_fcurrentMusicStartTime = time; }
    bool Playing() const { return m_bPlaying; }
    EMode GetMode() const { return m_lMode; }
    void Set3DStartMusicRequest(EType nextMusic) { m_3DStartMusicRequest = nextMusic; }
    int32 GetCurrentLocationId() const { return m_lCurrentLocationId; }
    float GetCurrentMusicStartTime() const { return m_fcurrentMusicStartTime; }
    float GetCurrentMusicElapsedTime() const { return g_pSysInterface->FrameTime - GetCurrentMusicStartTime(); }
    REF Get3DMusic() const { return m_3DMusic; }
    REF Get3DMusicObject(int iMusicObj) const { return m_3DMusicObjects[iMusicObj]; }
    ZMusicController();
    void Update();
    void StartMusic();
    bool Fade();
    bool ControlMix();
    bool CanPreempt(SPlayListEntry *pNext);

public:
    REFTAB32 m_rtExternalSources;                  // 0x004
    REFTAB32 m_rtMusicStartReceivers;              // 0x0b0
    ZMSG m_msgStarted;                             // 0x15c
    ZMSG m_msgStopped;                             // 0x15e
    SREF m_rMusic;                                 // 0x160
    SREF m_rAlienSource;                           // 0x164
    EType m_lAlienResourceEnum;                    // 0x168
    bool m_bDeleteSourceObject;                    // 0x16c
    eControllerState m_eState;                     // 0x170
    eFadeState m_eFadeState;                       // 0x174
    int32 m_lLocation;                             // 0x178
    int32 m_lPreIdleLocation;                      // 0x17c
    EType m_lPreIdleLocationMusic;                 // 0x180
    ZGEOM *m_pTrackObject;                         // 0x184
    ZMSG m_msgDialog;                              // 0x188
    bool m_bPlaying;                               // 0x18a
    bool m_bLocationPreventsAction;                // 0x18b
    TIMETYPE m_fEnterLocationTime;                 // 0x18c
    float m_fActionTime;                           // 0x190
    float m_fAdditionalActionTime;                 // 0x194
    EMode m_lMode;                                 // 0x198
    TIMETYPE m_fActionExitTime;                    // 0x19c
    TIMETYPE m_fcurrentMusicStartTime;             // 0x1a0
    bool m_bExitAction;                            // 0x1a4
    bool m_bExitActionAtOnce;                      // 0x1a5
    bool m_bFadeOutDelete;                         // 0x1a6
    bool m_bTerminated;                            // 0x1a7
    bool m_bLocationChanged;                       // 0x1a8
    bool m_bChangeMusic;                           // 0x1a9
    bool m_bInitialized;                           // 0x1aa
    bool m_bLoopIdleList;                          // 0x1ab
    bool m_bLoopLocationList;                      // 0x1ac
    bool m_bLoopActionList;                        // 0x1ad
    int32 m_lCurrentLocationId;                    // 0x1b0
    int32 m_lPreviousLocationId;                   // 0x1b4
    int32 m_lActionEntries;                        // 0x1b8
    int32 m_lLocationEntries;                      // 0x1bc
    int32 m_lIdleEntries;                          // 0x1c0
    int32 m_lActionPlayIndex;                      // 0x1c4
    int32 m_lLocationPlayIndex;                    // 0x1c8
    int32 m_lIdlePlayIndex;                        // 0x1cc
    bool m_bIdleListEnabled;                       // 0x1d0
    float m_fMaxIdleTime;                          // 0x1d4
    float m_fIdleTime;                             // 0x1d8
    bool m_bLocationStall;                         // 0x1dc
    TIMETYPE m_fLocationStall;                     // 0x1e0
    TIMETYPE m_fSilenceStartTime;                  // 0x1e4
    REF m_rNotifyTarget;                           // 0x1e8
    REF m_rStartReceiver;                          // 0x1ec
    ZMSG m_msgMusicStart;                          // 0x1f0
    float m_fMixAdd;                               // 0x1f4
    float m_fMixTarget;                            // 0x1f8
    float m_fCurrentMix;                           // 0x1fc
    float m_fCurrentVolume;                        // 0x200
    float m_fVolumeAdd;                            // 0x204
    float m_fCutsequenceVolume;                    // 0x208
    float m_fVolumeBackup;                         // 0x20c
    float m_fTargetVolume;                         // 0x210
    bool m_bTransition;                            // 0x214
    bool m_bInCutsequence;                         // 0x215
    int32 m_lDialogCode;                           // 0x218
    SPlayListEntry m_LocationList[12];             // 0x21c
    SPlayListEntry m_ActionList[12];               // 0x4ec
    SPlayListEntry m_IdleList[12];                 // 0x7bc
    SMusic m_Music[63];                            // 0xa8c
    SPlayListEntry m_DummyEntry;                   // 0x1a4c
    SPlayListEntry m_CurrentMusic;                 // 0x1a88
    SPlayListEntry m_EventQue;                     // 0x1ac4
    EType m_PreviousMusicId;                       // 0x1b00
    bool m_bQueedEvent;                            // 0x1b04
    bool m_UseGeneralRules;                        // 0x1b05
    float m_LocationMusicBeforeEvent[63];          // 0x1b08
    SLocationTimeout m_LocationTimeout;            // 0x1c04
    bool m_bLocationTimeOutCancelled;              // 0x1c24
    ActionCallbackFn ActionCallback;               // 0x1c28
    LocationCallbackFn LocationCallback;           // 0x1c2c
    ExitLocationCallbackFn ExitLocationCallback;   // 0x1c30
    IdleCallbackFn IdleCallback;                   // 0x1c34
    EventCallbackFn EventCallback;                 // 0x1c38
    StoppedCallbackFn StoppedCallback;             // 0x1c3c
    Stopped3DCallbackFn Stopped3dMusicCallback;      // 0x1c40
    bool m_bActionFadeout;                         // 0x1c44
    bool m_bAreaControlled;                        // 0x1c45
    int32 m_lNewLocationId;                        // 0x1c48
    int32 m_lRoomLocationId;                       // 0x1c4c
    bool m_bEnabled;                               // 0x1c50
    REF m_3DMusic;                                 // 0x1c54
    REF m_3DMusicObjects[3];                       // 0x1c58
    SREF m_3DMusicZSoundObjects[3];                // 0x1c64
    float m_3DMusicStartTimes[3];                  // 0x1c70
    bool m_3DMusicStarted[3];                      // 0x1c7c
    EType m_3DStartMusicRequest;                   // 0x1c80
    bool m_3DMusicStopped[3];                      // 0x1c84
    bool m_bEventCalled;                           // 0x1c87
};

inline bool IsSoundObjectPlaying(const ZSoundObject *pSoundObject) {
    return !(pSoundObject->SoundCon & SOUNDCON_Paused) && pSoundObject->m_eState == STATE_PLAYING;
}

typedef char check_zmusiccontroller_size[(sizeof(void *) != 4 || (sizeof(ZMusicController) == 0x1c88)) ? 1 : -1];

typedef ZMusicController::eLocationCallBack eLocationCallBack;
const eLocationCallBack LC_Ok = ZMusicController::LC_Ok;
const eLocationCallBack LC_Ignore = ZMusicController::LC_Ignore;
const eLocationCallBack LC_NoMusicChange = ZMusicController::LC_NoMusicChange;
const eLocationCallBack LC_NoBackupList = ZMusicController::LC_NoBackupList;

#endif
