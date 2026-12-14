#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_PACKED_STREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_PACKED_STREAM_H

#include "engine/serializerlib/serializerstream.h"
#include "engine/serializerlib/inputstreambase.h"
#include "common/zstl/zstlstring.h"
#include "engine/serializerlib/dictionary.h"
#include "engine/serializerlib/streambase.h"
#include "engine/serializerlib/high_level_stream.h"

class ZMemoryOutputStream;

class ZPackedStream {
public:
    enum ETag {
        TAG_NULL = 0,
        TAG_FLAG_Named = 128,
        TAG_Array = 1,
        TAG_BeginObject = 2,
        TAG_Reference = 3,
        TAG_Container = 4,
        TAG_Char = 5,
        TAG_Bool = 6,
        TAG_Int8 = 7,
        TAG_Int16 = 8,
        TAG_Int32 = 9,
        TAG_Float32 = 10,
        TAG_Float64 = 11,
        TAG_String = 12,
        TAG_RawData = 13,
        TAG_Enum = 14,
        TAG_Bitfield = 15,
        TAG_EndArray = 124,
        TAG_SkipMark = 125,
        TAG_EndObject = 126,
        TAG_EndOfStream = 127,
        TAG_NamedArray = TAG_FLAG_Named | TAG_Array,
        TAG_BeginNamedObject = TAG_FLAG_Named | TAG_BeginObject,
        TAG_NamedReference = TAG_FLAG_Named | TAG_Reference,
        TAG_NamedContainer = TAG_FLAG_Named | TAG_Container,
        TAG_NamedChar = TAG_FLAG_Named | TAG_Char,
        TAG_NamedBool = TAG_FLAG_Named | TAG_Bool,
        TAG_NamedInt8 = TAG_FLAG_Named | TAG_Int8,
        TAG_NamedInt16 = TAG_FLAG_Named | TAG_Int16,
        TAG_NamedInt32 = TAG_FLAG_Named | TAG_Int32,
        TAG_NamedFloat32 = TAG_FLAG_Named | TAG_Float32,
        TAG_NamedFloat64 = TAG_FLAG_Named | TAG_Float64,
        TAG_NamedString = TAG_FLAG_Named | TAG_String,
        TAG_NamedRawData = TAG_FLAG_Named | TAG_RawData,
        TAG_NamedEnum = TAG_FLAG_Named | TAG_Enum,
        TAG_NamedBitfield = TAG_FLAG_Named | TAG_Bitfield
    };

    static bool IsNamed(const ETag tag) { return (tag >> 7) != 0; }
    static const char *GetName(ETag tag);
    static ETag GetHeaderTag(ISerializerStream::EPropertyType type);
    static ETag GetNamedHeaderTag(ISerializerStream::EPropertyType type);
    static ETag GetFooterTag(ISerializerStream::EPropertyType type);
};

class ZPackedInput : public IInputSerializerStream, public ZPackedStream {
public:
    ZPackedInput(ZInputStreamBase &in, ZInputStreamBase *data);
    void Init();
    virtual ~ZPackedInput();
    virtual void End();
    virtual void ExchangeContainer(const ZToken token, uint32 &size);
    virtual void ExchangeRaw(const ZToken token, void *address, const uint32 size);
    virtual ZToken GetToken(const char *name);
    virtual void BeginArray(const ZToken token, const uint32 size);
    virtual void EndArray();
    virtual void ExchangeHeader(const ZToken name, const EPropertyType type);
    virtual void ExchangeFooter(const EPropertyType type);
    virtual void ExchangeData(bool &data);
    virtual void ExchangeData(int32 &data);
    virtual void ExchangeData(uint32 &data);
    virtual void ExchangeData(int16 &data);
    virtual void ExchangeData(uint16 &data);
    virtual void ExchangeData(char &data);
    virtual void ExchangeData(uint8 &data);
    virtual void ExchangeData(float &data);
    virtual void ExchangeData(double &data);
    virtual void ExchangeData(const char *&data);
    virtual void ExchangeData(zstring &data);
    virtual void ExchangeData(void *data, const ZEnumInfo &description);
    virtual void ExchangeData(ZBitfieldBase &data, const ZEnumInfo &description);
    virtual void ExchangeData(ZSerializable &data);
    virtual bool Visit(ISerializerVisitor &visitor);

    void VisitStringTable(ISerializerVisitor &visitor, const ZToken name);
    void VisitBitfield(ISerializerVisitor &visitor, const ZToken name);
    void VisitStringTableBitfield(ISerializerVisitor &visitor, const ZToken name);

private:
    bool CheckTag(ETag expected_tag);
    bool CheckName(const ZToken expected_token);
    void CheckSignature();

    ZInputStreamBase &m_Input; // 0x24
    ZInputStreamBase *m_DataStream; // 0x28
    ZPackedDictionary_Serializerlib m_Dictionary; // 0x2c
    ZTokenTable_Serializerlib m_StringTable; // 0x44
    bool m_BigEndian; // 0x50
    bool m_Finishing; // 0x51
    unsigned char unknown_052[0x2];
};

typedef char check_zoutputstreambase_size[(sizeof(void *) != 4 || (sizeof(ZOutputStreamBase) == 0x8)) ? 1 : -1];

inline ZOutputStreamBase &operator<<(ZOutputStreamBase &out, const uint32 &value) {
    out.Write(&value, 1);
    return out;
}

class ZPackedOutput : public IOutputSerializerStream, public ZPackedStream {
public:
    ZPackedOutput(IOutputStream &out, IOutputStream *data_stream, const EType type, const EContent content,
        const bool big_endian);
    virtual ~ZPackedOutput();
    virtual void Skip();
    virtual void End();
    virtual void ExchangeContainer(const ZToken token, uint32 &size);
    virtual void ExchangeRaw(const ZToken token, void *address, const uint32 size);
    virtual ZToken GetToken(const char *name);
    virtual void BeginArray(const ZToken token, const uint32 size);
    virtual void EndArray();
    virtual void ExchangeHeader(const ZToken name, const EPropertyType type);
    virtual void ExchangeFooter(const EPropertyType type);
    virtual void ExchangeData(bool &data);
    virtual void ExchangeData(int32 &data);
    virtual void ExchangeData(uint32 &data);
    virtual void ExchangeData(int16 &data);
    virtual void ExchangeData(uint16 &data);
    virtual void ExchangeData(char &data);
    virtual void ExchangeData(uint8 &data);
    virtual void ExchangeData(float &data);
    virtual void ExchangeData(double &data);
    virtual void ExchangeData(const char *&data);
    virtual void ExchangeData(zstring &data);
    virtual void ExchangeData(void *data, const ZEnumInfo &description);
    virtual void ExchangeData(ZBitfieldBase &data, const ZEnumInfo &description);
    virtual void ExchangeData(ZSerializable &data);

private:
    void WriteTag(ETag tag) {
        if (m_Type & TYPE_Tags) {
            uint8 value = tag;
            m_DataStream->Write(&value, 1);
        }
    }

    ZOutputStream m_Output; // 0x18
    ZOutputStreamBase *m_DataStream; // 0x1028
    ZMemoryOutputStream *m_TemporaryStream; // 0x102c
    uint32 m_NumberOfObjects; // 0x1030
    ZFastDictionary m_Dictionary; // 0x1034
    IDictionary *m_StringTable; // 0x1240
    IDictionary_Serializerlib *m_StringTableSave; // 0x1244
};

typedef char check_zpackedinput_size[(sizeof(void *) != 4 || (sizeof(ZPackedInput) == 0x54)) ? 1 : -1];
typedef char check_zpackedoutput_size[(sizeof(void *) != 4 || (sizeof(ZPackedOutput) == 0x1248)) ? 1 : -1];

#endif
