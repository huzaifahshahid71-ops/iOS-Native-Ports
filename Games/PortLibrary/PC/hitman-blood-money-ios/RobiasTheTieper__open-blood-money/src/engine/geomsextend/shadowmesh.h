#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SHADOWMESH_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SHADOWMESH_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
struct ZBaseGeom;

class ZShadowMesh : public ZSTDOBJ {
public:
    ZShadowMesh(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZShadowMesh();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
};

typedef char check_shadowmesh_size[(sizeof(void *) != 4 || (sizeof(ZShadowMesh) == 0x10)) ? 1 : -1];

#endif
