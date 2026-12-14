#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDVOLUMETRICSOURCE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDVOLUMETRICSOURCE_H

#include "engine/geomsbase/cbaseevent.h"

class ZSNDOBJ;

enum EListenerState {
    LISTENER_INSIDE = 0,
    LISTENER_OUTSIDE = 1
};

class ZSoundVolumetricSource : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZSoundVolumetricSource();
    const ZPropertyInfo &GetProperties() const;
    void PostInit();
    void FrameUpdate();
    float StereoHeadModel(float fLeftEarAngle);
    void VolumeUpdate();
    void SetSourceVolume(float fVolume, float fPan);
    void GetscaleX(float &v);
    void SetscaleX(const float &v);
    void GetscaleY(float &v);
    void SetscaleY(const float &v);
    void GetscaleZ(float &v);
    void SetscaleZ(const float &v);
private:
    EListenerState m_eListenerState; // 0x30
    EListenerState m_eTimeUpdateState; // 0x34
    M33 m_m; // 0x38
    V3 m_v; // 0x5c
    float m_fStateVolume; // 0x68
    float m_fVolumeChange; // 0x6c
    float m_fTimeUpdate; // 0x70
    float m_fVolumeUpdateTime; // 0x74
    int32 m_dwType; // 0x78
    bool m_bNoTimeUpdate; // 0x7c
    unsigned char unknown_07d[0x3];
    int32 m_dwVolumeChangeCount; // 0x80
    float m_fMiddleDimension; // 0x84
    float m_fLongestDimension; // 0x88
    float m_fRolloffAttenuation; // 0x8c
    float m_fLogFactor0; // 0x90
    float m_fLogFactor1; // 0x94
    bool m_bSetVolume; // 0x98
    unsigned char unknown_099[0x3];
    float m_fPan; // 0x9c
    float m_fVolume; // 0xa0
    V3 m_vSize; // 0xa4
    bool m_bSoundInside; // 0xb0
    unsigned char unknown_0b1[0x3];
    float m_fAttenuationInside; // 0xb4
    float m_fVolumeChangeTime; // 0xb8
    float m_fMinDist; // 0xbc
    float m_fRolloffFactor; // 0xc0
    float m_fPanFactor; // 0xc4
    float m_fMaxDist; // 0xc8
    bool m_bPersistent; // 0xcc
    unsigned char unknown_0cd[0x3];
};

typedef char check_zsoundvolumetricsource_size[(sizeof(void *) != 4 || (sizeof(ZSoundVolumetricSource) == 0xd0)) ? 1 : -1];

#endif
