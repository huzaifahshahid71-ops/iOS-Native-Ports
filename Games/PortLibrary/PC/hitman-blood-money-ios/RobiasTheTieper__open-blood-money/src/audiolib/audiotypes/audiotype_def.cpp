#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype_def.h"
#include "audiolib/common/audiotypelist.h"

// 0x0044ebac: TAudioTypeList<unsigned int, unsigned int>::GetPackedEntry (68 bytes)
template <> uint32 TAudioTypeList<uint32, uint32>::GetPackedEntry(uint32 _entryIndex) const {
    if (_entryIndex >= m_EntryCount) {
        return 0;
    }
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    return offsets[_entryIndex];
}

// 0x002374c0: ZAudioType<(ZAudioTypes::EType)5>::ZPacked::GetSoundIndexFromEnum (28 bytes)
int32 ZAudioType<ZAudioTypes::Def>::ZPacked::GetSoundIndexFromEnum(uint8 _enumIndex) const {
    return m_Entries.GetPackedEntry(_enumIndex);
}
