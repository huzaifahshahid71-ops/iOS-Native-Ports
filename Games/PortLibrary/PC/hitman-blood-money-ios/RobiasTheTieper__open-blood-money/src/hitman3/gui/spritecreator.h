#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_SPRITECREATOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_SPRITECREATOR_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "hitman3/gui/osd.h"

class ZGEOMCLASSINFO;

class ZSpriteCreator : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZSpriteCreator(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZSpriteCreator();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZGEOM *pSource);
    virtual void ClassInit();
    const SSpriteInfo *GetSpriteInfoPtr() { return m_aSpriteInfo; }
    uint32 GetSpriteTextureId(EOSD_SPRITE_ID id) const { return m_aiTextureIds[id]; }
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    uint32 m_aiTextureIds[128]; // 0x10
    SSpriteInfo m_aSpriteInfo[17]; // 0x210
};

typedef char check_zspritecreator_size[(sizeof(void *) != 4 || (sizeof(ZSpriteCreator) == 0x2dc)) ? 1 : -1];

#endif
