#include "common/zstl/zstlalgo.h"
#include "common/zstl/zstlvector.h"
#include "engine/audio/soundengine/packeddata.h"
#include "engine/serializerlib/serializerstream.h"
#include "common/basic/md5.h"

inline Audio::ZPackedData::ZCheckSum::ZCheckSum() {
    m_Chunks.resize(numChunks);
    Clear();
}

inline void Audio::ZPackedData::ZCheckSum::Clear() {
    std::fill(m_Chunks.begin(), m_Chunks.end(), Entry());
}

// 0x00164c58: Audio::ZPackedData::Serialize (152 bytes)
void Audio::ZPackedData::Serialize(ISerializerStream &_stream) {
    if (_stream.IsSaving())
        _Save(_stream);
    else if (_stream.IsLoading())
        _Load(_stream);
}

// 0x00164cf0: Audio::ZPackedData::_Save (896 bytes)
void Audio::ZPackedData::_Save(ISerializerStream &_stream) {
    int id = 'snd';
    _stream.Exchange("PackedID", id);
    _stream.Exchange("PackedSize", m_DataSize);
    int iNumChunks = numChunks;
    _stream.Exchange("NumChunks", iNumChunks);
    if (!m_DataSize)
        return;
    if (IsUsingCheckSums()) {
        ZCheckSum originalCheckSum = GetCheckSum();
        ZCheckSum newCheckSum = _RecalculateCheckSum();
        for (int i = 0; i < numChunks; i++) {
            bool bSerializeEntry = originalCheckSum.m_Chunks[i] != newCheckSum.m_Chunks[i];
            _stream.Exchange("SerializeEntry", bSerializeEntry);
            if (bSerializeEntry) {
                int iChunkSize = GetChunkSizeAtIndex(i);
                _stream.ExchangeRaw("PackedData", GetDataAtIndex(i), iChunkSize);
            }
        }
    } else {
        _stream.ExchangeRaw("PackedData", m_pData, m_DataSize);
    }
}

// 0x00165070: Audio::ZPackedData::_Load (452 bytes)
void Audio::ZPackedData::_Load(ISerializerStream &_stream) {
    int id = 0;
    _stream.Exchange("PackedID", id);
    uint32 iPackedSize = 0;
    _stream.Exchange("PackedSize", iPackedSize);
    if (!m_DataSize)
        return;
    int iNumChunks = 0;
    _stream.Exchange("NumChunks", iNumChunks);
    if (IsUsingCheckSums()) {
        for (int i = 0; i < numChunks; i++) {
            bool bSerializeEntry = false;
            _stream.Exchange("SerializeEntry", bSerializeEntry);
            if (bSerializeEntry)
                _stream.ExchangeRaw("PackedData", GetDataAtIndex(i), GetChunkSizeAtIndex(i));
        }
    } else {
        _stream.ExchangeRaw("PackedData", m_pData, m_DataSize);
    }
}

// 0x00165234: Audio::ZPackedData::_RecalculateCheckSum (564 bytes)
Audio::ZPackedData::ZCheckSum Audio::ZPackedData::_RecalculateCheckSum() {
    ZCheckSum temp;
    for (unsigned int i = 0; i < numChunks; i++) {
        MD5Engine_t m_md5Engine;
        m_md5Engine.reset();
        m_md5Engine.update(reinterpret_cast<uint8 *>(GetDataAtIndex(i)), GetChunkSizeAtIndex(i));
        MD5_t checkSum;
        checkSum.reset();
        m_md5Engine.final(checkSum);
        temp.SetEntry(i, ZCheckSum::Entry(checkSum.md5));
    }
    return temp;
}
