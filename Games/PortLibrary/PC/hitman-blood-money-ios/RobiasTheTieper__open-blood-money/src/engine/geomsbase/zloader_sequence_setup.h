#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLOADER_SEQUENCE_SETUP_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLOADER_SEQUENCE_SETUP_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/reftab.h"

enum {
    GEOMCLASS_LoaderSequenceSetup = 0x20011b
};

class ZLoader_Sequence_Setup : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZLoader_Sequence_Setup(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZLoader_Sequence_Setup();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual void ClassInit();
    virtual void ClassInit2();
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

protected:
    ZRTString m_Loader_Script_File;             // 0x10
    REFTAB32 m_Pictures;                        // 0x14
};

typedef char check_zloader_sequence_setup_size[(sizeof(void *) != 4 || (sizeof(ZLoader_Sequence_Setup) == 0xc0)) ? 1 : -1];

#endif
