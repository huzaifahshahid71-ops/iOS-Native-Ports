#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_USEPOINT_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_USEPOINT_H

class ZGEOM;
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZUsePoint : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZUsePoint(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZUsePoint();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void CopyData(const ZGEOM *pZSourceGeom);
    void Relocate();
    void SetLocked(bool bLocked) { m_bLocked = bLocked; }
    bool IsLocked() const { return m_bLocked; }
    void SetProbability(float fProbability) { m_fProbability = fProbability; }
    float GetProbability() const { return m_fProbability; }

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    float m_fProbability;
    bool m_bLocked;
    REF m_rRelocBox;
    ZGEOM *m_pRelocBox;
};

typedef char check_zusepoint_size[(sizeof(void *) != 4 || (sizeof(ZUsePoint) == 0x20)) ? 1 : -1];

#endif
