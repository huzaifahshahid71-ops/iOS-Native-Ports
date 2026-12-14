#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPROPERTYINFO_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPROPERTYINFO_H

struct cNode;

namespace RTP {

struct cNode;

struct ZPropertyInfo {
    cNode *First;
    ZPropertyInfo *Super;
    const char *Name;
};

}

using RTP::ZPropertyInfo;

struct ZSerializableBase {
};

struct ZStructureBase : ZSerializableBase {
};

typedef char check_zpropertyinfo_size[(sizeof(void *) != 4 || (sizeof(ZPropertyInfo) == 12)) ? 1 : -1];

#endif
