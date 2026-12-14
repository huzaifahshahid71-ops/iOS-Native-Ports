#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_EXT_CONSTSTRING_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_EXT_CONSTSTRING_H

class ISerializerStream;
struct ZRTString;

namespace RTP {
void SaveConstString(ISerializerStream &stream, const char *name, ZRTString &string);
void LoadConstString(ISerializerStream &stream, const char *name, ZRTString &string);
}

#endif
