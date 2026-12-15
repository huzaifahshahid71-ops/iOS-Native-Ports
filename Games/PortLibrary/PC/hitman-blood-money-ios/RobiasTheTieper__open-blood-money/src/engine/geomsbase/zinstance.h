#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZINSTANCE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZINSTANCE_H

#include "engine/geomsbase/zgroup.h"

struct ZInstanceLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZTemplate : public ZGROUP {
public:
    ZTemplate(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZTemplate();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
};

typedef char check_ztemplate_size[(sizeof(void *) != 4 || (sizeof(ZTemplate) == 0x4c)) ? 1 : -1];

class ZInstance : public ZGROUP {
    friend struct ZInstanceLayoutCheck;

public:
    ZInstance(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZInstance();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();

private:
    REF m_rTemplate;  // 0x4c geometry template instantiated by this object
};

typedef char check_zinstance_size[(sizeof(void *) != 4 || (sizeof(ZInstance) == 0x50)) ? 1 : -1];
typedef char check_zinstance_align[(sizeof(void *) != 4 || (__alignof__(ZInstance) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
struct ZInstanceLayoutCheck {
    typedef char check_zinstance_template_offset[((unsigned int)&(((ZInstance *)0)->m_rTemplate) == 0x4c) ? 1 : -1];
};
#endif

#endif
