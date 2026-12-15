#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/abs.h"
#include "engine/audio/sounddefowner.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

static inline void SetSoundStartOffset(ZSoundObject *pSound, float fOffset) {
    float fLength = pSound->GetWaveLength();
    if (fLength > 0.0f) {
        pSound->m_fStartOffset = fast_mod(fOffset, fLength);
    } else {
        pSound->m_fStartOffset = 0.0f;
    }
}

// 0x00400248: ZMusicController::SPlayListEntry::SPlayListEntry (64 bytes)
ZMusicController::SPlayListEntry::SPlayListEntry() {
    m_fVolume = 0.0f;
    m_fFadeIn = 0.0f;
    m_fFadeOut = 0.0f;
    m_lFlags = 0;
    m_fPreemptTime = 0.0f;
    m_lPlayTimes = 0;
    m_fMixTarget = 0.0f;
    m_fMixTime = 0.0f;
    m_fDelay = 0.0f;
    m_fStartTime = 0.0f;
    m_fSaveTime = 0.0f;
    m_fPauseTime = 0.0f;
    m_lLoops = 0;
    m_eMusic = Audio::Definitions::Project::Music::eSilence;
    m_lPriority = 0;
}

// 0x00400288: ZMusicController::SPlayListEntry::Exchange (300 bytes)
void ZMusicController::SPlayListEntry::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_fVolume);
    stream.Exchange(ZToken::Void, m_fFadeIn);
    stream.Exchange(ZToken::Void, m_fFadeOut);
    stream.Exchange(ZToken::Void, m_lFlags);
    stream.Exchange(ZToken::Void, m_fPreemptTime);
    stream.Exchange(ZToken::Void, m_lPlayTimes);
    stream.Exchange(ZToken::Void, m_fMixTarget);
    stream.Exchange(ZToken::Void, m_fMixTime);
    stream.Exchange(ZToken::Void, m_fStartTime);
    stream.Exchange(ZToken::Void, m_fSaveTime);
    stream.Exchange(ZToken::Void, m_fPauseTime);
    stream.Exchange(ZToken::Void, m_lLoops);
    uint8 lMusic = static_cast<uint8>(m_eMusic);
    stream.Exchange(ZToken::Void, lMusic);
    m_eMusic = static_cast<EType>(lMusic);
    stream.Exchange(ZToken::Void, m_lPriority);
}

// 0x004003b4: ZMusicController::SMusic::Exchange (196 bytes)
void ZMusicController::SMusic::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_lWaveIdx);
    stream.Exchange(ZToken::Void, m_lTimesPlayed);
    stream.Exchange(ZToken::Void, m_fLastPlayed);
    stream.Exchange(ZToken::Void, m_fLastPauseTime);
    uint8 lMusic = static_cast<uint8>(m_eMusic);
    stream.Exchange(ZToken::Void, lMusic);
    m_eMusic = static_cast<EType>(lMusic);
    stream.Exchange(ZToken::Void, m_bPlaying);
    stream.ExchangeArray(ZToken::Void, m_fStartOffsets, 10);
}

// 0x00400478: ZMusicController::SLocationTimeout::Exchange (192 bytes)
void ZMusicController::SLocationTimeout::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_fEnterTime.secs);
    stream.Exchange(ZToken::Void, m_bActive);
    stream.Exchange(ZToken::Void, m_fFadeInTime);
    stream.Exchange(ZToken::Void, m_fFadeInVolume);
    stream.Exchange(ZToken::Void, m_fThreshold);
    stream.Exchange(ZToken::Void, m_fTimeout);
    stream.Exchange(ZToken::Void, m_lEnterRoomId);
    stream.Exchange(ZToken::Void, m_Music);
}

// 0x00400538: ZMusicController::Initialize (204 bytes)
void ZMusicController::Initialize(ZSDOwner &MusicDef, ZGEOM *pTrackObject) {
    m_msgStarted = g_pEngineData->RegisterZMsg("MSG_SOUNDNOTIFYSTARTED", 0, 0, 0);
    m_msgStopped = g_pEngineData->RegisterZMsg("MSG_SOUNDNOTIFYSTOPPED", 0, 0, 0);
    m_msgDialog = g_pEngineData->RegisterZMsg("MSG_DIALOGPLAYING", 0, 0, 0);
    m_pTrackObject = pTrackObject;
    m_bInitialized = true;
    memset(m_Music, 0, sizeof(m_Music));
}

// 0x00400604: ZMusicController::ZMusicController (696 bytes)
ZMusicController::ZMusicController()
    : m_fEnterLocationTime(0), m_fActionExitTime(0), m_fcurrentMusicStartTime(0), m_fLocationStall(0),
      m_fSilenceStartTime(0), m_UseGeneralRules(true), ActionCallback(0), m_3DMusic(0), m_bEventCalled(false) {
    memset(m_LocationMusicBeforeEvent, 0, sizeof(m_LocationMusicBeforeEvent));
    m_rMusic = 0;
    m_rAlienSource = 0;
    m_lLocation = 0;
    m_lRoomLocationId = 0;
    m_lActionEntries = 0;
    m_lLocationEntries = 0;
    m_lActionPlayIndex = 0;
    m_lLocationPlayIndex = 0;
    m_lIdleEntries = 0;
    m_lIdlePlayIndex = 0;
    m_lCurrentLocationId = 0;
    m_lPreviousLocationId = 0;
    LocationCallback = 0;
    ExitLocationCallback = 0;
    EventCallback = 0;
    StoppedCallback = 0;
    Stopped3dMusicCallback = 0;
    IdleCallback = 0;
    m_bPlaying = false;
    m_eState = CS_IDLE;
    m_lAlienResourceEnum = Audio::Definitions::Project::Music::eSilence;
    m_bAreaControlled = false;
    m_bLocationChanged = false;
    m_bChangeMusic = false;
    m_lMode = ZMC_LOCATION;
    m_fActionExitTime = 0;
    m_bExitAction = false;
    m_PreviousMusicId = Audio::Definitions::Project::Music::LastEntry;
    m_bExitActionAtOnce = false;
    SetActionTime(10.0f);
    m_pTrackObject = 0;
    m_fSilenceStartTime = 0;
    m_bInitialized = false;
    m_bLocationStall = false;
    m_fIdleTime = 0.0f;
    EnableIdlePlayList(false, 2.0f);
    memset(&m_CurrentMusic, 0, sizeof(m_CurrentMusic));
    ClearAllLists();
    m_CurrentMusic.m_eMusic = Audio::Definitions::Project::Music::eSilence;
    m_bQueedEvent = false;
    m_bLoopIdleList = true;
    m_bLoopActionList = false;
    m_bLoopLocationList = false;
    m_bActionFadeout = false;
    m_LocationTimeout.m_bActive = false;
    m_bLocationPreventsAction = false;
    m_bTransition = false;
    m_fTargetVolume = 0.0f;
    m_bLocationTimeOutCancelled = false;
    m_fCurrentVolume = 0.0f;
    m_bFadeOutDelete = false;
    SetCutsequenceVolume(25.0f);
    m_fVolumeBackup = 0.0f;
    m_bInCutsequence = false;
    m_lDialogCode = 0;
    m_fMixAdd = 0.0f;
    m_fMixTarget = 0.0f;
    m_fCurrentMix = 0.0f;
    m_bTerminated = false;
    m_bEnabled = !g_pSysInterface->GetOption("DisableMusic", 0);
    m_bDeleteSourceObject = true;
    m_rStartReceiver = 0;
    m_msgMusicStart = 0;
    for (int i = 0; i != 3; i++) {
        m_3DMusicObjects[i] = 0;
        m_3DMusicStopped[i] = true;
        m_3DMusicZSoundObjects[i] = 0;
        m_3DMusicStartTimes[i] = 0.0f;
        m_3DMusicStarted[i] = false;
    }
}

// 0x004008bc: ZMusicController::Exchange (1460 bytes)
void ZMusicController::Exchange(ISerializerStream &stream) {
    uint8 c;
    stream.Exchange(ZToken::Void, m_bInCutsequence);
    stream.Exchange(ZToken::Void, m_fCutsequenceVolume);
    stream.Exchange(ZToken::Void, m_fVolumeBackup);
    stream.Exchange(ZToken::Void, m_bFadeOutDelete);
    stream.Exchange(ZToken::Void, m_bTransition);
    stream.Exchange(ZToken::Void, m_fTargetVolume);
    stream.Exchange(ZToken::Void, m_bLocationTimeOutCancelled);
    stream.Exchange(ZToken::Void, m_bLocationPreventsAction);
    stream.Exchange(ZToken::Void, m_bPlaying);
    c = static_cast<uint8>(m_lMode);
    stream.Exchange(ZToken::Void, c);
    m_lMode = static_cast<EMode>(c);
    m_CurrentMusic.Exchange(stream);
    m_EventQue.Exchange(stream);
    m_LocationTimeout.Exchange(stream);
    stream.Exchange(ZToken::Void, m_bQueedEvent);
    stream.Exchange(ZToken::Void, m_rMusic);
    stream.Exchange(ZToken::Void, m_fEnterLocationTime.secs);
    stream.Exchange(ZToken::Void, m_fActionTime);
    stream.Exchange(ZToken::Void, m_fAdditionalActionTime);
    stream.Exchange(ZToken::Void, m_fActionExitTime.secs);
    stream.Exchange(ZToken::Void, m_bExitAction);
    stream.Exchange(ZToken::Void, m_bExitActionAtOnce);
    stream.Exchange(ZToken::Void, m_bLocationChanged);
    stream.Exchange(ZToken::Void, m_bChangeMusic);
    stream.Exchange(ZToken::Void, m_bLoopIdleList);
    stream.Exchange(ZToken::Void, m_bLoopLocationList);
    stream.Exchange(ZToken::Void, m_bLoopActionList);
    stream.Exchange(ZToken::Void, m_lCurrentLocationId);
    stream.Exchange(ZToken::Void, m_lPreviousLocationId);
    stream.Exchange(ZToken::Void, m_lActionEntries);
    stream.Exchange(ZToken::Void, m_lLocationEntries);
    stream.Exchange(ZToken::Void, m_lIdleEntries);
    stream.Exchange(ZToken::Void, m_lActionPlayIndex);
    stream.Exchange(ZToken::Void, m_lLocationPlayIndex);
    stream.Exchange(ZToken::Void, m_lIdlePlayIndex);
    stream.Exchange(ZToken::Void, m_bIdleListEnabled);
    stream.Exchange(ZToken::Void, m_fMaxIdleTime);
    stream.Exchange(ZToken::Void, m_fIdleTime);
    stream.Exchange(ZToken::Void, m_bLocationStall);
    stream.Exchange(ZToken::Void, m_fLocationStall.secs);
    stream.Exchange(ZToken::Void, m_fSilenceStartTime.secs);
    stream.Exchange(ZToken::Void, m_fCurrentVolume);
    stream.Exchange(ZToken::Void, m_fVolumeAdd);
    stream.Exchange(ZToken::Void, m_rNotifyTarget);
    c = static_cast<uint8>(m_PreviousMusicId);
    stream.Exchange(ZToken::Void, c);
    m_PreviousMusicId = static_cast<EType>(c);
    stream.Exchange(ZToken::Void, m_bQueedEvent);
    stream.Exchange(ZToken::Void, m_bActionFadeout);
    stream.Exchange(ZToken::Void, m_msgStopped);
    stream.Exchange(ZToken::Void, m_msgStarted);
    c = static_cast<uint8>(m_eState);
    stream.Exchange(ZToken::Void, c);
    m_eState = static_cast<eControllerState>(c);
    c = static_cast<uint8>(m_eFadeState);
    stream.Exchange(ZToken::Void, c);
    m_eFadeState = static_cast<eFadeState>(c);
    stream.Exchange(ZToken::Void, m_lLocation);
    stream.Exchange(ZToken::Void, m_fMixAdd);
    stream.Exchange(ZToken::Void, m_fMixTarget);
    stream.Exchange(ZToken::Void, m_fCurrentMix);
    stream.Exchange(ZToken::Void, m_msgDialog);
    stream.Exchange(ZToken::Void, m_lDialogCode);
    stream.Exchange(ZToken::Void, m_UseGeneralRules);
    stream.Exchange(ZToken::Void, m_rAlienSource);
    stream.Exchange(ZToken::Void, reinterpret_cast<int32 &>(m_lAlienResourceEnum));
    stream.Exchange(ZToken::Void, m_bDeleteSourceObject);
    stream.Exchange(ZToken::Void, m_rStartReceiver);
    stream.Exchange(ZToken::Void, m_msgMusicStart);
    stream.Exchange(ZToken::Void, m_3DMusic);
    stream.Exchange(ZToken::Void, m_bEventCalled);
    stream.ExchangeArray("ExternalSources", &m_rtExternalSources, 1);
    uint32 lEntry;
    for (lEntry = 0; lEntry < sizeof(m_LocationList) / sizeof(m_LocationList[0]); lEntry++) {
        m_LocationList[lEntry].Exchange(stream);
    }
    for (lEntry = 0; lEntry < sizeof(m_ActionList) / sizeof(m_ActionList[0]); lEntry++) {
        m_ActionList[lEntry].Exchange(stream);
    }
    for (lEntry = 0; lEntry < sizeof(m_IdleList) / sizeof(m_IdleList[0]); lEntry++) {
        m_IdleList[lEntry].Exchange(stream);
    }
    for (lEntry = 0; lEntry < sizeof(m_Music) / sizeof(m_Music[0]); lEntry++) {
        m_Music[lEntry].Exchange(stream);
    }
    for (int i = 0; i != 3; i++) {
        stream.Exchange(ZToken::Void, m_3DMusicStartTimes[i]);
        stream.Exchange(ZToken::Void, m_3DMusicStarted[i]);
        stream.Exchange(ZToken::Void, m_3DMusicZSoundObjects[i]);
        stream.Exchange(ZToken::Void, m_3DMusicStopped[i]);
    }
}

// 0x00400e70: ZMusicController::~ZMusicController (64 bytes)
ZMusicController::~ZMusicController() {}

// 0x00400eb0: ZMusicController::SetState (8 bytes)
void ZMusicController::SetState(eControllerState NewState) {
    m_eState = NewState;
}

// 0x00400eb8: ZMusicController::AddMusic (108 bytes)
void ZMusicController::AddMusic(ZSDOwner &MusicDef, EType lDefEntry) {
    if (g_pSysInterface->m_pSoundDll && m_bEnabled) {
        m_Music[lDefEntry].m_lWaveIdx = MusicDef.GetSoundFromEnumIndex(lDefEntry);
        m_Music[lDefEntry].m_eMusic = lDefEntry;
        m_Music[lDefEntry].m_lTimesPlayed = 0;
        m_Music[lDefEntry].m_fLastPlayed = 0.0f;
        m_Music[lDefEntry].m_fLastPauseTime = 0.0f;
    }
}

// 0x00400f24: ZMusicController::AddMusicStartOffSet (104 bytes)
void ZMusicController::AddMusicStartOffSet(int32 lOffsetID, float fOffsetTime, EType lDefEntry) {
    if (Duration(lDefEntry) < fOffsetTime) {
        return;
    }
    m_Music[lDefEntry].m_fStartOffsets[lOffsetID] = fOffsetTime;
}

// 0x00400f8c: ZMusicController::GetMusicStartOffset (72 bytes)
float ZMusicController::GetMusicStartOffset(float fProbeTime, EType lDefEntry) {
    if (fProbeTime != 0.0f) {
        for (int i = 0; i < 9; i++) {
            float fOffset = m_Music[lDefEntry].m_fStartOffsets[i];
            if (fProbeTime <= fOffset) {
                return fOffset;
            }
        }
    }
    return 0.0f;
}

// 0x00400fd4: ZMusicController::FindMusicType (44 bytes)
EType ZMusicController::FindMusicType(uint32 rSound) {
    for (int i = 0; i < 63; i++) {
        if (m_Music[i].m_lWaveIdx == rSound) {
            return m_Music[i].m_eMusic;
        }
    }
    return Audio::Definitions::Project::Music::eSilence;
}

// 0x00401000: ZMusicController::ClearAllLists (72 bytes)
void ZMusicController::ClearAllLists() {
    ClearPlayList(ZMC_LOCATION);
    ClearPlayList(ZMC_ACTION);
    ClearPlayList(ZMC_EVENT);
    ClearPlayList(ZMC_IDLE);
}

// 0x00401048: ZMusicController::ResetLocationList (12 bytes)
void ZMusicController::ResetLocationList() {
    m_lLocationEntries = 0;
    m_lLocationPlayIndex = 0;
}

// 0x00401054: ZMusicController::RestartIdleList (8 bytes)
void ZMusicController::RestartIdleList() {
    m_lIdlePlayIndex = 0;
}

// 0x0040105c: ZMusicController::ResetActionList (12 bytes)
void ZMusicController::ResetActionList() {
    m_lActionEntries = 0;
    m_lActionPlayIndex = 0;
}

// 0x00401068: ZMusicController::EnterDialog (276 bytes)
void ZMusicController::EnterDialog(int32 lEnter) {
    if (m_lDialogCode == 0 && (lEnter == 2 || lEnter == 4)) {
        return;
    }
    if (lEnter == 1 || lEnter == 3) {
        if (m_bInCutsequence) {
            return;
        }
        m_lDialogCode = lEnter;
        m_bInCutsequence = true;
        if (m_fCurrentVolume > m_fCutsequenceVolume) {
            m_fVolumeBackup = m_fTargetVolume;
            SetupFade(m_CurrentMusic.m_fVolume * 0.5f, 0.8f, 0.8f, m_CurrentMusic.m_fVolume);
        } else {
            m_fVolumeBackup = 0.0f;
        }
        return;
    }
    if (!m_bInCutsequence) {
        return;
    }
    if (lEnter == 2) {
        if (m_lDialogCode != 1) {
            return;
        }
    } else if (lEnter == 4) {
        if (m_lDialogCode != 3) {
            return;
        }
    }
    m_bInCutsequence = false;
    SetupFade(m_fVolumeBackup, 2.0f, 2.0f, m_CurrentMusic.m_fVolume);
    m_lDialogCode = 0;
}

// 0x0040117c: ZMusicController::PreventActionMode (12 bytes)
void ZMusicController::PreventActionMode(bool bPrevent) {
    m_bLocationPreventsAction = bPrevent;
}

// 0x00401188: ZMusicController::EnterActionMode (80 bytes)
void ZMusicController::EnterActionMode() {
    if (m_bLocationPreventsAction) {
        return;
    }
    switch (m_lMode) {
    case ZMC_ACTION:
        m_bExitAction = false;
        if (m_bActionFadeout) {
            m_bActionFadeout = false;
        }
        break;
    default:
        SetMode(ZMC_ACTION);
        break;
    }
}

// 0x004011d8: ZMusicController::ExitActionMode (76 bytes)
bool ZMusicController::ExitActionMode() {
    if (m_lMode != ZMC_ACTION || m_bExitAction) {
        return false;
    }
    m_fActionExitTime = g_pSysInterface->FrameTime;
    m_bExitAction = true;
    return true;
}

// 0x00401224: ZMusicController::ExitActionModeAtOnce (48 bytes)
void ZMusicController::ExitActionModeAtOnce() {
    if (ExitActionMode()) {
        m_bExitActionAtOnce = true;
    }
}

// 0x00401254: ZMusicController::SetMode (144 bytes)
void ZMusicController::SetMode(EMode lMode) {
    RestartIdleList();
    if (m_lMode == ZMC_ACTION && lMode != ZMC_IDLE) {
        return;
    }
    if (lMode == ZMC_ACTION) {
        SetFadeOut(0.4f);
        m_bChangeMusic = true;
        m_LocationTimeout.m_bActive = false;
    }
    if (lMode == ZMC_IDLE) {
        m_lLocationPlayIndex = 0;
    }
    if (lMode != ZMC_LOCATION || m_lMode == ZMC_IDLE) {
        m_lMode = lMode;
    }
}

// 0x004012e4: ZMusicController::StopAll (32 bytes)
void ZMusicController::StopAll() {
    StopCurrentMusic(3.0f);
}

// 0x00401304: ZMusicController::StopMusic (228 bytes)
void ZMusicController::StopMusic() {
    ZSoundObject *pMusic = g_pEngineData->SRefToPtr(m_rMusic);
    if (pMusic) {
        m_Music[m_CurrentMusic.m_eMusic].m_fLastPauseTime = pMusic->GetCurrentPlayPosition();
        m_CurrentMusic.m_eMusic = Audio::Definitions::Project::Music::eSilence;
        if (m_bDeleteSourceObject) {
            delete pMusic;
        }
        char szDebugText[32];
    }
    m_bFadeOutDelete = false;
    m_bPlaying = false;
}

// 0x004013e8: ZMusicController::SetupMix (76 bytes)
bool ZMusicController::SetupMix(float fMixValue, float fMixTime) {
    m_fMixTarget = fMixValue;
    if (fMixTime == 0.0f) {
        fMixTime = 1.0f;
    }
    m_fMixAdd = (fMixValue - m_fCurrentMix) / fMixTime;
    bool bChanged = false;
    if (m_fMixAdd != 0.0f) {
        bChanged = true;
    }
    return bChanged;
}

// 0x00401434: ZMusicController::SetupFade (148 bytes)
bool ZMusicController::SetupFade(float fTargetVolume, float fFadeInTime, float fFadeOutTime, float fVolume) {
    m_fTargetVolume = fTargetVolume;
    if (fFadeInTime == 0.0f) {
        fFadeInTime = 1.0f;
    }
    if (fFadeOutTime == 0.0f) {
        fFadeOutTime = 1.0f;
    }
    float fDifference = ZAbs(m_fCurrentVolume - fTargetVolume);
    float fVolumeAdd;
    if (m_fCurrentVolume < fTargetVolume) {
        m_eFadeState = FS_IN;
        fVolumeAdd = fDifference / fFadeInTime;
    } else if (fTargetVolume < m_fCurrentVolume) {
        m_eFadeState = FS_OUT;
        fVolumeAdd = -(fDifference / fFadeOutTime);
    } else {
        m_eFadeState = FS_NOFADE;
        return false;
    }
    m_fVolumeAdd = fVolumeAdd;
    return true;
}

// 0x004014c8: ZMusicController::Fade (480 bytes)
bool ZMusicController::Fade() {
    bool bDone = false;
    m_fCurrentVolume += m_fVolumeAdd * g_pSysInterface->DeltaFrameTime;
    if (m_eFadeState == FS_IN) {
        if (m_fCurrentVolume >= m_fTargetVolume) {
            m_fCurrentVolume = m_fTargetVolume;
            bDone = true;
        }
    } else if (m_fCurrentVolume <= m_fTargetVolume) {
        m_fCurrentVolume = m_fTargetVolume;
        bDone = true;
    }
    ZSoundObject *pObj = g_pEngineData->SRefToPtr(m_rMusic);
    if (pObj) {
        pObj->SetVolumeAttenuation(m_fCurrentVolume * 0.01f, 0);
    }
    if (&m_rtExternalSources) {
        RefRun RRun;
        (&m_rtExternalSources)->RunInitNxtRef(&RRun);
        SREF rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
            if (pSource) {
                pSource->SetVolumeAttenuation(m_fCurrentVolume * 0.01f, 0);
            }
            rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
        }
    }
    for (int i = 0; i != 3; i++) {
        if (Is3DMusicObjectPlaying(i)) {
            ZSoundObject *pMusicObject = Get3DMusicZSoundObject(i);
            if (pMusicObject) {
                pMusicObject->SetVolumeAttenuation(m_fCurrentVolume * 0.01f, 0);
                break;
            }
        }
    }
    return bDone;
}

// 0x004016a8: ZMusicController::ControlMix (452 bytes)
bool ZMusicController::ControlMix() {
    bool bDone = false;
    m_fCurrentMix += m_fMixAdd * g_pSysInterface->DeltaFrameTime;
    if (m_fMixAdd > 0.0f) {
        if (m_fCurrentMix >= m_fMixTarget) {
            m_fCurrentMix = m_fMixTarget;
            bDone = true;
        }
    } else if (m_fCurrentMix <= m_fMixTarget) {
        m_fCurrentMix = m_fMixTarget;
        bDone = true;
    }
    ZSoundObject *pMusic = g_pEngineData->SRefToPtr(m_rMusic);
    if (pMusic && (m_CurrentMusic.m_lFlags & PLF_Mix)) {
        float fMix = 100.0f - m_fCurrentMix;
        fMix *= 0.01f;
        pMusic->SetLowpassCross(fMix);
        if (&m_rtExternalSources) {
            RefRun RRun;
            (&m_rtExternalSources)->RunInitNxtRef(&RRun);
            SREF rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    pSource->EnableLowpass(true);
                    pSource->SetLowpassCross(fMix);
                }
                rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
            }
        }
    }
    return bDone;
}

// 0x0040186c: ZMusicController::Update (2056 bytes)
void ZMusicController::Update() {
    if (!m_bInitialized) {
        return;
    }
    Update3DMusicObjects();
    if (m_fCurrentVolume != m_fTargetVolume) {
        if (m_eFadeState == FS_NOFADE) {
            if (m_fCurrentVolume < m_fTargetVolume) {
                m_eFadeState = FS_IN;
            } else {
                m_eFadeState = FS_OUT;
            }
        }
        if (Fade()) {
            if (m_bTransition) {
                m_bTransition = false;
                if (m_eFadeState == FS_IN) {
                    SetState(CS_PLAYING);
                } else {
                    if (StoppedCallback) {
                        StoppedCallback(*this, m_CurrentMusic.m_eMusic);
                    }
                    StopMusic();
                    SetState(CS_IDLE);
                }
            } else if (m_bActionFadeout && m_eFadeState != FS_IN) {
                m_bActionFadeout = false;
                m_lMode = ZMC_LOCATION;
                StopMusic();
            } else if (m_bFadeOutDelete && m_eFadeState != FS_IN) {
                m_bFadeOutDelete = false;
                StopMusic();
            }
            m_eFadeState = FS_NOFADE;
        }
    }
    if (m_fCurrentMix != m_fMixTarget) {
        ControlMix();
    }
    if (m_bInCutsequence) {
        return;
    }
    if (m_bTerminated) {
        return;
    }
    if (!m_pTrackObject) {
        return;
    }
    ZROOM *pRoom = m_pTrackObject->m_pBaseGeom->GetOwnerRoom();
    uint32 lRoomMusicId = pRoom->m_lMusicId;
    if (pRoom != g_pEngineData->m_pRoot) {
        m_lRoomLocationId = lRoomMusicId;
        if (!m_bAreaControlled) {
            LocationSelect(m_lRoomLocationId);
        }
    }
    if (EventCallback && (m_CurrentMusic.m_lFlags & PLF_EventList) && !m_bEventCalled) {
        if (!m_UseGeneralRules || (Playing() && GetCurrentMusicElapsedTime() > m_LocationMusicBeforeEvent[GetCurrentMusic()])) {
            ZSoundObject *pObject = g_pEngineData->SRefToPtr(m_rMusic);
            if (pObject && pObject->m_eState == STATE_PLAYING) {
                EventCallback(*this, m_CurrentMusic, m_lCurrentLocationId);
                m_bEventCalled = true;
            }
        }
    }
    if (m_LocationTimeout.m_bActive) {
        if (m_LocationTimeout.m_fTimeout <= static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_LocationTimeout.m_fEnterTime)) {
            m_LocationTimeout.m_bActive = false;
            StopMusic();
        }
    }
    switch (m_lMode) {
    case ZMC_LOCATION:
        if (m_bLocationStall && static_cast<float>(m_fLocationStall) <= static_cast<float>(g_pSysInterface->FrameTime)) {
            m_bChangeMusic = true;
            m_bLocationStall = false;
        } else if (m_bLocationChanged) {
            if (m_bLocationTimeOutCancelled) {
                m_bLocationTimeOutCancelled = false;
                if (m_LocationTimeout.m_lEnterRoomId != m_lCurrentLocationId) {
                    m_bChangeMusic = true;
                }
            } else if (!m_bLocationStall && !m_LocationTimeout.m_bActive) {
                m_bChangeMusic = true;
            }
            m_bLocationChanged = false;
        }
        break;
    case ZMC_ACTION:
        m_bLocationStall = false;
        if (m_bExitAction) {
            if (static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_fActionExitTime) > m_fActionTime + m_fAdditionalActionTime || m_bExitActionAtOnce) {
                m_CurrentMusic.m_lFlags &= ~PLF_PreemptionMask;
                m_bExitActionAtOnce = false;
                m_bExitAction = false;
                m_lLocationPlayIndex = 0;
                m_lActionPlayIndex = 0;
                m_bActionFadeout = true;
                m_bChangeMusic = true;
                m_lMode = ZMC_LOCATION;
            }
        }
        break;
    case ZMC_EVENT:
    case ZMC_IDLE:
        break;
    }
    if (m_eState != CS_IDLE || m_LocationTimeout.m_bActive || m_bLocationStall) {
        m_fIdleTime = 0.0f;
    }
    m_fIdleTime += g_pSysInterface->DeltaFrameTime;
    if (m_bChangeMusic) {
        char szDebugText[0x40];
        SPlayListEntry *pNext = PeekNextEntry();
        if (pNext) {
            if (pNext->m_eMusic == m_CurrentMusic.m_eMusic) {
                SetupMix(pNext->m_fMixTarget, pNext->m_fMixTime);
                if (m_eFadeState == FS_OUT && pNext->m_eMusic == GetCurrentMusic()) {
                    SetupFade(pNext->m_fVolume, pNext->m_fFadeIn, pNext->m_fFadeOut, pNext->m_fVolume);
                    m_bChangeMusic = false;
                } else if (pNext->m_eMusic == Audio::Definitions::Project::Music::eSilence) {
                    m_bChangeMusic = false;
                } else {
                    SetupFade(pNext->m_fVolume, pNext->m_fFadeIn, pNext->m_fFadeOut, ZAbs(pNext->m_fVolume - m_fCurrentVolume));
                    if (m_bPlaying) {
                        m_bChangeMusic = false;
                    }
                }
            } else {
                m_bChangeMusic = CanPreempt(pNext);
            }
        } else if (m_eState != CS_IDLE) {
            if (m_CurrentMusic.m_lFlags & PLF_EventList) {
                if (m_CurrentMusic.m_lFlags & PLF_Bit18) {
                    m_bChangeMusic = false;
                } else {
                    SetupFade(m_CurrentMusic.m_fVolume, m_CurrentMusic.m_fFadeIn, m_CurrentMusic.m_fFadeOut, m_fCurrentVolume);
                    SetupMix(m_CurrentMusic.m_fMixTarget, m_CurrentMusic.m_fMixTime);
                    m_bChangeMusic = false;
                }
            }
            if (m_CurrentMusic.m_lFlags & PLF_Bit10) {
                m_bChangeMusic = false;
            }
        }
        if (m_bChangeMusic) {
            m_bTransition = true;
            m_bChangeMusic = false;
            if (!SetupFade(0.0f, m_CurrentMusic.m_fFadeIn, m_CurrentMusic.m_fFadeOut, m_CurrentMusic.m_fVolume)) {
                m_eState = CS_IDLE;
            }
        } else if (pNext && (pNext->m_lFlags & PLF_Bit1)) {
            m_bQueedEvent = false;
        }
    }
    if (m_eState == CS_IDLE) {
        if (GetNextEntry()) {
            m_fCurrentVolume = 0.0f;
            m_Music[m_CurrentMusic.m_eMusic].m_fLastPlayed = -1.0f;
            if (m_CurrentMusic.m_eMusic != Audio::Definitions::Project::Music::eSilence) {
                StartMusic();
                SetState(CS_PLAYING);
                SetupFade(m_CurrentMusic.m_fVolume, m_CurrentMusic.m_fFadeIn, m_CurrentMusic.m_fFadeOut, m_CurrentMusic.m_fVolume);
            } else {
                m_fSilenceStartTime = g_pSysInterface->FrameTime;
                SetState(CS_SILENCE);
            }
        } else if (m_bIdleListEnabled && m_fIdleTime > m_fMaxIdleTime) {
            m_bChangeMusic = true;
            SetMode(ZMC_IDLE);
            if (m_lIdleEntries <= m_lIdlePlayIndex) {
                if (IdleCallback) {
                    switch (IdleCallback(*this)) {
                    case IC_Ok:
                    case IC_LoopCurrent:
                        m_lIdlePlayIndex = 0;
                        break;
                    case IC_ResetIdleList:
                        m_lIdleEntries = 0;
                        m_bChangeMusic = false;
                        break;
                    case IC_PlayLocationMusic:
                        m_bIdleListEnabled = false;
                    case IC_PlayLocationMusicThenIdle:
                        SetMode(ZMC_LOCATION);
                        m_bChangeMusic = true;
                        break;
                    }
                } else if (m_bLoopIdleList) {
                    m_lIdlePlayIndex = 0;
                }
            }
        }
    }
    if (m_eState == CS_SILENCE) {
        if (m_CurrentMusic.m_fVolume <= static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_fSilenceStartTime)) {
            if (StoppedCallback) {
                StoppedCallback(*this, Audio::Definitions::Project::Music::eSilence);
            }
            SetState(CS_IDLE);
        }
    }
    if (m_eState == CS_PLAYING) {
        ZSoundObject *pObj = g_pEngineData->SRefToPtr(m_rMusic);
        if (!pObj || pObj->m_fTimeLeft == 0.0f) {
            if (StoppedCallback) {
                StoppedCallback(*this, m_CurrentMusic.m_eMusic);
            }
            SetState(CS_IDLE);
        }
    }
}

// 0x00402074: ZMusicController::CanPreempt (328 bytes)
bool ZMusicController::CanPreempt(SPlayListEntry *pNext) {
    bool bPreempt = false;
    if (pNext) {
        bPreempt = true;
        if (m_lMode == ZMC_ACTION) {
            if (!(pNext->m_lFlags & PLF_ActionList)) {
                if (pNext->m_lFlags & PLF_PreemptAlways) {
                    bPreempt = true;
                } else {
                    bPreempt = false;
                }
            }
            if (m_CurrentMusic.m_lFlags & PLF_NoPreempt) {
                bPreempt = false;
            }
            if (m_CurrentMusic.m_lFlags & PLF_NoPreemptBySameList) {
                bPreempt = false;
            }
        } else if (m_CurrentMusic.m_lFlags & PLF_EventList) {
            bPreempt = false;
            if (m_Music[m_CurrentMusic.m_eMusic].m_lTimesPlayed < m_CurrentMusic.m_lPlayTimes) {
                if (pNext->m_lFlags & PLF_PreemptUnfinished) {
                    bPreempt = true;
                } else {
                    bPreempt = false;
                }
            }
            if (pNext->m_lFlags & PLF_PreemptEvent) {
                bPreempt = true;
            }
            if (pNext->m_lFlags & PLF_LocationList) {
                if (m_CurrentMusic.m_lFlags & PLF_EventYieldsToLocation) {
                    bPreempt = true;
                }
            }
            if (pNext->m_lFlags & PLF_PreemptAlways) {
                bPreempt = true;
            }
            if (m_CurrentMusic.m_lFlags & PLF_NoPreempt) {
                bPreempt = false;
            }
        } else if (m_CurrentMusic.m_lFlags & (PLF_LocationList | PLF_IdleList)) {
            if (m_Music[m_CurrentMusic.m_eMusic].m_lTimesPlayed < m_CurrentMusic.m_lPlayTimes) {
                bPreempt = false;
                if (pNext->m_lFlags & PLF_PreemptUnfinished) {
                    bPreempt = true;
                }
            } else if (pNext->m_lFlags & PLF_PreemptEvent) {
                bPreempt = true;
            }
            if (pNext->m_lFlags & PLF_LocationList) {
                if (m_CurrentMusic.m_lFlags & PLF_NoPreemptBySameList) {
                    bPreempt = false;
                }
            }
            if (pNext->m_lFlags & PLF_PreemptAlways) {
                bPreempt = true;
            }
            if (m_CurrentMusic.m_lFlags & PLF_NoPreemptInLocation) {
                bPreempt = false;
            }
        }
    }
    return bPreempt;
}

// 0x004021bc: ZMusicController::GetTimeLeft (52 bytes)
float ZMusicController::GetTimeLeft() const {
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rMusic);
    if (pSound) {
        return pSound->m_fTimeLeft;
    }
    return 0.0f;
}

// 0x004021f0: ZMusicController::SetLocation (72 bytes)
void ZMusicController::SetLocation(uint32 lLocationID, bool bInside) {
    if (bInside) {
        LocationSelect(lLocationID);
        m_bAreaControlled = true;
    } else {
        LocationSelect(m_lRoomLocationId);
        m_bAreaControlled = false;
    }
}

// 0x00402238: ZMusicController::SetLocationStall (124 bytes)
void ZMusicController::SetLocationStall(float fTime) {
    if (fTime <= 0.0f) {
        return;
    }
    m_fLocationStall = g_pSysInterface->FrameTime;
    m_bLocationStall = true;
    m_fLocationStall += fTime;
}

// 0x004022b4: ZMusicController::GetCurrentMusicElapsedPercentage (244 bytes)
float ZMusicController::GetCurrentMusicElapsedPercentage() const {
    float fTotalTime = GetCurrentMusicElapsedTime() + GetTimeLeft();
    return GetCurrentMusicElapsedTime() * 100.0f / fTotalTime;
}

// 0x004023a8: ZMusicController::GetCurrentMusicTimeLeft (48 bytes)
float ZMusicController::GetCurrentMusicTimeLeft() {
    SREF rMusic = m_rMusic;
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(rMusic);
    if (pSound) {
        return pSound->m_fTimeLeft;
    }
    return 0.0f;
}

// 0x004023d8: ZMusicController::SetCutsequenceVolume (44 bytes)
void ZMusicController::SetCutsequenceVolume(float fVolume) {
    if (fVolume < 0.0f) {
        fVolume = 0.0f;
    } else {
        fVolume = ZMIN(fVolume, 100.0f);
    }
    m_fCutsequenceVolume = fVolume;
}

// 0x00402404: ZMusicController::FadeMusicTo (68 bytes)
void ZMusicController::FadeMusicTo(float fTargetVolume, float fFadeTime) {
    float fVolume = m_fCurrentVolume;
    if (fVolume < fTargetVolume) {
        SetupFade(fTargetVolume, fFadeTime, 0.0f, fVolume);
    } else if (fTargetVolume < fVolume) {
        SetupFade(fTargetVolume, 0.0f, fFadeTime, fVolume);
    }
}

// 0x00402448: ZMusicController::StopCurrentMusic (76 bytes)
void ZMusicController::StopCurrentMusic(float fFadeTime) {
    char szDebugText[0x40];
    if (fFadeTime > 0.0f) {
        SetupFade(0.0f, 0.0f, fFadeTime, m_CurrentMusic.m_fVolume);
    }
    m_bFadeOutDelete = true;
}

// 0x00402494: ZMusicController::GetCurrentMusic (8 bytes)
EType ZMusicController::GetCurrentMusic() {
    return m_CurrentMusic.m_eMusic;
}

// 0x0040249c: ZMusicController::SetFadeOut (84 bytes)
void ZMusicController::SetFadeOut(float fTime) {
    char szDebugText[0x40];
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rMusic);
    if (pSound) {
        fTime = ZMIN(fTime, pSound->m_fTimeLeft);
    }
    fTime = ZMAX(fTime, 0.0f);
    m_CurrentMusic.m_fFadeOut = fTime;
}

// 0x004024f0: ZMusicController::PeekNextEntry (236 bytes)
ZMusicController::SPlayListEntry *ZMusicController::PeekNextEntry() {
    SPlayListEntry *playList;
    int32 playIndex;
    switch (m_lMode) {
    case ZMC_LOCATION:
        if (m_lLocationPlayIndex >= m_lLocationEntries) {
            if (!m_bLoopLocationList || !m_lLocationEntries) {
                return 0;
            }
            m_lLocationPlayIndex = 0;
        }
        playIndex = m_lLocationPlayIndex;
        playList = m_LocationList;
        break;
    case ZMC_ACTION:
        if (m_lActionPlayIndex >= m_lActionEntries) {
            return 0;
        }
        playIndex = m_lActionPlayIndex;
        playList = m_ActionList;
        if (ActionCallback) {
            ActionCallback(*this, playList[playIndex]);
        }
        break;
    case ZMC_IDLE:
        if (m_lIdlePlayIndex >= m_lIdleEntries) {
            return 0;
        }
        playIndex = m_lIdlePlayIndex;
        playList = m_IdleList;
        break;
    default:
        return 0;
    }
    return &playList[playIndex];
}

// 0x004025dc: ZMusicController::GetNextEntry (392 bytes)
bool ZMusicController::GetNextEntry() {
    if (m_lMode != ZMC_ACTION && m_bQueedEvent) {
        m_bQueedEvent = false;
        m_PreviousMusicId = m_CurrentMusic.m_eMusic;
        memcpy(&m_CurrentMusic, &m_EventQue, sizeof(SPlayListEntry));
        if (EventCallback) {
            EventCallback(*this, m_CurrentMusic, m_lCurrentLocationId);
        }
        return true;
    }
    SPlayListEntry *playList;
    int32 playIndex;
    switch (m_lMode) {
    case ZMC_LOCATION:
        if (m_lLocationPlayIndex >= m_lLocationEntries) {
            if (!m_bLoopLocationList || !m_lLocationEntries) {
                return false;
            }
            m_lLocationPlayIndex = 0;
        }
        playIndex = m_lLocationPlayIndex;
        playList = m_LocationList;
        break;
    case ZMC_ACTION:
        if (m_lActionPlayIndex >= m_lActionEntries) {
            return false;
        }
        playIndex = m_lActionPlayIndex;
        playList = m_ActionList;
        break;
    case ZMC_IDLE:
        if (m_lIdlePlayIndex >= m_lIdleEntries) {
            return false;
        }
        playIndex = m_lIdlePlayIndex;
        playList = m_IdleList;
        break;
    default:
        return false;
    }
    m_PreviousMusicId = m_CurrentMusic.m_eMusic;
    memcpy(&m_CurrentMusic, &playList[playIndex], sizeof(SPlayListEntry));
    switch (m_lMode) {
    case ZMC_LOCATION:
        m_lLocationPlayIndex++;
        break;
    case ZMC_ACTION:
        m_lActionPlayIndex++;
        break;
    case ZMC_IDLE:
        m_lIdlePlayIndex++;
        break;
    }
    return true;
}

// 0x00402764: ZMusicController::StartMusic (1736 bytes)
void ZMusicController::StartMusic() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    ZSoundObject *pObj = g_pEngineData->SRefToPtr(m_rMusic);
    if (pObj) {
        if (m_bDeleteSourceObject) {
            delete pObj;
        } else {
            pObj->SetVolumeAttenuation(0.0f, 0);
        }
    }
    if (m_CurrentMusic.m_lFlags & PLF_AlienSource) {
        m_rMusic = m_rAlienSource;
    } else {
        m_rMusic = g_pEngineData->m_pRoot->AddSound2d(m_Music[m_CurrentMusic.m_eMusic].m_lWaveIdx);
    }
    if (m_CurrentMusic.m_lFlags & PLF_KeepSource) {
        m_bDeleteSourceObject = false;
    } else {
        m_bDeleteSourceObject = true;
    }
    pObj = g_pEngineData->SRefToPtr(m_rMusic);
    if (pObj) {
        if (m_CurrentMusic.m_lFlags & PLF_ResumeOnLoad) {
            pObj->ChangeCon(SOUNDCON_ResumeOnLoad, SOUNDCON_RestartOnLoad);
        } else if (m_CurrentMusic.m_lFlags & PLF_RestartOnLoad) {
            pObj->ChangeCon(SOUNDCON_RestartOnLoad, SOUNDCON_ResumeOnLoad);
        }
        pObj->SetSourceType(ZAudioTypes::Wave);
        pObj->AddNotifyTarget(m_rNotifyTarget);
        pObj->SetDelay(m_CurrentMusic.m_fDelay);
        REF rCurrent;
        RefRun RRun;
        if (&m_rtMusicStartReceivers) {
            (&m_rtMusicStartReceivers)->RunInitNxtRef(&RRun);
            rCurrent = (&m_rtMusicStartReceivers)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                pObj->AddNotifyStarted(rCurrent);
                pObj->ChangeCon(SOUNDCON_NotifyStarted, 0);
                rCurrent = (&m_rtMusicStartReceivers)->RunNxtRef(&RRun);
            }
        }
        m_rtMusicStartReceivers.Clear();
        m_bPlaying = true;
        pObj->SetLooping(m_CurrentMusic.m_lFlags & PLF_Loop);
        if (m_CurrentMusic.m_fStartTime != 0.0f) {
            m_Music[m_CurrentMusic.m_eMusic].m_fLastPauseTime = 0.0f;
            float fStartTime = m_CurrentMusic.m_fStartTime;
            SetSoundStartOffset(pObj, fStartTime);
            pObj->m_fTimeLeft -= fStartTime;
        } else if (m_lMode == ZMC_ACTION) {
            float fStartTime = GetMusicStartOffset(m_Music[m_CurrentMusic.m_eMusic].m_fLastPauseTime, m_CurrentMusic.m_eMusic);
            SetSoundStartOffset(pObj, fStartTime);
            pObj->m_fTimeLeft -= fStartTime;
        } else if (m_Music[m_CurrentMusic.m_eMusic].m_fLastPauseTime != 0.0f && m_Music[m_CurrentMusic.m_eMusic].m_fLastPlayed > 300.0f) {
            SetSoundStartOffset(pObj, 0.0f);
            m_CurrentMusic.m_fFadeIn = 1.0f;
        } else {
            float fPauseTime = m_Music[m_CurrentMusic.m_eMusic].m_fLastPauseTime;
            if (fPauseTime != 0.0f && m_Music[m_CurrentMusic.m_eMusic].m_fLastPlayed < pObj->m_fTimeLeft) {
                SetSoundStartOffset(pObj, fPauseTime);
                pObj->m_fTimeLeft -= fPauseTime;
                m_CurrentMusic.m_fFadeIn = 1.0f;
            }
        }
        if (m_CurrentMusic.m_lFlags & PLF_GroupSources) {
            REFTAB32 tab;
            tab.Add(m_rMusic);
            static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GroupSources(tab);
        }
        if (m_CurrentMusic.m_fMixTarget != 0.0f && (m_CurrentMusic.m_lFlags & PLF_Mix)) {
            pObj->EnableLowpass(true);
            pObj->SetLowpassCross((100.0f - m_CurrentMusic.m_fMixTarget) * 0.01f);
            m_fCurrentMix = m_CurrentMusic.m_fMixTarget;
        }
        SetCurrentMusicStartTime(g_pSysInterface->FrameTime);
        m_Music[m_CurrentMusic.m_eMusic].m_lTimesPlayed++;
        m_Music[m_CurrentMusic.m_eMusic].m_fLastPlayed = g_pSysInterface->FrameTime;
        if (m_rStartReceiver) {
            if (m_CurrentMusic.m_lFlags & PLF_NotifyStartReceiver) {
                ZGEOM *pReceiver = ZGEOM::RefToPtr(m_rStartReceiver);
                if (pReceiver) {
                    pReceiver->SendCommand(m_msgMusicStart, reinterpret_cast<void *>(m_rMusic), 0);
                }
            }
            m_rStartReceiver = 0;
            m_msgMusicStart = 0;
        }
        if (&m_rtExternalSources) {
            RefRun RRun;
            (&m_rtExternalSources)->RunInitNxtRef(&RRun);
            SREF rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    pSource->SetVolumeAttenuation(m_fCurrentVolume * 0.01f, 0);
                    pSource->SetSourceType(ZAudioTypes::Wave);
                    pSource->SetDelay(m_CurrentMusic.m_fDelay);
                    pSource->SetLooping(m_CurrentMusic.m_lFlags & PLF_Loop);
                    if (m_CurrentMusic.m_fMixTarget != 0.0f && (m_CurrentMusic.m_lFlags & PLF_Mix)) {
                        pSource->EnableLowpass(true);
                        pSource->SetLowpassCross((100.0f - m_CurrentMusic.m_fMixTarget) * 0.01f);
                    }
                    float fStartOffset = pObj->m_fStartOffset;
                    SetSoundStartOffset(pSource, fStartOffset);
                    pSource->m_fTimeLeft -= fStartOffset;
                }
                rSource = (&m_rtExternalSources)->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x00402e2c: ZMusicController::AddMusicStartReceiver (24 bytes)
void ZMusicController::AddMusicStartReceiver(REF rReceiver) {
    m_rtMusicStartReceivers.Add(rReceiver);
}

// 0x00402e44: ZMusicController::AddSilenceToPlayList (96 bytes)
void ZMusicController::AddSilenceToPlayList(EMode lType, float fDuration) {
    SPlayListEntry *pEntry = AddToPlayList(lType, Audio::Definitions::Project::Music::eSilence, 0, 0.0f, 2.0f, 0.0f);
    if (pEntry) {
        pEntry->m_lFlags = 0;
        pEntry->m_fFadeIn = 0.0f;
        pEntry->m_fVolume = fDuration;
        pEntry->m_fFadeOut = 0.0f;
    }
}

// 0x00402ea4: ZMusicController::EventMusic (76 bytes)
ZMusicController::SPlayListEntry *ZMusicController::EventMusic(EType Music, char Priority) {
    m_lLocationPlayIndex = 0;
    m_bLocationStall = false;
    m_bQueedEvent = true;
    return AddToPlayList(ZMC_EVENT, Music, Priority, 0.0f, 2.0f, 0.0f);
}

// 0x00402ef0: ZMusicController::AddToPlayList (544 bytes)
ZMusicController::SPlayListEntry *ZMusicController::AddToPlayList(EMode lType, EType Music, char PriorityOffset, float fFadeInTime, float fadeOutTime, float waitTime) {
    SPlayListEntry *pList;
    int32 lEntry;
    uint8 newPriority;
    switch (lType) {
    case ZMC_LOCATION:
        lEntry = m_lLocationEntries++;
        newPriority = PriorityOffset;
        pList = m_LocationList;
        break;
    case ZMC_ACTION:
        if (m_bLocationPreventsAction) {
            return 0;
        }
        lEntry = m_lActionEntries++;
        newPriority = PriorityOffset;
        pList = m_ActionList;
        break;
    case ZMC_EVENT:
        newPriority = PriorityOffset;
        if (m_bPlaying && (m_CurrentMusic.m_lFlags & PLF_EventList)) {
            if (!(m_EventQue.m_lPriority < newPriority)) {
                return 0;
            }
            StopCurrentMusic(3.0f);
        }
        lEntry = 0;
        m_bQueedEvent = true;
        pList = &m_EventQue;
        m_bLocationStall = true;
        break;
    case ZMC_IDLE:
        if (m_bLocationPreventsAction) {
            return 0;
        }
        lEntry = m_lIdleEntries++;
        pList = m_IdleList;
        newPriority = 0;
        break;
    default:
        return &m_DummyEntry;
    }
    if (lEntry > 12) {
        return &m_DummyEntry;
    }
    SPlayListEntry *pEntry = &pList[lEntry];
    memset(pEntry, 0, sizeof(SPlayListEntry));
    pEntry->m_eMusic = Music;
    pEntry->m_fFadeIn = fFadeInTime;
    pEntry->m_fFadeOut = fadeOutTime;
    pEntry->m_fVolume = 100.0f;
    pEntry->m_lFlags = PLF_ResumeOnLoad;
    pEntry->m_fDelay = waitTime;
    pEntry->m_lPriority = newPriority;
    pEntry->m_fPreemptTime = 0.0f;
    pEntry->m_lPlayTimes = 0;
    pEntry->m_fStartTime = 0.0f;
    pEntry->m_fSaveTime = 0.0f;
    pEntry->m_fPauseTime = 0.0f;
    pEntry->m_lLoops = 0;
    switch (lType) {
    case ZMC_LOCATION:
        pEntry->m_lFlags |= PLF_LocationList;
        break;
    case ZMC_ACTION:
        pEntry->m_lFlags |= PLF_ActionList;
        break;
    case ZMC_EVENT:
        pEntry->m_lFlags |= PLF_EventList;
        break;
    case ZMC_IDLE:
        pEntry->m_lFlags |= PLF_IdleList;
        break;
    }
    return &pList[lEntry];
}

// 0x00403110: ZMusicController::ClearPlayList (208 bytes)
void ZMusicController::ClearPlayList(EMode lType) {
    switch (lType) {
    case ZMC_LOCATION:
        ResetLocationList();
        memset(m_LocationList, 0, sizeof(m_LocationList));
        break;
    case ZMC_ACTION:
        memset(m_ActionList, 0, sizeof(m_ActionList));
        break;
    case ZMC_EVENT:
        memset(&m_EventQue, 0, sizeof(m_EventQue));
        break;
    case ZMC_IDLE:
        memset(m_IdleList, 0, sizeof(m_IdleList));
        break;
    }
    if (GetCurrentMusic() == Audio::Definitions::Project::Music::eSilence) {
        m_fSilenceStartTime = g_pSysInterface->FrameTime;
        SetState(CS_IDLE);
    }
}

// 0x004031e0: ZMusicController::ClearPlayEntry (220 bytes)
void ZMusicController::ClearPlayEntry(EMode lType, int32 lEntry) {
    switch (lType) {
    case ZMC_LOCATION:
        memset(&m_LocationList[lEntry], 0, sizeof(SPlayListEntry));
        break;
    case ZMC_ACTION:
        memset(&m_ActionList[lEntry], 0, sizeof(SPlayListEntry));
        break;
    case ZMC_IDLE:
        memset(&m_IdleList[lEntry], 0, sizeof(SPlayListEntry));
        break;
    case ZMC_EVENT:
        break;
    }
    if (GetCurrentMusic() == Audio::Definitions::Project::Music::eSilence) {
        m_fSilenceStartTime = g_pSysInterface->FrameTime;
        SetState(CS_IDLE);
    }
    return;
}

// 0x004032bc: ZMusicController::TimesPlayed (16 bytes)
int32 ZMusicController::TimesPlayed(EType Music) {
    return m_Music[Music].m_lTimesPlayed;
}

// 0x004032cc: ZMusicController::Duration (68 bytes)
float ZMusicController::Duration(EType Music) {
    float fDuration = 0.0f;
    if (g_pSysInterface->m_pSoundDll) {
        fDuration = static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetWaveDuration(m_Music[Music].m_lWaveIdx);
    }
    return fDuration;
}

// 0x00403310: ZMusicController::LocationSelect (380 bytes)
void ZMusicController::LocationSelect(uint32 lLocationId) {
    if (lLocationId == m_lCurrentLocationId) {
        return;
    }
    m_lNewLocationId = lLocationId;
    if (ExitLocationCallback) {
        ExitLocationCallback(*this, m_lCurrentLocationId);
    }
    if (LocationCallback) {
        SPlayListEntry backupList[12];
        memcpy(backupList, m_LocationList, sizeof(backupList));
        int32 backupIndex = m_lLocationPlayIndex;
        int32 backupEntries = m_lLocationEntries;
        ResetLocationList();
        int32 previousLocation = m_lPreviousLocationId;
        m_lPreviousLocationId = m_lCurrentLocationId;
        switch (LocationCallback(*this, lLocationId)) {
        case LC_Ok:
            m_bLocationChanged = true;
            m_fEnterLocationTime = g_pSysInterface->FrameTime;
            m_lCurrentLocationId = lLocationId;
            SetMode(ZMC_LOCATION);
            break;
        case LC_Ignore:
            m_lPreviousLocationId = previousLocation;
            memcpy(m_LocationList, backupList, sizeof(backupList));
            m_lLocationPlayIndex = backupIndex;
            m_lLocationEntries = backupEntries;
            break;
        case LC_NoMusicChange:
            memcpy(m_LocationList, backupList, sizeof(backupList));
            m_lLocationEntries = backupEntries;
            m_lLocationPlayIndex = backupIndex;
        case LC_NoBackupList:
            m_lCurrentLocationId = lLocationId;
            break;
        }
    }
}

// 0x0040348c: ZMusicController::Command (316 bytes)
void ZMusicController::Command(ZMSG msg, void *pData) {
    if (!m_bInitialized) {
        return;
    }
    if (msg == m_msgStopped) {
        if (!pData) {
            return;
        }
        const SSndMsg *pStopped = static_cast<const SSndMsg *>(pData);
        if (pStopped->rObject != m_rMusic || !m_rMusic) {
            return;
        }
        m_bPlaying = false;
        m_LocationTimeout.m_bActive = false;
        m_bActionFadeout = false;
        EType eMusic = FindMusicType(pStopped->rSound);
        if (StoppedCallback) {
            StoppedCallback(*this, eMusic);
        }
        if (eMusic == GetCurrentMusic()) {
            switch (m_lMode) {
            case ZMC_LOCATION:
                if (m_lLocationPlayIndex) {
                    ClearPlayEntry(ZMC_LOCATION, m_lLocationPlayIndex - 1);
                }
                break;
            case ZMC_IDLE:
                if (m_lIdlePlayIndex) {
                    ClearPlayEntry(ZMC_IDLE, m_lIdlePlayIndex - 1);
                }
                break;
            }
        }
        SetState(CS_IDLE);
    } else if (msg == m_msgStarted) {
        return;
    } else if (msg == m_msgDialog) {
        if (pData == reinterpret_cast<void *>(1)) {
            EnterDialog(1);
        } else {
            EnterDialog(2);
        }
    }
}

// 0x004035c8: ZMusicController::Start3DMusic (932 bytes)
bool ZMusicController::Start3DMusic(float fadeinTime) {
    if ((GetCurrentEntry().m_lFlags & PLF_EventList) || (GetCurrentEntry().m_lFlags & PLF_ActionList)) {
        ZSNDOBJ *pObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(Get3DMusic()));
        if (pObj) {
            if (pObj->ChkEvents()) {
                if (&pObj->pExData->_Events) {
                    ZGeomEventListBuffers::ValueRun RRun;
                    pObj->pExData->_Events.InitValueRun(RRun);
                    REF Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                    while (RRun.m_bFin != true) {
                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                        if (pEvent) {
                            pEvent->ActivateFrameUpdate(false);
                        }
                        pObj->pExData->_Events.NextValueRun(RRun);
                        RRun.m_bRunRemove = false;
                        Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                    }
                }
            }
            pObj->Start(0.0f);
            ZSoundObject *pSoundObject = pObj->GetSoundObject();
            if (pSoundObject) {
                if (fadeinTime != 0.0f) {
                    pSoundObject->SetVolumeAttenuation(0.0f, 0);
                }
                pSoundObject->SetFadeIn(fadeinTime, 0.0f, 1.0f);
                float fOffset = (pSoundObject->GetWaveLength() - 25.0f) * g_pSysInterface->FRand(0, 0) + pSoundObject->GetWaveLength();
                float fDuration = pSoundObject->GetWaveLength();
                if (fDuration > 0.0f) {
                    pSoundObject->m_fStartOffset = fast_mod(fOffset, fDuration);
                } else {
                    pSoundObject->m_fStartOffset = 0.0f;
                }
                pSoundObject->m_fTimeLeft -= fOffset;
                return true;
            }
        }
    }
    return false;
}

// 0x0040396c: ZMusicController::Stop3DMusic (468 bytes)
bool ZMusicController::Stop3DMusic(float fadeoutTime) {
    ZSNDOBJ *pObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(Get3DMusic()));
    if (pObj) {
        if (pObj->ChkEvents()) {
            if (&pObj->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pObj->pExData->_Events.InitValueRun(RRun);
                REF Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                    if (pEvent) {
                        pEvent->DeactivateFrameUpdate();
                    }
                    pObj->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        }
        pObj->Stop(fadeoutTime);
        return true;
    }
    return false;
}

// 0x00403b40: ZMusicController::GeneralLocationMusicHandler (240 bytes)
bool ZMusicController::GeneralLocationMusicHandler(eLocationCallBack &_state) {
    if (GetCurrentMusic() == Audio::Definitions::Project::Music::eSilence) {
        ClearPlayList(ZMC_LOCATION);
        return false;
    }
    if (m_lMode != ZMC_LOCATION) {
        ClearPlayList(ZMC_LOCATION);
        return false;
    }
    if (!m_bPlaying) {
        ClearPlayList(ZMC_LOCATION);
        return false;
    }
    SPlayListEntry backup = m_CurrentMusic;
    // The reference tests bit 29 of the flags with an arithmetic shift.
    if ((static_cast<int32>(backup.m_lFlags) >> 29) & 1) {
        ClearPlayList(ZMC_LOCATION);
        return false;
    }
    if (GetCurrentMusicElapsedPercentage() < 75.0f) {
        _state = LC_NoMusicChange;
        return true;
    }
    ClearPlayList(ZMC_LOCATION);
    return false;
}

// 0x00403c30: ZMusicController::AddGeneralLocationMusicToPlaylist (220 bytes)
eLocationCallBack ZMusicController::AddGeneralLocationMusicToPlaylist(EType Music, char Priority, float fFadeInTime, float fFadeOutTime) {
    eLocationCallBack eState = LC_Ok;
    if (m_bPlaying) {
        if (GetCurrentMusic() != Audio::Definitions::Project::Music::eSilence) {
            ClearPlayList(ZMC_LOCATION);
            if (m_lMode != ZMC_LOCATION) {
                eState = LC_NoBackupList;
            } else if (15.0f < GetCurrentMusicTimeLeft()) {
                return LC_NoMusicChange;
            }
        }
    }
    AddToPlayList(ZMC_LOCATION, Music, Priority, fFadeInTime, fFadeOutTime, 0.0f);
    return eState;
}

// 0x00403d0c: ZMusicController::Register3DMusicObject (564 bytes)
void ZMusicController::Register3DMusicObject(REF _music, int iMusicObj) {
    m_3DMusicObjects[iMusicObj] = _music;
    m_3DMusicZSoundObjects[iMusicObj] = 0;
    ZSNDOBJ *pObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(_music));
    if (pObj) {
        ZSoundObject *pSoundObject = pObj->GetSoundObject();
        if (pSoundObject) {
            pSoundObject->SoundCon = (pSoundObject->SoundCon & ~SOUNDCON_AutoDelete) | SOUNDCON_ResumeOnLoad;
            m_3DMusicZSoundObjects[iMusicObj] = g_pEngineData->SPtrToRef(pSoundObject);
        }
        if (pObj->ChkEvents()) {
            if (&pObj->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pObj->pExData->_Events.InitValueRun(RRun);
                REF Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                    if (pEvent) {
                        pEvent->DeactivateFrameUpdate();
                    }
                    pObj->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        }
    }
    Start3DMusicObject(iMusicObj, 1.0f, 0.0f, 0.0f);
}

// 0x00403f40: ZMusicController::Begin3DMusicObject (60 bytes)
void ZMusicController::Begin3DMusicObject(int iMusicObj) {
    m_3DMusicStartTimes[iMusicObj] = static_cast<float>(g_pSysInterface->FrameTime);
    bool *started = m_3DMusicStarted + iMusicObj;
    *started = true;
}

// 0x00403f7c: ZMusicController::End3DMusicObject (12 bytes)
void ZMusicController::End3DMusicObject(int iMusicObj) {
    bool *started = m_3DMusicStarted + iMusicObj;
    *started = false;
}

// 0x00403f88: ZMusicController::Start3DMusicObject (776 bytes)
ZSoundObject *ZMusicController::Start3DMusicObject(int iMusicObj, float fadeinTime, float delayTime, float startTime) {
    ZSoundObject *pSoundObject = 0;
    ZSNDOBJ *pObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(Get3DMusicObject(iMusicObj)));
    if (pObj) {
        if (pObj->ChkEvents()) {
            if (&pObj->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pObj->pExData->_Events.InitValueRun(RRun);
                REF Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                    if (pEvent) {
                        pEvent->ActivateFrameUpdate(false);
                    }
                    pObj->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        }
        pSoundObject = g_pEngineData->SRefToPtr(m_3DMusicZSoundObjects[iMusicObj]);
        if (pSoundObject) {
            pSoundObject->m_fFade_StartTime = 0.0f;
            pSoundObject->m_fFade_Interval = 0.0f;
            pSoundObject->ChangeCon(0, SOUNDCON_FadingIn | SOUNDCON_FadingOut);
            pSoundObject->m_fFade_Destination = 0.0f;
            startTime = ZMAX(startTime, 0.0f);
            float fDuration = pSoundObject->GetWaveLength();
            if (fDuration > 0.0f) {
                pSoundObject->m_fStartOffset = fast_mod(startTime, fDuration);
            } else {
                pSoundObject->m_fStartOffset = 0.0f;
            }
            pSoundObject->ChangeCon(SOUNDCON_FadingIn, SOUNDCON_FadingOut);
            pSoundObject->m_fTimeLeft -= startTime;
            pSoundObject->Start();
            if (fadeinTime != 0.0f) {
                pSoundObject->SetVolumeAttenuation(0.0f, 0);
            }
            pSoundObject->SetFadeIn(fadeinTime, 0.0f, 1.0f);
            float fVolume = pSoundObject->m_iVolume;
            m_fCurrentVolume = fVolume;
            m_fTargetVolume = fVolume;
            m_CurrentMusic.m_fVolume = fVolume;
        }
    }
    bool *pStopped = m_3DMusicStopped + iMusicObj;
    *pStopped = false;
    return pSoundObject;
}

// 0x00404290: ZMusicController::Stop3DMusicObject (476 bytes)
bool ZMusicController::Stop3DMusicObject(int iMusicObj, float fadeoutTime) {
    ZSNDOBJ *pObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(Get3DMusicObject(iMusicObj)));
    if (pObj) {
        if (pObj->ChkEvents()) {
            if (&pObj->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pObj->pExData->_Events.InitValueRun(RRun);
                REF Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                    if (pEvent) {
                        pEvent->DeactivateFrameUpdate();
                    }
                    pObj->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    Ref = pObj->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        }
        pObj->Stop(fadeoutTime);
        return true;
    }
    return false;
}

// 0x0040446c: ZMusicController::Update3DMusicObjects (148 bytes)
void ZMusicController::Update3DMusicObjects() {
    for (int i = 0; i != 3; i++) {
        ZSoundObject *pSound = Get3DMusicZSoundObject(i);
        if (pSound && !m_3DMusicStopped[i] && pSound->m_eState == STATE_DEPRICATED) {
            if (Stopped3dMusicCallback) {
                Stopped3dMusicCallback(*this, i);
            }
            m_3DMusicStopped[i] = true;
        }
    }
}

// 0x00404500: ZMusicController::Get3DMusicZSoundObject (40 bytes)
ZSoundObject *ZMusicController::Get3DMusicZSoundObject(int iMusicObj) {
    return g_pEngineData->SRefToPtr(m_3DMusicZSoundObjects[iMusicObj]);
}

// 0x00404528: ZMusicController::Is3DMusicObjectOn (36 bytes)
bool ZMusicController::Is3DMusicObjectOn(int iMusicObj) {
    SREF rSound = m_3DMusicZSoundObjects[iMusicObj];
    bool *started = m_3DMusicStarted + iMusicObj;
    if (!rSound) {
        return false;
    }
    return *started;
}

// 0x0040454c: ZMusicController::Is3DMusicObjectPlaying (88 bytes)
bool ZMusicController::Is3DMusicObjectPlaying(int iMusicObj) {
    bool bPlaying = false;
    if (m_3DMusicZSoundObjects[iMusicObj]) {
        ZSoundObject *pSoundObject = g_pEngineData->SRefToPtr(m_3DMusicZSoundObjects[iMusicObj]);
        bPlaying = IsSoundObjectPlaying(pSoundObject);
    }
    return bPlaying;
}

// 0x004045a4: ZMusicController::IsAny3DMusicObjectPlaying (88 bytes)
bool ZMusicController::IsAny3DMusicObjectPlaying() {
    for (int i = 0; i != 3; i++) {
        if (Is3DMusicObjectPlaying(i)) {
            return true;
        }
    }
    return false;
}

// 0x004045fc: ZMusicController::Init3DMusicSoundObjects (124 bytes)
void ZMusicController::Init3DMusicSoundObjects() {
    for (int iMusicObj = 0; iMusicObj != 3; iMusicObj++) {
        if (!Is3DMusicObjectOn(iMusicObj)) {
            ZSNDOBJ *pMusicObject = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(m_3DMusicObjects[iMusicObj]));
            if (pMusicObject) {
                pMusicObject->GetSoundObject()->Stop();
            }
        }
    }
}

