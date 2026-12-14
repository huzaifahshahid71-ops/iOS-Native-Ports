#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPATHFINDERDOORMARKER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPATHFINDERDOORMARKER_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

class ZPathfinderDoorMarker : public ZSTDOBJ {
public:
    ZPathfinderDoorMarker(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZPathfinderDoorMarker();
    virtual bool PostLoad(ISerializerStream &);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckBoxInside(const float *, const float *, const float *);
    virtual void CopyData(const ZSTDOBJ *Source);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static const float DefaultScale[3];

    V3 m_vScale;                        // 0x10
};

typedef char check_zpathfinderdoormarker_size[(sizeof(void *) != 4 || (sizeof(ZPathfinderDoorMarker) == 0x1c)) ? 1 : -1];

#endif
