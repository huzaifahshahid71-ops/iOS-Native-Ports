#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZEXTCHAROBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZEXTCHAROBJ_H

#include "engine/zwindows/interface.h"

class ZExtCharObj : public ZCHAROBJ {
public:
    ZExtCharObj(const char *Name = 0, ZBaseGeom *pBaseGeom = 0) : ZCHAROBJ(Name, pBaseGeom) {}
    virtual ~ZExtCharObj() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
};

typedef char check_zextcharobj_size[(sizeof(void *) != 4 || (sizeof(ZExtCharObj) == 0x9c)) ? 1 : -1];

#endif
