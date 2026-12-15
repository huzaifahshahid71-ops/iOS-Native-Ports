#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SKIPSAVEGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SKIPSAVEGROUP_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
struct ZBaseGeom;
class ISerializerStream;

class ZSkipSaveGroup : public ZGROUP {
public:
    ZSkipSaveGroup(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZSkipSaveGroup();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
};

typedef char check_skipsavegroup_size[(sizeof(void *) != 4 || (sizeof(ZSkipSaveGroup) == 0x4c)) ? 1 : -1];

#endif
