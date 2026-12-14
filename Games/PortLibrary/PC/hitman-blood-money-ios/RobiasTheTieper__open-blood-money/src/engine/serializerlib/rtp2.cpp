#include "engine/serializerlib/rtp2.h"

// 0x0016a42c: RTP::ZEnumProperty::Save (108 bytes)
void RTP::ZEnumProperty::Save(ZEnumProperty &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    EnumValue &value = object.*self.m_Offset;
    const ZEnumInfo &enumInfo = *self.m_Info;
    stream.ExchangeEnum(stream.GetToken(name), &value, 1, enumInfo);
}

// 0x0016a498: RTP::ZEnumProperty::Load (108 bytes)
void RTP::ZEnumProperty::Load(ZEnumProperty &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    EnumValue &value = object.*self.m_Offset;
    const ZEnumInfo &enumInfo = *self.m_Info;
    stream.ExchangeEnum(stream.GetToken(name), &value, 1, enumInfo);
}
