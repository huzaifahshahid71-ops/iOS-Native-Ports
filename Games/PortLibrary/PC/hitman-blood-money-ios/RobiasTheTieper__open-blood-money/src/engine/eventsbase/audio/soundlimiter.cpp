#include "common/zstl/zstlalgo.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/soundlimiter.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundobject_controllers.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zgeom.h"

class IFunctor;

ZROUTCLASSINFO ZSNDOBJ_SoundLimiter_ClassInfo("ZSNDOBJ_SoundLimiter", sizeof(ZSoundLimiter), 0, "SoundLimiter", "ZSNDOBJ", 0, 0, 0);
ZFactoryProducer<ZSoundLimiter> ZSoundLimiter_Producer("ZSNDOBJ_SoundLimiter",
    ZSNDOBJ_SoundLimiter_ClassInfo);
ZFactoryProducer<ZSoundLimiter> ZSoundLimiter_Producer2("SoundLimiter",
    ZSNDOBJ_SoundLimiter_ClassInfo);
ZROUTCLASSINFO ZSNDOBJ_SoundLimiterFade_ClassInfo("ZSNDOBJ_SoundLimiterFade", sizeof(ZSoundLimiterFade), 0, "SoundLimiterFade", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundLimiterFade> ZSoundLimiterFade_Producer("ZSNDOBJ_SoundLimiterFade",
    ZSNDOBJ_SoundLimiterFade_ClassInfo);
ZFactoryProducer<ZSoundLimiterFade> ZSoundLimiterFade_Producer2("SoundLimiterFade",
    ZSNDOBJ_SoundLimiterFade_ClassInfo);

// 0x001f8c9c: ZSoundLimiter::ZSoundLimiter (56 bytes)
ZSoundLimiter::ZSoundLimiter() : m_rPlayList(0), m_rSilenceList(0) {}

// 0x001f8cd4: ZSoundLimiter::~ZSoundLimiter (120 bytes)
ZSoundLimiter::~ZSoundLimiter() {
    delete m_rPlayList;
    delete m_rSilenceList;
}

// 0x001f8dd4: ZSoundLimiter::PostInit (320 bytes)
void ZSoundLimiter::PostInit() {
    ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
    ZSoundObject *pSoundObject = pSoundObj->GetSoundObject();
    if (pSoundObject) {
        RefRun run;
        if (m_rPlayList) {
            if (m_rPlayList->Count()) {
                if (m_rPlayList) {
                    m_rPlayList->RunInitNxtRef(&run);
                    for (REF ref = m_rPlayList->RunNxtRef(&run); run._RunPtr; ref = m_rPlayList->RunNxtRef(&run))
                        pSoundObject->AddCanPlayIn(ref);
                }
            }
        }
        if (m_rSilenceList) {
            if (m_rSilenceList->Count()) {
                if (m_rSilenceList) {
                    m_rSilenceList->RunInitNxtRef(&run);
                    for (REF ref = m_rSilenceList->RunNxtRef(&run); run._RunPtr; ref = m_rSilenceList->RunNxtRef(&run))
                        pSoundObject->AddDontPlayIn(ref);
                }
            }
        }
        if (m_bDisableSoundGraph)
            pSoundObject->SoundCon &= ~SOUNDCON_Bit2;
    }
    Remove();
}

// 0x001f8f14: ZSoundLimiterFade::ZSoundLimiterFade (84 bytes)
ZSoundLimiterFade::ZSoundLimiterFade() {
    m_rSilenceList = 0;
    m_pRoom = 0;
    m_pLastRoom = 0;
    m_bResultLast = false;
    m_bRunning = true;
    m_bRoomBasedOnly = true;
    m_fVolume = 0.0f;
    m_rPlayList = 0;
}

// 0x001f8f68: ZSoundLimiterFade::~ZSoundLimiterFade (120 bytes)
ZSoundLimiterFade::~ZSoundLimiterFade() {
    delete m_rPlayList;
    delete m_rSilenceList;
}

// 0x001f9068: ZSoundLimiterFade::Init (220 bytes)
void ZSoundLimiterFade::Init() {
    ZSoundObject *pSound = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (pSound)
        pSound->m_Hooks.add(new TFunctor<ZSoundLimiterFade, void *, void>(*this, &ZSoundLimiterFade::WillPlaySound));
    if (m_fFadeInTime == 0.0f)
        m_fFadeInTime = 0.00001f;
    if (m_fFadeOutTime == 0.0f)
        m_fFadeOutTime = 0.00001f;
}

// 0x001f9144: ZSoundLimiterFade::PostInit (336 bytes)
void ZSoundLimiterFade::PostInit() {
    ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
    pSoundObj->GetSoundObject();
    RefRun run;
    if (m_rPlayList) {
        m_rPlayList->RunInitNxtRef(&run);
        for (REF ref = m_rPlayList->RunNxtRef(&run); run._RunPtr; ref = m_rPlayList->RunNxtRef(&run)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
            if (!pGeom)
                continue;
            if (IsGeomType<ZROOM>(pGeom))
                continue;
            m_bRoomBasedOnly = false;
            break;
        }
    }
    if (m_rSilenceList) {
        m_rSilenceList->RunInitNxtRef(&run);
        for (REF ref = m_rSilenceList->RunNxtRef(&run); run._RunPtr; ref = m_rSilenceList->RunNxtRef(&run)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
            if (!pGeom)
                continue;
            if (IsGeomType<ZROOM>(pGeom))
                continue;
            m_bRoomBasedOnly = false;
            break;
        }
    }
}

// 0x001f9294: ZSoundLimiterFade::FrameUpdate (608 bytes)
void ZSoundLimiterFade::FrameUpdate() {
    if (!g_pSysInterface->m_pSoundDll)
        return;
    ZSoundObject *pSound = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (!pSound)
        return;
    pSound->GetPacked(ZSoundObject::eCurrent)->GetResourceName();
    bool bSetVolume = false;
    float fTargetFadeInVolume = 1.0f;
    float fSoundObjectVolume = pSound->m_fVolumeAttenuation[0];
    if (CanPlayInRoom()) {
        m_bResultLast = true;
        bool bDoFade = true;
        if (fSoundObjectVolume != m_fVolume)
            fTargetFadeInVolume = fSoundObjectVolume;
        if (m_fVolume > fTargetFadeInVolume)
            bDoFade = false;
        if (bDoFade) {
            m_fVolume = m_fVolume + g_pSysInterface->DeltaFrameTime / m_fFadeInTime;
            if (fTargetFadeInVolume < m_fVolume)
                m_fVolume = fTargetFadeInVolume;
            pSound->ChangeCon(SOUNDCON_FadingIn, 0);
            bSetVolume = true;
        }
    } else if (m_bRunning) {
        m_bResultLast = false;
        if (fSoundObjectVolume != m_fVolume)
            m_fVolume = fSoundObjectVolume;
        if (m_fFadeOutTime != 0.0f && 0.0f < m_fVolume) {
            m_fVolume = m_fVolume - g_pSysInterface->DeltaFrameTime / m_fFadeOutTime;
            if (m_fVolume < 0.0f)
                m_fVolume = 0.0f;
            pSound->ChangeCon(SOUNDCON_FadingOut, 0);
            bSetVolume = true;
        }
    }
    if (0.0f < m_fVolume) {
        if (!m_bUseHm3Hack) {
            if ((!m_bRunning || pSound->TestConFlag(SOUNDCON_LoopingShift)) && !(pSound->SoundCon & SOUNDCON_Active))
                StartCurrentSound();
        } else {
            if ((!m_bRunning && pSound->TestConFlag(SOUNDCON_LoopingShift)) && !(pSound->SoundCon & SOUNDCON_Active))
                StartCurrentSound();
        }
    } else if (m_fVolume == 0.0f) {
        if (((pSound->SoundCon & SOUNDCON_Active) && pSound->TestConFlag(SOUNDCON_LoopingShift)) || m_bRunning)
            StopCurrentSound();
    }
    if (bSetVolume)
        pSound->SetVolumeAttenuation(m_fVolume, 0);
}

// 0x001f94f4: ZSoundLimiterFade::CanPlayInRoom (552 bytes)
bool ZSoundLimiterFade::CanPlayInRoom() {
    bool bResult = false;
    if (m_rPlayList != 0 || m_rSilenceList != 0) {
        m_pRoom = g_pSysInterface->m_pSoundDll->GetListenerRoom();
        if (!m_pRoom)
            return false;
        if (m_bRoomBasedOnly && m_pRoom == m_pLastRoom)
            return m_bResultLast;
        m_pLastRoom = m_pRoom;
        REF roomRef = m_pRoom->GetRef();
        if (m_rPlayList) {
            RefRun run;
            m_rPlayList->RunInitNxtRef(&run);
            for (REF ref = m_rPlayList->RunNxtRef(&run); run._RunPtr; ref = m_rPlayList->RunNxtRef(&run)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom && !IsGeomType<ZROOM>(pGeom)) {
                    if (CheckInside(pGeom)) {
                        bResult = true;
                        break;
                    }
                    continue;
                }
                if (roomRef == ref) {
                    bResult = true;
                    break;
                }
            }
        }
        if (m_rSilenceList) {
            if (m_rPlayList == 0)
                bResult = true;
            RefRun run;
            m_rSilenceList->RunInitNxtRef(&run);
            for (REF ref = m_rSilenceList->RunNxtRef(&run); run._RunPtr; ref = m_rSilenceList->RunNxtRef(&run)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom && !IsGeomType<ZROOM>(pGeom)) {
                    if (CheckInside(pGeom)) {
                        bResult = false;
                        break;
                    }
                    continue;
                }
                if (roomRef == ref) {
                    bResult = false;
                    break;
                }
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}

// 0x001f971c: ZSoundLimiterFade::CanPlayInRoom_Quick (520 bytes)
bool ZSoundLimiterFade::CanPlayInRoom_Quick() {
    bool bResult = false;
    if (m_rPlayList != 0 || m_rSilenceList != 0) {
        m_pRoom = g_pSysInterface->m_pSoundDll->GetListenerRoom();
        if (!m_pRoom)
            return false;
        REF roomRef = m_pRoom->GetRef();
        if (m_rPlayList) {
            RefRun run;
            m_rPlayList->RunInitNxtRef(&run);
            for (REF ref = m_rPlayList->RunNxtRef(&run); run._RunPtr; ref = m_rPlayList->RunNxtRef(&run)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom && !IsGeomType<ZROOM>(pGeom)) {
                    if (CheckInside(pGeom)) {
                        bResult = true;
                        break;
                    }
                    continue;
                }
                if (roomRef == ref) {
                    bResult = true;
                    break;
                }
            }
        }
        if (m_rSilenceList) {
            if (m_rPlayList == 0)
                bResult = true;
            RefRun run;
            m_rSilenceList->RunInitNxtRef(&run);
            for (REF ref = m_rSilenceList->RunNxtRef(&run); run._RunPtr; ref = m_rSilenceList->RunNxtRef(&run)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom && !IsGeomType<ZROOM>(pGeom)) {
                    if (CheckInside(pGeom)) {
                        bResult = false;
                        break;
                    }
                    continue;
                }
                if (roomRef == ref) {
                    bResult = false;
                    break;
                }
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}

// 0x001f9924: ZSoundLimiterFade::CheckInside (144 bytes)
bool ZSoundLimiterFade::CheckInside(ZGEOM *pGeom) {
    ZGEOM *pListener = static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->GetListener();
    if (pListener && pGeom) {
        V3 vPos;
        pListener->GetCen(vPos);
        pListener->GetRootPoint(vPos);
        pGeom->GetLocalPoint(vPos);
        return pGeom->CheckPointInside(vPos, -10.0f);
    }
    return false;
}

// 0x001f99b4: ZSoundLimiterFade::PostLoad (32 bytes)
// Clearing the cached rooms before restoring the event base state lets the
// compiler place the second store in the call's delay slot, matching the
// original. The explicit qualification emits the direct call to
// ZEventBase::PostLoad at 0x0017481c rather than a virtual dispatch.
bool ZSoundLimiterFade::PostLoad(ISerializerStream &stream) {
    m_pRoom = 0;
    m_pLastRoom = 0;
    return ZEventBase::PostLoad(stream);
}

// 0x001f99d4: ZSoundLimiterFade::WillPlaySound (180 bytes)
void ZSoundLimiterFade::WillPlaySound() {
    ZSoundObject *pSoundObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (pSoundObject) {
        pSoundObject->SetVolumeAttenuation(0.0f, 0);
        if (m_bDisableSoundGraph)
            pSoundObject->SoundCon &= ~SOUNDCON_Bit2;
    }
    if (pSoundObject && pSoundObject->TestConFlag(SOUNDCON_LoopingShift)) {
        m_bRunning = false;
        pSoundObject->Stop();
    } else if (!CanPlayInRoom()) {
        StopCurrentSound();
    }
}

// 0x001f9a88: ZSoundLimiterFade::StartCurrentSound (132 bytes)
bool ZSoundLimiterFade::StartCurrentSound() {
    ZSoundObject *pSoundObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (pSoundObject) {
        // The original resolves the packed resource name here and drops it.
        pSoundObject->GetPacked(ZSoundObject::eCurrent)->GetResourceName();
        pSoundObject->m_pControllers->SetEnabled(true);
    }
    if (static_cast<ZSNDOBJ *>(m_pBaseGeom)->Start(0.0f)) {
        m_bRunning = true;
        return true;
    }
    return false;
}

// 0x001f9b0c: ZSoundLimiterFade::StopCurrentSound (132 bytes)
bool ZSoundLimiterFade::StopCurrentSound() {
    m_bRunning = false;
    ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
    ZSoundObject *pSoundObject = pSoundObj->GetSoundObject();
    if (pSoundObject) {
        pSoundObject->m_eState = STATE_DEPRICATED;
        pSoundObject->SoundCon &= ~SOUNDCON_AutoDelete;
        pSoundObject->SoundCon &= ~(SOUNDCON_FadingIn | SOUNDCON_FadingOut);
        bool bStopped = pSoundObject->Stop();
        pSoundObject->m_pControllers->SetEnabled(false);
        return bStopped;
    }
    return false;
}

// 0x0044a368: TFunctorList<SoundObject::HooksContainer, std::allocator>::add (132 bytes)
template <template <class, class> class Container, template <class> class Allocator>
bool TFunctorList<Container, Allocator>::add(IFunctor *_functor) {
    IFunctor **end = m_Container.end();
    IFunctor **found = std::find(m_Container.begin(), end, _functor);
    if (found == end) {
        m_Container.push_back(_functor);
        return true;
    }
    return false;
}

template bool TFunctorList<SoundObject::HooksContainer, std::allocator>::add(IFunctor *);

// 0x0044a3ec: std::find<IFunctor**, IFunctor*> (32 bytes)
template IFunctor **std::find<IFunctor **, IFunctor *>(IFunctor **, IFunctor **, IFunctor *const &);

// 0x0044a40c: std::__find<IFunctor**, IFunctor*> (208 bytes)
template IFunctor **std::__find<IFunctor **, IFunctor *>(IFunctor **, IFunctor **, IFunctor *const &, const std::random_access_iterator_tag &);

// 0x0044a4dc: ZSoundLimiter::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundLimiter::GetProperties() const {
    return Info;
}

// 0x0044a4e8: ZSoundLimiterFade::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundLimiterFade::GetProperties() const {
    return Info;
}

// 0x0044a4f4: TFunctor<ZSoundLimiterFade, void*, void>::operator() (96 bytes)
template <class T, class P1, class R>
void TFunctor<T, P1, R>::operator()() const {
    if (m_pFunction)
        (m_Object.*m_pFunction)();
}

template void TFunctor<ZSoundLimiterFade, void *, void>::operator()() const;

// 0x0044a554: TFunctor<ZSoundLimiterFade, void*, void>::operator() (136 bytes)
template <class T, class P1, class R>
void TFunctor<T, P1, R>::operator()(P1 _pParameter) const {
    operator()();
    if (m_pFunction2)
        (m_Object.*m_pFunction2)(_pParameter);
}

template void TFunctor<ZSoundLimiterFade, void *, void>::operator()(void *) const;

// 0x0044a5dc: ZFactoryProducer<ZSoundLimiter>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundLimiter>::Create(ZROUTCLASSINFO &);

// 0x0044a638: ZFactoryProducer<ZSoundLimiterFade>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundLimiterFade>::Create(ZROUTCLASSINFO &);

