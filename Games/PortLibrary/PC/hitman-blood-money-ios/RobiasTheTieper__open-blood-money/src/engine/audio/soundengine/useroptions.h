#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_USEROPTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_USEROPTIONS_H

#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype_group.h"
#include "common/zstl/zstlstring.h"
#include "openblood/crt.h"

enum EAudioOptions {
    GroupVolume = 0,
    Channels = 1,
    Last = 2
};

#include "common/zstl/zstlvector.h"

struct IAudioOptionParameters {};

typedef ZAudioType<ZAudioTypes::Group>::ZPacked ZGroupPacked;

template <EAudioOptions Option> class TAudioOptionParameters;

template <> class TAudioOptionParameters<GroupVolume> : public IAudioOptionParameters {
public:
    TAudioOptionParameters() { _FindAudioGroups(); }

    ZGroupPacked *FindGroup(const char *_name) {
        ZGroupPacked **end = m_pAudioGroups.end();
        ZGroupPacked **i = m_pAudioGroups.begin();
        while (i != end) {
            if (strcmp((*i)->GetName(), _name) == 0)
                return *i;
            ++i;
        }
        return 0;
    }

private:
    void _FindAudioGroups();

    std::vector<ZGroupPacked *, std::allocator<ZGroupPacked *> > m_pAudioGroups; // 0x0
};

template <> class TAudioOptionParameters<Channels> : public IAudioOptionParameters {
public:
    TAudioOptionParameters() : m_Channels(0) {}

    uint8 m_Channels; // 0x0
};

class IAudioUserOptions {
public:
    IAudioUserOptions();
    virtual ~IAudioUserOptions();
    template <EAudioOptions Option> TAudioOptionParameters<Option> &GetOptionParameters();
private:
    IAudioOptionParameters *m_OptionParameters[Last];
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char IAudioUserOptions_size_check[sizeof(IAudioUserOptions) == 0xc ? 1 : -1];
#endif

#endif
