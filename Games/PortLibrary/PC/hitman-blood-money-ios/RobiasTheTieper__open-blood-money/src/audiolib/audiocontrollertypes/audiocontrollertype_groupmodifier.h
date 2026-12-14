#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GROUPMODIFIER_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GROUPMODIFIER_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "audiolib/audiotypes/audiotype_group.h"

enum EFadeType {
    eInvalid = 0,
    eIn = 1,
    eOut = 2
};

template <>
struct ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::GroupModifier>::TPacked {
    endian_float VolumeAttenuationFactor;
    endian_float PitchOffset;
    endian_float FadeInDelay;
    endian_float FadeOutDelay;
    endian_float FadeInTime;
    endian_float FadeOutTime;
    endian_uint32 GroupOffset;
    bool FadeVolume;
    bool FadePitch;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::GroupModifier>::TUpdater {
public:
    ZUpdater() {
        _SetDefaultValues(m_CurrentValues);
        _SetDefaultValues(m_OldValues);
    }
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();
    virtual void End();

private:
    static void _SetDefaultValues(ZAudioType<ZAudioTypes::Group>::ZPacked::ZValues &_values) {
        _values.VolumeAttenuation = 1.0f;
        _values.Pitch = 0.0f;
        _values.MaxChannels = 100;
    }

    float _GetVolumeAttenuationDestination() const;
    float _GetPitchDestination() const;
    void _SetupFadeOut(bool _useDuration);

    ZAudioType<ZAudioTypes::Group>::ZPacked::ZValues m_CurrentValues;
    ZAudioType<ZAudioTypes::Group>::ZPacked::ZValues m_OldValues;
    float m_fFade_StartTime;
    float m_fFade_EndTime;
    float m_fFade_VolumeInterval;
    float m_fFade_PitchInterval;
    EFadeType m_State;
};

typedef char check_updater_19_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater) == 0x44)) ? 1 : -1];

#endif
