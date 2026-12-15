#include "engine/serializerlib/ext_conststring.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zrtstring.h"

// 0x00166668: RTP::SaveConstString (44 bytes)
void RTP::SaveConstString(ISerializerStream &stream, const char *name, ZRTString &string) {
    const char *text = string.GetString();
    stream.Exchange(name, text);
}

// 0x00166694: RTP::LoadConstString (252 bytes)
void RTP::LoadConstString(ISerializerStream &stream, const char *name, ZRTString &string) {
    const char *text;
    stream.Exchange(name, text);
    string = text;
}

// 0x00166790: __tcf_1 (28 bytes)

