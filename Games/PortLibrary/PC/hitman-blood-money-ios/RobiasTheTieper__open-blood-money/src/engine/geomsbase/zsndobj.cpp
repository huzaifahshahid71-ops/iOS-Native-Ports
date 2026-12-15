#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiotypes/audiotype_group.h"
#include "engine/audio/soundobject_controllers.h"
#include "engine/eventsbase/audio/soundlimiter.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/enginedata/eventbuffer.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/replaceable.h"
template <> void ISerializerStream::Exchange<char>(ZToken token, char &data);

typedef float V4[4];

template SWave *ZDllSound::GetPackedObjectAs<ZAudioType<(ZAudioTypes::EType)4>::ZPacked>(uint32);
template ZAudioType<ZAudioTypes::Group>::ZPacked *
    ZDllSound::GetPackedObjectAs<ZAudioType<ZAudioTypes::Group>::ZPacked>(uint32);

// 0x00193cac: ZSoundObject::ZSoundObject (172 bytes)
ZSoundObject::ZSoundObject() {
    m_fFade_StartTime = 0.0f;
    m_dwPriority = 2;
    m_lActiveSlaves = 0;
    m_fFade_Interval = 0.0f;
    m_fFade_Destination = 0.0f;
    m_fTimeLeft = m_fFade_StartTime;
    m_fDelay = m_fFade_StartTime;
    m_fStartOffset = m_fFade_StartTime;
    m_lCurrentSeqIndex = 0;
    m_eState = STATE_IDLE;
    vreset(m_vLocalPos);
    m_pPoseData = 0;
    vreset(m_vPosition);
    m_pGroup = 0;
    vreset(m_vLocalOrient);
    m_rMaster = 0;
    SoundCon = 0;
    m_rSound = 0;
    m_lOrigSound = 0;
    m_fCreateTime.secs = 0;
    m_eSourceType = ZAudioTypes::Base;
    zmath::vset(m_vOrientation, 0.0f, 0.0f, 1.0f);
    ResetPathes();
}

// 0x00193d58: ZSoundObject::~ZSoundObject (52 bytes)
ZSoundObject::~ZSoundObject() {
    Destructor();
    Finalize();
    m_Hooks.clear();
    return;
}

// 0x00193d8c: ZSoundObject::operator delete (60 bytes)
void ZSoundObject::operator delete(void *Ptr) {
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->DeleteSoundPtr(static_cast<ZSoundObject *>(Ptr));
}

// 0x00193dc8: ZSoundObject::Initalize (168 bytes)
void ZSoundObject::Initalize() {
    int32 lPitch = m_lPitch;
    m_fFade_StartTime = 0.0f;
    m_lPitch = 0;
    SoundCon = (SoundCon & ~SOUNDCON_DistanceDelay) | SOUNDCON_AutoDelete | SOUNDCON_Bit2 | SOUNDCON_Bit5;
    m_iVolume = 100;
    m_lChainIdxCanPlayIn = 0;
    m_lChainIdxDontPlayIn = 0;
    m_lChainIdxNotifyTab = 0;
    m_lChainIdxSlaves = 0;
    m_lChainIdxGroup = 0;
    m_pGroup = 0;
    m_fFade_Interval = 0.0f;
    m_fFade_Destination = 0.0f;
    m_fDelay = m_fFade_StartTime;
    m_fPrio = m_fFade_StartTime;
    m_fVolumeDistance = 1.0f;
    m_fVolumeAttenuation[0] = 1.0f;
    m_fVolumeAttenuation[1] = 1.0f;
    m_lLoops = 0;
    m_fInnerConeAngle = 360.0f;
    m_OuterConeVolume = 0;
    m_fLPCutOffFreq = m_fFade_StartTime;
    m_lPan = 0;
    m_rGeomRef = 0;
    m_eSourceType = ZAudioTypes::Base;
    m_fStartOffset = m_fFade_StartTime;
    m_lDeltaPitch = -lPitch;
    m_fOuterConeAngle = 360.0f;
}

// 0x00193e70: ZSoundObject::Destructor (64 bytes)
void ZSoundObject::Destructor() {
    Stopped();
    if (m_pControllers)
        m_pControllers->Clear();
}

// 0x00193eb0: ZSoundObject::Finalize (708 bytes)
void ZSoundObject::Finalize() {
    if (!g_pSysInterface->m_pSoundDll)
        return;
    if (g_pSysInterface->m_pSoundDll->IsClosing())
        return;
    if (m_rGeomRef) {
        ZSNDOBJ *pSndObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(m_rGeomRef));
        if (pSndObj) {
            pSndObj->m_rZSoundRef = 0;
            pSndObj->Delete();
        }
    }
    if (m_rMaster) {
        ZSoundObject *pMaster = g_pEngineData->SRefToPtr(m_rMaster);
        if (pMaster)
            pMaster->m_lActiveSlaves--;
    }
    if (m_lChainIdxNotifyTab && m_rSound) {
        SSndMsg sMsg;
        sMsg.rSound = m_rSound;
        sMsg.rObject = g_pEngineData->SPtrToRef(this);
        sMsg.bPreempted = true;
        if (m_fTimeLeft < 0.1f)
            sMsg.bPreempted = false;
        g_pSysInterface->m_pSoundDll->NotifyStopped(m_lChainIdxNotifyTab, &sMsg);
    }
    if (m_lChainIdxNotifyTab)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxNotifyTab);
    if (m_lChainIdxCanPlayIn)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxCanPlayIn);
    if (m_lChainIdxDontPlayIn)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxDontPlayIn);
    if (m_lChainIdxNotifyStarted)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxNotifyStarted);
    if (m_lChainIdxSlaves)
        g_pSysInterface->m_pSoundDll->DeleteRefChain(m_lChainIdxSlaves);
    SRefLink *p = g_pSysInterface->m_pSoundDll->m_AllocRef.GetLink(m_lChainIdxGroup);
    uint32 lChainIdx = 0;
    while (p) {
        if (p->m_rRef && p->m_rRef != m_lKey) {
            lChainIdx = g_pSysInterface->m_pSoundDll->AddToRefChain(lChainIdx, p->m_rRef);
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(p->m_rRef);
            if (pSource)
                pSource->m_lChainIdxGroup = lChainIdx;
        }
        p = g_pSysInterface->m_pSoundDll->m_AllocRef.GetLink(p->m_lNext);
    }
    if (m_lChainIdxGroup)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxGroup);
    m_lChainIdxNotifyTab = 0;
    m_lChainIdxCanPlayIn = 0;
    m_lChainIdxDontPlayIn = 0;
    m_lChainIdxNotifyStarted = 0;
    m_lChainIdxSlaves = 0;
    m_lChainIdxGroup = 0;
}

// 0x00194174: ZSoundObject::Exchange (1536 bytes)
void ZSoundObject::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_rSound);
    stream.Exchange(ZToken::Void, m_lOrigSound);
    stream.ExchangeArray(ZToken::Void, m_vBFormat, 4);
    stream.ExchangeArray(ZToken::Void, m_vLocalPos, 3);
    stream.ExchangeArray(ZToken::Void, m_vLocalOrient, 3);
    stream.Exchange(ZToken::Void, m_rGeomRef);
    stream.Exchange(ZToken::Void, m_rParent);
    stream.Exchange(ZToken::Void, m_rMaster);
    stream.Exchange(ZToken::Void, m_lKey);
    stream.Exchange(ZToken::Void, m_lActiveSlaves);
    stream.Exchange(ZToken::Void, SoundCon);
    stream.Exchange(ZToken::Void, m_lDeltaPitch);
    stream.Exchange(ZToken::Void, m_lPitch);
    stream.Exchange(ZToken::Void, m_lPan);
    stream.Exchange(ZToken::Void, m_fInnerConeAngle);
    stream.Exchange(ZToken::Void, m_fOuterConeAngle);
    stream.Exchange(ZToken::Void, m_fLPCutOffFreq);
    stream.Exchange(ZToken::Void, m_fMinDist);
    stream.Exchange(ZToken::Void, m_fMinDistFactor);
    stream.Exchange(ZToken::Void, m_fMaxDist);
    stream.Exchange(ZToken::Void, m_fFade_StartTime);
    stream.Exchange(ZToken::Void, m_fFade_Interval);
    stream.Exchange(ZToken::Void, m_fFade_Destination);
    stream.Exchange(ZToken::Void, m_fLatency);
    stream.ExchangeArray(ZToken::Void, m_fVolumeAttenuation, 2);
    stream.Exchange(ZToken::Void, m_fVolumeDistance);
    stream.Exchange(ZToken::Void, m_lCurrentSeqIndex);
    stream.Exchange(ZToken::Void, m_lChainIdxGroup);
    uint8 c = m_eSourceType;
    stream.Exchange(ZToken::Void, c);
    m_eSourceType = static_cast<ZAudioTypes::EType>(c);
    stream.Exchange(ZToken::Void, m_dwPriority);
    stream.Exchange(ZToken::Void, m_iMaxDistModel);
    stream.Exchange(ZToken::Void, m_OuterConeVolume);
    stream.Exchange(ZToken::Void, m_lLoops);
    stream.Exchange(ZToken::Void, m_iVolume);
    stream.Exchange(ZToken::Void, m_lLowpassPct);
    if (stream.IsSaving()) {
        int32 iGroup = 0;
        if (m_pGroup)
            iGroup = m_pGroup->AsIndex();
        stream.Exchange(ZToken::Void, iGroup);
        float fTimeLeft = m_fTimeLeft;
        float fStartOffset = m_fStartOffset;
        float fDelay = m_fDelay;
        TIMETYPE fCreateTime = m_fCreateTime;
        ESoundObject_State lState;
        if (SoundCon & SOUNDCON_ResumeOnLoad) {
            if (SoundCon & SOUNDCON_Paused) {
                float fElapsed = TIMETYPE(g_pSysInterface->m_pSoundDll->m_fPauseTime) - TIMETYPE(fCreateTime) - m_fLatency;
                fStartOffset = fast_mod(fElapsed + m_fStartOffset, GetWaveLength());
            } else {
                fStartOffset = fast_mod(GetCurrentPlayPosition(), GetWaveLength());
            }
            fCreateTime = g_pSysInterface->RealTime();
            fDelay = 0.0f;
            fTimeLeft = GetWaveLength() - fStartOffset;
            lState = STATE_PENDING;
        } else if (SoundCon & SOUNDCON_RestartOnLoad) {
            fCreateTime = g_pSysInterface->RealTime();
            fTimeLeft = GetWaveLength();
            lState = STATE_PENDING;
            fStartOffset = 0.0f;
        } else {
            lState = TestConFlag(SOUNDCON_LoopingShift) ? STATE_PENDING : STATE_DEPRICATED;
        }
        stream.Exchange(ZToken::Void, fDelay);
        stream.Exchange(ZToken::Void, fCreateTime.secs);
        stream.Exchange(ZToken::Void, fTimeLeft);
        stream.Exchange(ZToken::Void, fStartOffset);
        uint8 cState = lState;
        stream.Exchange(ZToken::Void, cState);
    } else if (stream.IsLoading()) {
        int32 iGroup = 0;
        stream.Exchange(ZToken::Void, iGroup);
        m_pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<ZAudioType<ZAudioTypes::Group>::ZPacked>(iGroup);
        stream.Exchange(ZToken::Void, m_fDelay);
        stream.Exchange(ZToken::Void, m_fCreateTime.secs);
        stream.Exchange(ZToken::Void, m_fTimeLeft);
        stream.Exchange(ZToken::Void, m_fStartOffset);
        uint8 cState;
        stream.Exchange(ZToken::Void, cState);
        m_eState = static_cast<ESoundObject_State>(cState);
        m_pPoseData = 0;
        SoundCon &= ~SOUNDCON_Paused;
        m_lNumPathes = 0;
        m_lBufferId = -1;
    }
    m_pControllers->Exchange(stream);
}

// 0x00194774: ZSoundObject::PlayFrom (264 bytes)
void ZSoundObject::PlayFrom(SSound &_sound) {
    SetSoundIdx(_sound.AsIndex());
    UpdateExistingSound();
    m_lDeltaPitch = 0;
    TIMETYPE fCreateTime = g_pSysInterface->RealTime();
    m_fCreateTime = fCreateTime;
    uint8 lLoops = m_lLoops;
    if (lLoops == 0)
        lLoops = 1;
    float fDuration = g_pSysInterface->m_pSoundDll->GetWaveDuration(m_rSound) * lLoops;
    int32 iPitch = m_lPitch;
    if (m_pGroup)
        iPitch = int32(float(iPitch) + m_pGroup->GetPitch());
    float fPitch = g_pSysInterface->m_pSoundDll->GetPitchChange(iPitch);
    float fTime = fDuration / fPitch;
    float fTimeLeft = 0.3f;
    if (fTimeLeft < fTime)
        fTimeLeft = fTime;
    SetTimeLeft(fTimeLeft);
}

// 0x0019487c: ZSoundObject::UpdateExistingSound (404 bytes)
void ZSoundObject::UpdateExistingSound() {
    const SSound *pSound = GetPackedSound(eCurrent);
    if (pSound->m_lFlags & SSound::FLAG_LOOPING)
        SetLooping(true);
    else
        ChangeCon(0, SOUNDCON_Looping);
    SetLoops(pSound->GetLoops());
    SetVolume(pSound->GetVolume());
    SetVolumeAttenuation(1.0f, 0);
    SetDistanceFromVolume(*pSound);
    m_iMaxDistModel = pSound->GetMaxDistanceModel();
    int32 lPitch = pSound->GetPitch();
    m_lDeltaPitch = lPitch - m_lPitch;
    m_fMinDistFactor = 1.0f;
    SetOuterConeVolume(pSound->GetOuterConeVolume());
    m_lPitch = lPitch;
    SetCone(pSound->GetInnerConeAngle(), pSound->GetOuterConeAngle());
    SetCutOffFrequency(pSound->GetLPCutOffFreq());
    m_eSourceType = pSound->GetSourceType();
}

// 0x00194a10: ZSoundObject::CopyControllersFrom (312 bytes)
void ZSoundObject::CopyControllersFrom(ZPackedBase &_playable, bool _deleteExisting) {
    if (_playable.GetControllerCount() == 0) {
        if (_deleteExisting)
            GetControllers().Clear();
        return;
    }
    if (_deleteExisting)
        GetControllers().Clear();
    if (GetControllers().Exists(_playable))
        return;
    uint8 i = 0;
    while (i < _playable.GetControllerCount()) {
        IAudioControllerType::ZPacked *pBase =
            static_cast<IAudioControllerType::ZPacked *>(_playable.GetControllerAtIndex(i++));
        if (!pBase)
            return;
        int32 type = pBase->m_Type;
        if (type >= ZAudioControllerTypes::LastEntry || type == ZAudioControllerTypes::Base || type < 0)
            return;
        IAudioControllerType *pControllerType =
            ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase>::Instance().Types[type];
        if (!pControllerType)
            continue;
        IAudioControllerType::ZUpdater::ZValues values;
        values.m_pPacked = &_playable;
        values.m_pPackedController = pBase;
        values.m_pSoundObject = this;
        pControllerType->SetUpdaterValues(values);
        IAudioControllerType::ZUpdater *pUpdater = pControllerType->GetNewUpdater();
        if (pUpdater && pUpdater->GetType() == type)
            GetControllers().Add(_playable, pUpdater);
    }
}

// 0x00194b48: ZSoundObject::Start (468 bytes)
bool ZSoundObject::Start() {
    if (SoundCon & SOUNDCON_Active)
        return false;
    SREF rSound = g_pEngineData->SPtrToRef(this);
    TIMETYPE fCreateTime = g_pSysInterface->RealTime();
    m_fCreateTime = fCreateTime;
    SetState(STATE_IDLE);
    UpdateWorldTrans();
    ChangeCon(0, SOUNDCON_FadingIn | SOUNDCON_FadingOut);
    m_fFade_StartTime = 0.0f;
    m_fFade_Interval = 0.0f;
    m_fFade_Destination = 0.0f;
    if (!g_pSysInterface->m_pSoundDll->AddNewPlayBuffer(rSound))
        return false;
    m_pControllers->CallEvent(&IAudioControllerType::ZUpdater::PreInit);
    if (!(SoundCon & SOUNDCON_Active))
        return false;
    m_pControllers->CallEvent(&IAudioControllerType::ZUpdater::Init);
    if (!(SoundCon & SOUNDCON_Active))
        return false;
    m_Hooks();
    m_Hooks.clear();
    if (!(SoundCon & SOUNDCON_Active))
        return false;
    if (!m_pGroup)
        m_pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<ZAudioType<ZAudioTypes::Group>::ZPacked>(
            g_pSysInterface->m_pSoundDll->GetPackedInfo()->m_DefaultGroup);
    if (m_pGroup) {
        g_pSysInterface->m_pSoundDll->CalcPriority(this);
        if (!m_pGroup->RegisterSound(*this))
            return false;
    }
    return true;
}

// 0x00194d1c: ZSoundObject::Stop (84 bytes)
bool ZSoundObject::Stop() {
    Stopped();
    g_pSysInterface->m_pSoundDll->RemovePlayBuffer(g_pEngineData->SPtrToRef(this));
    return true;
}

// 0x00194d70: ZSoundObject::Stopped (184 bytes)
void ZSoundObject::Stopped() {
    RemoveSlaves();
    if (m_pControllers) {
        m_pControllers->CallEvent(&IAudioControllerType::ZUpdater::End);
        ZPackedBase *pPlayable = g_pSysInterface->m_pSoundDll->GetPackedObject(m_lOrigSound);
        if (pPlayable)
            m_pControllers->RemoveAllExcept(*pPlayable);
    }
    m_rSound = m_lOrigSound;
    if (m_pGroup)
        m_pGroup->UnregisterSound(*this);
    m_pGroup = 0;
    float fFadeTime = 0.0f;
    m_fTimeLeft = fFadeTime;
    m_fFade_StartTime = fFadeTime;
    m_fFade_Interval = fFadeTime;
    m_fFade_Destination = fFadeTime;
    ChangeCon(0, SOUNDCON_FadingIn | SOUNDCON_FadingOut);
}

// 0x00194e28: ZSoundObject::SetSoundIdx (104 bytes)
void ZSoundObject::SetSoundIdx(int32 _index) {
    if (_index == m_rSound)
        return;
    m_rSound = _index;
    ZPackedBase *pPacked = g_pSysInterface->m_pSoundDll->GetPackedObject(_index);
    if (pPacked)
        CopyControllersFrom(*pPacked, false);
}

// 0x00194e90: ZSoundObject::ChangeSoundIndex (188 bytes)
void ZSoundObject::ChangeSoundIndex(int32 _index) {
    if (_index) {
        SSound *pSound = static_cast<SSound *>(
            g_pSysInterface->m_pSoundDll->GetPlayableSound(_index, this));
        if (pSound) {
            PlayFrom(*pSound);
            if (m_fTimeLeft > 0.0f) {
                TIMETYPE fCreateTime = g_pSysInterface->RealTime();
                m_fCreateTime = fCreateTime;
                float fDuration = g_pSysInterface->m_pSoundDll->GetWaveDuration(m_rSound);
                m_fTimeLeft = fDuration < 0.3f ? 0.3f : fDuration;
            }
        }
    } else {
        Stop();
    }
}

// 0x00194f4c: ZSoundObject::AddCanPlayIn (84 bytes)
void ZSoundObject::AddCanPlayIn(REF rGeom) {
    m_lChainIdxCanPlayIn = g_pSysInterface->m_pSoundDll->AddToRefChain(m_lChainIdxCanPlayIn, rGeom);
    SoundCon |= 1;
}

// 0x00194fa0: ZSoundObject::AddDontPlayIn (84 bytes)
void ZSoundObject::AddDontPlayIn(REF rGeom) {
    m_lChainIdxDontPlayIn = g_pSysInterface->m_pSoundDll->AddToRefChain(m_lChainIdxDontPlayIn, rGeom);
    SoundCon |= 1;
}

// 0x00194ff4: ZSoundObject::AddNotifyTarget (76 bytes)
void ZSoundObject::AddNotifyTarget(REF rGeom) {
    if (rGeom)
        m_lChainIdxNotifyTab = g_pSysInterface->m_pSoundDll->AddToRefChain(m_lChainIdxNotifyTab, rGeom);
}

// 0x00195040: ZSoundObject::AddSlave (72 bytes)
void ZSoundObject::AddSlave(SREF rSlave) {
    m_lChainIdxSlaves = g_pSysInterface->m_pSoundDll->AddToRefChain(m_lChainIdxSlaves, rSlave);
}

// 0x00195088: ZSoundObject::RemoveSlaves (84 bytes)
void ZSoundObject::RemoveSlaves() {
    if (g_pSysInterface->m_pSoundDll && m_lChainIdxSlaves) {
        g_pSysInterface->m_pSoundDll->DeleteRefChain(m_lChainIdxSlaves);
        m_lChainIdxSlaves = 0;
    }
}

// 0x001950dc: ZSoundObject::NotifyStarted (108 bytes)
void ZSoundObject::NotifyStarted() {
    if (!m_lChainIdxNotifyStarted || !m_rSound)
        return;
    SSourceStarted started;
    started.lResourceIdentifier = m_rSound;
    started.rObject = g_pEngineData->SPtrToRef(this);
    g_pSysInterface->m_pSoundDll->NotifyStarted(m_lChainIdxNotifyStarted, &started);
}

// 0x00195148: ZSoundObject::AddNotifyStarted (72 bytes)
void ZSoundObject::AddNotifyStarted(REF rGeom) {
    m_lChainIdxNotifyStarted = g_pSysInterface->m_pSoundDll->AddToRefChain(m_lChainIdxNotifyStarted, rGeom);
}

// 0x00195190: ZSoundObject::RemoveAllNotifyTargets (120 bytes)
void ZSoundObject::RemoveAllNotifyTargets() {
    if (m_lChainIdxNotifyTab)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxNotifyTab);
    if (m_lChainIdxNotifyStarted)
        g_pSysInterface->m_pSoundDll->FreeRefChain(m_lChainIdxNotifyStarted);
    m_lChainIdxNotifyTab = 0;
    m_lChainIdxNotifyStarted = 0;
}

// 0x00195208: ZSoundObject::UpdateWorldTrans (172 bytes)
void ZSoundObject::UpdateWorldTrans() {
    ZGEOM *pParent = ZGEOM::RefToPtr(m_rParent);
    if (!pParent)
        return;
    vcopy(m_vPosition, m_vLocalPos);
    vcopy(m_vOrientation, m_vLocalOrient);
    pParent->GetRootPoint(m_vPosition);
    pParent->GetRootVect(m_vOrientation);
}

// 0x001952b4: ZSoundObject::GetCurrentRoom (244 bytes)
OBM_FN ZROOM *ZSoundObject::GetCurrentRoom() {
    V3 vPos;
    V3 vSize;
    M33 mRot;

    mreset(mRot);
    vcopy(vPos, m_vPosition);
    // The reference copies a nine-float rotation block starting at the
    // orientation vector.
    mcpy(mRot, m_vOrientation);
    zmath::vset(vSize, 1.0f, 1.0f, 1.0f);
    ZROOM *pInnerRoomList[4] = { 0, 0, 0, 0 };
    uint32 lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(
        pInnerRoomList, pInnerRoomList + 4, mRot, vPos, vSize, false);
    ZROOM *pRoom = pInnerRoomList[0];
    if (lNrInnerRooms >= 2) {
        if (pRoom && IsGeomType<ZBackdrop>(pRoom))
            pRoom = pInnerRoomList[1];
    }
    return pRoom;
}

// 0x001953a8: ZSoundObject::IsStreamed (52 bytes)
bool ZSoundObject::IsStreamed() const {
    const SWave *pWave = GetWave();
    if (!pWave)
        return false;
    return pWave->IsStreamed();
}

// 0x001953dc: ZSoundObject::GetWave (92 bytes)
const SWave *ZSoundObject::GetWave() const {
    if (GetPackedSound(eCurrent) == 0)
        return 0;
    const SSound *pSound = GetPackedSound(eCurrent);
    return g_pSysInterface->m_pSoundDll
        ->GetPackedObjectAs<ZAudioType<ZAudioTypes::Wave>::ZPacked>(
            pSound->m_lWaveOffset);
}

// 0x00195438: ZSoundObject::Update (116 bytes)
void ZSoundObject::Update() {
    UpdateFade();
    if (m_lLoops >= 2) {
        float timeLeft = m_fTimeLeft;
        if (timeLeft < g_pSysInterface->m_pSoundDll->GetWaveDuration(m_rSound))
            SoundCon &= ~SOUNDCON_Looping;
    }
}

// 0x001954ac: ZSoundObject::SetFadeIn (300 bytes)
bool ZSoundObject::SetFadeIn(float _fInterval, float _fWait, float _destination) {
    float calculatedInterval;
    if (m_fVolumeAttenuation[0] == _destination)
        return false;
    if (!(SoundCon & SOUNDCON_Active))
        return false;
    if (_destination < m_fVolumeAttenuation[0])
        return false;
    if (_fInterval == 0.0f)
        _fInterval = 0.001f;
    calculatedInterval = (_destination - m_fVolumeAttenuation[0]) / _fInterval;
    float fStartTime = g_pSysInterface->ActualTime() + m_fDelay + _fWait;
    if (SoundCon & SOUNDCON_FadingIn) {
        if (m_fFade_Destination == _destination
            || fStartTime - m_fFade_StartTime < g_pSysInterface->m_fActualTimeDelta)
            return false;
    }
    m_fFade_Destination = _destination;
    m_fFade_Interval = calculatedInterval;
    m_fFade_StartTime = fStartTime;
    ChangeCon(SOUNDCON_FadingIn, SOUNDCON_FadingOut);
    return true;
}

// 0x001955d8: ZSoundObject::SetFadeOut (428 bytes)
bool ZSoundObject::SetFadeOut(float _fInterval, float _fWait, float _destination) {
    if (m_fVolumeAttenuation[0] < _destination)
        return false;
    if (!(SoundCon & SOUNDCON_Active) || (_fInterval == 0.0f && _fWait == 0.0f && _destination == 0.0f)) {
        m_eState = STATE_DEPRICATED;
        Stop();
        if (TestConFlag(SOUNDCON_AutoDeleteShift))
            delete this;
        return true;
    }
    float fDifference = m_fVolumeAttenuation[0] - _destination;
    float fStartTime = g_pSysInterface->ActualTime() + m_fDelay + _fWait;
    float calculatedInterval;
    if (_fInterval != 0.0f)
        calculatedInterval = fDifference / _fInterval;
    else
        calculatedInterval = fDifference * 999.99994f;
    if (SoundCon & SOUNDCON_FadingOut) {
        if (m_fFade_Destination == _destination
            || fStartTime - m_fFade_StartTime < g_pSysInterface->m_fActualTimeDelta)
            return false;
    }
    m_fFade_StartTime = fStartTime;
    m_fFade_Destination = _destination;
    m_fFade_Interval = calculatedInterval;
    ChangeCon(SOUNDCON_FadingOut, SOUNDCON_FadingIn);
    return true;
}

// 0x00195784: ZSoundObject::SetFadeTo (108 bytes)
bool ZSoundObject::SetFadeTo(float _fInterval, float _fWait, float _destination) {
    float current = m_fVolumeAttenuation[0];
    if (current == _destination) {
        return false;
    }
    float difference = current - _destination;
    if (difference + 0.02f < 0.0f) {
        return SetFadeIn(_fInterval, _fWait, _destination);
    }
    if (0.0f < difference - 0.02f) {
        return SetFadeOut(_fInterval, _fWait, _destination);
    }
    return false;
}

// 0x001957f0: ZSoundObject::UpdateFade (448 bytes)
void ZSoundObject::UpdateFade() {
    bool bFading = IsFading();
    if (!bFading)
        return;
    bool bStarted = IsFadeStarted(g_pSysInterface->ActualTime());
    if (!bStarted)
        return;
    if (SoundCon & SOUNDCON_FadingOut) {
        SetVolumeAttenuation(m_fVolumeAttenuation[0] - m_fFade_Interval * g_pSysInterface->m_fActualTimeDelta, 0);
        if (m_fVolumeAttenuation[0] <= m_fFade_Destination) {
            if (m_fFade_Destination == 0.0f) {
                m_eState = STATE_DEPRICATED;
                Stop();
                if (TestConFlag(SOUNDCON_AutoDeleteShift) && !TestConFlag(SOUNDCON_LoopingShift))
                    delete this;
            } else {
                m_fFade_StartTime = 0.0f;
                m_fFade_Interval = 0.0f;
                m_fFade_Destination = 0.0f;
                ChangeCon(0, SOUNDCON_FadingIn | SOUNDCON_FadingOut);
            }
        }
    } else {
        SetVolumeAttenuation(m_fVolumeAttenuation[0] + m_fFade_Interval * g_pSysInterface->m_fActualTimeDelta, 0);
        if (m_fFade_Destination <= m_fVolumeAttenuation[0]) {
            m_fFade_StartTime = 0.0f;
            m_fFade_Interval = 0.0f;
            m_fFade_Destination = 0.0f;
            ChangeCon(0, SOUNDCON_FadingIn | SOUNDCON_FadingOut);
        }
    }
}

// 0x001959b0: ZSoundObject::SetOrigSoundIdx (160 bytes)
void ZSoundObject::SetOrigSoundIdx(int32 lIdx) {
    if (lIdx == m_lOrigSound)
        return;
    Stop();
    m_pControllers->Clear();
    m_lOrigSound = lIdx;
    m_rSound = lIdx;
    ZPackedBase *pPacked = g_pSysInterface->m_pSoundDll->GetPackedObject(lIdx);
    if (pPacked)
        CopyControllersFrom(*pPacked, true);
    else
        Destructor();
}

// 0x00195a50: ZSoundObject::GetPacked (60 bytes)
const ZPackedBase *ZSoundObject::GetPacked(EPackedType _type) const {
    int32 sound = _type == eCurrent ? m_rSound : m_lOrigSound;
    return g_pSysInterface->m_pSoundDll->GetPackedObject(sound);
}

// 0x00195a8c: ZSoundObject::GetPackedSound (60 bytes)
const SSound *ZSoundObject::GetPackedSound(EPackedType _type) const {
    const SSound *pSound = static_cast<const SSound *>(GetPacked(_type));
    if (pSound && pSound->m_Type == ZAudioTypes::Sound)
        return pSound;
    return 0;
}

// 0x00195ac8: ZSNDOBJ::ZSNDOBJ (80 bytes)
ZSNDOBJ::ZSNDOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_rZSoundRef = 0;
    m_bPlayable = true;
    m_bActive = false;
    m_pBaseGeom->SetControl(0, BASEGEOM_ReceiveShadow | BASEGEOM_CastShadow | BASEGEOM_DynamicLit | 0x3);
}

// 0x00195b18: ZSNDOBJ::GetBoundTreeType (8 bytes)
eGlobalTreeType ZSNDOBJ::GetBoundTreeType() {
    return GT_None;
}

// 0x00195b20: ZSNDOBJ::Free (124 bytes)
void ZSNDOBJ::Free() {
    if (g_pSysInterface->m_pSoundDll) {
        if (!m_rZSoundRef)
            return;
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rZSoundRef);
        if (pSound) {
            pSound->m_rGeomRef = 0;
            if (pSound->m_lKey) {
                pSound->~ZSoundObject();
                ZSoundObject::operator delete(pSound);
            }
        }
    }
    m_rZSoundRef = 0;
}

// 0x00195b9c: ZSNDOBJ::PostClassInit2 (20 bytes)
void ZSNDOBJ::PostClassInit2() {
    ZGEOM::PostClassInit2();
}

// 0x00195bb0: ZSNDOBJ::~ZSNDOBJ (56 bytes)
ZSNDOBJ::~ZSNDOBJ() {
    Free();
}

// 0x00195be8: ZSNDOBJ::~ZSNDOBJ (60 bytes)

// 0x00195c24: ZSNDOBJ::Start (888 bytes)
bool ZSNDOBJ::Start(float fadein) {
    if (!Active())
        return false;
    if (!m_bPlayable)
        return false;
    bool bAdjustVolume = false;
    if (ChkEvents() && &pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZSoundLimiterFade *pFade = static_cast<ZSoundLimiterFade *>(
                ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
            if (pFade) {
                if ((pFade->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate) && !strcmp(pFade->EventName(), "SoundLimiterFade")) {
                    if (!pFade->CanPlayInRoom_Quick())
                        return false;
                    bAdjustVolume = pFade->UseHm3Hack();
                }
            }
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    if (!g_pSysInterface->m_pSoundDll) {
        Delete();
        return false;
    }
    if (g_pEngineData->m_bSoundDisplay)
        Display(true);
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rZSoundRef);
    if (pSound && !(pSound->SoundCon & SOUNDCON_Active) && pSound->m_lOrigSound) {
        if (bAdjustVolume)
            pSound->m_pControllers->SetEnabled(true);
        vcopy(pSound->m_vLocalPos, m_pBaseGeom->m_vPos);
        vcopy(pSound->m_vLocalOrient, m_pBaseGeom->m_mMat);
        if (!pSound->Start())
            return false;
        if (fadein != 0.0f)
            pSound->SetFadeIn(fadein, 0.0f, 1.0f);
    }
    m_bActive = true;
    pSound->SoundCon |= SOUNDCON_ActivateSoundEvents;
    if (bAdjustVolume) {
        if (!pSound->TestConFlag(SOUNDCON_LoopingShift))
            pSound->SetVolumeAttenuation(1.0f, 0);
    }
    return true;
}

// 0x00195f9c: ZSNDOBJ::Stop (204 bytes)
bool ZSNDOBJ::Stop(float fadeout) {
    ZSoundObject *sound = g_pEngineData->SRefToPtr(m_rZSoundRef);
    ZDllSound *soundDll = g_pSysInterface->m_pSoundDll;
    if (soundDll && sound) {
        if (fadeout != 0.0f) {
            if (!sound->SetFadeOut(fadeout, 0.0f, 0.0f))
                g_pSysInterface->m_pSoundDll->RemovePlayBuffer(m_rZSoundRef);
        } else {
            soundDll->RemovePlayBuffer(m_rZSoundRef);
        }
    }
    m_bActive = false;
    if (sound)
        sound->SoundCon |= SOUNDCON_ClearedOnActivate;
    return true;
}

// 0x00196068: ZSNDOBJ::Activate (152 bytes)
void ZSNDOBJ::Activate(bool bActive) {
    ZGEOM::Activate(bActive);
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rZSoundRef);
    if (pSound) {
        pSound->SoundCon &= ~SOUNDCON_ClearedOnActivate;
        if (bActive)
            Start(0.0f);
        else
            Stop(0.0f);
    }
}

// 0x00196100: ZSNDOBJ::ModifyGeomCon (36 bytes)
void ZSNDOBJ::ModifyGeomCon(int32 AddBits, int32 RemoveBits) {
    m_pBaseGeom->SetControl(0, SNDOBJ_GEOMCON_REMOVE_MASK);
}

// 0x00196124: ZSNDOBJ::CopyData (108 bytes)
void ZSNDOBJ::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    if ((Source->GetObjectId() & m_Mask) == m_Id) {
        const ZSNDOBJ *pSource = static_cast<const ZSNDOBJ *>(Source);
        m_bActive = pSource->m_bActive;
        m_rZSoundRef = pSource->m_rZSoundRef;
    }
}

// 0x00196190: ZSNDOBJ::CalcCenSize (92 bytes)
// The reference frame carries a 16-byte local slot that the shipped code never
// references; as in ZInstance::ClassInit, the declared array keeps the normal
// call to SetRadius instead of a sibling tail call.
void ZSNDOBJ::CalcCenSize() {
    unsigned char unreferencedFrameBuffer[16];
    float zero = 0.0f;
    SetCen(zero, zero, zero);
    SetSize(zero, zero, zero);
    SetRadius(zero);
}

// 0x001961ec: ZSNDOBJ::ClassInit (324 bytes)
void ZSNDOBJ::ClassInit() {
    if (!g_pSysInterface->m_pSoundDll)
        return;
    if (m_rZSoundRef)
        return;
    ZSoundObject *pSound = g_pSysInterface->m_pSoundDll->AllocateObject();
    if (!pSound) {
        Delete();
        return;
    }
    AttachToDefaultRoom(false);
    m_rZSoundRef = g_pEngineData->SPtrToRef(pSound);
    pSound->m_rGeomRef = GetRef();
    pSound->ChangeCon(0, SOUNDCON_Looping);
    pSound->ResetPathes();
    pSound->SetTimeLeft(0.0f);
    pSound->ChangeCon(SOUNDCON_AutoDelete | SOUNDCON_Bit2, 0);
    pSound->SetLatency(0.0f);
    pSound->ChangeCon(0, SOUNDCON_Bit5);
    V4 vBFormat;
    vBFormat[0] = vBFormat[1] = vBFormat[2] = vBFormat[3] = 0.0f;
    pSound->SetPitch(0);
    pSound->SetDeltaPitch(0);
    pSound->SetSourceType(ZAudioTypes::Base);
    v4copy(pSound->m_vBFormat, vBFormat);
    TIMETYPE fCreateTime = g_pSysInterface->RealTime();
    pSound->m_fCreateTime = fCreateTime;
    pSound->m_rParent = m_pBaseGeom->ParentGroup()->GetRef();
    pSound->SetOrigSoundIdx(m_AudioRef);
}

// 0x00196330: ZSNDOBJ::ClassInit2 (76 bytes)
void ZSNDOBJ::ClassInit2() {
    if (g_pSysInterface->m_pSoundDll && Active())
        Start(0.0f);
}

// 0x0019637c: ZSNDOBJ::ClassCommand (372 bytes)
int32 ZSNDOBJ::ClassCommand(ZMSG Msg, void *pData) {
    ZGEOM::ClassCommand(Msg, pData);
    if (Msg == m_msgDeleteSound) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rZSoundRef);
        if (pSound->m_eState != STATE_PLAYING && pSound->m_eState != STATE_LOOPING) {
            pSound->m_eState = STATE_DELETEME;
            if (g_pSysInterface->m_pSoundDll)
                g_pSysInterface->m_pSoundDll->RemovePlayBuffer(m_rZSoundRef);
        } else {
            pSound->SetFadeOut(2.0f, 0.0f, 0.0f);
        }
    } else if (Msg == m_msgActivateSound) {
        m_bPlayable = true;
        Activate(true);
    } else if (Msg == m_msgDeactivateSound) {
        m_bPlayable = false;
        Activate(false);
    } else if (Msg == m_msgActivate) {
        Activate(true);
        MakeActive();
    } else if (Msg == m_msgDeactivate) {
        Activate(false);
        MakeInactive();
    }
    return 0;
}

// 0x001964f0: ZSNDOBJ::GetSoundObject (36 bytes)
ZSoundObject *ZSNDOBJ::GetSoundObject() {
    return g_pEngineData->SRefToPtr(m_rZSoundRef);
}

// 0x00196514: ZSNDOBJ::SetNewParent (264 bytes)
void ZSNDOBJ::SetNewParent(REF rParent) {
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rZSoundRef);
    if (!pSound)
        return;
    M33 pMat;
    V3 vPos;
    vset(vPos, 0.0f, 0.0f, 0.0f);
    GetRootTM(pMat, vPos);
    m_pBaseGeom->SetParent(ZGeomBuffer::m_Instance->GeomRefToBasePtr(rParent));
    m_pBaseGeom->ParentGroup()->GetLocalMatPos(pMat, vPos);
    SetWorldPosition(vPos);
    vcopy(pSound->m_vLocalPos, m_pBaseGeom->m_vPos);
    vcopy(pSound->m_vLocalOrient, &m_pBaseGeom->m_mMat[2]);
    pSound->m_rParent = rParent;
}

// 0x0019661c: ZSNDOBJ::AttachToDefaultRoom (272 bytes)
bool ZSNDOBJ::AttachToDefaultRoom(bool bOverride) {
    if (bOverride || !m_pBaseGeom->ParentGroup() || m_pBaseGeom->ParentGroup()->IsRoot()) {
        V3 vPos;
        V3 vSize;
        M33 mRot;
        mreset(mRot);
        vcopy(vPos, m_pBaseGeom->m_vPos);
        mcpy(mRot, m_pBaseGeom->m_mMat);
        GetSize(vSize);
        ZROOM *InnerRoomList[10];
        uint32 lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(
            InnerRoomList, InnerRoomList + 10, mRot, vPos, vSize, false);
        if (lNrInnerRooms != 0) {
            InnerRoomList[0]->AttachGeom(m_pBaseGeom, true);
            SetNewParent(InnerRoomList[0]->GetRef());
            return true;
        }
    }
    return false;
}

TypeID ZSNDOBJ::m_Id = 0;
TypeID ZSNDOBJ::m_Mask = 0;
ZFactoryProducer<ZSNDOBJ> ZSNDOBJ_Producer(0x200012,
    ZGEOMCLASSINFO("ZSNDOBJ", sizeof(ZSNDOBJ), 0, 0x200012, 0, "ZSTDOBJ",
        ZGeomValidator<ZSNDOBJ>::SetTypeIDAndMask, &ZSNDOBJ::m_Id, &ZSNDOBJ::m_Mask));
ZGEOMCLASSINFO &ZSNDOBJ::m_OldClassInfo = ZSNDOBJ_Producer.m_Data;

ZMessageResolver ZSNDOBJ::m_msgDeleteSound("DeleteSound");
ZMessageResolver ZSNDOBJ::m_msgActivateSound("ActivateSound");
ZMessageResolver ZSNDOBJ::m_msgDeactivateSound("DeactivateSound");
ZMessageResolver ZSNDOBJ::m_msgActivate("Activate");
ZMessageResolver ZSNDOBJ::m_msgDeactivate("Deactivate");

// 0x00442134: TFunctorList<SoundObject::HooksContainer, std::allocator>::clear (104 bytes)
template <template <class, class> class Container, template <class> class Allocator>
void TFunctorList<Container, Allocator>::clear() {
    IFunctor **pEnd = m_Container.end();
    for (IFunctor **it = m_Container.begin(); it != pEnd; ++it)
        delete *it;
    m_Container.clear();
}

template void TFunctorList<SoundObject::HooksContainer, std::allocator>::clear();

// 0x0044219c: ISerializerStream::Exchange<char> (100 bytes)
template <>
void ISerializerStream::Exchange<char>(ZToken token, char &data) {
    ExchangeHeader(token, PT_Char);
    ExchangeData(data);
    ExchangeFooter(PT_Char);
}

// 0x00442224: ZDllSound::GetPackedObjectAs<ZAudioType<(ZAudioTypes::EType)4>::ZPacked> (36 bytes)
// The body is the member template above; the explicit instantiation at the top
// of the unit emits this symbol.

// 0x00442248: ZSNDOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZSNDOBJ::GetProperties() const {
    return Info;
}

// 0x00442254: ZSNDOBJ::GetObjectId (12 bytes)
TypeID ZSNDOBJ::GetObjectId() const {
    return m_Id;
}

// 0x00442260: ZSNDOBJ::GetObjectIdAndMask (28 bytes)
void ZSNDOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044227c: ZSNDOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSNDOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00442288: ZSNDOBJ::DisableParentBoundAdjust (8 bytes)
bool ZSNDOBJ::DisableParentBoundAdjust() {
    return true;
}

// 0x00442290: ZGeomValidator<ZSNDOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSNDOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004422a4: ZFactoryProducer<ZSNDOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSNDOBJ>::Create(ZGEOMCLASSINFO &);

template ZSNDOBJ *znew_placement<ZSNDOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

