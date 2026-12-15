#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUND_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUND_H

class IInputSerializerStream;
class IOutputSerializerStream;
class IStructEventCall;
class ISerializerStream;
struct SWaveHeader;
struct ZPacked;

#include "openblood/engine_types.h"
#include "engine/zstdlib/dllbase.h"
#include "engine/zstdlib/zmessage.h"
#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "audiolib/audiotypes/audiotype_sound.h"
#include "audiolib/audiotypes/audiotype_wave.h"
#include "audiolib/audiotypes/audiotype_group.h"
#include "audiolib/audiotypes/audiotype_seq.h"
#include "audiolib/audiotypes/audiotype_set.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/packeddata.h"
#include "engine/audio/soundengine/locationcontroller.h"
#include "engine/system/sysinterface.h"
extern ZSysInterface *g_pSysInterface;
#include "common/basic/zfunctor.h"
#include "openblood/crt.h"

class ZGEOM;
class ZROOM;
class ZGROUP;
struct LINKSORTREFTAB;
class ZMemStream;
class zstring;
struct ZSynth;
struct SAudioEvent;
struct SAudioEventNoiseLevel;
typedef int BOOL;

namespace SoundObject { class ZControllers; }

typedef ZAudioTypeBase::ZPackedBase ZPackedBase;

// Packed records for the two audio types this unit resolves by index. Both are
// only named through pointers here, so the full record layouts stay with the
// headers that own them.
typedef ZAudioType<ZAudioTypes::Sound>::ZPacked SSound;
typedef ZAudioType<ZAudioTypes::Wave>::ZPacked SWave;

// The sound object's group record, complete so its calculated volume and pitch
// can be read; the reference names it by the same packed type.
typedef ZAudioType<ZAudioTypes::Group>::ZPacked SSoundGroup;

// Object reference and resource index handed to the sound DLL when a play
// request actually starts.
struct SSourceStarted {
    uint32 lResourceIdentifier; // 0x0
    uint32 rObject;             // 0x4
};

typedef char check_ssourcestarted_size[(sizeof(SSourceStarted) == 0x8) ? 1 : -1];

enum ESoundObject_State {
    STATE_PLAYING = 1,
    STATE_SUSPENDED = 2,
    STATE_IDLE = 3,
    STATE_STOPPED = 4,
    STATE_STARTPLAY = 5,
    STATE_REMOVE = 6,
    STATE_DISABLED = 7,
    STATE_LOOPING = 8,
    STATE_RESUME = 9,
    STATE_PENDING = 10,
    STATE_DEPRICATED = 11,
    STATE_DELETEME = 12
};

enum ESoundConFlags {
    SOUNDCON_Bit0 = 0x1,
    SOUNDCON_AutoDelete = 0x2,
    SOUNDCON_Bit2 = 0x4,
    SOUNDCON_Looping = 0x8,
    SOUNDCON_DistanceDelay = 0x10,
    SOUNDCON_Bit5 = 0x20,
    SOUNDCON_Paused = 0x40,
    SOUNDCON_RestartOnLoad = 0x80,
    SOUNDCON_ResumeOnLoad = 0x100,
    SOUNDCON_ListenerRelative = 0x200,
    SOUNDCON_Slave = 0x400,
    SOUNDCON_Sequence = 0x800,
    SOUNDCON_ActivateSoundEvents = 0x2000,
    SOUNDCON_Active = 0x4000,
    SOUNDCON_InSourceList = 0x8000,
    SOUNDCON_PendingRemove = 0x10000,
    SOUNDCON_EventTriggered = 0x20000,
    SOUNDCON_Bit18 = 0x40000,
    SOUNDCON_FadingIn = 0x80000,
    SOUNDCON_FadingOut = 0x100000,
    SOUNDCON_Lowpass = 0x200000,
    SOUNDCON_CountedLoops = 0x400000,
    SOUNDCON_Bit23 = 0x800000,
    SOUNDCON_Bit24 = 0x1000000,
    SOUNDCON_EventsSuspended = 0x2000000,
    SOUNDCON_Reversed = 0x4000000,
    SOUNDCON_IgnoreOcclusion = 0x8000000,
    SOUNDCON_Bit28 = 0x10000000,
    SOUNDCON_NotifyStarted = 0x20000000,
    SOUNDCON_Bit31 = 0x80000000
};

enum {
    SOUNDCON_AutoDeleteShift = 1,
    SOUNDCON_LoopingShift = 3,
    SOUNDCON_DistanceDelayShift = 4,
    SOUNDCON_CountedLoopsShift = 22
};

enum {
    WAVE_HEADER_UNSET = 0xCDCDCDCC,
    WAVE_HEADER_UNSET_ALT = 0xCDCDCDCD
};

class ZSoundObject {
public:
    enum EPackedType {
        eCurrent = 0,
        eOriginal = 1
    };

    ZSoundObject();
    ~ZSoundObject();
    // Sound objects live inside their manager's array; the placement form
    // only hands back the storage the caller already owns.
    static void *operator new(size_t, void *pMemory) { return pMemory; }
    void Destructor();
    void Initalize();
    void Finalize();
    void Exchange(ISerializerStream &stream);
    void PlayFrom(SSound &_sound);
    void UpdateExistingSound();
    void CopyControllersFrom(ZPackedBase &_playable, bool _deleteExisting);
    bool Start();
    bool Stop();
    void Stopped();
    void SetSoundIdx(int32 _index);
    void ChangeSoundIndex(int32 _index);
    void UpdateWorldTrans();
    ZROOM *GetCurrentRoom();
    bool IsStreamed() const;
    const SWave *GetWave() const;
    TIMETYPE GetCreateTime() const { return m_fCreateTime; }
    void SetCreateTime(TIMETYPE tCreateTime) { m_fCreateTime = tCreateTime; }
    void Update();
    void UpdateFade();
    void SetOrigSoundIdx(int32 lIdx);
    const SSound *GetPackedSound(EPackedType _type) const;
    void RemoveAllNotifyTargets();
    const ZPackedBase *GetPacked(EPackedType _type) const;
    void AddCanPlayIn(REF rGeom);
    void AddDontPlayIn(REF rGeom);
    void AddNotifyTarget(REF rGeom);
    void AddSlave(SREF rSlave);
    void AddNotifyStarted(REF rGeom);
    void NotifyStarted();
    void RemoveSlaves();
    static void operator delete(void *pMemory);

    bool SetFadeIn(float _fInterval, float _fWait, float _destination);
    bool SetFadeOut(float _fInterval, float _fWait, float _destination);
    bool SetFadeTo(float _fInterval, float _fWait, float _destination);
    void SetCone(float fInnerDeg, float fOuterDeg) {
        m_fInnerConeAngle = fInnerDeg;
        m_fOuterConeAngle = fOuterDeg;
    }
    void SetOuterConeVolume(int8 iVolume) { m_OuterConeVolume = iVolume; }
    int8 GetOuterConeVolume() const { return m_OuterConeVolume; }
    float GetOuterConeAngle() const { return m_fOuterConeAngle; }
    float GetInnerConeAngle() const { return m_fInnerConeAngle; }
    void SetPriority(uint32 iPriority) { m_dwPriority = iPriority; }
    void SetVolume(int8 iVolume) {
        if (iVolume > 100)
            iVolume = 100;
        else if (iVolume < 0)
            iVolume = 0;
        m_iVolume = iVolume;
    }
    void SetCutOffFrequency(float fFrequency) { m_fLPCutOffFreq = fFrequency; }
    void SetVolumeAttenuation(float fAttenuation, uint8 lIndex) {
        if (fAttenuation > 1.0f) {
            fAttenuation = 1.0f;
        } else if (fAttenuation < 0.0f) {
            fAttenuation = 0.0f;
        }
        m_fVolumeAttenuation[lIndex] = fAttenuation;
    }
    float GetVolumeAttenuation(uint8 lIndex) const { return m_fVolumeAttenuation[lIndex]; }
    float GetDefaultVolume() const {
        float fDefault = m_iVolume;
        return fDefault;
    }
    float GetCombinedAttenuation() const { return m_fVolumeAttenuation[0] * m_fVolumeAttenuation[1]; }
    float GetGroupAttenuation() const {
        float fVolumeAttenuation = GetCombinedAttenuation();
        if (m_pGroup)
            return fVolumeAttenuation * m_pGroup->GetVolume();
        return fVolumeAttenuation;
    }
    float GetConeVolume() const {
        float fConeVolume = GetDefaultVolume() * GetGroupAttenuation();
        if (fConeVolume > 100.0f)
            fConeVolume = 100.0f;
        else if (fConeVolume < 0.0f)
            fConeVolume = 0.0f;
        return fConeVolume;
    }
    float GetCurrentVolume() const { return GetConeVolume() * m_fVolumeDistance; }
    float GetWaveLength() const {
        const SWave *pWave = GetWave();
        if (pWave) {
            return pWave->m_fDuration;
        }
        return 0.0f;
    }
    void ChangeCon(uint32 lSetBits, uint32 lClearBits) { SoundCon = (SoundCon | lSetBits) & ~lClearBits; }
    SoundObject::ZControllers &GetControllers() { return *m_pControllers; }
    V3 &GetLocalPos() { return m_vLocalPos; }
    V3 &GetPosition() { return m_vPosition; }
    V3 &GetOrientation() { return m_vOrientation; }
    V1 GetMinDist() const { return m_fMinDist; }
    V1 GetMaxDistSquared() const { return m_fMaxDist * m_fMaxDist; }
    V3 &GetLocalPosition() { return m_vLocalPos; }
    void SetDelay(float fDelay) { m_fDelay = fDelay; }
    void SetLatency(float fLatency) { m_fLatency = fLatency; }
    float GetLatency() const { return m_fLatency; }
    float GetTimePlayed() const { return g_pSysInterface->RealTime() - GetCreateTime() - GetLatency(); }
    float GetCurrentPlayPosition() { return GetTimePlayed() + m_fStartOffset; }
    float GetDelay() const { return m_fDelay; }
    float GetTimeLeft() const { return m_fTimeLeft; }
    char *GetPoseData() const { return m_pPoseData; }
    void SetTimeLeft(float fTimeLeft) { m_fTimeLeft = fTimeLeft; }
    void SetStartOffset(float fStartOffset) { m_fStartOffset = fStartOffset; }
    bool IsPlaying() const { return !(SoundCon & SOUNDCON_Paused) && m_eState == STATE_PLAYING; }
    void SetSourceType(ZAudioTypes::EType lType) { m_eSourceType = lType; }
    void SetLoops(uint8 lLoops) {
        if (lLoops > 1) {
            ChangeCon(SOUNDCON_CountedLoops, 0);
        }
        m_lLoops = lLoops;
    }
    void SetLooping(bool bLoop) {
        if (bLoop) {
            SetLoops(1);
            ChangeCon(SOUNDCON_Looping, 0);
        }
    }
    void EnableLowpass(bool bEnable) {
        if (bEnable) {
            ChangeCon(SOUNDCON_Lowpass, 0);
        } else {
            ChangeCon(0, SOUNDCON_Lowpass);
        }
    }
    void SetLowpassCross(float fPct) {
        if (fPct < 0.0f) {
            fPct = 0.0f;
        } else if (fPct > 1.0f) {
            fPct = 1.0f;
        }
        int32 lPct = static_cast<int32>(fPct * 127.0f);
        m_lLowpassPct = lPct;
    }

    void SetDistanceFromVolume(const SSound &_sound) {
        float fMinDist = _sound.GetMinDistance();
        if (m_iVolume == 0) {
            m_fMinDist = 1.0f;
            m_fMaxDist = 2.0f;
        } else {
            m_fMinDist = fMinDist * 100.0f;
            m_fMaxDist = m_iVolume * 5.1200652f;
            m_fMaxDist *= m_fMinDist;
        }
    }

    void SetDistanceFromVolume(float fMinDist) {
        if (m_iVolume == 0) {
            m_fMinDist = 1.0f;
            m_fMaxDist = 2.0f;
        } else {
            m_fMinDist = fMinDist * 100.0f;
            m_fMaxDist = m_iVolume * 5.1200652f;
            m_fMaxDist *= m_fMinDist;
        }
        m_iMaxDistModel = 10;
    }

    ZAudioTypes::EType GetSourceType() const { return m_eSourceType; }
    SSoundGroup *GetGroup() const { return m_pGroup; }
    void SetGroup(SSoundGroup *_pGroup) {
        if (_pGroup == m_pGroup) {
            return;
        }
        if (m_pGroup && (SoundCon & SOUNDCON_Active)) {
            m_pGroup->UnregisterSound(*this);
        }
        if (_pGroup && GetState() == STATE_PLAYING) {
            _pGroup->RegisterSound(*this);
        }
        m_pGroup = _pGroup;
    }
    int32 GetPitch() const { return m_lPitch; }
    float GetMinDistanceFactor() const { return m_fMinDistFactor; }
    float GetMinDistance() const { return m_fMinDist * GetMinDistanceFactor(); }
    void SetPitch(int32 lPitch) { m_lPitch = lPitch; }
    void SetDeltaPitch(int32 lDeltaPitch) { m_lDeltaPitch = lDeltaPitch; }
    ESoundObject_State GetState() const {
        ESoundObject_State lState = m_eState;
        return lState;
    }
    void SetState(ESoundObject_State lState) { m_eState = lState; }
    int8 GetBufferId() const { return m_lBufferId; }
    void SetBufferId(int8 lBufferId) { m_lBufferId = lBufferId; }
    int32 GetPathIndex() const {
        if (m_lNumPathes > 0)
            return m_PathIndices[0];
        return -1;
    }
    void ResetPathes() { m_lNumPathes = 0; }
    void AddPath(int32 lPathIdx) {
        m_PathIndices[m_lNumPathes] = lPathIdx;
        m_lNumPathes++;
    }
    uint32 TestCon(uint32 lTestBits) const { return SoundCon & lTestBits; }
    bool IsFadingIn() const { return TestCon(SOUNDCON_FadingIn); }
    bool IsFadingOut() const { return TestCon(SOUNDCON_FadingOut); }
    bool IsFading() const {
        bool bFading = false;
        if (IsFadingIn() || IsFadingOut())
            bFading = true;
        return bFading;
    }
    bool IsFadeStarted(float fNow) const { return m_fFade_StartTime < fNow; }
    int32 TestConFlag(uint32 lBit) const {
        uint8 lFlag = (static_cast<int32>(SoundCon) >> lBit) & 1;
        return lFlag;
    }
    uint8 GetLoops() const { return m_lLoops; }
    bool IsLooping() const {
        uint8 lFlag = (static_cast<int32>(SoundCon) >> SOUNDCON_LoopingShift) & 1;
        return lFlag;
    }
    bool IsLoopingLimited() const {
        uint8 lFlag = (static_cast<int32>(SoundCon) >> SOUNDCON_CountedLoopsShift) & 1;
        return lFlag;
    }
    bool HasAutoDelete() const {
        uint8 lFlag = (static_cast<int32>(SoundCon) >> SOUNDCON_AutoDeleteShift) & 1;
        return lFlag;
    }

    Hooks m_Hooks; // 0x00
    SoundObject::ZControllers *m_pControllers; // 0x24
    V1 m_vBFormat[4]; // 0x28
    V3 m_vLocalPos; // 0x38
    V3 m_vLocalOrient; // 0x44
    V3 m_vPosition; // 0x50
    V3 m_vOrientation; // 0x5c
    char *m_pPoseData; // 0x68
    SSoundGroup *m_pGroup; // 0x6c
    REF m_rGeomRef; // 0x70
    REF m_rParent; // 0x74
    SREF m_rMaster; // 0x78
    SREF m_lKey; // 0x7c
    uint8 m_lActiveSlaves; // 0x80
    unsigned char unknown_081[0x3];
    uint32 SoundCon; // 0x84
    uint32 m_lChainIdxCanPlayIn; // 0x88
    uint32 m_lChainIdxDontPlayIn; // 0x8c
    uint32 m_lChainIdxNotifyTab; // 0x90
    uint32 m_lChainIdxNotifyStarted; // 0x94
    uint32 m_lChainIdxSlaves; // 0x98
    int32 m_lDeltaPitch; // 0x9c
    int32 m_lPitch; // 0xa0
    int32 m_lPan; // 0xa4
    int32 m_rSound; // 0xa8
    int32 m_lOrigSound; // 0xac
    V1 m_fInnerConeAngle; // 0xb0
    V1 m_fOuterConeAngle; // 0xb4
    V1 m_fLPCutOffFreq; // 0xb8
    V1 m_fMinDist; // 0xbc
    V1 m_fMinDistFactor; // 0xc0
    V1 m_fMaxDist; // 0xc4
    float m_fFade_StartTime; // 0xc8
    float m_fFade_Interval; // 0xcc
    float m_fFade_Destination; // 0xd0
    TIMETYPE m_fCreateTime; // 0xd4
    float m_fTimeLeft; // 0xd8
    float m_fLatency; // 0xdc
    float m_fDelay; // 0xe0
    float m_fStartOffset; // 0xe4
    V1 m_fVolumeAttenuation[2]; // 0xe8
    float m_fVolumeDistance; // 0xf0
    uint8 m_lCurrentSeqIndex; // 0xf4
    unsigned char unknown_0f5[0x3];
    int32 m_PathIndices[8]; // 0xf8
    float m_fPrio; // 0x118
    uint32 m_lChainIdxGroup; // 0x11c
    ZAudioTypes::EType m_eSourceType; // 0x120
    ESoundObject_State m_eState; // 0x124
    uint8 m_dwPriority; // 0x128
    uint8 m_iMaxDistModel; // 0x129
    int8 m_OuterConeVolume; // 0x12a
    uint8 m_lLoops; // 0x12b
    int8 m_iVolume; // 0x12c
    int8 m_lNumPathes; // 0x12d
    int8 m_lBufferId; // 0x12e
    int8 m_lLowpassPct; // 0x12f
};
typedef char check_zsoundobject_size[(sizeof(void *) != 4 || (sizeof(ZSoundObject) == 0x130)) ? 1 : -1];

enum EListenerMode {
    LM_NORMAL = 0
};

enum { AUDIO_LISTENER_COUNT = 4 };

struct SListener {
    bool bActive;
    EListenerMode eMode;
    REF rPosObj;
    REF rDirObj;
};

// Sound data info block of a packed sound file. The block sits at the offset
// the first word of the packed data names.
// Type of the last command in a filled frame buffer; the synthesizer stops
// parsing the buffer when it reaches it.
enum {
    SYNTH_CMD_END_MARKER = 0x10000,
    SYNTH_CMD_PUSH_SCENE = 0x80,
    SYNTH_CMD_POP_SCENE = 0x81,
    SYNTH_CMD_MUTE_ALL_WAVES = 0x200,
    SYNTH_CMD_LOAD = 0x100,
    SYNTH_CMD_LOAD_WAVE = 0x101,
    SYNTH_CMD_LOAD_STREAM_WAVE = 0x102,
    SYNTH_CMD_REMOVE_SOUND = 0x04,
    SYNTH_CMD_OBSOLETE_CHAINS = 0x32,
    SYNTH_CMD_LP_FADE = 0x45,
    SYNTH_CMD_FMV_VOLUME = 0x46,
    SYNTH_CMD_PAUSE_SOUND = 0x50,
    SYNTH_CMD_START_MEM_STREAM = 0x300,
    SYNTH_CMD_STOP_MEM_STREAM = 0x301,
    SYNTH_CMD_GROUP_START = 0x0a,
    SYNTH_CMD_GROUP_END = 0x0b,
    SYNTH_CMD_MEMSTREAM_CURSOR = 0x304,
    SYNTH_CMD_SOURCE_STARTED = 0x1001,
    SYNTH_CMD_SOURCE_PREEMPTED = 0x1002,
    SYNTH_CMD_SOURCE_UPDATED = 0x1003,
    SYNTH_CMD_SOURCE_BUFFER_ID = 0x1004,
    SYNTH_CMD_SOURCE_METADATA_READY = 0x1008,
    SYNTH_CMD_SOURCE_OBSOLETE = 0x1009,
    SYNTH_CMD_DVD_ERROR = 0x1100
};

enum {
    SYNTH_CMD_FRAME_SIZE = 0x4000,
    SYNTH_REPLY_COMMAND_SIZE = 0x1000,
    SYNTH_METADATA_BUFFER_SIZE = 0x1000,
    SYNTH_METADATA_BUFFER_COUNT = 8
};

struct SSynthReplyBuffer {
    char commands[SYNTH_REPLY_COMMAND_SIZE];
    char metadata[SYNTH_METADATA_BUFFER_COUNT][SYNTH_METADATA_BUFFER_SIZE];
};

typedef char SynthReplyBufferSize[(sizeof(SSynthReplyBuffer) == 0x9000) ? 1 : -1];

// Header shared by every synthesizer command in the frame command buffer.
struct SSynthCmdBase {
    uint32 m_lType; // 0x00
    uint32 m_lSize; // 0x04
};

// Wave header block the sound DLL copies into the frame command buffer.
struct SSynthLoad : SSynthCmdBase {
    int32 m_lFileSize; // 0x08
    char m_szFilename[128]; // 0x0c
};

struct SCmdLPFade : SSynthCmdBase {
    uint32 m_lGeomRef; // 0x08
    int32 m_lFadePct; // 0x0c
};

struct SCmdRemoveSound : SSynthCmdBase {
    uint32 m_lGeomRef; // 0x08
    uint32 m_lFadeOutInterval; // 0x0c
    int32 m_lBufferId; // 0x10
};

struct SCmdFmvVolume : SSynthCmdBase {
    int32 m_lVolume; // 0x08
};

struct SCmdRemoveChains : SSynthCmdBase {
    int32 m_lNumChains; // 0x08
};

struct SCmdPauseSound : SSynthCmdBase {
    uint32 m_lSndRef; // 0x08
};

// Commands that name one source object and nothing else.
struct SCmdSourceRef : SSynthCmdBase {
    uint32 m_lGeomRef; // 0x08
};

struct SCmdSourceBufferId : SCmdSourceRef {
    int8 m_lBufferId; // 0x0c
};

struct SCmdSourceMetadata : SCmdSourceRef {
    uint32 m_lBufferIndex; // 0x0c
};

// Playback position the synthesizer reports for the streamed ring buffer.
struct SCmdMemStreamCursor : SSynthCmdBase {
    int32 m_lCursor;      // 0x08
    int32 m_lBytesPlayed; // 0x0c
};

struct SGroupStart : SSynthCmdBase {
    int32 m_lGroupEntries; // 0x08
};

typedef char check_ssynthload_size[(sizeof(SSynthLoad) == 0x8c) ? 1 : -1];

enum { SYNTH_VOLUME_FULL_SCALE = 0x3fff };

struct SStartSoundBase : SSynthCmdBase {
    int32 m_lLowpassEnabled; // 0x08
    int32 m_lFlags;          // 0x0c
    int32 m_lPause;          // 0x10
    int32 m_lPathIdx;        // 0x14
    uint32 m_lPrio;          // 0x18
    int32 m_bLooping;        // 0x1c
    uint32 m_lSndRef;        // 0x20
    uint32 m_lHeaderOffset;  // 0x24
    uint32 m_lBufferType;    // 0x28
    int32 m_lPitch;          // 0x2c
    int32 m_lBufferId;       // 0x30
    uint32 m_lStartOffset;   // 0x34
    int32 m_lVolume;         // 0x38
    int32 m_lVolumeL;        // 0x3c
    int32 m_lVolumeR;        // 0x40
    int32 m_lVolumeS;        // 0x44
    int32 m_lVolumeLS;       // 0x48
    int32 m_lVolumeRS;       // 0x4c
    int32 m_lAngleH;         // 0x50
};

struct ZControllerCollection {
    int32 m_iCount;
    endian_uint32 m_iOffset;
};

typedef char check_controller_collection_size[(sizeof(ZControllerCollection) == 0x8) ? 1 : -1];

struct ZControllerCollections {
    ZControllerCollection m_Collections[ZAudioControllerTypes::LastEntry];
};

struct SSoundDataInfo {
    endian_uint32 m_lMappingMatrix;
    endian_uint32 m_StreamFilenameOffset;
    endian_uint32 m_DefaultGroup;
    int32 m_TypeCount[ZAudioTypes::LastEntry];
    endian_uint32 m_TypeOffset[ZAudioTypes::LastEntry];
    ZControllerCollections m_Controllers;
};

typedef char check_sound_data_info_size[(sizeof(SSoundDataInfo) == 0x1dc) ? 1 : -1];

// A packed sound file starts with a section table; its first word holds the
// offset of the sound data info block relative to the file start.
struct ZPackedSoundFile {
    uint32 m_lSoundDataInfoOffset; // 0x00
};

#include "engine/audio/soundengine/soundobjectmanager.h"

class ZSoundGraph;
class ZMusicControllerBase;
class CEVENTCONTROLLER;

class SExit;
struct SSourceStarted;
struct SStartSoundBase;

// Payload of the sound-stopped notification the DLL sends to its clients.
struct SSndMsg {
    uint32 rObject;
    uint32 rSound;
    bool bPreempted;
};

class ZSoundDllBase : public ZDllBase, public ZSerializable {
public:
    enum EMode {
        CAMERA_POS_CAMERA_ORIENTATION = 0,
        PLAYER_POS_CAMERA_ORIENTATION = 1,
        PLAYER_POS_PLAYER_ORIENTATION = 2,
        CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME = 3
    };

    virtual ~ZSoundDllBase() {}
    virtual void Initialize() = 0;
    virtual void Init2();
    virtual ZSoundObject *AllocateObject() = 0;
    virtual bool AddNewPlayBuffer(ZSoundObject *) = 0;
    virtual bool AddNewPlayBuffer(SREF) = 0;
    virtual void RemovePlayBuffer(SREF) = 0;
    virtual void CalcPriority(ZSoundObject *) = 0;
    virtual ZPackedBase *GetPackedObject(int32) = 0;
    virtual uint32 GetMapping(uint32, uint32) = 0;
    virtual void AdjustExit(ZROOM *, int32, float) = 0;
    virtual SExit *GetExit(uint32) = 0;
    virtual void RegisterAudioEvents(SAudioEvent *, SAudioEventNoiseLevel *) = 0;
    virtual void SetMaxGraphReflections(uint8) = 0;
    virtual void ActorRegister(ZGEOM *) = 0;
    virtual void ActorRemove(ZGEOM *) = 0;
    virtual void InstallSoundGraph(char *, int32) = 0;
    virtual void InitializeSoundGraph() = 0;
    virtual void InstallWavesWait() = 0;
    virtual bool InstallWaves(int32, const char *) = 0;
    virtual bool InstallSounds(char *, uint32) = 0;
    virtual bool InstallStreamWaves(int32, const char *) = 0;
    virtual bool InstallWaveHeaders(int32, const char *) = 0;
    virtual void InitFrame() = 0;
    virtual bool RenderFrame() = 0;
    virtual void DispatchSoundEvents() = 0;
    virtual char *TEMPCALCSOUNDGRAPH(uint32 *) = 0;
    virtual ZSoundGraph *GetGraph() = 0;
    virtual void SetDefaultEnv(REF rRoom);
    virtual void SetTemporaryEnv(REF rEnv);
    virtual void MuteAllWaves(float) = 0;
    virtual bool AddEvent(ZGROUP *, float *, int32, REF, REF, REF) = 0;
    virtual void SetPlayerListener(ZGEOM &rGeom);
    virtual ZGEOM *GetPlayerListener() = 0;
    virtual void SetCameraListener(ZGEOM &rGeom);
    virtual void SetDefaultCameraListener();
    virtual ZGEOM *GetCameraListener() = 0;
    virtual EMode GetListenerMode() = 0;
    virtual bool IsListenerFreeCam(ZGEOM *) = 0;
    virtual void SetMusicController(ZMusicControllerBase *pController);
    virtual ZMusicControllerBase *GetMusicController() = 0;
    virtual void InitSoundPack() = 0;
    virtual void InitSoundPackPS2() = 0;
    virtual void InitSoundPackXBox() = 0;
    virtual void InitSoundPackGC() = 0;
    virtual void InitSoundPackXenon() = 0;
    virtual bool IsPlayingMono(uint32) = 0;
    virtual void EnableMultiListeners(bool) = 0;
    virtual bool ListenerEnable(int32, REF, REF) = 0;
    virtual bool ListenerDisable(int32) = 0;
    virtual void SetFmvVolume(int32) = 0;
    virtual void SetMasterVolume(int32) = 0;
    virtual float GetPitchChange(int32) = 0;
    virtual void DeleteSnd(SREF) = 0;
    virtual void DeleteSoundPtr(ZSoundObject *) = 0;
    virtual ZSoundObject *AddSound(int32, ZGEOM *, float *, float *) = 0;
    virtual SREF AddSound3d(ZGEOM *, int32, float *, float *) = 0;
    virtual SREF AddSound2d(int32) = 0;
    virtual ZSoundObject *SRefToPtr(SREF) = 0;
    virtual SREF SPtrToRef(ZSoundObject *) = 0;
    virtual uint32 AddToRefChain(uint32, REF) = 0;
    virtual void FreeRefChain(uint32) = 0;
    virtual void NotifyStopped(uint32, SSndMsg *) = 0;
    virtual void NotifyStarted(uint32, SSourceStarted *) = 0;
    virtual void DeleteRefChain(uint32) = 0;
    virtual void GetRefChainObjects(uint32, REFTAB32 *) = 0;
    virtual void Pause(bool, bool) = 0;
    virtual bool IsPaused() const = 0;
    virtual void EnableDiscWarning(bool) = 0;
    virtual bool MemStreamCreate(char *) = 0;
    virtual void MemStreamDestroy() = 0;
    virtual int32 MemStreamPushData(char *, int32) = 0;
    virtual int32 MemStreamBufferSize() = 0;
    virtual ZROOM *GetListenerRoom() = 0;

    ZSoundDllBase() : m_bClosing(false), m_pPlayer(0) {}

    // The DLL raises this while it shuts down, so clients stop touching it.
    bool IsClosing() const { return m_bClosing; }

protected:
    bool m_bClosing;                             // 0x10
    ZGEOM *m_pPlayer;                            // 0x14
};

typedef char check_zsounddllbase_size[(sizeof(void *) != 4 || (sizeof(ZSoundDllBase) == 0x18)) ? 1 : -1];
typedef char check_zsounddllbase_align[(sizeof(void *) != 4 || (__alignof__(ZSoundDllBase) == 4)) ? 1 : -1];

// Current listener placement mode. The original .data image initialises it to
// CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME; the recovered variable keeps its
// int storage and is exposed through the typed EMode accessor.
extern int g_iListenerMode;

class IAudioInterface;

class ZDllSound : public ZSoundDllBase {
public:
    friend class IAudioInterface;
    friend class ZSoundObjectManager;
    friend class ZSoundObject;

    void ShowBuildId();
    ZDllSound();
    virtual ~ZDllSound();
    virtual void Init();
    virtual void End();
    virtual void PushScene(const char *pszName);
    virtual void PopScene();
    virtual void AllocSequenceStart();
    virtual void AllocSequenceEnd();
    virtual void InsertStart();
    virtual void InsertEnd();
    virtual void CrashFree();
    virtual void PrintStatus();
    virtual void Initialize();
    virtual void Init2();
    virtual ZSoundObject *AllocateObject();
    virtual bool AddNewPlayBuffer(ZSoundObject *pSndObj);
    virtual bool AddNewPlayBuffer(SREF rSndObj);
    virtual void RemovePlayBuffer(SREF rSource);
    virtual void CalcPriority(ZSoundObject *pSndObj);
    virtual ZPackedBase *GetPackedObject(int32 lPackedOffset);
    ZPackedBase *GetPlayableSound(int32 iSoundIndex, ZSoundObject *pPossibleSound);
    // Resolves a packed record by its table index and presents it as the
    // caller's audio type; the record itself is still the sound DLL's.
    template <class T>
    T *GetPackedObjectAs(uint32 _packedIndex);
    virtual uint32 GetMapping(uint32 lResourceIdx1, uint32 lResourceIdx2);
    virtual void AdjustExit(ZROOM *pRoom, int32 lExitIndex, float fOpenness);
    virtual SExit *GetExit(uint32 iId);
    virtual void RegisterAudioEvents(SAudioEvent *pEventArray, SAudioEventNoiseLevel *pNoiseLevelArray);
    virtual void SetMaxGraphReflections(uint8 lReflections);
    virtual void ActorRegister(ZGEOM *);
    virtual void ActorRemove(ZGEOM *);
    virtual void InstallSoundGraph(char *pGraphData, int32 lGraphDataSize);
    virtual void InitializeSoundGraph();
    virtual void InstallWavesWait();
    virtual bool InstallWaves(int32 lSize, const char *pszFilename);
    virtual bool InstallSounds(char *pSoundData, uint32 iSize);
    virtual bool InstallStreamWaves(int32 lSize, const char *pszFilename);
    virtual bool InstallWaveHeaders(int32 lSize, const char *pszFilename);
    virtual void InitFrame();
    virtual bool RenderFrame();
    virtual void DispatchSoundEvents();
    virtual char *TEMPCALCSOUNDGRAPH(uint32 *lSoundGraphDataSize);
    virtual ZSoundGraph *GetGraph();
    virtual void SetDefaultEnv(REF rRoom);
    virtual void SetTemporaryEnv(REF rEnv);
    virtual void MuteAllWaves(float fFadeTime);
    virtual bool AddEvent(ZGROUP *pRoom, float *Pos, int32 dwEvent, REF rSound, REF rSender, REF rSender2);
    virtual void SetPlayerListener(ZGEOM &_geom);
    virtual ZGEOM *GetPlayerListener();
    virtual void SetCameraListener(ZGEOM &_geom);
    virtual void SetDefaultCameraListener();
    virtual ZGEOM *GetCameraListener();
    virtual EMode GetListenerMode();
    virtual bool IsListenerFreeCam(ZGEOM *pListener);
    virtual void SetMusicController(ZMusicControllerBase *pMusicController);
    virtual ZMusicControllerBase *GetMusicController();
    virtual void InitSoundPack();
    virtual void InitSoundPackPS2();
    virtual void InitSoundPackXBox();
    virtual void InitSoundPackGC();
    virtual void InitSoundPackXenon();
    virtual bool IsPlayingMono(uint32 lIdx);
    virtual void EnableMultiListeners(bool bOnOff);
    virtual bool ListenerEnable(int32 lListener, REF rDir, REF rPos);
    virtual bool ListenerDisable(int32 lListener);
    virtual void SetFmvVolume(int32 lVolume);
    virtual void SetMasterVolume(int32 lVolume);
    virtual float GetPitchChange(int32 lPitch);
    virtual void DeleteSnd(SREF lKey);
    virtual void DeleteSoundPtr(ZSoundObject *pObj);
    virtual ZSoundObject *AddSound(int32 _soundIndex, ZGEOM *_pParent, float *_mOrientation, float *_vPosition);
    virtual SREF AddSound3d(ZGEOM *pParent, int32 lSoundIdx, float *_mOrientation, float *_vPosition);
    virtual SREF AddSound2d(int32 lSoundIdx);
    virtual ZSoundObject *SRefToPtr(SREF lKey);
    virtual SREF SPtrToRef(ZSoundObject *pObj);
    virtual uint32 AddToRefChain(uint32 lRefChainIdx, REF rValue);
    virtual void FreeRefChain(uint32 lRefChainIdx);
    virtual void NotifyStopped(uint32 lChainIdx, SSndMsg *pMsgDat);
    virtual void NotifyStarted(uint32 lChainIdx, SSourceStarted *pMsgDat);
    virtual void DeleteRefChain(uint32 lChainIdx);
    virtual void GetRefChainObjects(uint32 lChainIdx, REFTAB32 *pDestTab);
    virtual void Pause(bool bPause, bool bForce);
    virtual bool IsPaused() const;
    virtual void EnableDiscWarning(bool bEnable);
    virtual bool MemStreamCreate(char *pStreamSource);
    virtual void MemStreamDestroy();
    virtual int32 MemStreamPushData(char *pSource, int32 lLength);
    virtual int32 MemStreamBufferSize();
    virtual ZROOM *GetListenerRoom();
    void GetListenerLocation(V3 &_positionStorage, M33 &_rotationStorage);
    virtual void ResetSynth();
    virtual SWave *GetWave(ZAudioTypeBase::ZPackedBase *);
    virtual float GetWaveDuration(ZAudioType<ZAudioTypes::Wave>::ZPacked *);
    virtual float GetWaveDuration(int32 lIdx);
    virtual bool InstallSynthesizer() = 0;
    virtual void CalculateSoundGraph();
    virtual char *GetSoundGraph(uint32 *pSize);
    virtual char *GetRemapTable(uint32 *pSize);
    virtual void Reset();
    virtual void SetAllVolumes(float fVolume);
    virtual int32 IsDVDReady();
    virtual void SendDVDReadyRequest();
    virtual void SendDVDUnlockRequest();
    virtual bool RenderFrame(REFTAB32 &rtSources);
    void GroupSources(REFTAB32 &rtSources);
    virtual bool RenderFrameMulti(REFTAB32 &rtSources, LINKSORTREFTAB &rtAllPrioritized);
    virtual BOOL SetMasterPan(int32 pan);
    virtual void UpdateBufferVolumes();
    virtual int32 CalcVolume(float fDistance, float fMinDist, float fdBVolume);
    virtual float CalcDelayTime(float fDist);
    virtual ZGROUP *ParentRoom(ZGEOM *pGeom);
    virtual ZGROUP *GetCurrentRoom(ZGEOM *pListener);
    virtual int32 GetMemStreamPlayCursor();
    virtual void TransferMemStreamData(char *pSource, int32 lWriteCursor);
    virtual void InitAudioStream();
    virtual void StartAudioStream();
    virtual void StopAudioStream();
    virtual bool RunAudioStream();
    virtual bool SetEnvironment();
    virtual void StopBuffers();
    virtual int32 CalcVolume(float fVolume);
    virtual void SendSynthCmd(int32 lCommand);
    virtual bool SendCmdFrameBuffer();
    virtual void GetDeletedSounds(REFTAB32 &rtSources, REFTAB32 &rtDeletedSources);
    virtual void CalcPrioTab(REFTAB32 &rtAudiable, LINKSORTREFTAB &rtPrioritized);
    virtual void GetAudiable(REFTAB32 &rtSources, REFTAB32 &rtPreAudiable, REFTAB32 &rtAudiable, REFTAB32 &rtSuspended);
    virtual void BuildFrame(LINKSORTREFTAB &rtPrioritized, REFTAB32 &rtStoppedSources, REFTAB32 &rtDeletedSources);
    virtual void AddFilterChainCommands();
    virtual void AddSourceCommands(LINKSORTREFTAB &rtPrioritized);
    bool AddSequenceObjects(REFTAB32 &rtSlaves, SREF rSource);
    void AddSoundSequenceObjects();
    void AddSourceCommandGeneric(ZSoundObject *pSndObj, SStartSoundBase *pSS, SREF rSource, SWave *pWave);
    virtual void AddSourceCommand(ZSoundObject *pObject, SStartSoundBase *pStart) = 0;
    virtual void AddListenerCommands() = 0;
    virtual void FreeSynth() = 0;
    virtual char *GetSynthCmdArray();
    virtual void ProcessSynthCmdArray();
    virtual bool ProcessSynthCmd(const char *pCmd);
    virtual bool SynthModuleReady() = 0;
    virtual void ResetSynthReady();
    virtual void SignalSoundEngineReady();
    virtual bool FrameReady();
    virtual void SaveObject(IOutputSerializerStream &_stream);
    virtual void LoadObject(IInputSerializerStream &_stream);

    void *GetPackedDataFromIndex(uint32 lPackedOffset);
    ZPackedBase *GetPackedController(int32 lPackedOffset);
    uint32 GetPackedObjectTypeCount(ZAudioTypes::EType eType);
    ZPackedBase *GetPackedObjectTypeAt(ZAudioTypes::EType eType, int32 iIndex);
    char *GetMetaDataBuffer(uint32 lBufferIndex);
    void GetStreamFilename(zstring &_storage);
    bool TestGraph(uint32 lRoomId1, uint32 lRoomId2);
    bool CanPlayInRoom(ZSoundObject *pSource, ZGEOM *pRoom);
    char *GetCmdFrameBuffer();
    void InitListeners();
    ZGEOM *GetListener();
    float GetSndVolume(float *vCamPos, ZSoundObject *pSnd);
    bool EnvMorphEnabled() { return m_bEnvMorph; }
    ZRefAlloc *GetRefAlloc() { return &m_AllocRef; }

    // The movie player raises this flag while a decoded video frame is on
    // screen, so the sound engine knows sound and picture are in step.
    void SetMovieRunningAndFrameIsShown(bool bShown) { m_bMovieRunningAndFrameIsShown = bShown; }

    SSoundDataInfo *GetPackedInfo() {
        int8 *pData = m_PackedData.m_pData;
        const ZPackedSoundFile *pHeader = reinterpret_cast<const ZPackedSoundFile *>(pData);
        return reinterpret_cast<SSoundDataInfo *>(pData + pHeader->m_lSoundDataInfoOffset);
    }

    uint32 *GetMappingMatrix() {
        int8 *pData = m_PackedData.m_pData;
        if (!pData)
            return 0;
        SSoundDataInfo *pInfo = GetPackedInfo();
        if (!pInfo || !pInfo->m_lMappingMatrix)
            return 0;
        return reinterpret_cast<uint32 *>(pData + pInfo->m_lMappingMatrix);
    }

    uint32 GetPackedMaterialCount() {
        SSoundDataInfo *pInfo = GetPackedInfo();
        return pInfo->m_TypeCount[ZAudioTypes::SurfaceProperty] + pInfo->m_TypeCount[ZAudioTypes::ObjectProperty];
    }

    char *GetPackedAddress() { return reinterpret_cast<char *>(m_PackedData.m_pData); }

    // A packed wave whose header offset carries WAVE_FLAG_MONO is played back
    // as a single channel.
    bool IsMonoWave(SWave *pWave) {
        if (!pWave)
            return false;
        return (pWave->m_lHeaderOffset & WAVE_FLAG_MONO) != 0;
    }

protected:
    ZSoundObjectManager m_ObjectManager; // 0x18
    ZLocationController m_LocationController;    // 0x82c
    SListener m_Listeners[AUDIO_LISTENER_COUNT]; // 0x904
    ZRefAlloc m_AllocRef; // 0x944
    MYSTR m_sCurrentScene;                       // 0x4f8c
    int32 m_lNumListeners; // 0x500c
    bool m_bMultiListener; // 0x5010
    unsigned char unknown_5011[0x5014 - 0x5011];
    M33 m_mListener; // 0x5014
    V3 m_vListener; // 0x5038
    V3 m_vPrevListenerPos; // 0x5044
    ZGEOM *m_pListenerGeomPlayer;                // 0x5050
    ZGEOM *m_pListenerGeomCamera;                // 0x5054
    uint32 m_lFrameCount; // 0x5058
    ZMemStream *m_pMemStream; // 0x505c
    SAudioEvent *m_pEventArray; // 0x5060
    SAudioEventNoiseLevel *m_pNoiseLevelArray; // 0x5064
    int32 m_lCmdFrameSize; // 0x5068
    bool m_bStartMemStream; // 0x506c
    bool m_bMemStream; // 0x506d
    bool m_bStopMemStream; // 0x506e
    bool m_bMemStreamCursor; // 0x506f
    int32 m_lMemStreamDataAddr; // 0x5070
    int32 m_lMemStreamDataSize; // 0x5074
    bool m_bMemStreamFirst; // 0x5078
    unsigned char unknown_5079[0x3];
    int32 m_lMemStreamLastWritePos; // 0x507c
    int32 m_lMemStreamCursor; // 0x5080
    int32 m_lMemStreamBytesPlayed; // 0x5084
    int32 m_lFmvVolume; // 0x5088
    V3 m_vRealListenerPos; // 0x508c
    bool m_bEnableDiscWarning; // 0x5098
    bool m_bEnvMorph; // 0x5099
    bool m_bPaused;                              // 0x509a
    unsigned char unknown_509b[0x509c - 0x509b];
    TIMETYPE m_fPauseTime; // 0x509c
    bool m_bSynthInstalled; // 0x50a0
    unsigned char unknown_50a1[0x3];
    float m_fDispInfo; // 0x50a4
    int32 m_lUniqueIdCount; // 0x50a8
    char *m_pCmdFrameBuffer;                     // 0x50ac
    char *m_pCmdDat; // 0x50b0
    float m_fMasterVolume; // 0x50b4
    ZSynth *m_pSynth; // 0x50b8
    bool m_bMovieRunningAndFrameIsShown; // 0x50bc
    unsigned char unknown_50bd[0x3];
    REF m_rDefaultEnv; // 0x50c0
    REF m_rTempEnv; // 0x50c4
    CEVENTCONTROLLER *m_pEventController;        // 0x50c8

public:
    ZSoundGraph *m_pSoundGraph;                  // 0x50cc
    ZMusicControllerBase *m_pMusicController;    // 0x50d0
    static ZMessageResolver m_msgNotifyStopped;
    static ZMessageResolver m_msgNotifyStarted;
    static ZMessageResolver m_msgActivateSoundEvents;
    static ZMessageResolver m_msgNotifyMetaStreamReady;

protected:
    REFTAB32 m_rtRemovedSources;                 // 0x50d4
    REFTAB32 m_rtSources;                        // 0x5180
    Audio::ZPackedData m_PackedData; // 0x522c

public:
    bool m_bHasRunFirstFrame; // 0x90b8

protected:
    unsigned char unknown_90b9[0x90bc - 0x90b9];
};

template <class T>
T *ZDllSound::GetPackedObjectAs(uint32 _packedIndex) {
    return static_cast<T *>(GetPackedObject(_packedIndex));
}

typedef char check_zdllsound_size[(sizeof(void *) != 4 || (sizeof(ZDllSound) == 0x90bc)) ? 1 : -1];
typedef char check_zdllsound_align[(sizeof(void *) != 4 || (__alignof__(ZDllSound) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zdllsound_musiccontroller_offset[(((char *)&((ZDllSound *)0)->m_pMusicController - (char *)0) == 0x50d0)
        ? 1
        : -1];
#endif

class ZMemStream {
public:
    ZMemStream();
    virtual int32 ProcessHeader(char *pSourceData, int32 lDataLength);
    int32 PushData(char *pSource, int32 lLength);
    bool GetData(int32 lRequestedBytes, char **ppContiguous, int32 *pContiguousBytes, char **ppWrapped, int32 *pWrappedBytes);

    // The sound DLL preloads a platform stream with the caller's buffer.
    friend class ZDllSoundPS2;

    // Platform adapters size the ring and destination buffers themselves, so the
    // stream state is visible to derivatives.
protected:
    int32 m_lRingBufferSize; // 0x04
    int32 m_lDestBufferSize; // 0x08
    bool m_bGotHeader; // 0x0c
    int32 m_lBytesAvailable; // 0x10
    char *m_pBuffer; // 0x14
    bool m_bPreLoaded; // 0x18
    int32 m_lWriteOffset; // 0x1c
    int32 m_lReadOffset; // 0x20
    int32 m_lLoaded; // 0x24
};

// The sound DLL records the synthesizer command buffer bounds; the geometry
// and animation loaders validate their packed buffers against them.
extern uintptr lStartMetaData;
extern uintptr lEndMetaData;
#if !defined(OPENBLOOD_TARGET_PS2)
bool SoundAdvanceSpeechPose(uint32 soundRef, uint32 block, uint32 poses, char *buffer);
#endif

#endif
