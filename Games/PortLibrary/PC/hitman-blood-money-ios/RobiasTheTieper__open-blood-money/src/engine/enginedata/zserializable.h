#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ZSERIALIZABLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ZSERIALIZABLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ISerializerStream;

// Root of the serializable class chain. The debug record gives a polymorphic
// class of size 0x4; the slot order below is the reference vtable
// _ZTV13ZSerializable (tools/vtable_evidence.py --declarations ZSerializable).
// The scalar and deleting destructors occupy slots 0 and 1.
class IInputSerializerStream;
class IOutputSerializerStream;

class ZSerializable : public ZSerializableBase {
public:
    virtual ~ZSerializable() {}
    virtual void PreSave(ISerializerStream &stream) {}
    virtual void PostSave(ISerializerStream &stream) {}
    virtual void PreLoad(ISerializerStream &stream) {}
    virtual bool PostLoad(ISerializerStream &stream) { return true; }
    virtual bool PostProcess(const FILTER filter, const uint32 pass) { return true; }
    virtual void LoadSave(ISerializerStream &stream, const bool saving) {}
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual void ExchangeObject(ISerializerStream &stream) {}
    virtual void SetToDefault() {}
    virtual uint32 GetTypeID() { return 0; }
};

typedef char check_zserializable_size[(sizeof(void *) != 4 || (sizeof(ZSerializable) == 0x4)) ? 1 : -1];
typedef char check_zserializable_align[(sizeof(void *) != 4 || (__alignof__(ZSerializable) == 4)) ? 1 : -1];

#endif
