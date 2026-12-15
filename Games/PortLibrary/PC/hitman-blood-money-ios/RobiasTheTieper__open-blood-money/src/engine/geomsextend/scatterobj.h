#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SCATTEROBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_SCATTEROBJ_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
struct ZBaseGeom;

class ZScatterObj : public ZSTDOBJ {
public:
    ZScatterObj(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZScatterObj();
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

typedef char check_scatterobj_size[(sizeof(void *) != 4 || (sizeof(ZScatterObj) == 0x10)) ? 1 : -1];

#endif
