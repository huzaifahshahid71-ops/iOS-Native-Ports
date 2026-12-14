#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SET_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SET_H

#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiotypelist.h"

template <>
struct ZAudioType<ZAudioTypes::Set>::TPacked : ZAudioTypeBase::ZPackedBase {
};

template <>
struct ZAudioType<ZAudioTypes::Set>::ZPacked : ZAudioType<ZAudioTypes::Set>::TPacked {
    enum EType {
        Linear = 0,
        Random = 1,
        Shuffle = 2,
        LastEntry = 3
    };

    void SetPlayedBitTable(uint32 _bitTable) { m_PlayedBitTable = _bitTable; }
    uint32 GetPlayedBitTable() const { return m_PlayedBitTable; }
    const TAudioTypeList<uint32, ZAudioTypeBase::ZPackedBase> &GetEntries() const { return m_Entries; }
    void SetPlayKind(EType _playKind) { m_PlayType = _playKind; }
    EType GetPlayKind() const { return m_PlayType; }
    ZAudioTypeBase::ZPackedBase *GetNextEntry();
    static void BuildBitTable();

private:
    TAudioTypeList<uint32, ZAudioTypeBase::ZPackedBase> m_Entries; // 0x14
    uint32 m_PlayedBitTable; // 0x1c
    EType m_PlayType; // 0x20
    static uint32 m_iBitTable[32];
};

typedef ZAudioType<ZAudioTypes::Set>::ZPacked SSoundSet;

#endif
