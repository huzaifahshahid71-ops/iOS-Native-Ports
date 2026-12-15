#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HITMANANIM_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HITMANANIM_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"

class ISerializerStream;

class ZHitmanAnim : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZHitmanAnim(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHitmanAnim();
    virtual bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZSTDOBJ *pZSourceGeom);

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    ZRTString m_pHMAnimFileName;
};

typedef char check_zhitmananim_size[(sizeof(void *) != 4 || (sizeof(ZHitmanAnim) == 0x14)) ? 1 : -1];

#endif
