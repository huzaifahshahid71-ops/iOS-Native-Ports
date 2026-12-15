#include "openblood/engine_types.h"
#include "engine/serializerlib/serializerstream.h"

// 0x00240a18: TIMETYPE::LoadSave (36 bytes)
void TIMETYPE::LoadSave(ISerializerStream &stream) {
    stream.Exchange("secs", secs);
}

