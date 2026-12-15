#include "engine/enginedata/enginedatabase.h"
#include "engine/serializerlib/serializerstream.h"

// 0x0016a504: ZSerializable::LoadObject (36 bytes)
void ZSerializable::LoadObject(IInputSerializerStream &stream) {
    ExchangeObject(stream);
}

// 0x0016a528: ZSerializable::SaveObject (36 bytes)
void ZSerializable::SaveObject(IOutputSerializerStream &stream) {
    ExchangeObject(stream);
}

