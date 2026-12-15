#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPRIMITIVE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPRIMITIVE_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

class ZBoxPrimitive : public ZSTDOBJ {
public:
    ZBoxPrimitive(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBoxPrimitive() {}
    virtual bool PostLoad(ISerializerStream &);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckBoxInside(const float *, const float *, const float *);
    virtual void CopyData(const ZGEOM *Source);
    virtual void CalcPositionInBox(V3 &pos);
    virtual bool GetClosestPosDirInBox(float *vTarget, float edgeDist, float *pos, float *dir);
    virtual void Setscale(float, float, float);
    virtual void Getscale(V3 &) const;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    void GetscaleX(float &v);
    void SetscaleX(const float &v);
    void GetscaleY(float &v);
    void SetscaleY(const float &v);
    void GetscaleZ(float &v);
    void SetscaleZ(const float &v);

    V3 m_vScale;                        // 0x10
};

typedef char check_zboxprimitive_size[(sizeof(void *) != 4 || (sizeof(ZBoxPrimitive) == 0x1c)) ? 1 : -1];

#endif
