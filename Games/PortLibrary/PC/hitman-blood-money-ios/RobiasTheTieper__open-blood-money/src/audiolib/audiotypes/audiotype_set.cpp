#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype_set.h"
#include "audiolib/common/audiotypelist.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "audiolib/common/audiointerface.h"

// 0x002374dc: ZAudioType<(ZAudioTypes::EType)2>::ZPacked::GetNextEntry (548 bytes)
template <>
ZAudioTypeBase::ZPackedBase *TAudioTypeList<uint32, ZAudioTypeBase::ZPackedBase>::GetEntry(uint8 _entryIndex) const;

ZAudioTypeBase::ZPackedBase *ZAudioType<ZAudioTypes::Set>::ZPacked::GetNextEntry() {
    ZPackedBase *pCurrentEntry = this;
    uint32 iOffset;
    if (!GetEntries().IsValid()) {
        return 0;
    }
    if (GetEntries().GetCount() == 0) {
        return 0;
    }
    if (GetPlayKind() == Shuffle) {
        if (GetEntries().GetCount() == 1) {
            SetPlayKind(Linear);
        } else if (GetEntries().GetCount() > 32u) {
            SetPlayKind(Random);
        }
    }
    int32 lIndex;
    switch (GetPlayKind()) {
    case Random:
        lIndex = GetEntries().GetCount() * g_pSysInterface->FRand(0, 0);
        break;
    case Shuffle: {
        uint8 uFreeSounds[32];
        uint8 iFreeIndex = 0;
        for (uint8 i = 0; i < GetEntries().GetCount(); i++) {
            if (!(GetPlayedBitTable() & m_iBitTable[i])) {
                uFreeSounds[iFreeIndex] = i;
                iFreeIndex++;
            }
        }
        if (iFreeIndex == 0) {
            SetPlayedBitTable(0);
        }
        lIndex = static_cast<int32>(iFreeIndex * g_pSysInterface->FRand(0, 0));
        lIndex = uFreeSounds[lIndex];
        if (iFreeIndex == 1) {
            SetPlayedBitTable(0);
        }
        SetPlayedBitTable(GetPlayedBitTable() | m_iBitTable[lIndex]);
        break;
    }
    case Linear:
        lIndex = GetPlayedBitTable();
        SetPlayedBitTable(GetPlayedBitTable() + 1);
        if (GetPlayedBitTable() >= GetEntries().GetCount()) {
            SetPlayedBitTable(0);
        }
        break;
    default:
        return 0;
    }
    if (lIndex >= GetEntries().GetCount()) {
        lIndex = GetEntries().GetCount() - 1;
    }
    if (!GetEntries().IsValid()) {
        return 0;
    }
    pCurrentEntry = GetEntries().GetEntry(lIndex);
    if (!pCurrentEntry) {
        return 0;
    }
    iOffset = pCurrentEntry->AsIndex();
    return g_pSysInterface->m_pSoundDll->GetPackedObject(iOffset);
}

// 0x00237700: ZAudioType<(ZAudioTypes::EType)2>::ZPacked::BuildBitTable (68 bytes)
void ZAudioType<ZAudioTypes::Set>::ZPacked::BuildBitTable() {
    m_iBitTable[0] = 1;
    for (uint8 i = 1; i < 32u; i++) {
        m_iBitTable[i] = m_iBitTable[i - 1] << 1;
    }
}

// 0x0044ec24: TAudioTypeList<unsigned int, ZAudioTypeBase::ZPackedBase>::GetPackedEntry (68 bytes)
template <> uint32 TAudioTypeList<uint32, ZAudioTypeBase::ZPackedBase>::GetPackedEntry(uint32 _entryIndex) const {
    if (_entryIndex >= m_EntryCount) {
        return 0;
    }
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    return offsets[_entryIndex];
}

uint32 ZAudioType<ZAudioTypes::Set>::ZPacked::m_iBitTable[32];

template <> IAudioInterface *ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance;

// 0x0044ebf0: TAudioTypeList<unsigned int, ZAudioTypeBase::ZPackedBase>::GetEntry (52 bytes)
template <> ZAudioTypeBase::ZPackedBase *TAudioTypeList<uint32, ZAudioTypeBase::ZPackedBase>::GetEntry(
    uint8 _entryIndex) const {
    IAudioInterface *pInterface =
        ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance;
    return static_cast<ZAudioTypeBase::ZPackedBase *>(pInterface->GetPackedData(GetPackedEntry(_entryIndex)));
}

