#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_DEF_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_DEF_H

#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiotypelist.h"

template <>
struct ZAudioType<ZAudioTypes::Def>::TPacked : ZAudioTypeBase::ZPackedBase {
    TPacked();
};

template <>
struct ZAudioType<ZAudioTypes::Def>::ZPacked : ZAudioType<ZAudioTypes::Def>::TPacked { // 0x1c
    ZPacked();
    ~ZPacked();
    int32 GetSoundIndexFromEnum(uint8 _enumIndex) const;
    const TAudioTypeList<uint32, uint32> &GetEntries() const { return m_Entries; }

private:
    TAudioTypeList<uint32, uint32> m_Entries;   // 0x14
};

typedef ZAudioType<ZAudioTypes::Def>::ZPacked SSoundDef;

typedef char check_zaudiotype_def_packed_size[(sizeof(ZAudioType<ZAudioTypes::Def>::ZPacked) == 0x1c) ? 1 : -1];

#endif
