#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"

template <> ZSNDOBJ *ref_cast<ZSNDOBJ>(REF ref);

// 0x0026bf20: Audio__Playsound2D (68 bytes)
int Audio__Playsound2D(int ResourceId) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    return g_pEngineData->m_pRoot->AddSound2d(ResourceId);
}

// 0x0026bf64: Audio__Playsound3D (156 bytes)
int Audio__Playsound3D(int ResourceId, int lGeomRef) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    ZGEOM *pGeom = ZGEOM::RefToPtr(lGeomRef);
    if (!pGeom)
        return 0;
    ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
    float *vPosition = pBaseGeom->m_vPos;
    return pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, vPosition, ResourceId, 0, 0, 0);
}

// 0x0026c000: Audio__Playlocaleresource2D (80 bytes)
int Audio__Playlocaleresource2D(const char *localeId) {
    Resource resource;
    g_pEngineData->m_pLocaleResources->GetResource(localeId, &resource);
    return g_pEngineData->m_pRoot->AddSound2d(resource.GetSoundResourceId());
}

// 0x0026c050: Audio__Getlocaleresource (56 bytes)
int Audio__Getlocaleresource(const char *localeId) {
    Resource resource;
    g_pEngineData->m_pLocaleResources->GetResource(localeId, &resource);
    return resource.GetSoundResourceId();
}

// 0x0026c088: Audio__Setnotifytarget (72 bytes)
void Audio__Setnotifytarget(REF rTarget, int lSourceRef) {
    ZSoundObject *pSound = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(lSourceRef));
    if (pSound)
        pSound->AddNotifyTarget(rTarget);
}

// 0x0026c0d0: Audio__Getplayposition (220 bytes)
float Audio__Getplayposition(int lSourceRef) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0.0f;
    ZSoundObject *pSource = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(lSourceRef));
    if (pSource) {
        float fWaveLength = pSource->GetWaveLength();
        float fElapsed = g_pSysInterface->RealTime() - pSource->GetCreateTime() - pSource->m_fLatency;
        return fast_mod(fElapsed + pSource->m_fStartOffset, fWaveLength);
    }
    return 0.0f;
}

// 0x0026c1ac: Audio__Gettimeleft (68 bytes)
float Audio__Gettimeleft(int lSourceRef) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0.0f;
    ZSoundObject *pSound = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(lSourceRef));
    if (!pSound)
        return 0.0f;
    return pSound->m_fTimeLeft;
}

// 0x0026c1f0: Audio__Stopsound (88 bytes)
void Audio__Stopsound(int lSourceRef) {
    ZSoundObject *pSound = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(lSourceRef));
    if (pSound)
        delete pSound;
}

// 0x0026c248: Audio__Setvolume (96 bytes)
void Audio__Setvolume(int lSourceRef, float fVolume) {
    ZSoundObject *pSource = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(lSourceRef));
    if (pSource)
        pSource->SetVolume(static_cast<int8>(fVolume));
}

// 0x0026c2a8: Audio__Getsndobjsoundobjectref (44 bytes)
REF Audio__Getsndobjsoundobjectref(REF rSndObj) {
    ZSNDOBJ *pSndObj = ref_cast<ZSNDOBJ>(rSndObj);
    REF soundObjectRef = 0;
    if (pSndObj)
        soundObjectRef = pSndObj->m_rZSoundRef;
    return soundObjectRef;
}

// 0x0026c2d4: Audio__Setsoundobjectautodelete (88 bytes)
void Audio__Setsoundobjectautodelete(REF rSoundObjectRef, uint8 bAutoDelete) {
    ZSoundObject *pSound = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(rSoundObjectRef));
    if (!pSound)
        return;
    if (bAutoDelete)
        pSound->SoundCon |= SOUNDCON_AutoDelete;
    else
        pSound->SoundCon &= ~SOUNDCON_AutoDelete;
}

// 0x00453328: geom_cast<ZSNDOBJ> (88 bytes)
template <> ZSNDOBJ *geom_cast<ZSNDOBJ>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZSNDOBJ>(pObj))
        return static_cast<ZSNDOBJ *>(pObj);
    return 0;
}

// 0x00453308: ref_cast<ZSNDOBJ> (32 bytes)
template <> ZSNDOBJ *ref_cast<ZSNDOBJ>(REF ref) {
    return geom_cast<ZSNDOBJ>(ZGEOM::RefToPtr(ref));
}

