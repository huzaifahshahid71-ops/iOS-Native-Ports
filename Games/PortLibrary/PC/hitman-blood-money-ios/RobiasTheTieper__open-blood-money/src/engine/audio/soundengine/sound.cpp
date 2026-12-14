#include "common/zstl/zstlalgo.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/hitman3/hm3audioevents.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundobject_controllers.h"
#include "engine/audio/soundengine/packeddata.h"
#include "engine/audio/soundengine/audioevents.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "common/zstl/vectorS"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/audio/soundengine/eventcontroller.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysfile.h"
#include "common/zstl/zstlstring.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sqrt.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

enum {
    WAVE_HEADER_FLAG = 0x1,
    SOURCE_COMMAND_LIMIT = 0x31
};

enum {
    ZREFALLOC_END = 0x80000000
};

uintptr lStartMetaData = 0;
bool g_DVDError = false;
int g_iListenerMode = 3;

uintptr lEndMetaData = 0;

template <>
void ISerializerStream::ExchangeArray<REFTAB32>(const char *name, REFTAB32 *data, const uint32 amount);

inline void Audio::ZPackedData::ZCheckSum::Clear() {
    std::fill(m_Chunks.begin(), m_Chunks.end(), Entry());
}

inline Audio::ZPackedData::ZCheckSum::ZCheckSum() {
    m_Chunks.resize(1000);
    Clear();
}

inline Audio::ZPackedData::ZPackedData() : m_pData(0), m_DataSize(0) {}

inline Audio::ZPackedData::ZPackedData(int8 *pData, uint32 dataSize) : m_pData(pData), m_DataSize(dataSize) {
    m_CheckSum = _RecalculateCheckSum();
}

inline void Audio::ZPackedData::Clear() {
    delete m_pData;
    m_pData = 0;
    m_DataSize = 0;
    std::fill(m_CheckSum.m_Chunks.begin(), m_CheckSum.m_Chunks.end(), ZCheckSum::Entry());
}

ZMessageResolver ZDllSound::m_msgNotifyStopped("MSG_SOUNDNOTIFYSTOPPED");
ZMessageResolver ZDllSound::m_msgNotifyStarted("MSG_SOUNDNOTIFYSTARTED");
ZMessageResolver ZDllSound::m_msgNotifyMetaStreamReady("MSG_SOUNDMETASTREAMREADY");
ZMessageResolver ZDllSound::m_msgActivateSoundEvents("ActivateSoundEvents");

// 0x0015b018: ZDllSound::ZDllSound (432 bytes)
ZDllSound::ZDllSound()
    : m_bMultiListener(false),
      m_pListenerGeomPlayer(0),
      m_pListenerGeomCamera(0),
      m_lFrameCount(0),
      m_pMemStream(0),
      m_pEventArray(0),
      m_pNoiseLevelArray(0),
      m_lCmdFrameSize(SYNTH_CMD_FRAME_SIZE),
      m_bStartMemStream(false),
      m_bStopMemStream(false),
      m_lMemStreamDataAddr(0),
      m_lMemStreamBytesPlayed(0),
      m_lFmvVolume(100),
      m_bEnableDiscWarning(true),
      m_bEnvMorph(true),
      m_bPaused(false),
      m_fPauseTime(0),
      m_bSynthInstalled(false),
      m_pCmdFrameBuffer(0),
      m_pCmdDat(0),
      m_fMasterVolume(1.0f),
      m_pSynth(0),
      m_rDefaultEnv(0),
      m_pEventController(0),
      m_pSoundGraph(0),
      m_pMusicController(0),
      m_bHasRunFirstFrame(false) {
    ShowBuildId();
    ZAudioType<ZAudioTypes::Set>::ZPacked::BuildBitTable();
}

// 0x0015b1c8: ZDllSound::~ZDllSound (216 bytes)
ZDllSound::~ZDllSound() {
    m_bClosing = true;
    m_ObjectManager.Destroy();
    delete m_pSoundGraph;
    delete m_pEventController;
}

// 0x0015b454: ZDllSound::GetMetaDataBuffer (80 bytes)
char *ZDllSound::GetMetaDataBuffer(uint32 lBufferIndex) {
    if (lBufferIndex >= SYNTH_METADATA_BUFFER_COUNT)
        return 0;
    if (static_cast<int32>(lBufferIndex) < 0)
        return 0;
    return reinterpret_cast<SSynthReplyBuffer *>(GetSynthCmdArray())->metadata[lBufferIndex];
}

// 0x0015b4a4: ZDllSound::SetMasterVolume (32 bytes)
void ZDllSound::SetMasterVolume(int32 lVolume) { m_fMasterVolume = lVolume * 0.01f; }

// 0x0015b4c4: ZDllSound::SetFmvVolume (8 bytes)
void ZDllSound::SetFmvVolume(int32 lVolume) { m_lFmvVolume = lVolume; }

// 0x0015b4cc: ZDllSound::Init (20 bytes)
void ZDllSound::Init() { InitListeners(); }

// 0x0015b4e0: ZDllSound::Init2 (8 bytes)
void ZDllSound::Init2() {}

// 0x0015b4e8: ZDllSound::Initialize (188 bytes)
void ZDllSound::Initialize() {
    g_DVDError = false;
    m_bClosing = false;
    CConfiguration *pConf = g_pSysInterface->GetConfiguration();
    if (pConf)
        g_iListenerMode = pConf->GetGenericInt("ListenerMode", CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME);
    if (InstallSynthesizer())
        m_bSynthInstalled = true;
    const SSynthReplyBuffer *pReplies = reinterpret_cast<const SSynthReplyBuffer *>(GetSynthCmdArray());
    const char *pMetaData = reinterpret_cast<const char *>(&pReplies->metadata);
    lEndMetaData = reinterpret_cast<uintptr>(pMetaData + sizeof(pReplies->metadata));
    lStartMetaData = reinterpret_cast<uintptr>(pMetaData);
}

// 0x0015b5a4: ZDllSound::End (36 bytes)
void ZDllSound::End() {
    FreeSynth();
}

// 0x0015b5c8: ZDllSound::InstallWaves (300 bytes)
bool ZDllSound::InstallWaves(int32 lSize, const char *pszFilename) {
    if (!m_bSynthInstalled)
        return true;
    if (lSize == -1)
        return false;
    MYSTR sFilename;
    sFilename = g_pSysFile->ConvertFilename(pszFilename);
    SSynthLoad *pCmd = reinterpret_cast<SSynthLoad *>(m_pCmdDat);
    pCmd->m_lType = SYNTH_CMD_LOAD;
    pCmd->m_lSize = sizeof(SSynthLoad);
    pCmd->m_lFileSize = lSize;
    strcpy(pCmd->m_szFilename, sFilename);
    m_pCmdDat += pCmd->m_lSize;
    SSynthCmdBase *pCmdEnd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
    pCmdEnd->m_lSize = sizeof(SSynthCmdBase);
    pCmdEnd->m_lType = SYNTH_CMD_END_MARKER;
    while (!SynthModuleReady()) {
    }
    SendCmdFrameBuffer();
    InstallWavesWait();
    m_bHasRunFirstFrame = false;
    return true;
}

// 0x0015b6f4: ZDllSound::InstallStreamWaves (236 bytes)
bool ZDllSound::InstallStreamWaves(int32 lSize, const char *pszFilename) {
    if (!m_bSynthInstalled)
        return true;
    m_pCmdDat = GetCmdFrameBuffer();
    if (lSize == -1)
        return false;
    MYSTR sFilename;
    sFilename = g_pSysFile->ConvertFilename(pszFilename);
    SSynthLoad *pCmd = reinterpret_cast<SSynthLoad *>(m_pCmdDat);
    pCmd->m_lType = SYNTH_CMD_LOAD_STREAM_WAVE;
    pCmd->m_lSize = sizeof(SSynthLoad);
    pCmd->m_lFileSize = lSize;
    strcpy(pCmd->m_szFilename, sFilename);
    m_pCmdDat += pCmd->m_lSize;
    return true;
}

// 0x0015b7e0: ZDllSound::InstallWaveHeaders (220 bytes)
bool ZDllSound::InstallWaveHeaders(int32 lSize, const char *pszFilename) {
    if (!m_bSynthInstalled)
        return true;
    if (lSize == -1)
        return false;
    MYSTR sFilename;
    sFilename = g_pSysFile->ConvertFilename(pszFilename);
    SSynthLoad *pCmd = reinterpret_cast<SSynthLoad *>(m_pCmdDat);
    pCmd->m_lType = SYNTH_CMD_LOAD_WAVE;
    pCmd->m_lSize = sizeof(SSynthLoad);
    pCmd->m_lFileSize = lSize;
    strcpy(pCmd->m_szFilename, sFilename);
    m_pCmdDat += pCmd->m_lSize;
    return true;
}

// 0x0015b8bc: ZDllSound::GetStreamFilename (68 bytes)
void ZDllSound::GetStreamFilename(zstring &_storage) {
    int8 *pData = m_PackedData.m_pData;
    uint32 lFilenameOffset = GetPackedInfo()->m_StreamFilenameOffset;
    if (lFilenameOffset)
        _storage.format("%s", pData + lFilenameOffset);
}

// 0x0015b900: ZDllSound::SendSynthCmd (132 bytes)
void ZDllSound::SendSynthCmd(int32 lCommand) {
    if (!m_bSynthInstalled)
        return;
    while (!SynthModuleReady()) {
    }
    SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(GetCmdFrameBuffer());
    pCmd->m_lType = lCommand;
    pCmd->m_lSize = sizeof(SSynthCmdBase);
    m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
    SSynthCmdBase *pCmdEnd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
    pCmdEnd->m_lSize = sizeof(SSynthCmdBase);
    pCmdEnd->m_lType = SYNTH_CMD_END_MARKER;
    SendCmdFrameBuffer();
}

// 0x0015b984: ZDllSound::SendCmdFrameBuffer (132 bytes)
bool ZDllSound::SendCmdFrameBuffer() {
    bool bResult = false;
    if (!m_bSynthInstalled)
        return bResult;
    if (!m_pCmdDat)
        return bResult;
    int32 lCmdOffset = static_cast<int32>(m_pCmdDat - GetCmdFrameBuffer());
    if (lCmdOffset > m_lCmdFrameSize)
        return bResult;
    if (reinterpret_cast<const SSynthCmdBase *>(m_pCmdDat)->m_lType != SYNTH_CMD_END_MARKER)
        ZDebugBreak();
    ResetSynthReady();
    bResult = true;
    return bResult;
}

// 0x0015ba08: ZDllSound::PushScene (244 bytes)
void ZDllSound::PushScene(const char *pszName) {
    char szDebugText[128];
    m_lFrameCount = 0;
    m_AllocRef.Initialize();
    {
        MYSTR sScene(pszName);
        m_sCurrentScene = sScene;
    }
    Audio::Events::Event_FrameUpdate.RemoveReceivers();
    m_ObjectManager.Initialize();
    m_pEventController = new CEVENTCONTROLLER;
    m_pEventController->FrameInit();
    SSynthCmdBase *pCmdEnd = reinterpret_cast<SSynthCmdBase *>(GetSynthCmdArray());
    if (pCmdEnd) {
        pCmdEnd->m_lType = SYNTH_CMD_END_MARKER;
        pCmdEnd->m_lSize = sizeof(SSynthCmdBase);
    }
    SendSynthCmd(SYNTH_CMD_PUSH_SCENE);
    if (!m_bSynthInstalled)
        return;
    while (!SynthModuleReady()) {
    }
}

// 0x0015bafc: ZDllSound::PopScene (308 bytes)
void ZDllSound::PopScene() {
    m_ObjectManager.PopScene();
    if (m_pSoundGraph)
        delete m_pSoundGraph;
    m_pSoundGraph = 0;
    m_PackedData.Clear();
    if (m_pEventController)
        delete m_pEventController;
    m_pEventController = 0;
    Reset();
    m_pListenerGeomCamera = 0;
    SendSynthCmd(SYNTH_CMD_POP_SCENE);
    if (!m_bSynthInstalled)
        return;
    while (!SynthModuleReady()) {
    }
}

// 0x0015bc30: ZDllSound::AllocSequenceStart (36 bytes)
void ZDllSound::AllocSequenceStart() {
    Reset();
}

// 0x0015bc54: ZDllSound::SetAllVolumes (172 bytes)
void ZDllSound::SetAllVolumes(float fVolume) {
    if (&m_rtSources) {
        RefRun RRun;
        (&m_rtSources)->RunInitNxtRef(&RRun);
        SREF rSource = (&m_rtSources)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSource);
            if (pSound) {
                pSound->SetVolumeAttenuation(fVolume, 0);
            }
            rSource = (&m_rtSources)->RunNxtRef(&RRun);
        }
    }
}

// 0x0015bd00: ZDllSound::Reset (76 bytes)
void ZDllSound::Reset() {
    m_lFrameCount = 0;
    m_rtSources.Clear();
    m_rtRemovedSources.Clear();
    Audio::Events::Event_FrameUpdate.RemoveReceivers();
    InitListeners();
    m_bPaused = false;
}

// 0x0015bd4c: ZDllSound::AllocSequenceEnd (8 bytes)
void ZDllSound::AllocSequenceEnd() {}

// 0x0015bd54: ZDllSound::InsertStart (12 bytes)
void ZDllSound::InsertStart() {
    ZDebugBreak();
}

// 0x0015bd60: ZDllSound::InsertEnd (8 bytes)
void ZDllSound::InsertEnd() {}

// 0x0015bd68: ZDllSound::CrashFree (8 bytes)
void ZDllSound::CrashFree() {}

// 0x0015bd70: ZDllSound::Pause (496 bytes)
void ZDllSound::Pause(bool bPause, bool bForce) {
    if (!bForce)
        return;
    if (m_bPaused == bPause)
        return;
    m_bPaused = bPause;
    if (bPause) {
        m_fPauseTime = g_pSysInterface->RealTime();
        if (&m_rtSources) {
            RefRun run;
            (&m_rtSources)->RunInitNxtRef(&run);
            REF rSource = (&m_rtSources)->RunNxtRef(&run);
            while (run._RunPtr) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    if (pSource->SoundCon & SOUNDCON_Active)
                        pSource->ChangeCon(SOUNDCON_Paused, 0);
                }
                rSource = (&m_rtSources)->RunNxtRef(&run);
            }
        }
    } else {
        m_fPauseTime = g_pSysInterface->RealTime() - m_fPauseTime;
        m_ObjectManager.CorrectDelayValue(m_fPauseTime);
        if (&m_rtSources) {
            RefRun run;
            (&m_rtSources)->RunInitNxtRef(&run);
            REF rSource = (&m_rtSources)->RunNxtRef(&run);
            while (run._RunPtr) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    if (pSource->SoundCon & SOUNDCON_Paused) {
                        pSource->ChangeCon(0, SOUNDCON_Paused);
                        TIMETYPE fCreateTime = pSource->m_fCreateTime;
                        fCreateTime = fCreateTime + m_fPauseTime;
                        pSource->SetCreateTime(fCreateTime);
                    }
                }
                rSource = (&m_rtSources)->RunNxtRef(&run);
            }
        }
    }
}

// 0x0015bf60: ZDllSound::RenderFrame (172 bytes)
bool ZDllSound::RenderFrame() {
    m_lFrameCount++;
    if (!g_pSysInterface->m_pSoundDll->GetCameraListener()) {
        if (g_pSysInterface->WindowFirst) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0));
            SetCameraListener(*pGeom);
        }
    }
    RenderFrame(m_rtSources);
    return true;
}

// 0x0015c00c: ZDllSound::DispatchSoundEvents (44 bytes)
void ZDllSound::DispatchSoundEvents() {
    if (m_pEventController) {
        m_pEventController->NotifyReceivers();
    }
}

// 0x0015c038: ZDllSound::AddEvent (412 bytes)
bool ZDllSound::AddEvent(ZGROUP *pRoom, float *Pos, int32 dwEvent, REF rSound, REF rSender, REF rSender2) {
    bool bResult = false;
    if (m_pEventArray && dwEvent) {
        if (m_pEventController) {
            float fNoiseLevelMultiplier = 1.0f;
            ZROOM *pCurrentRoom = pRoom->m_pBaseGeom->GetOwnerRoom();
            if (m_pNoiseLevelArray)
                fNoiseLevelMultiplier = m_pNoiseLevelArray[pCurrentRoom->m_eNoiseLevel].fMultiplier;
            CEVENT *pEvent = m_pEventController->AddEvent();
            pEvent->m_dwEvent = dwEvent;
            pEvent->m_rGroup = pRoom->GetRef();
            pEvent->m_rSender = rSender;
            pEvent->m_rSender2 = rSender2;
            if (memcmp(m_pEventArray[dwEvent].m_pszEventName, "HelpRequest", sizeof("HelpRequest") - 1) == 0 && fNoiseLevelMultiplier < 1.0f)
                pEvent->m_fDistance = m_pEventArray[dwEvent].fAudiableDistance * 100.0f;
            else
                pEvent->m_fDistance = m_pEventArray[dwEvent].fAudiableDistance * fNoiseLevelMultiplier * 100.0f;
            pEvent->m_lPriority = m_pEventArray[dwEvent].lPriority;
            v3copy(pEvent->m_Pos, Pos);
            pEvent->m_lFlags = m_pEventArray[dwEvent].lFlags;
        }
        bResult = true;
    }
    return bResult;
}

// 0x0015c1d4: ZDllSound::InstallSounds (424 bytes)
bool ZDllSound::InstallSounds(char *pSoundData, uint32 iSize) {
    m_PackedData = Audio::ZPackedData(static_cast<int8 *>(pSoundData), iSize);
    return true;
}

// 0x0015c37c: ZDllSound::GetPackedDataFromIndex (48 bytes)
void *ZDllSound::GetPackedDataFromIndex(uint32 lPackedOffset) {
    Audio::ZPackedData &packed = m_PackedData;
    if (lPackedOffset != 0 && packed.m_pData != 0 && packed.m_DataSize >= lPackedOffset) {
        return packed.m_pData + lPackedOffset;
    }
    return 0;
}

// 0x0015c3ac: ZDllSound::GetPackedObject (56 bytes)
ZPackedBase *ZDllSound::GetPackedObject(int32 lPackedOffset) {
    ZPackedBase *pPacked = static_cast<ZPackedBase *>(GetPackedDataFromIndex(lPackedOffset));
    ZPackedBase *pObject = 0;
    if (pPacked != 0 && pPacked->m_Type < ZAudioTypes::LastEntry) {
        pObject = pPacked;
    }
    return pObject;
}

// 0x0015c3e4: ZDllSound::GetPackedController (44 bytes)
ZPackedBase *ZDllSound::GetPackedController(int32 lPackedOffset) {
    ZPackedBase *pPacked = static_cast<ZPackedBase *>(GetPackedDataFromIndex(lPackedOffset));
    if (pPacked != 0 && pPacked->m_Type >= ZAudioControllerTypes::LastEntry) {
        pPacked = 0;
    }
    return pPacked;
}

// 0x0015c410: ZDllSound::GetPackedObjectTypeCount (40 bytes)
uint32 ZDllSound::GetPackedObjectTypeCount(ZAudioTypes::EType eType) {
    if (!m_PackedData.m_pData)
        return 0;
    return GetPackedInfo()->m_TypeCount[eType];
}

// 0x0015c438: ZDllSound::GetPackedObjectTypeAt (116 bytes)
ZPackedBase *ZDllSound::GetPackedObjectTypeAt(ZAudioTypes::EType eType, int32 iIndex) {
    if (GetPackedObjectTypeCount(eType) == 0)
        return 0;
    int8 *pData = m_PackedData.m_pData;
    const int32 *pObjectOffsets = reinterpret_cast<const int32 *>(pData + GetPackedInfo()->m_TypeOffset[eType]);
    return reinterpret_cast<ZPackedBase *>(pData + pObjectOffsets[iIndex]);
}

// 0x0015c4ac: ZDllSound::GetMapping (356 bytes)
OBM_FN uint32 ZDllSound::GetMapping(uint32 lResourceIdx1, uint32 lResourceIdx2) {
    if (!m_PackedData.m_pData)
        return 0;
    SSoundDataInfo *pInfo = GetPackedInfo();
    if (!pInfo)
        return 0;
    if (!pInfo->m_lMappingMatrix)
        return 0;
    {
        uint32 *pMatrix = reinterpret_cast<uint32 *>(m_PackedData.m_pData + pInfo->m_lMappingMatrix);
        ZPackedBase *pObj1 = GetPackedObject(lResourceIdx1);
        ZPackedBase *pObj2 = GetPackedObject(lResourceIdx2);
        if (!pObj1 || !pObj2)
            return 0;
        uint32 lMappingIdx;
        {
            uint32 lIndex1 = 0;
            uint32 lIndex2 = 0;
            if (pObj1->GetType() == ZAudioTypes::ObjectProperty || pObj1->GetType() == ZAudioTypes::SurfaceProperty)
                lIndex1 = static_cast<SObjectProperty *>(pObj1)->m_lMaterialId;
            if (pObj2->GetType() == ZAudioTypes::ObjectProperty || pObj2->GetType() == ZAudioTypes::SurfaceProperty)
                lIndex2 = static_cast<SObjectProperty *>(pObj2)->m_lMaterialId;
            lIndex1--;
            lIndex2--;
            uint32 lNumMaterials = GetPackedMaterialCount();
            if (lIndex1 < lIndex2)
                lMappingIdx = pMatrix[lIndex1 * lNumMaterials + lIndex2];
            else
                lMappingIdx = pMatrix[lIndex2 * lNumMaterials + lIndex1];
        }
        if (g_pSysInterface->GetOption("PrintSoundMapping", 0))
            GetPackedObject(lMappingIdx);
        return lMappingIdx;
    }
}

// 0x0015c610: ZDllSound::GetWave (104 bytes)
SWave *ZDllSound::GetWave(ZPackedBase *pObj) {
    if (!m_PackedData.m_pData)
        return 0;
    if (!pObj)
        return 0;
    switch (pObj->m_Type) {
    case ZAudioTypes::Sound: {
        SWave *pSound = static_cast<SWave *>(pObj);
        SWave *pWave = 0;
        if (pSound->m_lHeaderOffset)
            pWave = static_cast<SWave *>(GetPackedObject(pSound->m_lHeaderOffset));
        return pWave;
    }
    case ZAudioTypes::Wave:
        return static_cast<SWave *>(pObj);
    }
    return 0;
}

// 0x0015c678: ZDllSound::GetWaveDuration (164 bytes)
float ZDllSound::GetWaveDuration(int32 lIdx) {
    if (!m_PackedData.m_pData)
        return 0.0f;
    ZPackedBase *pObj = GetPackedObject(lIdx);
    if (!pObj)
        return 0.0f;
    switch (static_cast<int32>(pObj->m_Type)) {
    case ZAudioTypes::Sound:
        pObj = GetPackedObject(static_cast<SWave *>(pObj)->m_lHeaderOffset);
    case ZAudioTypes::Wave:
        return GetWaveDuration(static_cast<SWave *>(pObj));
    case ZAudioTypes::Set:
    case ZAudioTypes::Seq:
        return 0.0f;
    }
    return 0.0f;
}

// 0x0015c71c: ZDllSound::GetWaveDuration (20 bytes)
float ZDllSound::GetWaveDuration(SWave *pWave) {
    return pWave ? pWave->m_fDuration : 0.0f;
}

// 0x0015c730: ZDllSound::GetPitchChange (128 bytes)
float ZDllSound::GetPitchChange(int32 lPitch) {
    if (lPitch < 0) {
        return 1.0f / (1.0f + -static_cast<float>(lPitch) * 0.00083333329f);
    }
    if (lPitch > 0) {
        return 1.0f + lPitch * 0.00083333329f;
    }
    return 1.0f;
}

// 0x0015c7b0: ZDllSound::GetPlayableSound (248 bytes)
ZPackedBase *ZDllSound::GetPlayableSound(int32 iSoundIndex, ZSoundObject *pPossibleSound) {
    if (!iSoundIndex || !m_PackedData.GetData())
        return 0;
    if (GetPackedInfo()->m_TypeCount[ZAudioTypes::Sound] == 0
        && GetPackedInfo()->m_TypeCount[ZAudioTypes::Wave] == 0)
        return 0;
    ZPackedBase *pBase = GetPackedObject(iSoundIndex);
    if (!pBase)
        return 0;
    switch (pBase->GetType()) {
    case ZAudioTypes::Sound:
    case ZAudioTypes::Seq:
        return pBase;
    case ZAudioTypes::Set: {
        ZPackedBase *pNewEntry = static_cast<SSoundSet *>(pBase)->GetNextEntry();
        if (!pNewEntry)
            return 0;
        int32 iIndex = pNewEntry->AsIndex();
        if (pPossibleSound)
            pPossibleSound->SetSoundIdx(iIndex);
        return GetPlayableSound(iIndex, 0);
    }
    default:
        return 0;
    }
}

// 0x0015c8a8: ZDllSound::AddToRefChain (24 bytes)
uint32 ZDllSound::AddToRefChain(uint32 lRefChainIdx, REF rValue) {
    return m_AllocRef.AddToChain(lRefChainIdx, rValue);
}

// 0x0015c8c0: ZDllSound::FreeRefChain (40 bytes)
void ZDllSound::FreeRefChain(uint32 lRefChainIdx) {
    if (lRefChainIdx) {
        m_AllocRef.FreeChain(lRefChainIdx);
    }
}

// 0x0015c8e8: ZDllSound::NotifyStopped (180 bytes)
void ZDllSound::NotifyStopped(uint32 lChainIdx, SSndMsg *pMsgDat) {
    uint32 lChainIdxItr = lChainIdx;
    if (m_AllocRef.IsEmpty())
        return;
    while (lChainIdxItr != 0x80000000 && lChainIdxItr != 0) {
        SRefLink *pLink = m_AllocRef.GetLink(lChainIdxItr);
        lChainIdxItr = pLink->m_lNext;
        ZGEOM *pGeom = ZGEOM::RefToPtr(pLink->m_rRef);
        if (pGeom)
            pGeom->SendCommand(m_msgNotifyStopped, pMsgDat, 0);
    }
}

// 0x0015c99c: ZDllSound::NotifyStarted (180 bytes)
void ZDllSound::NotifyStarted(uint32 lChainIdx, SSourceStarted *pMsgDat) {
    uint32 lChainIdxItr = lChainIdx;
    if (m_AllocRef.IsEmpty())
        return;
    while (lChainIdxItr != 0x80000000 && lChainIdxItr != 0) {
        SRefLink *pLink = m_AllocRef.GetLink(lChainIdxItr);
        lChainIdxItr = pLink->m_lNext;
        ZGEOM *pGeom = ZGEOM::RefToPtr(pLink->m_rRef);
        if (pGeom)
            pGeom->SendCommand(m_msgNotifyStarted, pMsgDat, 0);
    }
}

// 0x0015ca50: ZDllSound::DeleteRefChain (212 bytes)
void ZDllSound::DeleteRefChain(uint32 lChainIdx) {
    if (m_AllocRef.IsEmpty())
        return;
    uint32 lChainIdxItr = lChainIdx;
    while (lChainIdxItr != 0x80000000 && lChainIdxItr != 0) {
        SRefLink *pLink = m_AllocRef.GetLink(lChainIdxItr);
        lChainIdxItr = pLink->m_lNext;
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(pLink->m_rRef);
        if (pSource)
            delete pSource;
    }
    FreeRefChain(lChainIdx);
}

// 0x0015cb24: ZDllSound::GetRefChainObjects (176 bytes)
void ZDllSound::GetRefChainObjects(uint32 lChainIdx, REFTAB32 *pDestTab) {
    if (m_AllocRef.IsEmpty())
        return;
    uint32 lChainIdxItr = lChainIdx;
    while (lChainIdxItr != 0x80000000 && lChainIdxItr != 0) {
        SRefLink *pLink = m_AllocRef.GetLink(lChainIdxItr);
        lChainIdxItr = pLink->m_lNext;
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(pLink->m_rRef);
        if (pSource)
            pDestTab->Add(reinterpret_cast<REF>(pSource));
    }
}

// 0x0015cbd4: ZDllSound::AddSound (488 bytes)
ZSoundObject *ZDllSound::AddSound(int32 _soundIndex, ZGEOM *_pParent, float *_mOrientation, float *_vPosition) {
    if (!_soundIndex)
        return 0;
    SREF lKey = m_ObjectManager.AllocateObject();
    if (!lKey)
        return 0;
    ZSoundObject *pObj = g_pEngineData->SRefToPtr(lKey);
    if (pObj->m_iVolume == 0) {
        pObj->m_fMinDist = 1.0f;
        pObj->m_fMaxDist = 2.0f;
    } else {
        pObj->m_fMinDist = 10000.0f;
        pObj->m_fMaxDist = pObj->m_iVolume * 5.1200652f;
        pObj->m_fMaxDist *= 10000.0f;
    }
    pObj->m_fMinDistFactor = 1.0f;
    if (_mOrientation && _vPosition) {
        v3copy(pObj->m_vLocalPos, _vPosition);
        v3copy(pObj->m_vLocalOrient, _mOrientation);
    }
    ZPackedBase *pObject = GetPackedObject(_soundIndex);
    if (!pObject || pObject->GetType() <= ZAudioTypes::Base || pObject->GetType() >= ZAudioTypes::LastEntry || pObject->GetControllerCount() >= 0x20) {
        delete pObj;
        return 0;
    }
    pObj->SetOrigSoundIdx(_soundIndex);
    pObj->m_rParent = (_pParent ? _pParent : g_pEngineData->m_pRoot)->GetRef();
    if (!pObj->Start()) {
        delete pObj;
        pObj = 0;
    }
    return pObj;
}

// 0x0015cdbc: ZDllSound::AddSound3d (72 bytes)
SREF ZDllSound::AddSound3d(ZGEOM *pParent, int32 lSoundIdx, float *_mOrientation, float *_vPosition) {
    ZSoundObject *pObj = AddSound(lSoundIdx, pParent, _mOrientation, _vPosition);
    if (!pObj)
        return 0;
    return g_pEngineData->SPtrToRef(pObj);
}

// 0x0015ce04: ZDllSound::AddSound2d (228 bytes)
SREF ZDllSound::AddSound2d(int32 lSoundIdx) {
    ZSoundObject *pObj = AddSound(lSoundIdx, 0, 0, 0);
    if (!pObj)
        return 0;
    pObj->SetCone(360.0f, 360.0f);
    pObj->SetOuterConeVolume(0);
    if (pObj->m_iVolume == 0) {
        pObj->m_fMinDist = 1.0f;
        pObj->m_fMaxDist = 2.0f;
    } else {
        pObj->m_fMinDist = 10000.0f;
        pObj->m_fMaxDist = pObj->m_iVolume * 5.1200652f;
        pObj->m_fMaxDist *= 10000.0f;
    }
    pObj->m_fMinDistFactor = 1.0f;
    pObj->ChangeCon(0, SOUNDCON_Bit2);
    pObj->ChangeCon(0, SOUNDCON_Bit5);
    return g_pEngineData->SPtrToRef(pObj);
}

// 0x0015cee8: ZDllSound::AllocateObject (56 bytes)
ZSoundObject *ZDllSound::AllocateObject() {
    SREF lKey = m_ObjectManager.AllocateObject();
    if (lKey != 0) {
        return g_pEngineData->SRefToPtr(lKey);
    }
    return 0;
}

// 0x0015cf20: ZDllSound::AddNewPlayBuffer (84 bytes)
bool ZDllSound::AddNewPlayBuffer(SREF rSndObj) {
    ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSndObj);
    bool bResult = false;
    if (pSndObj)
        bResult = AddNewPlayBuffer(pSndObj);
    return bResult;
}

// 0x0015cf74: ZDllSound::AddNewPlayBuffer (472 bytes)
bool ZDllSound::AddNewPlayBuffer(ZSoundObject *pSndObj) {
    if (pSndObj->SoundCon & SOUNDCON_InSourceList)
        return true;
    if (pSndObj->GetState() != STATE_IDLE)
        return false;
    ZPackedBase *pObj = GetPlayableSound(pSndObj->m_lOrigSound, pSndObj);
    if (!pObj)
        return false;
    pSndObj->SetBufferId(-1);
    int32 iIndex = pObj->AsIndex();
    float fWaveLength = GetWaveDuration(iIndex);
    pSndObj->SetSoundIdx(iIndex);
    {
        TIMETYPE fCreateTime = g_pSysInterface->RealTime();
        pSndObj->m_fCreateTime = fCreateTime;
    }
    pSndObj->SetTimeLeft(fWaveLength);
    pSndObj->SetDelay(0.0f);
    pSndObj->SetLatency(0.0f);
    if (fWaveLength < 0.3f)
        pSndObj->SetTimeLeft(0.3f);
    if (m_bPaused && static_cast<float>(pSndObj->m_fCreateTime) == m_fPauseTime)
        pSndObj->ChangeCon(SOUNDCON_Paused, 0);
    switch (pObj->GetType()) {
    case ZAudioTypes::Sound:
        pSndObj->PlayFrom(*static_cast<SSound *>(pObj));
        break;
    case ZAudioTypes::Seq: {
        pSndObj->m_lActiveSlaves = static_cast<SSequence *>(pObj)->GetKeys().GetCount();
        TIMETYPE fSeqCreateTime = g_pSysInterface->RealTime();
        pSndObj->m_fCreateTime = fSeqCreateTime;
        pSndObj->m_lCurrentSeqIndex = 0;
        pSndObj->ChangeCon(SOUNDCON_Sequence | SOUNDCON_RestartOnLoad, 0);
        break;
    }
    default:
        return false;
    }
    pSndObj->SetState(STATE_PENDING);
    m_rtSources.Add(pSndObj->m_lKey);
    pSndObj->ChangeCon(SOUNDCON_Active | SOUNDCON_InSourceList, 0);
    return true;
}

// 0x0015d14c: ZDllSound::RemovePlayBuffer (216 bytes)
void ZDllSound::RemovePlayBuffer(SREF rSource) {
    ZSoundObject *pSnd = g_pEngineData->SRefToPtr(rSource);
    if (!pSnd)
        return;
    pSnd->m_fStartOffset = 0.0f;
    if (pSnd->SoundCon & SOUNDCON_Active) {
        pSnd->ChangeCon(0, SOUNDCON_Active);
        if (!(pSnd->SoundCon & SOUNDCON_PendingRemove)) {
            m_rtRemovedSources.Add(rSource);
            pSnd->ChangeCon(SOUNDCON_PendingRemove, 0);
        }
        pSnd->ChangeCon(0, SOUNDCON_Paused);
    } else {
        if (pSnd->m_eState != STATE_DELETEME)
            return;
        if (pSnd->SoundCon & SOUNDCON_PendingRemove)
            return;
        m_rtRemovedSources.Add(rSource);
        pSnd->ChangeCon(SOUNDCON_PendingRemove, 0);
    }
}

// 0x0015d224: ZDllSound::AdjustExit (64 bytes)
void ZDllSound::AdjustExit(ZROOM *pRoom, int32 lExitIndex, float fOpenness) {
    if (m_pSoundGraph && pRoom) {
        SExit *exit = m_pSoundGraph->GetExit(pRoom->m_lSoundGraphId, lExitIndex);
        if (exit)
            exit->m_fOpenness = fOpenness;
    }
}

// 0x0015d264: ZDllSound::GetExit (8 bytes)
SExit *ZDllSound::GetExit(uint32 iId) { return 0; }

// 0x0015d26c: ZDllSound::CalculateSoundGraph (8 bytes)
void ZDllSound::CalculateSoundGraph() {}

// 0x0015d274: ZDllSound::GetSoundGraph (16 bytes)
char *ZDllSound::GetSoundGraph(uint32 *pSize) {
    ZDebugBreak();
    *pSize = 0;
    return 0;
}

// 0x0015d284: ZDllSound::GetRemapTable (16 bytes)
char *ZDllSound::GetRemapTable(uint32 *pSize) {
    ZDebugBreak();
    *pSize = 0;
    return 0;
}

// 0x0015d294: ZDllSound::InstallSoundGraph (136 bytes)
void ZDllSound::InstallSoundGraph(char *pGraphData, int32 lGraphDataSize) {
    if (!pGraphData)
        return;
    m_pSoundGraph = new ZSoundGraph();
    m_pSoundGraph->InstallLoadedGraph(pGraphData, lGraphDataSize);
}

// 0x0015d31c: ZDllSound::InitializeSoundGraph (48 bytes)
void ZDllSound::InitializeSoundGraph() {
    if (m_pSoundGraph)
        m_pSoundGraph->Initialize();
}

// 0x0015d34c: ZDllSound::ActorRegister (44 bytes)
void ZDllSound::ActorRegister(ZGEOM *pActor) {
    if (m_pEventController) {
        m_pEventController->AddActor(pActor);
    }
}

// 0x0015d378: ZDllSound::ActorRemove (44 bytes)
void ZDllSound::ActorRemove(ZGEOM *pActor) {
    if (m_pEventController) {
        m_pEventController->RemoveActor(pActor);
    }
}

// 0x0015d3a4: ZDllSound::SetMaxGraphReflections (48 bytes)
void ZDllSound::SetMaxGraphReflections(uint8 lReflections) {
    GetGraph()->SetMaxReflections(lReflections);
}

// 0x0015d3d4: ZDllSound::GetCmdFrameBuffer (8 bytes)
char *ZDllSound::GetCmdFrameBuffer() {
    return m_pCmdFrameBuffer;
}

// 0x0015d3dc: ZDllSound::SetTemporaryEnv (8 bytes)
void ZDllSound::SetTemporaryEnv(REF rEnv) { m_rTempEnv = rEnv; }

// 0x0015d3e4: ZDllSound::SetDefaultEnv (8 bytes)
void ZDllSound::SetDefaultEnv(REF rRoom) { m_rDefaultEnv = rRoom; }

// 0x0015d3ec: ZDllSound::InitFrame (68 bytes)
void ZDllSound::InitFrame() {
    if (m_pEventController)
        m_pEventController->FrameInit();
    ProcessSynthCmdArray();
}

// 0x0015d430: ZDllSound::CalcVolume (100 bytes)
int32 ZDllSound::CalcVolume(float fDistance, float fMinDist, float fdBVolume) {
    float fRatio;
    if (fDistance == 0.0f) {
        fDistance = 1.0f;
    }
    if (fMinDist < fDistance) {
        fRatio = fDistance / fMinDist;
    } else {
        fRatio = 0.0f;
    }
    return static_cast<int32>((fdBVolume - 100.0f) * 100.0f - fRatio * fRatio * 10.0f);
}

// 0x0015d494: ZDllSound::ParentRoom (112 bytes)
ZGROUP *ZDllSound::ParentRoom(ZGEOM *pGeom) {
    ZGROUP *pParent = pGeom->m_pBaseGeom->ParentGroup();
    while (pParent != g_pEngineData->m_pRoot && !IsGeomType<ZROOM>(pParent))
        pParent = pParent->m_pBaseGeom->ParentGroup();
    return pParent;
}

// 0x0015d504: ZDllSound::GetCurrentRoom (120 bytes)
ZGROUP *ZDllSound::GetCurrentRoom(ZGEOM *pListener) {
    ZGROUP *pRoom = g_pEngineData->m_pRoot;
    if (pListener) {
        if (IsGeomType<ZCAMERA>(pListener))
            pRoom = static_cast<ZCAMERA *>(pListener)->CurrentRoom();
        else
            pRoom = pListener->m_pBaseGeom->GetOwnerRoom();
    }
    return pRoom;
}

// 0x0015d57c: ZDllSound::IsListenerFreeCam (112 bytes)
bool ZDllSound::IsListenerFreeCam(ZGEOM *pListener) {
    if (pListener && IsGeomType<ZCAMERA>(pListener) && (static_cast<ZCAMERA *>(pListener)->CameraCon & CAMERA_FREE_CAM))
        return true;
    return false;
}

// 0x0015d5ec: ZDllSound::GetListener (128 bytes)
ZGEOM *ZDllSound::GetListener() {
    ZGEOM *camera = GetCameraListener();
    if (IsListenerFreeCam(camera))
        return GetCurrentRoom(camera);
    ZGEOM *player = GetPlayerListener();
    return player ? player : camera;
}

// 0x0015d66c: ZDllSound::GetListenerRoom (56 bytes)
ZROOM *ZDllSound::GetListenerRoom() {
    return static_cast<ZROOM *>(GetCurrentRoom(GetListener()));
}

// 0x0015d6a4: ZDllSound::CalcDelayTime (48 bytes)
float ZDllSound::CalcDelayTime(float fDist) {
    if (fDist < 1000.0f) {
        return 0.0f;
    }
    return fDist * 0.0029154520f;
}

// 0x0015d6d4: ZDllSound::SetMasterPan (8 bytes)
BOOL ZDllSound::SetMasterPan(int32 pan) { return 1; }

// 0x0015d6dc: ZDllSound::CalcVolume (92 bytes)
int32 ZDllSound::CalcVolume(float fVolume) {
    float fVol = -10000.0f;
    if (fVolume != 0.0f) {
        fVol = fVolume * 0.01f;
        fVol = log10f(fVol) * 3000.0f;
    }
    return static_cast<int32>(fVol);
}

// 0x0015d738: ZDllSound::UpdateBufferVolumes (8 bytes)
void ZDllSound::UpdateBufferVolumes() {}

// 0x0015d740: ZDllSound::PrintStatus (8 bytes)
void ZDllSound::PrintStatus() {}

// 0x0015d748: ZDllSound::SetEnvironment (8 bytes)
bool ZDllSound::SetEnvironment() {
    return true;
}

// 0x0015d750: ZDllSound::StopBuffers (8 bytes)
void ZDllSound::StopBuffers() {}

// 0x0015d758: ZDllSound::TestGraph (132 bytes)
bool ZDllSound::TestGraph(uint32 lRoomId1, uint32 lRoomId2) {
    if (!GetGraph())
        return true;
    return GetGraph()->TestRooms(lRoomId1, lRoomId2, false);
}

// 0x0015d7dc: ZDllSound::CanPlayInRoom (252 bytes)
bool ZDllSound::CanPlayInRoom(ZSoundObject *pSource, ZGEOM *pRoom) {
    if (!pSource->m_lChainIdxCanPlayIn && !pSource->m_lChainIdxDontPlayIn)
        return true;
    if (pSource->m_lChainIdxCanPlayIn) {
        int32 lChainIdx = pSource->m_lChainIdxCanPlayIn;
        while (lChainIdx != 0x80000000 && lChainIdx != 0) {
            SRefLink *pLink = m_AllocRef.GetLink(lChainIdx);
            lChainIdx = pLink->m_lNext;
            ZGEOM *pGeom = ZGEOM::RefToPtr(pLink->m_rRef);
            if (pGeom == pRoom)
                return true;
        }
        return false;
    }
    int32 lChainIdx = pSource->m_lChainIdxDontPlayIn;
    while (lChainIdx != 0x80000000 && lChainIdx != 0) {
        SRefLink *pLink = m_AllocRef.GetLink(lChainIdx);
        lChainIdx = pLink->m_lNext;
        ZGEOM *pGeom = ZGEOM::RefToPtr(pLink->m_rRef);
        if (pGeom == pRoom)
            return false;
    }
    return true;
}

// 0x0015d8d8: ZDllSound::GetAudiable (2120 bytes)
void ZDllSound::GetAudiable(REFTAB32 &rtSources, REFTAB32 &rtPreAudiable, REFTAB32 &rtAudiable, REFTAB32 &rtSuspended) {
    ZGEOM *pListener = GetListener();
    ZGEOM *pRoom = static_cast<ZROOM *>(GetCurrentRoom(pListener));
    RefRun RRun;
    if (&rtSources) {
        rtSources.RunInitNxtRef(&RRun);
        for (REF rSource = rtSources.RunNxtRef(&RRun); RRun._RunPtr;
            rSource = rtSources.RunNxtRef(&RRun)) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            if (pSndObj) {
                pSndObj->Update();
                if (pSndObj->SoundCon & SOUNDCON_Sequence)
                    continue;
                if (pSndObj->GetState() == STATE_DEPRICATED)
                    continue;
                if (pSndObj->TestConFlag(SOUNDCON_DistanceDelayShift)) {
                    V3 dist;
                    vsub(dist, pSndObj->GetPosition(), m_vListener);
                    float fDist = vlen(dist);
                    float fDelay = fDist / 34.3f;
                    pSndObj->ChangeCon(0, SOUNDCON_DistanceDelay);
                    pSndObj->SetDelay(fDelay / 1000.0f + pSndObj->GetDelay());
                }
                if (g_pSysInterface->RealTime() < pSndObj->GetCreateTime() + pSndObj->GetDelay()) {
                    pSndObj->SetState(STATE_SUSPENDED);
                    continue;
                }
                if (pSndObj->GetState() == STATE_SUSPENDED || pSndObj->GetState() == STATE_PENDING)
                    pSndObj->SetState(STATE_STARTPLAY);
                if ((pSndObj->SoundCon & SOUNDCON_ListenerRelative) || pSndObj->GetSourceType() == ZAudioTypes::Seq || pSndObj->GetSourceType() == ZAudioTypes::Wave || pSndObj->GetSourceType() == ZAudioTypes::RoomEffect || pSndObj->GetSourceType() == ZAudioTypes::DefMaster || pSndObj->GetSourceType() == ZAudioTypes::LocationCues) {
                    if (CanPlayInRoom(pSndObj, pRoom)) {
                        rtAudiable.Add(rSource);
                        if (pSndObj->SoundCon & SOUNDCON_EventsSuspended) {
                            ZGEOM *pGeom = ZGEOM::RefToPtr(pSndObj->m_rGeomRef);
                            if (pGeom && pGeom->ChkEvents()) {
                                if (&pGeom->pExData->_Events) {
                                    ZGeomEventListBuffers::ValueRun ValueRun;
                                    pGeom->pExData->_Events.InitValueRun(ValueRun);
                                    REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(ValueRun);
                                    while (ValueRun.m_bFin != true) {
                                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                                        if (pEvent && !(pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                                            pEvent->ActivateFrameUpdate(false);
                                            pSndObj->SoundCon &= ~SOUNDCON_EventsSuspended;
                                            pSndObj->GetControllers().SetEnabled(true);
                                        }
                                        pGeom->pExData->_Events.NextValueRun(ValueRun);
                                        ValueRun.m_bRunRemove = false;
                                        Ref = pGeom->pExData->_Events.GetValueFromValueRun(ValueRun);
                                    }
                                }
                            }
                        }
                    } else {
                        pSndObj->SetState(STATE_SUSPENDED);
                        if (pSndObj->GetBufferId() >= 0)
                            rtSuspended.Add(rSource);
                        if (!(pSndObj->SoundCon & SOUNDCON_EventsSuspended)) {
                            ZGEOM *pGeom = ZGEOM::RefToPtr(pSndObj->m_rGeomRef);
                            if (pGeom && pGeom->ChkEvents()) {
                                if (&pGeom->pExData->_Events) {
                                    ZGeomEventListBuffers::ValueRun ValueRun;
                                    pGeom->pExData->_Events.InitValueRun(ValueRun);
                                    REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(ValueRun);
                                    while (ValueRun.m_bFin != true) {
                                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                                        if (pEvent && (pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                                            pEvent->DeactivateFrameUpdate();
                                            pSndObj->SoundCon |= SOUNDCON_EventsSuspended;
                                            pSndObj->GetControllers().SetEnabled(false);
                                        }
                                        pGeom->pExData->_Events.NextValueRun(ValueRun);
                                        ValueRun.m_bRunRemove = false;
                                        Ref = pGeom->pExData->_Events.GetValueFromValueRun(ValueRun);
                                    }
                                }
                            }
                        }
                    }
                } else if (CanPlayInRoom(pSndObj, pRoom)) {
                    if (pSndObj->GetSourceType() == ZAudioTypes::Base || pSndObj->GetSourceType() == ZAudioTypes::LocationSounds) {
                        V3 dist;
                        vsub(dist, pSndObj->GetPosition(), m_vListener);
                        float fSquaredDist = vdot(dist, dist);
                        if (pSndObj->m_iMaxDistModel != 0 && pSndObj->m_fMinDist * pSndObj->m_fMinDist * pSndObj->m_fMinDistFactor < fSquaredDist) {
                            float value = ZSqrt(fSquaredDist);
                            float fMaxDistanceModel = pSndObj->m_iMaxDistModel * 100.0f;
                            if (value < fMaxDistanceModel) {
                                pSndObj->m_fVolumeDistance = fast_cos(value * 1.5707964f / fMaxDistanceModel);
                                if (pSndObj->SoundCon & SOUNDCON_Bit0)
                                    rtAudiable.Add(rSource);
                                else
                                    rtPreAudiable.Add(rSource);
                            } else {
                                pSndObj->SetState(STATE_SUSPENDED);
                                if (pSndObj->GetBufferId() >= 0)
                                    rtSuspended.Add(rSource);
                            }
                        } else {
                            if (fSquaredDist < pSndObj->m_fMaxDist * pSndObj->m_fMaxDist * pSndObj->m_fMinDistFactor) {
                                if (pSndObj->SoundCon & SOUNDCON_Bit0)
                                    rtAudiable.Add(rSource);
                                else
                                    rtPreAudiable.Add(rSource);
                            } else {
                                pSndObj->SetState(STATE_SUSPENDED);
                                if (pSndObj->GetBufferId() >= 0)
                                    rtSuspended.Add(rSource);
                            }
                        }
                    } else {
                        rtPreAudiable.Add(rSource);
                    }
                } else {
                    pSndObj->SetState(STATE_SUSPENDED);
                    if (pSndObj->GetBufferId() >= 0)
                        rtSuspended.Add(rSource);
                }
            }
        }
    }
    if (m_pSoundGraph) {
        m_pSoundGraph->GetAudiable(static_cast<ZROOM *>(pRoom), rtPreAudiable, rtAudiable);
    } else if (&rtPreAudiable) {
        RefRun RRun;
        rtPreAudiable.RunInitNxtRef(&RRun);
        REF rCurrent = rtPreAudiable.RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            rtAudiable.Add(rCurrent);
            rtPreAudiable.RunDelRef(&RRun);
            rCurrent = rtPreAudiable.RunNxtRef(&RRun);
        }
    }
}

// 0x0015e120: ZDllSound::CalcPriority (496 bytes)
void ZDllSound::CalcPriority(ZSoundObject *pSndObj) {
    float fPrio;
    switch (pSndObj->GetSourceType()) {
    case ZAudioTypes::Sound:
    case ZAudioTypes::Set:
    case ZAudioTypes::Seq:
    case ZAudioTypes::Wave:
    case ZAudioTypes::Def:
    case ZAudioTypes::DefMaster:
    case ZAudioTypes::RoomEffect:
    case ZAudioTypes::LowPass:
    case ZAudioTypes::Ambience:
    case ZAudioTypes::LocationCues: {
        float fDefault = pSndObj->m_iVolume;
        float fAttenuation = pSndObj->m_fVolumeAttenuation[0] * pSndObj->m_fVolumeAttenuation[1];
        float fGroupAttenuation;
        if (pSndObj->m_pGroup)
            fGroupAttenuation = fAttenuation * pSndObj->m_pGroup->GetVolume();
        else
            fGroupAttenuation = fAttenuation;
        float fVolume = fDefault * fGroupAttenuation;
        if (fVolume > 100.0f)
            fVolume = 100.0f;
        else if (fVolume < 0.0f)
            fVolume = 0.0f;
        fPrio = fVolume;
        break;
    }
    case ZAudioTypes::Base:
    case ZAudioTypes::LocationSounds:
    default: {
        float Dist = vdist(m_vListener, pSndObj->m_vPosition);
        if (Dist == 0.0f)
            Dist = 1.0f;
        float fDivider = pSndObj->m_fMinDist * pSndObj->m_fMinDistFactor;
        if (fDivider == 0.0f)
            fDivider = 1.0f;
        float fHalfings = Dist / fDivider;
        if (fHalfings < 1.0f)
            fHalfings = 1.0f;
        float fDefault = pSndObj->m_iVolume;
        float fAttenuation = pSndObj->m_fVolumeAttenuation[0] * pSndObj->m_fVolumeAttenuation[1];
        float fGroupAttenuation;
        if (pSndObj->m_pGroup)
            fGroupAttenuation = fAttenuation * pSndObj->m_pGroup->GetVolume();
        else
            fGroupAttenuation = fAttenuation;
        float fVolume = fDefault * fGroupAttenuation;
        if (fVolume > 100.0f)
            fVolume = 100.0f;
        else if (fVolume < 0.0f)
            fVolume = 0.0f;
        fPrio = fVolume / fHalfings;
        break;
    }
    }
    if (fPrio > 0.0f) {
        const float multi[10] = { 0.0f, 100.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 800.0f, 900.0f };
        fPrio += multi[pSndObj->m_dwPriority];
    }
    float prio = (fPrio + 10.0f) * 10.0f;
    pSndObj->m_fPrio = prio;
}

// 0x0015e310: ZDllSound::CalcPrioTab (300 bytes)
void ZDllSound::CalcPrioTab(REFTAB32 &rtAudiable, LINKSORTREFTAB &rtPrioritized) {
    if (&rtAudiable) {
        RefRun RRun;
        (&rtAudiable)->RunInitNxtRef(&RRun);
        REF rSource = (&rtAudiable)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            if (pSndObj) {
                if (pSndObj->m_rSound) {
                    if (GetWave(GetPackedObject(pSndObj->m_rSound))) {
                        CalcPriority(pSndObj);
                        rtPrioritized.AddSort(rSource, -pSndObj->m_fPrio, 0);
                    }
                }
            }
            rSource = (&rtAudiable)->RunNxtRef(&RRun);
        }
    }
}

// 0x0015e43c: ZDllSound::GetDeletedSounds (1448 bytes)
void ZDllSound::GetDeletedSounds(REFTAB32 &rtSources, REFTAB32 &rtDeletedSources) {
    REF rSource;
    if (&m_rtRemovedSources) {
        RefRun RRun;
        (&m_rtRemovedSources)->RunInitNxtRef(&RRun);
        rSource = (&m_rtRemovedSources)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            if (pSndObj) {
                if (pSndObj->GetState() == STATE_DELETEME)
                    delete pSndObj;
                else
                    pSndObj->ChangeCon(0, SOUNDCON_PendingRemove);
            }
            rtDeletedSources.Add(rSource);
            (&m_rtRemovedSources)->RunDelRef(&RRun);
            rSource = (&m_rtRemovedSources)->RunNxtRef(&RRun);
        }
    }
    if (&rtSources) {
        RefRun RRun;
        rtSources.RunInitNxtRef(&RRun);
        for (rSource = rtSources.RunNxtRef(&RRun); RRun._RunPtr;
            rSource = rtSources.RunNxtRef(&RRun)) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            if (pSndObj) {
                if (pSndObj->SoundCon & SOUNDCON_ActivateSoundEvents) {
                    pSndObj->ChangeCon(0, SOUNDCON_ActivateSoundEvents);
                    ZGEOM *pGeom = ZGEOM::RefToPtr(pSndObj->m_rGeomRef);
                    if (pGeom) {
                        ZMSG lActivateSoundEvents = m_msgActivateSoundEvents;
                        pGeom->SendCommand(lActivateSoundEvents, 0, 0);
                    }
                }
                if (!(pSndObj->SoundCon & SOUNDCON_Active)) {
                    pSndObj->ChangeCon(0, SOUNDCON_InSourceList);
                    rtSources.RunDelRef(&RRun);
                } else if (pSndObj->m_rParent && !ZGEOM::RefToPtr(pSndObj->m_rParent)) {
                    pSndObj->ChangeCon(0, SOUNDCON_InSourceList);
                    rtSources.RunDelRef(&RRun);
                    rtDeletedSources.Add(rSource);
                    delete pSndObj;
                } else if (!(pSndObj->SoundCon & SOUNDCON_Paused)) {
                    ZSoundObject *pObj = g_pEngineData->SRefToPtr(rSource);
                    if (pObj->GetSourceType() != ZAudioTypes::Seq && pObj->GetSourceType() != ZAudioTypes::Wave && pObj->GetSourceType() != ZAudioTypes::RoomEffect && pObj->GetSourceType() != ZAudioTypes::DefMaster && pObj->GetSourceType() != ZAudioTypes::LocationCues) {
                        ZGEOM *pParent = ZGEOM::RefToPtr(pObj->m_rParent);
                        if (pObj->m_rGeomRef) {
                            ZGEOM *pLinkedTo = ZGEOM::RefToPtr(pObj->m_rGeomRef);
                            if (pLinkedTo) {
                                v3copy(pObj->m_vLocalPos, pLinkedTo->m_pBaseGeom->m_vPos);
                                v3copy(pObj->m_vLocalOrient, pLinkedTo->m_pBaseGeom->m_mMat);
                            }
                        }
                        v3copy(pObj->m_vPosition, pObj->m_vLocalPos);
                        v3copy(pObj->m_vOrientation, pObj->m_vLocalOrient);
                        if (pObj->SoundCon & SOUNDCON_ListenerRelative) {
                            vmmul(pObj->m_vPosition, pObj->m_vLocalPos, m_mListener);
                            vadd(pObj->m_vPosition, m_vListener);
                            vmmul(pObj->m_vOrientation, pObj->m_vLocalOrient, m_mListener);
                        } else if (pParent) {
                            pParent->GetRootPoint(pObj->m_vPosition);
                            pParent->GetRootVect(pObj->m_vOrientation);
                        }
                    }
                    if (!(pSndObj->SoundCon & SOUNDCON_Sequence) && (!pSndObj->IsLooping() || (pSndObj->SoundCon & SOUNDCON_CountedLoops))) {
                        if (g_pSysInterface->RealTime() >= pSndObj->GetCreateTime() + pSndObj->GetDelay()) {
                            float fTimeLeft = (pSndObj->GetTimeLeft() - g_pSysInterface->GetRealTimeDelta()) / GetPitchChange(pSndObj->m_lDeltaPitch);
                            pSndObj->SetDeltaPitch(0);
                            float fTotalTime = fTimeLeft > 0.0f ? fTimeLeft : 0.0f;
                            pSndObj->SetTimeLeft(fTotalTime);
                            float fElapsed =
                                g_pSysInterface->RealTime() - (pSndObj->GetCreateTime() + pSndObj->GetDelay());
                            fTotalTime = fElapsed + pSndObj->GetTimeLeft();
                            if (fTotalTime <= fElapsed) {
                                pSndObj->ChangeCon(0, SOUNDCON_Active | SOUNDCON_InSourceList);
                                pSndObj->SetState(STATE_IDLE);
                                if (pSndObj->HasAutoDelete())
                                    delete pSndObj;
                                else
                                    pSndObj->SetStartOffset(0.0f);
                                rtSources.RunDelRef(&RRun);
                                rtDeletedSources.Add(rSource);
                            } else if (pSndObj->GetState() == STATE_DEPRICATED) {
                                rtDeletedSources.Add(rSource);
                            }
                        }
                    }
                }
            } else {
                rtSources.RunDelRef(&RRun);
                rtDeletedSources.Add(rSource);
            }
        }
    }
}

// 0x0015e9e4: ZDllSound::AddFilterChainCommands (8 bytes)
void ZDllSound::AddFilterChainCommands() {}

// 0x0015e9ec: ZDllSound::AddSourceCommands (960 bytes)
void ZDllSound::AddSourceCommands(LINKSORTREFTAB &rtPrioritized) {
    REFTAB32 rtGroupedObjects;
    REF rSource;
    int32 lCnt = 0;
    RefRun RRun;
    if (&rtPrioritized) {
        (&rtPrioritized)->RunInitNxtRef(&RRun);
        rSource = (&rtPrioritized)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            ZPackedBase *pObj = g_pSysInterface->m_pSoundDll->GetPackedObject(pSndObj->m_rSound);
            if (pObj) {
                SWave *pWave = g_pSysInterface->m_pSoundDll->GetWave(pObj);
                if (pWave && (pWave->m_lHeaderOffset & ~WAVE_HEADER_FLAG)) {
                    if (pSndObj->SoundCon & SOUNDCON_Bit23) {
                        pSndObj->ChangeCon(SOUNDCON_Bit24, 0);
                        rtGroupedObjects.Add(rSource);
                    } else {
                        if (lCnt >= SOURCE_COMMAND_LIMIT)
                            break;
                        lCnt++;
                        AddSourceCommandGeneric(pSndObj, reinterpret_cast<SStartSoundBase *>(m_pCmdDat), rSource, pWave);
                    }
                }
            }
            rSource = (&rtPrioritized)->RunNxtRef(&RRun);
        }
    }
    if (&rtGroupedObjects) {
        RefRun RRun;
        (&rtGroupedObjects)->RunInitNxtRef(&RRun);
        rSource = (&rtGroupedObjects)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(rSource);
            if (pSndObj->SoundCon & SOUNDCON_Bit24) {
                uint32 lChainIdx = pSndObj->m_lChainIdxGroup;
                LINKSORTREFTAB rtSorted(32, 0);
                REF r;
                RefRun RRun;
                SSynthCmdBase *pE;
                while (lChainIdx != ZREFALLOC_END && lChainIdx) {
                    SRefLink *pLink = m_AllocRef.GetLink(lChainIdx);
                    lChainIdx = pLink->m_lNext;
                    ZSoundObject *pSndObj = g_pEngineData->SRefToPtr(pLink->m_rRef);
                    if (pSndObj && (pSndObj->SoundCon & SOUNDCON_Bit24)) {
                        pSndObj->ChangeCon(0, SOUNDCON_Bit24);
                        rtSorted.AddSort(reinterpret_cast<REF>(pSndObj), -(pSndObj->m_fPrio + 10.0f), 0);
                    }
                }
                {
                    SGroupStart *pG = reinterpret_cast<SGroupStart *>(m_pCmdDat);
                    pG->m_lGroupEntries = rtSorted.Count();
                    pG->m_lType = SYNTH_CMD_GROUP_START;
                    pG->m_lSize = pG->m_lGroupEntries * 8 + sizeof(SGroupStart);
                    int32 *pEntries = reinterpret_cast<int32 *>(m_pCmdDat + sizeof(SGroupStart));
                    rtSorted.RunInitNxtRef(&RRun);
                    r = rtSorted.RunNxtRef(&RRun);
                    while (RRun._RunPtr) {
                        *pEntries++ = reinterpret_cast<ZSoundObject *>(r)->m_lKey;
                        *pEntries++ = reinterpret_cast<ZSoundObject *>(r)->GetBufferId();
                        r = rtSorted.RunNxtRef(&RRun);
                    }
                }
                m_pCmdDat += reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize;
                rtSorted.RunInitNxtRef(&RRun);
                r = rtSorted.RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    SStartSoundBase *pSS = reinterpret_cast<SStartSoundBase *>(m_pCmdDat);
                    ZPackedBase *pObj = g_pSysInterface->m_pSoundDll->GetPackedObject(reinterpret_cast<ZSoundObject *>(r)->m_rSound);
                    SWave *pWave = g_pSysInterface->m_pSoundDll->GetWave(pObj);
                    AddSourceCommandGeneric(reinterpret_cast<ZSoundObject *>(r), pSS, reinterpret_cast<ZSoundObject *>(r)->m_lKey, pWave);
                    r = rtSorted.RunNxtRef(&RRun);
                }
                pE = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
                pE->m_lType = SYNTH_CMD_GROUP_END;
                pE->m_lSize = sizeof(SSynthCmdBase);
                m_pCmdDat += sizeof(SSynthCmdBase);
            }
            rSource = (&rtGroupedObjects)->RunNxtRef(&RRun);
        }
    }
}

// 0x0015edac: ZDllSound::AddSourceCommandGeneric (340 bytes)
void ZDllSound::AddSourceCommandGeneric(ZSoundObject *pSndObj, SStartSoundBase *pSS, SREF rSource, SWave *pWave) {
    pSS->m_lFlags = 0;
    if (pSndObj->GetState() == STATE_STARTPLAY) {
        pSndObj->SetState(STATE_PLAYING);
        pSS->m_lFlags = 1;
    }
    if (pSndObj->SoundCon & SOUNDCON_Bit28)
        pSS->m_lFlags |= 2;
    if (pSndObj->GetBufferId() < 0)
        pSndObj->SetBufferId(0x7f);
    pSS->m_lBufferId = pSndObj->GetBufferId();
    pSS->m_lSndRef = rSource;
    pSS->m_lPrio = static_cast<int32>(pSndObj->m_fPrio);
    uint32 lHeaderOffset = 0;
    if (pWave)
        lHeaderOffset = pWave->m_lHeaderOffset & ~WAVE_FLAG_MONO;
    pSS->m_lHeaderOffset = lHeaderOffset;
    pSS->m_bLooping = pSndObj->IsLooping();
    pSS->m_lPathIdx = pSndObj->GetPathIndex();
    pSS->m_lBufferType = pSndObj->GetSourceType();
    pSS->m_lPause = 0;
    pSS->m_lStartOffset = static_cast<int32>(pSndObj->m_fStartOffset * 256.0f);
    if (pSndObj->SoundCon & SOUNDCON_Lowpass)
        pSS->m_lLowpassEnabled = 1;
    else
        pSS->m_lLowpassEnabled = 0;
    if (pSS->m_lHeaderOffset == WAVE_HEADER_UNSET || pSS->m_lHeaderOffset == WAVE_HEADER_UNSET_ALT)
        return;
    AddSourceCommand(pSndObj, pSS);
    m_pCmdDat += reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize;
}

// 0x0015ef00: ZDllSound::GetSndVolume (752 bytes)
float ZDllSound::GetSndVolume(float *vCamPos, ZSoundObject *pSnd) {
    float fInner = pSnd->GetInnerConeAngle();
    float fOuter = pSnd->GetOuterConeAngle();
    float fAttenuation;
    float fVolume;
    V3 vConePos;
    V3 vConeDirection;
    V3 vDirection;
    V1 vAngle;

    if ((fInner == 0.0f && fOuter == 0.0f) || (fInner == 360.0f && fOuter == 360.0f))
        return pSnd->GetCurrentVolume();
    fAttenuation = pSnd->GetOuterConeVolume();
    fVolume = pSnd->GetCurrentVolume();
    if (fAttenuation == 0.0f) {
        fAttenuation = 0.0f;
    } else {
        fAttenuation /= 20.0f;
        fAttenuation = 1.0f - powf(10.0f, fAttenuation);
        if (fAttenuation < 0.0f)
            fAttenuation = 0.0f;
        else if (fAttenuation > 1.0f)
            fAttenuation = 1.0f;
    }
    v3copy(vConeDirection, pSnd->GetOrientation());
    v3copy(vConePos, pSnd->GetPosition());
    fInner = DegToRad(fInner);
    fOuter = DegToRad(fOuter);
    vsub(vDirection, vCamPos, pSnd->GetPosition());
    vnorm(vDirection);
    vAngle = ZDot(vDirection, vConeDirection);
    vAngle = fast_acos(vAngle);
    if (vAngle < 0.0f) {
        if (fOuter <= 3.1415927f)
            return fVolume - fVolume * fAttenuation;
        if (fInner > 3.1415927f)
            fInner = 6.2831855f - fInner;
        fOuter = 6.2831855f - fOuter;
    }
    fInner *= 0.5f;
    fOuter *= 0.5f;
    if (vAngle <= fInner)
        return fVolume;
    if (vAngle <= fOuter) {
        float fRange = fOuter - fInner;
        float fOffset = vAngle - fInner;
        fAttenuation *= fOffset / fRange;
    }
    return fVolume - fVolume * fAttenuation;
}

// 0x0015f1f0: ZDllSound::BuildFrame (1028 bytes)
void ZDllSound::BuildFrame(LINKSORTREFTAB &rtPrioritized, REFTAB32 &rtStoppedSources, REFTAB32 &rtDeletedSources) {
    REF rSource;
    RefRun RRun;
    SCmdFmvVolume *pCmdFmvVol;
    if (&m_rtSources) {
        (&m_rtSources)->RunInitNxtRef(&RRun);
        for (rSource = (&m_rtSources)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&m_rtSources)->RunNxtRef(&RRun)) {
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
            if (pSource && (pSource->SoundCon & SOUNDCON_Lowpass)) {
                SCmdLPFade *pCmd = reinterpret_cast<SCmdLPFade *>(m_pCmdDat);
                pCmd->m_lSize = sizeof(SCmdLPFade);
                pCmd->m_lType = SYNTH_CMD_LP_FADE;
                pCmd->m_lGeomRef = rSource;
                pCmd->m_lFadePct = pSource->m_lLowpassPct;
                m_pCmdDat += sizeof(SCmdLPFade);
            }
        }
    }
    if (&rtDeletedSources) {
        RefRun RRun;
        (&rtDeletedSources)->RunInitNxtRef(&RRun);
        for (rSource = (&rtDeletedSources)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtDeletedSources)->RunNxtRef(&RRun)) {
            {
                SCmdRemoveSound *pCmd = reinterpret_cast<SCmdRemoveSound *>(m_pCmdDat);
                pCmd->m_lSize = sizeof(SCmdRemoveSound);
                pCmd->m_lType = SYNTH_CMD_REMOVE_SOUND;
                pCmd->m_lGeomRef = rSource;
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    pCmd->m_lBufferId = pSource->GetBufferId();
                    pSource->SetBufferId(-1);
                } else {
                    pCmd->m_lBufferId = -1;
                }
                pCmd->m_lFadeOutInterval = 0;
            }
            m_pCmdDat += reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize;
        }
    }
    if (&rtStoppedSources) {
        RefRun RRun;
        (&rtStoppedSources)->RunInitNxtRef(&RRun);
        for (rSource = (&rtStoppedSources)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtStoppedSources)->RunNxtRef(&RRun)) {
            {
                SCmdRemoveSound *pCmd = reinterpret_cast<SCmdRemoveSound *>(m_pCmdDat);
                pCmd->m_lSize = sizeof(SCmdRemoveSound);
                pCmd->m_lType = SYNTH_CMD_REMOVE_SOUND;
                pCmd->m_lGeomRef = rSource;
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    if (pSource->GetBufferId() < 0)
                        continue;
                    pCmd->m_lBufferId = pSource->GetBufferId();
                    pSource->SetBufferId(-1);
                } else {
                    pCmd->m_lBufferId = -1;
                }
                pCmd->m_lFadeOutInterval = 0;
            }
            m_pCmdDat += reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize;
        }
    }
    if (m_pSoundGraph && m_pSoundGraph->m_rtObsoleteChains.Count()) {
        REFTAB *pObsolete = &m_pSoundGraph->m_rtObsoleteChains;
        SSynthCmdBase *pRemoveChains = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        pRemoveChains->m_lType = SYNTH_CMD_OBSOLETE_CHAINS;
        pRemoveChains->m_lSize = pObsolete->Count() * sizeof(REF) + sizeof(SCmdRemoveChains);
        int32 *pDat = reinterpret_cast<int32 *>(m_pCmdDat + sizeof(SCmdRemoveChains));
        reinterpret_cast<SCmdRemoveChains *>(m_pCmdDat)->m_lNumChains = pObsolete->Count();
        RefRun RRun;
        pObsolete->RunInitNxtRef(&RRun);
        for (REF rCurrent = pObsolete->RunNxtRef(&RRun); RRun._RunPtr; rCurrent = pObsolete->RunNxtRef(&RRun))
            *pDat++ = rCurrent;
        m_pCmdDat += reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize;
    }
    AddFilterChainCommands();
    AddSourceCommands(rtPrioritized);
    AddListenerCommands();
    pCmdFmvVol = reinterpret_cast<SCmdFmvVolume *>(m_pCmdDat);
    pCmdFmvVol->m_lSize = sizeof(SCmdFmvVolume);
    pCmdFmvVol->m_lType = SYNTH_CMD_FMV_VOLUME;
    pCmdFmvVol->m_lVolume = m_lFmvVolume;
    m_pCmdDat += sizeof(SCmdFmvVolume);
    if (m_bStopMemStream) {
        m_bStopMemStream = false;
        SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        pCmd->m_lSize = sizeof(SSynthCmdBase);
        pCmd->m_lType = SYNTH_CMD_STOP_MEM_STREAM;
        m_pCmdDat += sizeof(SSynthCmdBase);
    }
    if (m_bStartMemStream) {
        m_bStartMemStream = false;
        SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        pCmd->m_lSize = sizeof(SSynthCmdBase);
        pCmd->m_lType = SYNTH_CMD_START_MEM_STREAM;
        m_pCmdDat += sizeof(SSynthCmdBase);
    }
    *reinterpret_cast<uint32 *>(m_pCmdDat) = SYNTH_CMD_END_MARKER;
}

// 0x0015f5f4: ZDllSound::RenderFrameMulti (1208 bytes)
bool ZDllSound::RenderFrameMulti(REFTAB32 &rtSources, LINKSORTREFTAB &rtAllPrioritized) {
    REF rSource;
    LINKSORTREFTAB rtPrioritized[AUDIO_LISTENER_COUNT];
    V3 aListenerPositions[AUDIO_LISTENER_COUNT];
    M33 aListenerOrientations[AUDIO_LISTENER_COUNT];
    int32 iListener;
    float fPriority;
    RefRun RRun;
    for (iListener = 0; iListener < AUDIO_LISTENER_COUNT; iListener++) {
        if (m_Listeners[iListener].bActive) {
            ZGEOM *pCam = ZGEOM::RefToPtr(m_Listeners[iListener].rPosObj);
            pCam->GetRootTM(aListenerOrientations[iListener], aListenerPositions[iListener]);
        }
    }
    if (&rtSources) {
        (&rtSources)->RunInitNxtRef(&RRun);
        for (rSource = (&rtSources)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtSources)->RunNxtRef(&RRun)) {
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
            if (pSource && pSource->GetState() != STATE_DEPRICATED) {
                if (pSource->GetSourceType() == ZAudioTypes::Seq || pSource->GetSourceType() == ZAudioTypes::Wave || pSource->GetSourceType() == ZAudioTypes::RoomEffect || pSource->GetSourceType() == ZAudioTypes::DefMaster || pSource->GetSourceType() == ZAudioTypes::LocationCues) {
                    if (pSource->GetState() == STATE_SUSPENDED || pSource->GetState() == STATE_PENDING) {
                        pSource->SetState(STATE_STARTPLAY);
                    }
                    rtAllPrioritized.AddSort(rSource, 1000.0f, 0);
                    pSource->m_fPrio = 10000.0f;
                } else {
                    V1 fNearestDistanceSq = 1e38f;
                    V1 fMaxDistanceSq = pSource->GetMaxDistSquared();
                    int32 lListenerIdx = -1;
                    for (iListener = 0; iListener < AUDIO_LISTENER_COUNT; iListener++) {
                        if (m_Listeners[iListener].bActive) {
                            V1 fDistanceSq = vdist2(pSource->GetPosition(), aListenerPositions[iListener]);
                            if (fDistanceSq < fMaxDistanceSq) {
                                if (fDistanceSq < fNearestDistanceSq) {
                                    lListenerIdx = iListener;
                                    fNearestDistanceSq = fDistanceSq;
                                }
                            }
                        }
                    }
                    if (lListenerIdx != -1) {
                        V1 fDistance = ZSqrt(fNearestDistanceSq);
                        if (fDistance == 0.0f)
                            fDistance = 1.0f;
                        float fAttenuation = fDistance / pSource->GetMinDist();
                        fPriority = pSource->GetConeVolume() / fAttenuation;
                        if (pSource->GetState() == STATE_SUSPENDED || pSource->GetState() == STATE_PENDING) {
                            pSource->SetState(STATE_STARTPLAY);
                        }
                        rtPrioritized[lListenerIdx].AddSort(rSource, fPriority, 0);
                        vsub(pSource->GetPosition(), aListenerPositions[lListenerIdx]);
                        vmtmul(pSource->GetPosition(), aListenerOrientations[lListenerIdx]);
                        vmtmul(pSource->GetOrientation(), aListenerOrientations[lListenerIdx]);
                        pSource->ResetPathes();
                    }
                }
            }
        }
    }
    for (iListener = 0; iListener < AUDIO_LISTENER_COUNT; iListener++) {
        if (m_Listeners[iListener].bActive) {
            if (&rtPrioritized[iListener]) {
                RefRun RRun;
                (&rtPrioritized[iListener])->RunInitNxtRef(&RRun);
                for (REF *prSource = (&rtPrioritized[iListener])->RunNxtRefPtr(&RRun); prSource; prSource = (&rtPrioritized[iListener])->RunNxtRefPtr(&RRun)) {
                    fPriority = prSource[1];
                    rtAllPrioritized.AddSort(prSource[0], fPriority, 0);
                }
            }
        }
    }
    vreset(m_vListener);
    mreset(m_mListener);
    if (m_pSoundGraph)
        m_pSoundGraph->AddDefaultReverb();
    return true;
}

// 0x0015faac: ZDllSound::AddSequenceObjects (1868 bytes)
bool ZDllSound::AddSequenceObjects(REFTAB32 &rtSlaves, SREF rSource) {
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
    if (!pSource)
        return false;
    if (pSource->GetTimeLeft() <= 0.0f)
        return false;
    if (pSource->SoundCon & SOUNDCON_Paused)
        return false;
    ZPackedBase *pSound = GetPackedObject(pSource->m_rSound);
    if (!pSound)
        return false;
    if (pSound->GetType() != ZAudioTypes::Seq)
        return false;
    SSequence *pSeq = static_cast<SSequence *>(pSound);
    if (pSource->m_lCurrentSeqIndex >= pSeq->GetKeys().GetCount())
        return false;
    SSequenceKey *pKeys = reinterpret_cast<SSequenceKey *>(
        GetPackedObject(pSeq->GetKeys().GetEntryOffset()));
    if (!pKeys)
        return false;
    pSource->ChangeCon(SOUNDCON_Sequence, 0);
    if (!pSource->TestConFlag(SOUNDCON_CountedLoopsShift)) {
        uint8 iLoops = pSeq->GetLoopCount();
        if (iLoops != 0) {
            pSource->SetLooping(true);
            pSource->SetLoops(iLoops);
        }
    }
    bool bReverse = pSource->TestCon(SOUNDCON_Reversed);
    for (uint32 a = pSource->m_lCurrentSeqIndex; a < pSeq->GetKeys().GetCount(); a++) {
        SSequenceKey *pKey;
        if (bReverse)
            pKey = &pKeys[pSeq->GetKeys().GetCount() - a - 1];
        else
            pKey = &pKeys[a];
        SREF rSlave = 0;
        switch (pKey->m_lType) {
        case SSequenceKey::EventTriggered:
            if (pSource->TestCon(SOUNDCON_EventTriggered)) {
                pSource->ChangeCon(0, SOUNDCON_EventTriggered);
                rSlave = m_ObjectManager.AllocateObject();
                pSource->m_lCurrentSeqIndex++;
            }
            break;
        case SSequenceKey::Timed:
        case SSequenceKey::TimedDefinition: {
            float fKeyTime = pKey->m_lTime * 0.001f;
            if (bReverse) {
                if (pSource->m_fStartOffset < fKeyTime) {
                    pSource->m_lCurrentSeqIndex++;
                    break;
                }
                fKeyTime = pSource->m_fStartOffset * 2.0f - fKeyTime;
            } else if (fKeyTime < pSource->m_fStartOffset) {
                pSource->m_lCurrentSeqIndex++;
                break;
            }
            TIMETYPE tDelta = g_pSysInterface->RealTime() - pSource->GetCreateTime() + pSource->m_fStartOffset;
            TIMETYPE tKey = fKeyTime;
            if (tDelta >= tKey) {
                rSlave = m_ObjectManager.AllocateObject();
                pSource->m_lCurrentSeqIndex++;
                ZGEOM *pGeom = ZGEOM::RefToPtr(pSource->m_rParent);
                if (pGeom && IsGeomType<ZLNKWHANDS>(pGeom)) {
                    pSource->AddNotifyStarted(pGeom->GetRef());
                    pSource->AddNotifyTarget(pGeom->GetRef());
                }
                if (pKey->m_lType == SSequenceKey::TimedDefinition) {
                    pGeom = ZGEOM::RefToPtr(pSource->m_rParent);
                    if (pGeom && IsGeomType<ZLNKWHANDS>(pGeom)) {
                        pGeom = ZGEOM::RefToPtr(pSource->m_rParent);
                        if (static_cast<ZLNKWHANDS *>(pGeom)->GetSoundDef().GetEnumSize() >= pKey->m_lSoundOffset) {
                            SREF rSound = static_cast<ZLNKWHANDS *>(pGeom)->PlaySpeech(pKey->m_lSoundOffset, eAudioEvent_NONE, false);
                            ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
                            if (pSound)
                                pSound->SetVolumeAttenuation(pSeq->GetMasterVolumeAttenuation(), 0);
                        }
                    }
                    pKey->m_lSoundOffset = 0;
                }
            }
            break;
        }
        case SSequenceKey::TimedFootstep: {
            float fKeyTime = pKey->m_lTime * 0.001f;
            if (bReverse) {
                if (pSource->m_fStartOffset < fKeyTime) {
                    pSource->m_lCurrentSeqIndex++;
                    break;
                }
                fKeyTime = pSource->m_fStartOffset * 2.0f - fKeyTime;
            } else if (fKeyTime < pSource->m_fStartOffset) {
                pSource->m_lCurrentSeqIndex++;
                break;
            }
            TIMETYPE tDelta = g_pSysInterface->RealTime() - pSource->GetCreateTime() + pSource->m_fStartOffset;
            TIMETYPE tKey = fKeyTime;
            if (tDelta >= tKey) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(pSource->m_rParent);
                pSource->m_lCurrentSeqIndex++;
                if (pGeom && IsGeomType<ZLNKWHANDS>(pGeom)) {
                    pGeom = ZGEOM::RefToPtr(pSource->m_rParent);
                    SREF rSound = static_cast<ZLNKWHANDS *>(pGeom)->PlayFootStep(ZLNKWHANDS::CENTER);
                    g_pEngineData->SRefToPtr(rSound);
                } else {
                    rSlave = m_ObjectManager.AllocateObject();
                }
            }
            break;
        }
        default:
            continue;
        }
        ZSoundObject *pSlave = g_pEngineData->SRefToPtr(rSlave);
        if (!pSlave)
            continue;
        if (pSeq->GetMasterVolume() > 0.0f)
            pSlave->SetVolumeAttenuation(pSeq->GetMasterVolumeAttenuation(), 0);
        pSlave->SetOrigSoundIdx(pKey->m_lSoundOffset);
        pSlave->m_rGeomRef = pSource->m_rGeomRef;
        pSlave->m_rParent = pSource->m_rParent;
        v3copy(pSlave->m_vLocalPos, pSource->m_vLocalPos);
        v3copy(pSlave->m_vLocalOrient, pSource->m_vLocalOrient);
        if (pSource->m_pGroup)
            pSlave->SetGroup(pSource->m_pGroup);
        if (pSlave->Start()) {
            ZPackedBase *pSound = GetPackedObject(pSlave->m_lOrigSound);
            pSlave->ChangeCon(SOUNDCON_Slave, 0);
            pSlave->SetDelay(pSource->m_fDelay);
            pSource->AddSlave(rSlave);
            pSlave->m_rMaster = rSource;
            if (pSound && pSound->GetType() == ZAudioTypes::Seq)
                AddSequenceObjects(rtSlaves, rSlave);
            rtSlaves.Add(rSlave);
        } else {
            delete pSlave;
        }
    }
    return false;
}

// 0x001601f8: ZDllSound::AddSoundSequenceObjects (828 bytes)
void ZDllSound::AddSoundSequenceObjects() {
    REFTAB32 rtSlaves;
    RefRun RRun;
    if (&m_rtSources) {
        (&m_rtSources)->RunInitNxtRef(&RRun);
        REF rSource = (&m_rtSources)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (AddSequenceObjects(rtSlaves, rSource)) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource)
                    delete pSource;
            }
            rSource = (&m_rtSources)->RunNxtRef(&RRun);
        }
    }
    {
        RefRun runSlave;
        rtSlaves.RunInitNxtRef(&runSlave);
        REF rSlave = rtSlaves.RunNxtRef(&runSlave);
        while (runSlave._RunPtr) {
            if (g_pEngineData->SRefToPtr(rSlave) && !AddNewPlayBuffer(rSlave)) {
                ZSoundObject *pSlave = g_pEngineData->SRefToPtr(rSlave);
                if (pSlave)
                    delete pSlave;
            }
            rSlave = rtSlaves.RunNxtRef(&runSlave);
        }
    }
    if (&m_rtSources) {
        RefRun runSequence;
        (&m_rtSources)->RunInitNxtRef(&runSequence);
        REF rSequence = (&m_rtSources)->RunNxtRef(&runSequence);
        while (runSequence._RunPtr) {
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSequence);
            if (pSource) {
                if ((pSource->SoundCon & SOUNDCON_Sequence) && !pSource->m_lActiveSlaves) {
                    if (pSource->IsLooping()) {
                        bool bLooping = pSource->IsLoopingLimited();
                        if (bLooping && pSource->GetLoops() == 1) {
                            if (pSource->HasAutoDelete()) {
                                delete pSource;
                            } else {
                                pSource->RemoveSlaves();
                                pSource->SetTimeLeft(0.0f);
                            }
                        } else {
                            if (bLooping) {
                                pSource->SetLoops(pSource->GetLoops() - 1);
                            }
                            ZPackedBase *pObj = GetPlayableSound(pSource->m_lOrigSound, pSource);
                            if (pObj) {
                                pSource->RemoveSlaves();
                                TIMETYPE fCreateTime = g_pSysInterface->RealTime();
                                pSource->m_fCreateTime = fCreateTime;
                                pSource->m_lActiveSlaves = static_cast<SSequence *>(pObj)->GetKeys().GetCount();
                                pSource->m_lCurrentSeqIndex = 0;
                            }
                        }
                    } else {
                        if (pSource->HasAutoDelete()) {
                            delete pSource;
                        } else {
                            pSource->RemoveSlaves();
                        }
                    }
                }
            }
            rSequence = (&m_rtSources)->RunNxtRef(&runSequence);
        }
    }
}

// 0x00160534: ZDllSound::GetListenerLocation (368 bytes)
void ZDllSound::GetListenerLocation(V3 &_positionStorage, M33 &_rotationStorage) {
    V3 vTemp;
    M33 mTemp;
    vreset(_positionStorage);
    mreset(_rotationStorage);
    vreset(vTemp);
    mreset(mTemp);
    switch (g_iListenerMode) {
    case PLAYER_POS_CAMERA_ORIENTATION: {
        ZGEOM *pPlayer = GetPlayerListener();
        if (pPlayer)
            pPlayer->GetRootTM(mTemp, _positionStorage);
        ZGEOM *pCamera = GetCameraListener();
        if (!pCamera)
            return;
        pCamera->GetRootTM(_rotationStorage, vTemp);
        return;
    }
    case PLAYER_POS_PLAYER_ORIENTATION: {
        ZGEOM *pPlayer = GetPlayerListener();
        if (!pPlayer)
            return;
        pPlayer->GetRootTM(_rotationStorage, _positionStorage);
        vneg(_rotationStorage);
        vneg(&_rotationStorage[6]);
        v3copy(m_vRealListenerPos, _positionStorage);
        return;
    }
    case CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME: {
        ZGEOM *pCamera = GetCameraListener();
        if (!pCamera)
            return;
        pCamera->GetRootTM(_rotationStorage, _positionStorage);
        return;
    }
    }
}

// 0x001606a4: ZDllSound::GroupSources (240 bytes)
void ZDllSound::GroupSources(REFTAB32 &rtSources) {
    if (&rtSources) {
        RefRun run;
        (&rtSources)->RunInitNxtRef(&run);
        REF rRef = (&rtSources)->RunNxtRef(&run);
        uint32 lChainIdx = 0;
        while (run._RunPtr) {
            ZSoundObject *pObject = g_pEngineData->SRefToPtr(rRef);
            if (pObject) {
                pObject->SoundCon |= SOUNDCON_Bit23;
                pObject->m_lChainIdxGroup = AddToRefChain(lChainIdx, rRef);
                lChainIdx = pObject->m_lChainIdxGroup;
            }
            rRef = (&rtSources)->RunNxtRef(&run);
        }
    }
}

// 0x00160794: ZDllSound::RenderFrame (1540 bytes)
bool ZDllSound::RenderFrame(REFTAB32 &rtSources) {
    ZGEOM *pListener;
    bool bFreeCam;
    m_bHasRunFirstFrame = true;
    GetListenerLocation(m_vListener, m_mListener);
    v3copy(m_vRealListenerPos, m_vListener);
    AddSoundSequenceObjects();
    if (!IsPaused()) {
        StructEvent::empty empty;
        Audio::Events::Event_FrameUpdate(empty);
    }
    pListener = GetCameraListener();
    if (!pListener)
        return false;
    bFreeCam = false;
    if (IsGeomType<ZCAMERA>(pListener)) {
        V3 vPos;
        V3 vSize;
        M33 mRot;
        ZROOM *InnerRoomList[10];
        uint32 lNrInnerRooms;
        bFreeCam = (static_cast<ZCAMERA *>(pListener)->CameraCon & CAMERA_FREE_CAM) > 0;
        mreset(mRot);
        pListener->GetCen(vPos);
        pListener->GetSize(vSize);
        pListener->GetRootMatPos(mRot, vPos);
        lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(
            InnerRoomList, InnerRoomList + 10, mRot, vPos, vSize, false);
        static_cast<ZCAMERA *>(pListener)->FindCurrentRoom(InnerRoomList, lNrInnerRooms);
    }
    m_LocationController.Update(static_cast<ZROOM *>(GetCurrentRoom(pListener)), m_vListener);
    REFTAB32 rtDeletedSources;
    REFTAB32 rtPreAudiable;
    REFTAB32 rtAudiable;
    LINKSORTREFTAB rtPrioritized;
    GetDeletedSounds(rtSources, rtDeletedSources);
    if (m_bMultiListener) {
        RenderFrameMulti(rtSources, rtPrioritized);
    } else {
        GetAudiable(rtSources, rtPreAudiable, rtAudiable, rtDeletedSources);
        CalcPrioTab(rtAudiable, rtPrioritized);
    }
    if (!m_bSynthInstalled)
        return true;
    {
        REFTAB32 rtPaused;
        {
            REF rSource;
            RefRun RRun;
            (&rtPrioritized)->RunInitNxtRef(&RRun);
            for (rSource = (&rtPrioritized)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtPrioritized)->RunNxtRef(&RRun)) {
                ZSoundObject *pObj = g_pEngineData->SRefToPtr(rSource);
                if (pObj->TestCon(SOUNDCON_Paused)) {
                    (&rtPrioritized)->RunDelRef(&RRun);
                    (&rtPaused)->Add(rSource);
                }
            }
        }
        {
            REF rSource;
            RefRun RRun;
            (&rtPrioritized)->RunInitNxtRef(&RRun);
            for (rSource = (&rtPrioritized)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtPrioritized)->RunNxtRef(&RRun)) {
                ZSoundObject *pObj = g_pEngineData->SRefToPtr(rSource);
                if (pObj) {
                    float fDistanceFactor;
                    if (pObj->TestCon(SOUNDCON_ListenerRelative))
                        continue;
                    if (pObj->GetSourceType() == ZAudioTypes::Seq || pObj->GetSourceType() == ZAudioTypes::Wave || pObj->GetSourceType() == ZAudioTypes::RoomEffect || pObj->GetSourceType() == ZAudioTypes::DefMaster || pObj->GetSourceType() == ZAudioTypes::LocationCues)
                        continue;
                    if (!bFreeCam && g_iListenerMode == CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME && !m_bMultiListener) {
                        ZGEOM *pPlayer = GetPlayerListener();
                        if (!pPlayer)
                            continue;
                        M33 mVolumeRot;
                        V3 vVolumePos;
                        pPlayer->GetRootTM(mVolumeRot, vVolumePos);
                        vVolumePos[1] += 180.0f;
                        float fDistListener = vdist(m_vListener, pObj->GetPosition());
                        float fDistVolume = vdist(vVolumePos, pObj->GetPosition());
                        if (fDistVolume != 0.0f)
                            fDistanceFactor = fDistListener / fDistVolume;
                        else
                            fDistanceFactor = 10.0f;
                        pObj->m_fMinDistFactor = fDistanceFactor;
                    }
                }
            }
        }
        if (SynthModuleReady()) {
            m_pCmdDat = GetCmdFrameBuffer();
            reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lType = SYNTH_CMD_END_MARKER;
            reinterpret_cast<SSynthCmdBase *>(m_pCmdDat)->m_lSize = sizeof(SSynthCmdBase);
            REF rSource;
            RefRun RRun;
            (&rtPaused)->RunInitNxtRef(&RRun);
            for (rSource = (&rtPaused)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtPaused)->RunNxtRef(&RRun)) {
                g_pEngineData->SRefToPtr(rSource);
                SCmdPauseSound *p = reinterpret_cast<SCmdPauseSound *>(m_pCmdDat);
                p->m_lSize = sizeof(SCmdPauseSound);
                p->m_lType = SYNTH_CMD_PAUSE_SOUND;
                p->m_lSndRef = rSource;
                m_pCmdDat += sizeof(SCmdPauseSound);
            }
            BuildFrame(rtPrioritized, rtPreAudiable, rtDeletedSources);
            SendCmdFrameBuffer();
        } else {
            REF rSource;
            RefRun RRun;
            (&rtDeletedSources)->RunInitNxtRef(&RRun);
            for (rSource = (&rtDeletedSources)->RunNxtRef(&RRun); RRun._RunPtr; rSource = (&rtDeletedSources)->RunNxtRef(&RRun)) {
                ZSoundObject *pSnd = g_pEngineData->SRefToPtr(rSource);
                if (pSnd) {
                    if (!pSnd->TestCon(SOUNDCON_PendingRemove)) {
                        if (!m_rtRemovedSources.Exists(rSource))
                            m_rtRemovedSources.Add(rSource);
                        pSnd->ChangeCon(SOUNDCON_PendingRemove, 0);
                    }
                } else {
                    if (!m_rtRemovedSources.Exists(rSource))
                        m_rtRemovedSources.Add(rSource);
                }
            }
        }
    }
    return true;
}

// 0x00160d98: ZDllSound::ProcessSynthCmdArray (1116 bytes)
void ZDllSound::ProcessSynthCmdArray() {
    SSynthCmdBase *pCmdArray = reinterpret_cast<SSynthCmdBase *>(GetSynthCmdArray());
    if (!pCmdArray)
        return;
    if (!FrameReady())
        return;
    while (pCmdArray->m_lType != SYNTH_CMD_END_MARKER) {
        switch (pCmdArray->m_lType) {
        case SYNTH_CMD_DVD_ERROR:
            g_DVDError = true;
            break;
        case SYNTH_CMD_SOURCE_UPDATED: {
            ZSoundObject *pObj = g_pEngineData->SRefToPtr(
                static_cast<SCmdSourceRef *>(pCmdArray)->m_lGeomRef);
            if (pObj) {
                pObj->ChangeCon(SOUNDCON_Bit18, 0);
                pObj->SetTimeLeft(pObj->GetTimeLeft() + 2.0f);
            }
            break;
        }
        case SYNTH_CMD_SOURCE_PREEMPTED: {
            ZSoundObject *pObj = g_pEngineData->SRefToPtr(
                static_cast<SCmdSourceRef *>(pCmdArray)->m_lGeomRef);
            if (pObj) {
                uint32 lLooping = pObj->TestConFlag(SOUNDCON_LoopingShift);
                if (lLooping)
                    break;
                bool bAllowRestart = false;
                uint32 lChainIdx = pObj->m_lChainIdxGroup;
                while (lChainIdx != ZREFALLOC_END && lChainIdx != 0) {
                    SRefLink *pLink = m_AllocRef.GetLink(lChainIdx);
                    lChainIdx = pLink->m_lNext;
                    ZSoundObject *pOther = g_pEngineData->SRefToPtr(pLink->m_rRef);
                    if (pOther && pOther != pObj && pOther->GetState() == STATE_PLAYING) {
                        bAllowRestart = true;
                        pObj->ChangeCon(SOUNDCON_Bit31, 0);
                    }
                }
                if (pObj->GetState() == STATE_DISABLED)
                    break;
                if (bAllowRestart)
                    break;
                pObj->SetState(STATE_DEPRICATED);
            }
            break;
        }
        case SYNTH_CMD_SOURCE_STARTED: {
            ZSoundObject *pObj = g_pEngineData->SRefToPtr(
                static_cast<SCmdSourceRef *>(pCmdArray)->m_lGeomRef);
            if (pObj && !(pObj->SoundCon & SOUNDCON_Bit31)) {
                pObj->SetLatency(g_pSysInterface->RealTime() - pObj->GetCreateTime());
                g_pSysInterface->RealTime();
                pObj->ChangeCon(0, SOUNDCON_Bit18);
                pObj->SetTimeLeft(pObj->GetTimeLeft() + pObj->m_fLatency - pObj->GetDelay() - 2.0f);
                pObj->NotifyStarted();
                if (pObj->SoundCon & SOUNDCON_NotifyStarted) {
                    FreeRefChain(pObj->m_lChainIdxNotifyStarted);
                    pObj->m_lChainIdxNotifyStarted = 0;
                }
            }
            break;
        }
        case SYNTH_CMD_SOURCE_METADATA_READY: {
            SCmdSourceMetadata *pCmdMeta = static_cast<SCmdSourceMetadata *>(pCmdArray);
            ZSoundObject *pObj = g_pEngineData->SRefToPtr(pCmdMeta->m_lGeomRef);
            if (pObj) {
                if (!pObj->m_pPoseData) {
                    pObj->m_pPoseData = GetMetaDataBuffer(pCmdMeta->m_lBufferIndex);
                    uint32 lChainIdx = pObj->m_lChainIdxNotifyStarted;
                    while (lChainIdx != ZREFALLOC_END && lChainIdx != 0) {
                        SRefLink *pLink = m_AllocRef.GetLink(lChainIdx);
                        lChainIdx = pLink->m_lNext;
                        ZGEOM *pReceiver = ZGEOM::RefToPtr(pLink->m_rRef);
                        if (pReceiver) {
                            SSourceStarted sMsg;
                            sMsg.lResourceIdentifier = pObj->m_rSound;
                            sMsg.rObject = pCmdMeta->m_lGeomRef;
                            pReceiver->SendCommand(m_msgNotifyMetaStreamReady, &sMsg, 0);
                        }
                    }
                    pObj->ChangeCon(SOUNDCON_Bit28, 0);
                } else {
                    pObj->m_pPoseData = GetMetaDataBuffer(pCmdMeta->m_lBufferIndex);
                }
            }
            break;
        }
        case SYNTH_CMD_SOURCE_BUFFER_ID: {
            ZSoundObject *pObj = g_pEngineData->SRefToPtr(
                static_cast<SCmdSourceRef *>(pCmdArray)->m_lGeomRef);
            if (pObj)
                pObj->SetBufferId(static_cast<SCmdSourceBufferId *>(pCmdArray)->m_lBufferId);
            break;
        }
        case SYNTH_CMD_SOURCE_OBSOLETE:
            break;
        case SYNTH_CMD_MEMSTREAM_CURSOR: {
            SCmdMemStreamCursor *pCursor = static_cast<SCmdMemStreamCursor *>(pCmdArray);
            if (!m_bMemStreamCursor || !m_bMemStream) {
                m_lMemStreamCursor = pCursor->m_lCursor;
                m_lMemStreamBytesPlayed = pCursor->m_lBytesPlayed;
                m_bMemStreamCursor = true;
            }
            break;
        }
        default:
            if (!ProcessSynthCmd(reinterpret_cast<const char *>(pCmdArray)))
                ZDebugBreak();
            break;
        }
        pCmdArray = reinterpret_cast<SSynthCmdBase *>(reinterpret_cast<char *>(pCmdArray) + pCmdArray->m_lSize);
    }
    SSynthCmdBase *pCmdEnd = reinterpret_cast<SSynthCmdBase *>(GetSynthCmdArray());
    if (pCmdEnd)
        pCmdEnd->m_lType = SYNTH_CMD_END_MARKER;
    SignalSoundEngineReady();
}

// 0x001611f4: ZDllSound::ProcessSynthCmd (8 bytes)
bool ZDllSound::ProcessSynthCmd(const char *pCmd) {
    return true;
}

// 0x001611fc: ZDllSound::IsPlayingMono (104 bytes)
bool ZDllSound::IsPlayingMono(uint32 lIdx) {
    ZPackedBase *pObj = GetPackedObject(lIdx);
    if (!pObj)
        return false;
    SWave *pWave = GetWave(pObj);
    return IsMonoWave(pWave);
}

// 0x00161264: ZDllSound::TransferMemStreamData (8 bytes)
void ZDllSound::TransferMemStreamData(char *pSource, int32 lWriteCursor) {}

// 0x0016126c: ZDllSound::MemStreamCreate (8 bytes)
bool ZDllSound::MemStreamCreate(char *pStreamSource) { return false; }

// 0x00161274: ZDllSound::MemStreamDestroy (56 bytes)
void ZDllSound::MemStreamDestroy() {
    ZMemStream *memStream = m_pMemStream;
    if (memStream) {
        delete memStream;
    }
    m_pMemStream = 0;
}

// 0x001612ac: ZDllSound::MemStreamPushData (60 bytes)
int32 ZDllSound::MemStreamPushData(char *pSource, int32 lLength) {
    if (m_pMemStream && m_bSynthInstalled) {
        return m_pMemStream->PushData(pSource, lLength);
    }
    return 1;
}

// 0x001612e8: ZDllSound::MemStreamBufferSize (8 bytes)
int32 ZDllSound::MemStreamBufferSize() { return 0; }

// 0x001612f0: ZMemStream::ZMemStream (52 bytes)
ZMemStream::ZMemStream() {
    m_lReadOffset = 0;
    m_lWriteOffset = 0;
    m_pBuffer = 0;
    m_lLoaded = 0;
    m_bPreLoaded = false;
    m_lBytesAvailable = 0;
    m_bGotHeader = false;
    m_lRingBufferSize = 0;
    m_lDestBufferSize = 0;
}

// 0x00161324: ZMemStream::GetData (344 bytes)
bool ZMemStream::GetData(int32 lRequestedBytes, char **ppContiguous, int32 *pContiguousBytes, char **ppWrapped, int32 *pWrappedBytes) {
    *ppContiguous = 0;
    *pContiguousBytes = 0;
    *ppWrapped = 0;
    *pWrappedBytes = 0;
    if (!m_bPreLoaded) {
        return false;
    }
    if (m_lBytesAvailable < lRequestedBytes) {
        char silence[0x400];
        const int32 lSilenceBytes = sizeof(silence);
        memset(silence, 0, sizeof(silence));
        int32 lMissingBytes = lRequestedBytes - m_lBytesAvailable;
        while (lMissingBytes > 0) {
            int32 lChunkBytes = static_cast<uint32>(lMissingBytes) <= lSilenceBytes ? lMissingBytes : lSilenceBytes;
            PushData(silence, lChunkBytes);
            lMissingBytes -= lChunkBytes;
        }
    }
    m_lBytesAvailable -= lRequestedBytes;
    int32 lContiguousBytes = m_lRingBufferSize - m_lReadOffset;
    int32 lReadOffset = m_lReadOffset;
    if (lRequestedBytes < lContiguousBytes) {
        m_lReadOffset = lReadOffset + lRequestedBytes;
        *ppContiguous = m_pBuffer + lReadOffset;
        *pContiguousBytes = lRequestedBytes;
    } else {
        *pContiguousBytes = lContiguousBytes;
        *ppContiguous = m_pBuffer + lReadOffset;
        *pWrappedBytes = lRequestedBytes - lContiguousBytes;
        m_lReadOffset = lRequestedBytes - lContiguousBytes;
        *ppWrapped = m_pBuffer;
    }
    if (m_lReadOffset == m_lRingBufferSize) {
        m_lReadOffset = 0;
    }
    return true;
}

// 0x0016147c: ZMemStream::PushData (308 bytes)
int32 ZMemStream::PushData(char *pSource, int32 lLength) {
    if (m_lLoaded >= m_lDestBufferSize)
        m_bPreLoaded = true;
    if (!m_bGotHeader) {
        m_bGotHeader = true;
        int32 lHeaderSize = ProcessHeader(pSource, lLength);
        pSource += lHeaderSize;
        lLength -= lHeaderSize;
    }
    if (m_lRingBufferSize - m_lBytesAvailable < lLength)
        return 0;
    int32 lContiguousBytes = m_lRingBufferSize - m_lWriteOffset;
    if (lLength < lContiguousBytes) {
        memcpy(m_pBuffer + m_lWriteOffset, pSource, lLength);
        m_lWriteOffset += lLength;
    } else {
        int32 lWrappedBytes = lLength - lContiguousBytes;
        if (lContiguousBytes)
            memcpy(m_pBuffer + m_lWriteOffset, pSource, lContiguousBytes);
        memcpy(m_pBuffer, pSource + lContiguousBytes, lWrappedBytes);
        m_lWriteOffset = lWrappedBytes;
    }
    if (m_lWriteOffset == m_lRingBufferSize)
        m_lWriteOffset = 0;
    m_lLoaded += lLength;
    m_lBytesAvailable += lLength;
    return 1;
}

// 0x001615b0: ZDllSound::GetListenerMode (12 bytes)
// The vtable slot 52 accessor returns the placement mode shared by all
// listeners; the global keeps its original int storage.
ZDllSound::EMode ZDllSound::GetListenerMode() {
    return static_cast<EMode>(g_iListenerMode);
}

// 0x001615bc: ZDllSound::InitListeners (104 bytes)
void ZDllSound::InitListeners() {
    EnableMultiListeners(false);
    for (int32 i = 0; i < AUDIO_LISTENER_COUNT; i++)
        m_Listeners[i].bActive = false;
    SetDefaultCameraListener();
    m_pListenerGeomPlayer = 0;
}

// 0x00161624: ZDllSound::ListenerDisable (36 bytes)
bool ZDllSound::ListenerDisable(int32 lListener) {
    bool disabled = false;
    if (lListener < AUDIO_LISTENER_COUNT) {
        m_Listeners[lListener].bActive = false;
        disabled = true;
    }
    return disabled;
}

// 0x00161648: ZDllSound::ListenerEnable (48 bytes)
bool ZDllSound::ListenerEnable(int32 lListener, REF rDir, REF rPos) {
    if (lListener == AUDIO_LISTENER_COUNT) {
        return false;
    }
    m_Listeners[lListener].rDirObj = rDir;
    m_Listeners[lListener].rPosObj = rPos;
    m_Listeners[lListener].bActive = true;
    return true;
}

// 0x00161678: ZDllSound::ShowBuildId (12 bytes)
void ZDllSound::ShowBuildId() {
    char szDebugText[0x10];
}

// 0x00161684: ZDllSound::SetDefaultCameraListener (144 bytes)
void ZDllSound::SetDefaultCameraListener() {
    if (g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->GetCamera(0))
        SetCameraListener(*ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
    else
        m_pListenerGeomCamera = 0;
}

// 0x00161714: ZDllSound::SaveObject (176 bytes)
void ZDllSound::SaveObject(IOutputSerializerStream &_stream) {
    m_PackedData.Serialize(_stream);
    REF rTemp = m_pListenerGeomPlayer->GetRef();
    _stream.Exchange("Cam1", rTemp);
    rTemp = m_pListenerGeomCamera->GetRef();
    _stream.Exchange("Cam2", rTemp);
    _stream.ExchangeArray("Sources", &m_rtSources, 1);
    if (m_pEventController)
        m_pEventController->Save(_stream);
    m_ObjectManager.Save(_stream);
}

// 0x001617c4: ZDllSound::LoadObject (216 bytes)
void ZDllSound::LoadObject(IInputSerializerStream &_stream) {
    m_lFrameCount = 0;
    Audio::Events::Event_FrameUpdate.RemoveReceivers();
    m_PackedData.Serialize(_stream);
    REF rTemp = 0;
    _stream.Exchange("Cam1", rTemp);
    m_pListenerGeomPlayer = ZGEOM::RefToPtr(rTemp);
    rTemp = 0;
    _stream.Exchange("Cam2", rTemp);
    m_pListenerGeomCamera = ZGEOM::RefToPtr(rTemp);
    _stream.ExchangeArray("Sources", &m_rtSources, 1);
    if (m_pEventController)
        m_pEventController->Load(_stream);
    m_AllocRef.Initialize();
    m_ObjectManager.Load(_stream);
    m_bPaused = false;
}

// 0x0016189c: __static_initialization_and_destruction_0 (360 bytes)

// 0x00161a04: global constructors keyed to lStartMetaData (28 bytes)

// 0x00161a20: global destructors keyed to lStartMetaData (28 bytes)

// 0x0043de40: TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::RemoveReceivers (104 bytes)
// The receiver release is the template body in common/basic/zstructevent.h.

// 0x0043dea8: TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::operator() (220 bytes)
template void TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::operator()(StructEvent::empty &_parameter);

// 0x0043df84: ISerializerStream::ExchangeArray<REFTAB32> (88 bytes)
template <> void ISerializerStream::ExchangeArray<REFTAB32>(const char *name, REFTAB32 *data, const uint32 amount) {
    ExchangeArray(GetToken(name), data, amount);
}

// 0x0043dfdc: TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::_RemoveEvents (348 bytes)
template <class EventType, template <class, class> class ContainerType, template <class> class Allocator>
void TStructEvent<EventType, ContainerType, Allocator>::_RemoveEvents() {
    IStructEventCall *removeThese = 0;
    IStructEventCall **pEnd = std::remove(m_EventCalls.begin(), m_EventCalls.end(), removeThese);
    m_EventCalls.erase(pEnd, m_EventCalls.end());
}

// 0x0043de10: non-virtual thunk to ZDllSound::SaveObject(IOutputSerializerStream&) (24 bytes)
// The non-virtual thunk is emitted with ZDllSound::SaveObject, the second
// base's override it forwards to.

// 0x0043de28: non-virtual thunk to ZDllSound::LoadObject(IInputSerializerStream&) (24 bytes)
// The non-virtual thunk is emitted with ZDllSound::LoadObject, the second
// base's override it forwards to.

// 0x0043e138: std::find<IStructEventCall**, IStructEventCall*> (32 bytes)
template IStructEventCall **std::find<IStructEventCall **, IStructEventCall *>(IStructEventCall **, IStructEventCall **, IStructEventCall *const &);

// 0x0043e158: std::__find<IStructEventCall**, IStructEventCall*> (208 bytes)
template IStructEventCall **std::__find<IStructEventCall **, IStructEventCall *>(IStructEventCall **, IStructEventCall **, IStructEventCall *const &, const std::random_access_iterator_tag &);

// 0x0043e250: ZSoundDllBase::Init2 (8 bytes)
void ZSoundDllBase::Init2() {}

// 0x0043e2f8: ZSoundDllBase::SetDefaultEnv (8 bytes)
void ZSoundDllBase::SetDefaultEnv(REF rRoom) {}

// 0x0043e300: ZSoundDllBase::SetTemporaryEnv (8 bytes)
void ZSoundDllBase::SetTemporaryEnv(REF rEnv) {}

// 0x0043e308: ZSoundDllBase::SetPlayerListener (8 bytes)
void ZSoundDllBase::SetPlayerListener(ZGEOM &) {}

// 0x0043e310: ZSoundDllBase::SetCameraListener (8 bytes)
void ZSoundDllBase::SetCameraListener(ZGEOM &) {}

// 0x0043e318: ZSoundDllBase::SetDefaultCameraListener (8 bytes)
void ZSoundDllBase::SetDefaultCameraListener() {}

// 0x0043e320: ZSoundDllBase::SetMusicController (8 bytes)
void ZSoundDllBase::SetMusicController(ZMusicControllerBase *) {}

// 0x0043e328: ZMemStream::ProcessHeader (8 bytes)
int32 ZMemStream::ProcessHeader(char *pSourceData, int32 lDataLength) { return 0; }

// 0x0043e330: ZDllSound::ResetSynth (8 bytes)
void ZDllSound::ResetSynth() {}

// 0x0043e338: ZDllSound::InitSoundPack (8 bytes)
void ZDllSound::InitSoundPack() {}

// 0x0043e340: ZDllSound::InitSoundPackPS2 (8 bytes)
void ZDllSound::InitSoundPackPS2() {}

// 0x0043e348: ZDllSound::InitSoundPackXBox (8 bytes)
void ZDllSound::InitSoundPackXBox() {}

// 0x0043e350: ZDllSound::InitSoundPackGC (8 bytes)
void ZDllSound::InitSoundPackGC() {}

// 0x0043e358: ZDllSound::InitSoundPackXenon (8 bytes)
void ZDllSound::InitSoundPackXenon() {}

// 0x0043e360: ZDllSound::InstallWavesWait (56 bytes)
void ZDllSound::InstallWavesWait() {
    while (!SynthModuleReady()) {
    }
}

// 0x0043e398: ZDllSound::RegisterAudioEvents (12 bytes)
void ZDllSound::RegisterAudioEvents(SAudioEvent *pEventArray, SAudioEventNoiseLevel *pNoiseLevelArray) {
    m_pEventArray = pEventArray;
    m_pNoiseLevelArray = pNoiseLevelArray;
}

// 0x0043e3a4: ZDllSound::TEMPCALCSOUNDGRAPH (8 bytes)
char *ZDllSound::TEMPCALCSOUNDGRAPH(uint32 *lSoundGraphDataSize) { return 0; }

// 0x0043e3ac: ZDllSound::MuteAllWaves (8 bytes)
void ZDllSound::MuteAllWaves(float fFadeTime) {}

// 0x0043e3b4: ZDllSound::GetGraph (8 bytes)
ZSoundGraph *ZDllSound::GetGraph() {
    return m_pSoundGraph;
}

// 0x0043e3bc: ZDllSound::IsDVDReady (8 bytes)
// The mangled symbol carries no const qualifier. The base-platform body only
// returns zero; the PS2 subclass performs the actual drive query.
int32 ZDllSound::IsDVDReady() {
    return 0;
}

// 0x0043e3c4: ZDllSound::SendDVDReadyRequest (8 bytes)
void ZDllSound::SendDVDReadyRequest() {}

// 0x0043e3cc: ZDllSound::SendDVDUnlockRequest (8 bytes)
void ZDllSound::SendDVDUnlockRequest() {}

// 0x0043e3d4: ZDllSound::IsPaused (8 bytes)
bool ZDllSound::IsPaused() const {
    return m_bPaused;
}

// 0x0043e3dc: ZDllSound::EnableDiscWarning (12 bytes)
void ZDllSound::EnableDiscWarning(bool bEnable) {
    m_bEnableDiscWarning = bEnable;
}

// 0x0043e3e8: ZDllSound::GetMemStreamPlayCursor (8 bytes)
int32 ZDllSound::GetMemStreamPlayCursor() {
    return 0;
}

// 0x0043e3f0: ZDllSound::InitAudioStream (8 bytes)
void ZDllSound::InitAudioStream() {}

// 0x0043e3f8: ZDllSound::StartAudioStream (8 bytes)
void ZDllSound::StartAudioStream() {}

// 0x0043e400: ZDllSound::StopAudioStream (8 bytes)
void ZDllSound::StopAudioStream() {}

// 0x0043e408: ZDllSound::RunAudioStream (8 bytes)
bool ZDllSound::RunAudioStream() { return false; }

// 0x0043e410: ZDllSound::GetSynthCmdArray (8 bytes)
// The base sound DLL has no synthesizer, so it exposes no command array; the
// PS2 adapter overrides vtable slot 130 with its own static command buffer.
char *ZDllSound::GetSynthCmdArray() {
    return 0;
}

// 0x0043e418: ZDllSound::ResetSynthReady (8 bytes)
void ZDllSound::ResetSynthReady() {}

// 0x0043e420: ZDllSound::SignalSoundEngineReady (8 bytes)
void ZDllSound::SignalSoundEngineReady() {}

// 0x0043e428: ZDllSound::FrameReady (8 bytes)
bool ZDllSound::FrameReady() { return true; }

// 0x0043e430: ZDllSound::EnableMultiListeners (12 bytes)
void ZDllSound::EnableMultiListeners(bool bOnOff) {
    m_bMultiListener = bOnOff;
}

// 0x0043e43c: ZDllSound::DeleteSnd (24 bytes)
void ZDllSound::DeleteSnd(SREF lKey) { m_ObjectManager.FreeObject(lKey); }

// 0x0043e454: ZDllSound::DeleteSoundPtr (44 bytes)
void ZDllSound::DeleteSoundPtr(ZSoundObject *pObj) {
    if (pObj)
        DeleteSnd(pObj->m_lKey);
}

// 0x0043e480: ZDllSound::SetPlayerListener (8 bytes)
void ZDllSound::SetPlayerListener(ZGEOM &_geom) { m_pListenerGeomPlayer = &_geom; }

// 0x0043e488: ZDllSound::GetPlayerListener (8 bytes)
ZGEOM *ZDllSound::GetPlayerListener() {
    return m_pListenerGeomPlayer;
}

// 0x0043e490: ZDllSound::SetCameraListener (8 bytes)
void ZDllSound::SetCameraListener(ZGEOM &_geom) { m_pListenerGeomCamera = &_geom; }

// 0x0043e498: ZDllSound::GetCameraListener (8 bytes)
ZGEOM *ZDllSound::GetCameraListener() {
    return m_pListenerGeomCamera;
}

// 0x0043e4a0: ZDllSound::SetMusicController (8 bytes)
void ZDllSound::SetMusicController(ZMusicControllerBase *pMusicController) { m_pMusicController = pMusicController; }

// 0x0043e4a8: ZDllSound::GetMusicController (8 bytes)
ZMusicControllerBase *ZDllSound::GetMusicController() {
    return m_pMusicController;
}

// 0x0043e4b0: ZDllSound::SRefToPtr (24 bytes)
ZSoundObject *ZDllSound::SRefToPtr(SREF lKey) { return m_ObjectManager.ConvRefToPtr(lKey); }

// 0x0043e4c8: ZDllSound::SPtrToRef (20 bytes)
SREF ZDllSound::SPtrToRef(ZSoundObject *pObj) { return pObj ? pObj->m_lKey : 0; }

// 0x0043e4dc: std::vectorS<Audio::ZPackedData::ZCheckSum::Entry, 1000u>::resize (20 bytes)
template void std::vectorS<Audio::ZPackedData::ZCheckSum::Entry, 1000>::resize(unsigned int);

// 0x0043e4f0: std::fill<Audio::ZPackedData::ZCheckSum::Entry*, Audio::ZPackedData::ZCheckSum::Entry> (56 bytes)
template void std::fill<Audio::ZPackedData::ZCheckSum::Entry *, Audio::ZPackedData::ZCheckSum::Entry>(Audio::ZPackedData::ZCheckSum::Entry *, Audio::ZPackedData::ZCheckSum::Entry *, const Audio::ZPackedData::ZCheckSum::Entry &);

// 0x0043e528: std::__copy<Audio::ZPackedData::ZCheckSum::Entry const*, Audio::ZPackedData::ZCheckSum::Entry*, int> (72 bytes)
template Audio::ZPackedData::ZCheckSum::Entry *std::__copy<const Audio::ZPackedData::ZCheckSum::Entry *, Audio::ZPackedData::ZCheckSum::Entry *, int>(const Audio::ZPackedData::ZCheckSum::Entry *, const Audio::ZPackedData::ZCheckSum::Entry *, Audio::ZPackedData::ZCheckSum::Entry *, const std::random_access_iterator_tag &, int *);

