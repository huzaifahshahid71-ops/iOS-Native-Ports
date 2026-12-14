#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZBOUND_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZBOUND_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "openblood/eglobaltreetype.h"

class ZDrawBuffer;
class ISerializerStream;

class ZBOUND : public ZSTDOBJ {
public:
    ZBOUND(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBOUND();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual eGlobalTreeType GetBoundTreeType();
    virtual void Draw(ZDrawBuffer *pDrawBuffer, ZCAMERA *pZCamera, const float *m0, const float *p0);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
};

typedef char check_zbound_size[(sizeof(void *) != 4 || (sizeof(ZBOUND) == 0x10)) ? 1 : -1];

#endif
