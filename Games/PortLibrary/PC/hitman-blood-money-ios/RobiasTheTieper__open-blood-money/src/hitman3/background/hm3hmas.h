#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3HMAS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3HMAS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"

enum EDressQuality {
    eQualityBad = 0,
    eQualityGood = 1,
    eQualitySuper = 2,
    eQualityPerfect = 3,
    eQualityHitman = 4
};

#include "hitman3/background/securityzonetype.h"
#include "engine/zstdlib/zbitfield.h"

class ZHM3ClothBundle;

class ZHM3HmAs : public ZGROUP {
    friend struct cProperties;
    friend class ZHitman3;
    friend class ZHM3ClothBundle;
    friend class ZHM3Actor;
public:
    ZHM3HmAs(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3HmAs();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void CopyData(const ZGROUP *pZSourceGeom);
    virtual bool IsZoneAllowed(ESecurityZone eZone);

    ZHM3ClothBundle *GetClothBundle();
    REFTAB &GetWeaponsAllowed() { return m_rtWeaponsAllowed; }
    int32 GetDisguiseGroup() const { return m_iDisguiseGroup; }

    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

private:
    REF m_rClothBundleGroup;        // 0x4c
    AUDIOREF m_FootwearMaterial;    // 0x50
    REFTAB m_rtWeaponsAllowed;      // 0x54
public:
    EDressQuality m_eDressQuality;  // 0x70
private:
    ZBitfield<ESecurityZone> m_AllowedZones; // 0x74
    REFTAB m_rtItemContainerAllowed; // 0x78
    int32 m_iDisguiseGroup;         // 0x94
    bool m_bMayUseLadders;          // 0x98
    ZRTString ExtraOptionName;      // 0x9c
};

typedef char check_zhm3hmas_size[(sizeof(void *) != 4 || (sizeof(ZHM3HmAs) == 0xa0)) ? 1 : -1];

#endif
