#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_PACKEDDATA_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_PACKEDDATA_H

#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_PACKEDDATA_TYPES_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_PACKEDDATA_TYPES_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "openblood/crt.h"

class ISerializerStream;

// A packed sound file keeps one checksum record per 16-byte chunk. The record,
// the fixed-capacity checksum table and the packed data itself are nested types
// in the original declarations, which is the nesting the standard algorithms
// instantiated in sound.cpp carry in their symbols.
namespace Audio {

struct ZPackedData {
    static const int numChunks = 1000;
    static const int numWholeChunks = numChunks - 1;

    struct ZCheckSum {
        struct Entry {
            Entry() { memset(m_Buffer, 0, sizeof(m_Buffer)); }
            Entry(const uint8 (&buffer)[16]) { memcpy(m_Buffer, buffer, sizeof(m_Buffer)); }

            bool operator!=(const Entry &other) const {
                return memcmp(m_Buffer, other.m_Buffer, sizeof(m_Buffer)) != 0;
            }

            uint8 m_Buffer[16]; // 0x00
        };

        ZCheckSum();
        ~ZCheckSum() {}
        void Clear();

        void SetEntry(int index, const Entry &entry) { m_Chunks[index] = entry; }
        const Entry &GetEntry(int index) const { return m_Chunks[index]; }

        std::vectorS<Entry, 1000> m_Chunks; // 0x0000
    };

    int8 *m_pData;        // 0x0000
    uint32 m_DataSize;    // 0x0004
    ZCheckSum m_CheckSum; // 0x0008

    ZPackedData();
    ZPackedData(int8 *pData, uint32 dataSize);

    void Serialize(ISerializerStream &_stream);

    int8 *GetData() { return m_pData; }
    uint32 GetDataSize() const { return m_DataSize; }
    const ZCheckSum &GetCheckSum() const { return m_CheckSum; }

    bool IsUsingCheckSums() const { return GetDataSize() > numChunks * 2; }

    int GetChunkSizeAtIndex(int index) const {
        int iWholeDataSize = GetDataSize() / numWholeChunks;
        if (index < numWholeChunks)
            return iWholeDataSize;
        return GetDataSize() - iWholeDataSize * numWholeChunks;
    }

    int8 *GetDataAtIndex(int index) {
        int iChunkSize = GetChunkSizeAtIndex(index);
        if (index < numWholeChunks)
            return GetData() + iChunkSize * index;
        int iWholeDataSize = (GetDataSize() / numWholeChunks) * numWholeChunks;
        return GetData() + iWholeDataSize;
    }

    void Clear();

private:
    void _Save(ISerializerStream &_stream);
    void _Load(ISerializerStream &_stream);
    ZCheckSum _RecalculateCheckSum();
};

}

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zpackeddata_size[(sizeof(Audio::ZPackedData) == 0x3e8c) ? 1 : -1];
typedef char check_zpackeddata_checksum_offset[((unsigned int)&((Audio::ZPackedData *)0)->m_CheckSum == 0x8) ? 1 : -1];
#endif

#endif

#endif
