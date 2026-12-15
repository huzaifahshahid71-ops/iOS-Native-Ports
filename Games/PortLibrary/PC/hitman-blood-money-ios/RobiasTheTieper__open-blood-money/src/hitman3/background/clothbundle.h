#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CLOTHBUNDLE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CLOTHBUNDLE_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

struct SAccessoryGeom : ZStructureBase {
    REF rGeom;
    uint32 iBoneId;
    static ZPropertyInfo Info;
};

class ZHM3ClothBundle : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZHM3ClothBundle(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ClothBundle();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void ClassInit2();
    void PostClassInit();
    void SetAccessoryGeoms(SAccessoryGeom *pAccessoryGeoms);
    void PlaceOnLevel(float *m, float *v);
    void SetNumAccessoryGeoms(int8 iCount) { m_iNumAccessoryGeoms = iCount; }
    SAccessoryGeom *GetAccessoryGeoms() { return m_aAccessoryGeoms; }
    int8 GetNumAccessoryGeoms() const { return m_iNumAccessoryGeoms; }
    virtual void CopyData(const ZSTDOBJ *pZSourceGeom);
    void RetireFromLevel();
    void AttachToElevator();
    void DetachFromElevator();

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

public:
    REF m_rHitmanAs;
    bool m_bBloody;
private:
    REF m_rOriginalParent;
    REF m_rContainingElevator;
    REF m_rAction;
    SAccessoryGeom m_aAccessoryGeoms[3];
    char m_iNumAccessoryGeoms;
    unsigned char unknown_03d[3];
    REF IsClothInElevator();
};

typedef char check_zhm3clothbundle_size[(sizeof(void *) != 4 || (sizeof(ZHM3ClothBundle) == 0x40)) ? 1 : -1];

#endif
