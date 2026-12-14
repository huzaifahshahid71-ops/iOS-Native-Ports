#include "engine/serializerlib/rtp.h"
#include "hitman3/hitman3/hm3properties.h"

ZPropertyInfo RTP::cBase::Info = { 0, 0, "RTP::cBase" };

namespace RTP {

struct cProperty {
    cNode m_Node;
    tVirtualTable<cProperty> &m_VirtualTable;
};

}

// 0x0016a284: RTP::cBase::LoadObject (68 bytes)
void RTP::cBase::LoadObject(IInputSerializerStream &stream) {
    LoadSerializable(*this, GetProperties(), stream);
}

// 0x0016a2c8: RTP::cBase::SaveObject (68 bytes)
void RTP::cBase::SaveObject(IOutputSerializerStream &stream) {
    SaveSerializable(*this, GetProperties(), stream);
}

// 0x0016a30c: RTP::LoadSerializable (144 bytes)
void RTP::LoadSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream) {
    if (properties.Super) {
        LoadSerializable(serializable, *properties.Super, stream);
    }
    for (cNode *property = properties.First; property; property = property->m_Next) {
        if (stream.TestStreamFilter(property->m_Filter)) {
            cProperty *pProperty = reinterpret_cast<cProperty *>(property);
            pProperty->m_VirtualTable.Load(*pProperty, stream, serializable);
        }
    }
}

// 0x0016a39c: RTP::SaveSerializable (144 bytes)
void RTP::SaveSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream) {
    if (properties.Super) {
        SaveSerializable(serializable, *properties.Super, stream);
    }
    for (cNode *property = properties.First; property; property = property->m_Next) {
        if (stream.TestStreamFilter(property->m_Filter)) {
            cProperty *pProperty = reinterpret_cast<cProperty *>(property);
            pProperty->m_VirtualTable.Save(*pProperty, stream, serializable);
        }
    }
}

// 0x0043f234: RTP::cBase::~cBase (16 bytes)
// 0x0043f244: RTP::cBase::~cBase (32 bytes)

// 0x0043f264: RTP::cBase::GetProperties (12 bytes)
const ZPropertyInfo &RTP::cBase::GetProperties() const { return Info; }

// 0x0043f270: RTP::cBase::GetTypeID (8 bytes)
uint32 RTP::cBase::GetTypeID() { return 0; }

