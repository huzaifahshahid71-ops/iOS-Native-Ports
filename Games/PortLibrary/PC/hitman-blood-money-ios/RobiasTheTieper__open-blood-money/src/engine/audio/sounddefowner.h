#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDDEFOWNER_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDDEFOWNER_H

#include "openblood/engine_types.h"

class ZSoundObject;

class ZGEOM;

namespace RTP {
template <class T> struct Exchanger;
}

struct ZSDOwner {
    friend struct RTP::Exchanger<ZSDOwner>;
public:
    ZSDOwner();
    ~ZSDOwner();

    ZSoundObject *PlaySound(int32 _enumIndex);
    ZSoundObject *PlaySound(int32 _enumIndex, ZGEOM &_locationGeom, ZSoundObject *_pUseMe);
    int32 GetSoundFromEnumIndex(int32 _enumIndex) const;
    uint32 GetEnumSize();
    void SetResource(unsigned int iSoundDefinitionIndex) { m_iSoundDefinitionIndex = iSoundDefinitionIndex; }
    void StopCurrentSound();
    void AllowSounds();
    void SetEnsureOneChannel(bool bEnsureOneChannel) { m_bEnsureOneChannel = bEnsureOneChannel; }
    bool IsEnsuringOneChannel() const { return m_bEnsureOneChannel; }

private:
    int32 m_iSoundDefinitionIndex;   // 0x0
    bool m_bEnsureOneChannel;        // 0x4
    float m_Time_AllowedToPlay;      // 0x8
    SREF m_rLastPlayed;              // 0xc
};

typedef char check_zsdowner_size[(sizeof(ZSDOwner) == 0x10) ? 1 : -1];

#endif
