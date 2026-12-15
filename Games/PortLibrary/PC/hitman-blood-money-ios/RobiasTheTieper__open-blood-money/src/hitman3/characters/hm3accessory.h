#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACCESSORY_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACCESSORY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsextend/zlnkobj.h"

struct ZHM3AccessoryGeomLayoutCheck;

class ZHM3AccessoryGeom : public ZLNKOBJ {
    friend struct cProperties;
    friend struct ZHM3AccessoryGeomLayoutCheck;

public:
    ZHM3AccessoryGeom(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3AccessoryGeom();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantViewPrimHideUnhideRequest() const;
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual bool WantViewPrimHideMirrors(uint8 lLODControl) const;
    void SetOnHitman(bool bOnHitman) { m_bOnHitman = bOnHitman; }
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    bool m_bOnHitman;   // 0xf4
    unsigned char unknown_0f5[3];
};

typedef char check_zhm3accessorygeom_size[(sizeof(void *) != 4 || (sizeof(ZHM3AccessoryGeom) == 0xf8)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3AccessoryGeomLayoutCheck {
    typedef char check_zhm3accessorygeom_onhitman_offset[((unsigned int)&(((ZHM3AccessoryGeom *)0)->m_bOnHitman) == 0xf4) ? 1 : -1];
};
#endif

#endif
