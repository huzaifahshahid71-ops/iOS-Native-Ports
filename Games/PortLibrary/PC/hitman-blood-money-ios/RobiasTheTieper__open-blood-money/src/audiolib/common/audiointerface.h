#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_COMMON_AUDIOINTERFACE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_COMMON_AUDIOINTERFACE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zenginecomponents.h"
#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

class IAudioInterface : public ZComponentSingleton<IAudioInterface, ZStandardComponentBase> {
public:
    IAudioInterface();
    virtual ~IAudioInterface();
    void *GetPackedData(uint32 _offset);
    uint32 GetPackedAsIndex(const ZAudioTypeBase::ZPackedBase &_packed);
    uint32 GetPackedAsIndex(const IAudioControllerType::ZPacked &_packed);

    template <class T>
    T *GetPackedObject(uint32 _offset);
};

template <>
IAudioInterface *ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance;

#endif
