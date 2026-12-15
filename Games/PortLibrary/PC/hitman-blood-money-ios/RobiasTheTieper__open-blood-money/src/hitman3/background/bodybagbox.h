#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_BODYBAGBOX_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_BODYBAGBOX_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsextend/zactor.h"

class ZGuardQuarterController;

class ZBodyBagBox : public ZSTDOBJ {
    friend struct cProperties;
    friend class ZGuardQuarterController;

public:
    ZBodyBagBox(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZBodyBagBox();
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void ClassInit2();
    int GetPFBodyBagBoxTypeId();
    void AddBodyBagBoxToPF();
    void CopyData(const ZGEOM *pZSourceGeom);

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    PF4::ZMetaNode m_PFNode;
    int m_iCapacity;
};

typedef char check_zbodybagbox_size[(sizeof(void *) != 4 || (sizeof(ZBodyBagBox) == 0x3c)) ? 1 : -1];

#endif
