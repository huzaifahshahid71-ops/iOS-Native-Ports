#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVERAUDIO_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVERAUDIO_H

#include "openblood/engine_types.h"

class ZVehicle;
class ZSoundObject;

class ZBaseMoverAudio {
public:
    ZBaseMoverAudio();
    ~ZBaseMoverAudio();

    void PlaySound_Start();
    void PlaySound_Stop();
    void PlaySound_Running();
    void PlaySound_Skid();
    void SetVehicle(ZVehicle &vehicle) { m_pVehicle = &vehicle; }

private:
    ZVehicle *m_pVehicle;                        // 0x0
    bool m_pAudio_IsRunning;                     // 0x4
    ZSoundObject *m_pAudio_Running;              // 0x8
    ZSoundObject *m_pAudio_Skid;                 // 0xc
};

typedef char check_zbasemoveraudio_size[(sizeof(void *) != 4 || (sizeof(ZBaseMoverAudio) == 0x10)) ? 1 : -1];

#endif
