#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDVOLUMETRICRANDOM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDVOLUMETRICRANDOM_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZSNDOBJ;

class ZSoundVolumetricRandom : public CBaseEvent<ZSNDOBJ> {
public:
    virtual ~ZSoundVolumetricRandom();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void FrameUpdate();
    void GetscaleX(float &v);
    void SetscaleX(const float &v);
    void GetscaleY(float &v);
    void SetscaleY(const float &v);
    void GetscaleZ(float &v);
    void SetscaleZ(const float &v);
private:
    M33 m_m;
    V3 m_v; // 0x54
    bool m_bSetPos; // 0x60
    unsigned char unknown_061[0x3];
    V3 m_vSize; // 0x64
};

typedef char check_zsoundvolumetricrandom_size[(sizeof(void *) != 4 || (sizeof(ZSoundVolumetricRandom) == 0x70)) ? 1 : -1];

#endif
