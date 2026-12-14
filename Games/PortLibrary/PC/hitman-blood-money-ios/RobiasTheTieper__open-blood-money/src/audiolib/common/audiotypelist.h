#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_COMMON_AUDIOTYPELIST_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_COMMON_AUDIOTYPELIST_H

#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlalgo.h"
#include "openblood/crt.h"

// A type table stored inside the packed sound data block. The entries live at
// m_EntryOffset from the block start, so the base address is resolved through
// the sound DLL on every access.
class IAudioTypeList {
public:
    uint16 GetCount() const { return m_EntryCount; }
    uint16 GetCapacity() const { return m_EntryCapacity; }
    uint32 GetEntryOffset() const { return m_EntryOffset; }
    bool IsValid() const { return m_EntryOffset != 0; }

protected:
    void *_GetOffsetsAddress() const;

    uint32 m_EntryOffset;   // 0x0
    uint16 m_EntryCount;    // 0x4
    uint16 m_EntryCapacity; // 0x6
};

template <class T, class U>
class TAudioTypeList : public IAudioTypeList {
public:
    U *GetEntry(uint8 _entryIndex) const;
    T GetPackedEntry(uint32 _entryIndex) const;
    bool Exists(T _entry) const;
    bool ReplaceEntry(T _entry, T _replacement);
    bool AddEntry(T _entry);
    bool RemoveEntry(T _entry);
};

class ZAudioTypeList {
public:
    ZAudioTypeList() { m_Types.m_iSize = 0; }

    void Add(ZAudioTypes::EType _type) {
        if (!Exists(_type)) {
            m_Types.push_back(_type);
        }
    }
    void AddAll() {
        m_Types.clear();
        size_t i = 0;
        while (i < ZAudioTypes::LastEntry) {
            m_Types.push_back(static_cast<ZAudioTypes::EType>(i++));
        }
    }
    const std::vectorS<ZAudioTypes::EType, 25> &GetEntries() const { return m_Types; }
    bool Exists(ZAudioTypes::EType _type) const {
        return std::find(m_Types.begin(), m_Types.end(), _type) != m_Types.end();
    }

private:
    std::vectorS<ZAudioTypes::EType, 25> m_Types;
};

#endif
