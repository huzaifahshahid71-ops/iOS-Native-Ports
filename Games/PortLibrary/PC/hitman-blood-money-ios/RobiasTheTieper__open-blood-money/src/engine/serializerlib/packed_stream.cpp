#include "engine/serializerlib/packed_stream.h"
#include "engine/serializerlib/memorystream.h"
#include "engine/geomsextend/zitem.h"
#include "openblood/crt.h"

inline void *operator new(size_t, void *pMemory) throw() { return pMemory; }

enum { PACKED_BITFIELD_WIDTH = sizeof(uint32) * 8 };
static const char PACKED_STREAM_SIGNATURE[] = "IOPacked v0.1";

static inline const char *FindItemName(const ZEnumInfo &description, const void *data) {
    switch (description.GetSize()) {
    case 1:
        return description.FindItem(*static_cast<const uint8 *>(data));
    case 2:
        return description.FindItem(*static_cast<const uint16 *>(data));
    case 4:
        return description.FindItem(*static_cast<const uint32 *>(data));
    }
    return 0;
}

// 0x00167008: ZPackedStream::GetHeaderTag (156 bytes)
ZPackedStream::ETag ZPackedStream::GetHeaderTag(ISerializerStream::EPropertyType type) {
    switch (type) {
    case ISerializerStream::PT_RawData:
        return TAG_RawData;
    case ISerializerStream::PT_Char:
        return TAG_Char;
    case ISerializerStream::PT_Bool:
        return TAG_Bool;
    case ISerializerStream::PT_Int8:
    case ISerializerStream::PT_UInt8:
        return TAG_Int8;
    case ISerializerStream::PT_Int16:
    case ISerializerStream::PT_UInt16:
        return TAG_Int16;
    case ISerializerStream::PT_Int32:
    case ISerializerStream::PT_UInt32:
        return TAG_Int32;
    case ISerializerStream::PT_Float32:
        return TAG_Float32;
    case ISerializerStream::PT_Float64:
        return TAG_Float64;
    case ISerializerStream::PT_String:
        return TAG_String;
    case ISerializerStream::PT_Enum:
        return TAG_Enum;
    case ISerializerStream::PT_Bitfield:
        return TAG_Bitfield;
    case ISerializerStream::PT_Object:
        return TAG_BeginObject;
    case ISerializerStream::PT_Reference:
        return TAG_Reference;
    case ISerializerStream::PT_Container:
        return TAG_Container;
    }
    return TAG_NULL;
}

// 0x001670a4: ZPackedStream::GetNamedHeaderTag (156 bytes)
ZPackedStream::ETag ZPackedStream::GetNamedHeaderTag(ISerializerStream::EPropertyType type) {
    switch (type) {
    case ISerializerStream::PT_RawData:
        return TAG_NamedRawData;
    case ISerializerStream::PT_Char:
        return TAG_NamedChar;
    case ISerializerStream::PT_Bool:
        return TAG_NamedBool;
    case ISerializerStream::PT_Int8:
    case ISerializerStream::PT_UInt8:
        return TAG_NamedInt8;
    case ISerializerStream::PT_Int16:
    case ISerializerStream::PT_UInt16:
        return TAG_NamedInt16;
    case ISerializerStream::PT_Int32:
    case ISerializerStream::PT_UInt32:
        return TAG_NamedInt32;
    case ISerializerStream::PT_Float32:
        return TAG_NamedFloat32;
    case ISerializerStream::PT_Float64:
        return TAG_NamedFloat64;
    case ISerializerStream::PT_String:
        return TAG_NamedString;
    case ISerializerStream::PT_Enum:
        return TAG_NamedEnum;
    case ISerializerStream::PT_Bitfield:
        return TAG_NamedBitfield;
    case ISerializerStream::PT_Object:
        return TAG_BeginNamedObject;
    case ISerializerStream::PT_Reference:
        return TAG_NamedReference;
    case ISerializerStream::PT_Container:
        return TAG_NamedContainer;
    }
    return TAG_NULL;
}

// 0x00167140: ZPackedStream::GetFooterTag (16 bytes)
ZPackedStream::ETag ZPackedStream::GetFooterTag(ISerializerStream::EPropertyType type) {
    if (type == ISerializerStream::PT_Object)
        return TAG_EndObject;
    return TAG_NULL;
}

// 0x00167150: ZPackedStream::GetName (436 bytes)
const char *ZPackedStream::GetName(ETag tag) {
    switch (tag) {
    case TAG_Array:
        return "ZPackedStream::TAG_Array";
    case TAG_BeginObject:
        return "ZPackedStream::TAG_BeginObject";
    case TAG_Reference:
        return "ZPackedStream::TAG_Reference";
    case TAG_Container:
        return "ZPackedStream::TAG_Container";
    case TAG_Char:
        return "ZPackedStream::TAG_Char";
    case TAG_Bool:
        return "ZPackedStream::TAG_Bool";
    case TAG_Int8:
        return "ZPackedStream::TAG_Int8";
    case TAG_Int16:
        return "ZPackedStream::TAG_Int16";
    case TAG_Int32:
        return "ZPackedStream::TAG_Int32";
    case TAG_Float32:
        return "ZPackedStream::TAG_Float32";
    case TAG_Float64:
        return "ZPackedStream::TAG_Float64";
    case TAG_String:
        return "ZPackedStream::TAG_String";
    case TAG_RawData:
        return "ZPackedStream::TAG_RawData";
    case TAG_Bitfield:
        return "ZPackedStream::TAG_Bitfield";
    case TAG_EndArray:
        return "ZPackedStream::TAG_EndArray";
    case TAG_SkipMark:
        return "ZPackedStream::TAG_SkipMark";
    case TAG_EndObject:
        return "ZPackedStream::TAG_EndObject";
    case TAG_EndOfStream:
        return "ZPackedStream::TAG_EndOfStream";
    case TAG_NamedArray:
        return "ZPackedStream::TAG_NamedArray";
    case TAG_BeginNamedObject:
        return "ZPackedStream::TAG_BeginNamedObject";
    case TAG_NamedReference:
        return "ZPackedStream::TAG_NamedReference";
    case TAG_NamedContainer:
        return "ZPackedStream::TAG_NamedContainer";
    case TAG_NamedChar:
        return "ZPackedStream::TAG_NamedChar";
    case TAG_NamedBool:
        return "ZPackedStream::TAG_NamedBool";
    case TAG_NamedInt8:
        return "ZPackedStream::TAG_NamedInt8";
    case TAG_NamedInt16:
        return "ZPackedStream::TAG_NamedInt16";
    case TAG_NamedInt32:
        return "ZPackedStream::TAG_NamedInt32";
    case TAG_NamedFloat32:
        return "ZPackedStream::TAG_NamedFloat32";
    case TAG_NamedFloat64:
        return "ZPackedStream::TAG_NamedFloat64";
    case TAG_NamedString:
        return "ZPackedStream::TAG_NamedString";
    case TAG_NamedRawData:
        return "ZPackedStream::TAG_NamedRawData";
    case TAG_NamedBitfield:
        return "ZPackedStream::TAG_NamedBitfield";
    default:
        return "ZPackedStream::TAG_UNKNOWN";
    }
}

// 0x00167304: ZPackedInput::BeginArray (208 bytes)
void ZPackedInput::BeginArray(ZToken token, const uint32 size) {
    if (token == ZToken::Void || !UsesDictionary()) {
        CheckTag(TAG_Array);
    } else {
        CheckTag(TAG_NamedArray);
        CheckName(token);
    }
    if (UsesTags()) {
        uint32 storedSize;
        m_DataStream->Read(&storedSize, 1);
    }
}

// 0x001673d4: ZPackedInput::EndArray (24 bytes)
void ZPackedInput::EndArray() {
    CheckTag(TAG_EndArray);
}

// 0x001673ec: ZPackedInput::ExchangeHeader (144 bytes)
void ZPackedInput::ExchangeHeader(ZToken name, EPropertyType type) {
    if (name == ZToken::Void || !UsesDictionary()) {
        CheckTag(GetHeaderTag(type));
        return;
    }
    CheckTag(GetNamedHeaderTag(type));
    CheckName(name);
}

// 0x0016747c: ZPackedInput::ExchangeFooter (68 bytes)
void ZPackedInput::ExchangeFooter(EPropertyType type) {
    ETag tag = GetFooterTag(type);
    if (tag != TAG_NULL)
        CheckTag(tag);
}

// 0x001674c0: ZPackedInput::ExchangeData (68 bytes)
void ZPackedInput::ExchangeData(bool &data) {
    uint8 value;
    m_DataStream->Read(&value, 1);
    data = value != 0;
}

// 0x00167504: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(int32 &data) {
    m_DataStream->Read(&data, 1);
}

// 0x00167554: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(uint32 &data) {
    m_DataStream->Read(&data, 1);
}

// 0x001675a4: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(int16 &data) {
    m_DataStream->Read(&data, 1);
}

// 0x001675f4: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(uint16 &data) {
    m_DataStream->Read(&data, 1);
}

// 0x00167644: ZPackedInput::ExchangeData (40 bytes)
void ZPackedInput::ExchangeData(char &data) {
    m_DataStream->Read(&data, 1);
}

// 0x0016766c: ZPackedInput::ExchangeData (40 bytes)
void ZPackedInput::ExchangeData(uint8 &data) {
    m_DataStream->Read(&data, 1);
}

// 0x00167694: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(float &data) {
    m_DataStream->Read(&data, 1);
}

// 0x001676e4: ZPackedInput::ExchangeData (80 bytes)
void ZPackedInput::ExchangeData(double &data) {
    m_DataStream->Read(&data, 1);
}

// 0x00167734: ZPackedInput::ExchangeData (148 bytes)
void ZPackedInput::ExchangeData(const char *&data) {
    data = m_StringTable.GetWord(m_DataStream->Read<uint32>());
}

// 0x001677c8: ZPackedInput::ExchangeData (396 bytes)
void ZPackedInput::ExchangeData(zstring &data) {
    if (UsesStringTable()) {
        data = zstring(m_StringTable.GetWord(m_DataStream->Read<uint32>()));
    } else {
        const uint32 length = m_DataStream->Read<uint32>();
        char buffer[length];
        m_DataStream->Read(buffer, length);
        data = zstring(buffer, length);
    }
}

// 0x00167954: ZPackedInput::ExchangeData (512 bytes)
void ZPackedInput::ExchangeData(void *data, const ZEnumInfo &description) {
    uint32 value;
    if (UsesStringEnums()) {
        if (UsesStringTable()) {
            value = description.FindItem(m_StringTable.GetWord(m_DataStream->Read<uint32>()), 0);
        } else {
            uint32 length = m_DataStream->Read<uint32>();
            char name[length];
            m_DataStream->Read(name, length);
            value = description.FindItem(name, length, 0);
        }
    } else {
        *m_DataStream >> value;
    }
    switch (description.GetSize()) {
    case 1:
        *static_cast<uint8 *>(data) = value;
        break;
    case 2:
        *static_cast<uint16 *>(data) = value;
        break;
    case 4:
        *static_cast<uint32 *>(data) = value;
        break;
    }
}

// 0x00167b54: ZPackedInput::ExchangeData (620 bytes)
void ZPackedInput::ExchangeData(ZBitfieldBase &data, const ZEnumInfo &description) {
    uint32 value;
    if (UsesStringEnums()) {
        value = 0;
        const uint32 bits = m_DataStream->Read<uint32>();
        if (UsesStringTable()) {
            for (uint32 b = 0; b < bits; b++)
                value |= description.FindItem(m_StringTable.GetWord(m_DataStream->Read<uint32>()), 0);
        } else {
            for (uint32 b = 0; b < bits; b++) {
                uint32 length = m_DataStream->Read<uint32>();
                char name[length];
                m_DataStream->Read(name, length);
                value |= description.FindItem(name, length, 0);
            }
        }
    } else {
        *m_DataStream >> value;
    }
    data.SetBitfield(value);
}

// 0x00167dc0: ZPackedInput::ExchangeData (20 bytes)
void ZPackedInput::ExchangeData(ZSerializable &data) {
    _ExchangeObject(data);
}

// 0x00167dd4: ZPackedInput::CheckTag (92 bytes)
bool ZPackedInput::CheckTag(ETag expected_tag) {
    if (m_Type & TYPE_Tags) {
        uint8 tag;
        m_DataStream->Read(&tag, 1);
        if (tag != expected_tag)
            return false;
    }
    return true;
}

// 0x00167e30: ZPackedInput::CheckName (160 bytes)
bool ZPackedInput::CheckName(const ZToken expected_token) {
    if (UsesDictionary()) {
        ZToken token = m_DataStream->Read<uint32>();
        if (token != expected_token && expected_token != ZToken::Joker)
            return false;
    }
    return true;
}

// 0x00167ed0: ZPackedInput::ExchangeRaw (184 bytes)
void ZPackedInput::ExchangeRaw(ZToken token, void *address, const uint32 size) {
    ExchangeHeader(token, PT_RawData);
    if (UsesTags()) {
        uint32 storedSize;
        m_DataStream->Read(&storedSize, 1);
    }
    m_DataStream->Read(static_cast<char *>(address), size);
}

// 0x00167f88: ZPackedInput::ExchangeContainer (132 bytes)
void ZPackedInput::ExchangeContainer(ZToken token, uint32 &length) {
    ExchangeHeader(token, PT_Container);
    m_DataStream->Read(&length, 1);
}

// 0x0016800c: ZPackedInput::End (48 bytes)
void ZPackedInput::End() {
    m_Finishing = true;
    PostProcess();
    ISerializerStream::End();
}

// 0x0016803c: ZPackedInput::ZPackedInput (128 bytes)
ZPackedInput::ZPackedInput(ZInputStreamBase &in, ZInputStreamBase *data)
    : m_Input(in) {
    if (data != 0)
        m_DataStream = data;
    else
        m_DataStream = &in;
    Init();
}

// 0x001680bc: ZPackedInput::~ZPackedInput (132 bytes)
// 0x00168140: ZPackedInput::~ZPackedInput (136 bytes)
ZPackedInput::~ZPackedInput() {
}

// 0x001681c8: ZPackedInput::CheckSignature (84 bytes)
void ZPackedInput::CheckSignature() {
    const char *signature = PACKED_STREAM_SIGNATURE;
    char received;
    char expected;
    do {
        m_Input.Read(&received, 1);
        expected = *signature++;
    } while (expected);
}

// 0x0016821c: ZPackedInput::Init (380 bytes)
void ZPackedInput::Init() {
    CheckSignature();
    uint8 bigEndian;
    m_Input.Read(&bigEndian, 1);
    m_BigEndian = bigEndian != 0;
    m_Input.SetBigEndian(m_BigEndian);
    m_DataStream->SetBigEndian(m_BigEndian);
    int32 type;
    m_Input.Read(&type, 1);
    m_Type = static_cast<EType>(type);
    int32 content;
    m_Input.Read(&content, 1);
    m_Content = static_cast<EContent>(content);
    if (UsesDictionary())
        m_Dictionary.Load(m_Input);
    if (UsesStringTable())
        m_StringTable.Load(m_Input);
    uint32 numberOfObjects;
    m_Input.Read(&numberOfObjects, 1);
    ZSerializable *initialObject = 0;
    m_ProcessTable.Resize(numberOfObjects, initialObject);
    m_Finishing = false;
}

// 0x00168398: ZPackedInput::Visit (1464 bytes)
bool ZPackedInput::Visit(ISerializerVisitor &visitor) {
    uint8 tag_byte;
    m_DataStream->Read(&tag_byte, 1);
    const ETag tag = static_cast<ETag>(tag_byte);
    ZToken name = -1;
    if (IsNamed(tag)) {
        name = m_DataStream->Read<uint32>();
    } else {
        name = ZToken::Void;
    }
    switch (tag) {
    case TAG_BeginObject:
    case TAG_BeginNamedObject:
        visitor.BeginObject(name);
        return true;
    case TAG_SkipMark:
        visitor.Skip();
        return true;
    case TAG_EndObject:
        visitor.EndObject();
        return true;
    case TAG_Reference:
    case TAG_NamedReference:
        visitor.Reference(name, m_DataStream->Read<uint32>());
        return true;
    case TAG_Char:
    case TAG_Int8:
    case TAG_NamedChar:
    case TAG_NamedInt8: {
        char str;
        m_DataStream->Read(&str, 1);
        visitor.Data(name, str);
        return true;
    }
    case TAG_Container:
    case TAG_NamedContainer:
        visitor.Container(name, m_DataStream->Read<uint32>());
        return true;
    case TAG_Bool:
    case TAG_NamedBool: {
        bool data;
        uint8 raw;
        m_DataStream->Read(&raw, 1);
        data = raw != 0;
        visitor.Data(name, data);
        return true;
    }
    case TAG_Int16:
    case TAG_NamedInt16: {
        int16 data;
        m_DataStream->Read(&data, 1);
        visitor.Data(name, data);
        return true;
    }
    case TAG_Int32:
    case TAG_NamedInt32: {
        int32 data;
        m_DataStream->Read(&data, 1);
        visitor.Data(name, data);
        return true;
    }
    case TAG_Float32:
    case TAG_NamedFloat32: {
        float data;
        m_DataStream->Read(&data, 1);
        visitor.Data(name, data);
        return true;
    }
    case TAG_Float64:
    case TAG_NamedFloat64: {
        double data;
        m_DataStream->Read(&data, 1);
        visitor.Data(name, data);
        return true;
    }
    case TAG_String:
    case TAG_NamedString:
        VisitStringTable(visitor, name);
        return true;
    case TAG_RawData:
    case TAG_NamedRawData: {
        uint32 size;
        m_DataStream->Read(&size, 1);
        char *data = new char[size];
        m_DataStream->Read(data, size);
        visitor.Data(name, data, size);
        delete[] data;
        return true;
    }
    case TAG_Enum:
    case TAG_NamedEnum:
        if (UsesStringEnums()) {
            VisitStringTable(visitor, name);
        } else {
            int32 data;
            m_DataStream->Read(&data, 1);
            visitor.Data(name, data);
        }
        return true;
    case TAG_Bitfield:
    case TAG_NamedBitfield:
        if (UsesStringEnums()) {
            if (UsesStringTable())
                VisitStringTableBitfield(visitor, name);
            else
                VisitBitfield(visitor, name);
        } else {
            int32 data;
            m_DataStream->Read(&data, 1);
            visitor.Data(name, data);
        }
        return true;
    case TAG_Array:
    case TAG_NamedArray: {
        uint32 size;
        m_DataStream->Read(&size, 1);
        visitor.BeginArray(name, size);
        return true;
    }
    case TAG_EndArray:
        visitor.EndArray();
        return true;
    case TAG_EndOfStream:
        visitor.End();
        return false;
    }
    return false;
}

// 0x00168950: ZPackedInput::VisitStringTable (392 bytes)
void ZPackedInput::VisitStringTable(ISerializerVisitor &visitor, const ZToken name) {
    if (UsesStringTable()) {
        visitor.Data(name, m_StringTable.GetWord(m_DataStream->Read<uint32>()));
    } else {
        const uint32 length = m_DataStream->Read<uint32>();
        char buffer[length + 1];
        m_DataStream->Read(buffer, length);
        buffer[length] = 0;
        visitor.Data(name, buffer);
    }
}

// 0x00168ad8: ZPackedInput::VisitBitfield (628 bytes)
void ZPackedInput::VisitBitfield(ISerializerVisitor &visitor, const ZToken name) {
    m_DataStream->Read<uint32>();
    const char *values[PACKED_BITFIELD_WIDTH];
    zstring textValues[PACKED_BITFIELD_WIDTH];
    const uint32 bits = m_DataStream->Read<uint32>();
    for (uint32 b = 0; b < bits; b++) {
        const uint32 length = m_DataStream->Read<uint32>();
        char buffer[length];
        m_DataStream->Read(buffer, length);
        textValues[b] = zstring(buffer, length);
        values[b] = textValues[b].c_str();
    }
    for (uint32 b = bits; b < PACKED_BITFIELD_WIDTH; b++)
        values[b] = 0;
    visitor.Bitfield(name, values);
}

// 0x00168d4c: ZPackedInput::VisitStringTableBitfield (376 bytes)
void ZPackedInput::VisitStringTableBitfield(ISerializerVisitor &visitor, const ZToken name) {
    uint32 count = m_DataStream->Read<uint32>();
    const char *strings[PACKED_BITFIELD_WIDTH];
    for (uint32 i = 0; i < count; i++)
        strings[i] = m_StringTable.GetWord(m_DataStream->Read<uint32>());
    for (uint32 i = count; i < PACKED_BITFIELD_WIDTH; i++)
        strings[i] = 0;
    visitor.Bitfield(name, strings);
}

// 0x00168ec4: ZPackedOutput::ZPackedOutput (676 bytes)
ZPackedOutput::ZPackedOutput(IOutputStream &out, IOutputStream *data_stream, const EType type,
    const EContent content, const bool big_endian)
    : IOutputSerializerStream(type, content), m_Output(out) {
    if (data_stream != 0) {
        m_DataStream = new ZOutputStream(*data_stream);
        m_TemporaryStream = 0;
    } else {
        m_TemporaryStream = new ZMemoryOutputStream();
        m_DataStream = m_TemporaryStream;
    }
    m_DataStream->SetBigEndian(big_endian);
    m_Output.SetBigEndian(big_endian);
    m_Output.Write(PACKED_STREAM_SIGNATURE, sizeof(PACKED_STREAM_SIGNATURE));
    m_Output.Write(static_cast<uint8>(big_endian != 0));
    m_Output.Write(reinterpret_cast<const uint32 *>(&m_Type), 1);
    m_Output.Write(reinterpret_cast<const uint32 *>(&m_Content), 1);
    m_NumberOfObjects = 0;
    if (content == CONTENT_SavedGame) {
        ZDictionary_Serializerlib *stringTable = new ZDictionary_Serializerlib();
        m_StringTable = stringTable;
        m_StringTableSave = stringTable;
    } else {
        ZFastDictionary_Serializerlib *stringTable = new ZFastDictionary_Serializerlib();
        m_StringTable = stringTable;
        m_StringTableSave = stringTable;
    }
}

// 0x00169168: ZPackedOutput::~ZPackedOutput (268 bytes)
// 0x00169274: ZPackedOutput::~ZPackedOutput (272 bytes)
ZPackedOutput::~ZPackedOutput() {
    delete m_StringTable;
    delete m_DataStream;
}

// 0x00169384: ZPackedOutput::BeginArray (340 bytes)
void ZPackedOutput::BeginArray(ZToken token, const uint32 size) {
    uint8 value;
    if (token == ZToken::Void || !UsesDictionary()) {
        ETag tag = TAG_Array;
        if (UsesTags()) {
            value = tag;
            m_DataStream->Write(&value, 1);
        }
    } else {
        ETag tag = TAG_NamedArray;
        if (UsesTags()) {
            value = tag;
            m_DataStream->Write(&value, 1);
        }
        if (UsesDictionary()) {
            ZToken name = token;
            m_DataStream->Write(&name.m_Token, 1);
        }
    }
    if (UsesTags())
        m_DataStream->Write(&size, 1);
}

// 0x001694d8: ZPackedOutput::EndArray (72 bytes)
void ZPackedOutput::EndArray() {
    WriteTag(TAG_EndArray);
}

// 0x00169520: ZPackedOutput::ExchangeHeader (276 bytes)
void ZPackedOutput::ExchangeHeader(ZToken name, EPropertyType type) {
    uint8 value;
    if (name == ZToken::Void || !UsesDictionary()) {
        ETag tag = GetHeaderTag(type);
        if (UsesTags()) {
            value = tag;
            m_DataStream->Write(&value, 1);
        }
    } else {
        ETag tag = GetNamedHeaderTag(type);
        if (UsesTags()) {
            value = tag;
            m_DataStream->Write(&value, 1);
        }
        if (UsesDictionary()) {
            ZToken written = name;
            m_DataStream->Write(&written.m_Token, 1);
        }
    }
}

// 0x00169634: ZPackedOutput::ExchangeFooter (96 bytes)
void ZPackedOutput::ExchangeFooter(EPropertyType type) {
    ETag tag = GetFooterTag(type);
    if (tag != TAG_NULL)
        WriteTag(tag);
}

// 0x00169694: ZPackedOutput::ExchangeData (56 bytes)
void ZPackedOutput::ExchangeData(bool &data) {
    uint8 value = data;
    m_DataStream->Write(&value, 1);
}

// 0x001696cc: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(int32 &data) {
    m_DataStream->Write(&data, 1);
}

// 0x0016971c: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(uint32 &data) {
    m_DataStream->Write(&data, 1);
}

// 0x0016976c: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(int16 &data) {
    m_DataStream->Write(&data, 1);
}

// 0x001697bc: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(uint16 &data) {
    m_DataStream->Write(&data, 1);
}

// 0x0016980c: ZPackedOutput::ExchangeData (40 bytes)
void ZPackedOutput::ExchangeData(char &data) {
    m_DataStream->Write(&data, 1);
}

// 0x00169834: ZPackedOutput::ExchangeData (40 bytes)
void ZPackedOutput::ExchangeData(uint8 &data) {
    m_DataStream->Write(&data, 1);
}

// 0x0016985c: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(float &data) {
    m_DataStream->Write(&data, 1);
}

// 0x001698ac: ZPackedOutput::ExchangeData (80 bytes)
void ZPackedOutput::ExchangeData(double &data) {
    m_DataStream->Write(&data, 1);
}

// 0x001698fc: ZPackedOutput::ExchangeData (132 bytes)
void ZPackedOutput::ExchangeData(const char *&data) {
    ZOutputStreamBase *stream = m_DataStream;
    ZToken token = m_StringTable->GetToken(data);
    stream->Write(&token.m_Token, 1);
}

// 0x00169980: ZPackedOutput::ExchangeData (280 bytes)
void ZPackedOutput::ExchangeData(zstring &data) {
    if (UsesStringTable()) {
        ZOutputStreamBase *stream = m_DataStream;
        ZToken token = m_StringTable->GetToken(data.c_str());
        stream->Write(&token.m_Token, 1);
    } else {
        uint32 length = data.size();
        m_DataStream->Write(&length, 1);
        m_DataStream->Write(data.c_str(), length);
    }
}

// 0x00169a98: ZPackedOutput::ExchangeData (568 bytes)
void ZPackedOutput::ExchangeData(void *data, const ZEnumInfo &description) {
    if (UsesStringEnums()) {
        if (UsesStringTable()) {
            const char *name = FindItemName(description, data);
            *m_DataStream << m_StringTable->GetToken(name);
        } else {
            const char *name = FindItemName(description, data);
            const uint32 length = strlen(name);
            *m_DataStream << length;
            m_DataStream->Write(name, length);
        }
    } else {
        switch (description.GetSize()) {
        case 1:
            *m_DataStream << static_cast<uint32>(*static_cast<int8 *>(data));
            break;
        case 2:
            *m_DataStream << static_cast<uint32>(*static_cast<int16 *>(data));
            break;
        case 4:
            *m_DataStream << *static_cast<uint32 *>(data);
            break;
        }
    }
}

// 0x00169cd0: ZPackedOutput::ExchangeData (612 bytes)
void ZPackedOutput::ExchangeData(ZBitfieldBase &data, const ZEnumInfo &description) {
    const uint32 value = data.GetBitfield();
    if (UsesStringEnums()) {
        uint32 setBitCount = 0;
        for (uint32 b = 0; b < PACKED_BITFIELD_WIDTH; b++) {
            if (value & (1 << b))
                setBitCount++;
        }
        *m_DataStream << setBitCount;
        if (UsesStringTable()) {
            for (uint32 b = 0; b < PACKED_BITFIELD_WIDTH; b++) {
                if (value & (1 << b)) {
                    const char *name = description.FindItem(1 << b);
                    *m_DataStream << m_StringTable->GetToken(name);
                }
            }
        } else {
            for (uint32 b = 0; b < PACKED_BITFIELD_WIDTH; b++) {
                if (value & (1 << b)) {
                    const char *name = description.FindItem(1 << b);
                    const uint32 length = strlen(name);
                    *m_DataStream << length;
                    m_DataStream->Write(name, length);
                }
            }
        }
    } else {
        *m_DataStream << value;
    }
}

// 0x00169f34: ZPackedOutput::ExchangeData (32 bytes)
void ZPackedOutput::ExchangeData(ZSerializable &data) {
    m_NumberOfObjects++;
    _ExchangeObject(data);
}

// 0x00169f54: ZPackedOutput::GetToken (116 bytes)
ZToken ZPackedOutput::GetToken(const char *name) {
    if (UsesDictionary()) {
        ZFastDictionary::cNode &node = m_Dictionary.FindOrAdd(name);
        if (node.m_Token == ZToken::Void)
            node.m_Token = ++m_Dictionary.m_NextToken;
        return node.m_Token;
    }
    return ZToken::Void;
}

// 0x00169fc8: ZPackedOutput::ExchangeRaw (176 bytes)
void ZPackedOutput::ExchangeRaw(ZToken token, void *address, const uint32 size) {
    ExchangeHeader(token, PT_RawData);
    if (UsesTags())
        m_DataStream->Write(&size, 1);
    m_DataStream->Write(static_cast<const char *>(address), size);
}

// 0x0016a078: ZPackedOutput::ExchangeContainer (132 bytes)
void ZPackedOutput::ExchangeContainer(ZToken token, uint32 &length) {
    ExchangeHeader(token, PT_Container);
    m_DataStream->Write(&length, 1);
}

// 0x0016a0fc: ZPackedOutput::Skip (72 bytes)
void ZPackedOutput::Skip() {
    WriteTag(TAG_SkipMark);
}

// 0x0016a144: ZPackedOutput::End (320 bytes)
void ZPackedOutput::End() {
    WriteTag(TAG_EndOfStream);
    if (UsesDictionary()) {
        ZPackedDictionary_Serializerlib dictionary(m_Dictionary);
        dictionary.Save(m_Output);
    }
    if (UsesStringTable())
        m_StringTableSave->SaveAsTokenTable(m_Output);
    m_Output.Write(&m_NumberOfObjects, 1);
    if (m_TemporaryStream != 0)
        m_TemporaryStream->CopyTo(m_Output);
    ISerializerStream::End();
}

// 0x0043efc8: ZSimpleArray<ZSerializable*>::Resize (308 bytes)
template <class T> void ZSimpleArray<T>::Resize(const uint32 size, const T &init) {
    if (size == m_Size)
        return;
    char *new_array;
    if (size) {
        new_array = new char[size * sizeof(T)];
        Copy(reinterpret_cast<T *>(m_Array), reinterpret_cast<T *>(new_array), m_Size < size ? m_Size : size);
    } else
        new_array = 0;
    Destruct();
    delete[] m_Array;
    if (m_Size < size)
        Fill(reinterpret_cast<T *>(new_array) + m_Size, size - m_Size, init);
    m_Array = new_array;
    m_Size = size;
}

// 0x0043f12c: IInputSerializerStream::IsSaving (8 bytes)

// 0x0043f134: IOutputSerializerStream::IsSaving (8 bytes)

// 0x0043f13c: ZPackedInput::GetToken (48 bytes)
ZToken ZPackedInput::GetToken(const char *name) {
    if (name != 0)
        return m_Dictionary.GetToken(name);
    return ZToken::Joker;
}

// 0x0043f16c: ZSimpleArray<ZSerializable*>::Destruct (48 bytes)
template void ZSimpleArray<ZSerializable *>::Destruct();

// 0x0043f19c: TDynamicArray<ZRTString>::TDynamicArray (72 bytes)
template <class T> TDynamicArray<T>::TDynamicArray(const T &default_value)
    : m_DefaultValue(default_value) {
    m_Size = 0;
}

template TDynamicArray<ZRTString>::TDynamicArray(const ZRTString &default_value);

// 0x0043f1e4: TDynamicArray<ZDictionary::ZTokenizedString>::TDynamicArray (80 bytes)
template TDynamicArray<ZDictionary::ZTokenizedString>::TDynamicArray(const ZDictionary::ZTokenizedString &default_value);

