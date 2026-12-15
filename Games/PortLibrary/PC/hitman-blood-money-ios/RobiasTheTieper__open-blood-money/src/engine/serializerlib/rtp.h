#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_RTP_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_RTP_H

#include "openblood/engine_types.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP {

void LoadSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream);
void SaveSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream);

class cBase : public ZSerializable {
public:
    virtual ~cBase() {}
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual uint32 GetTypeID();
    static ZPropertyInfo Info;
};

}

#endif
