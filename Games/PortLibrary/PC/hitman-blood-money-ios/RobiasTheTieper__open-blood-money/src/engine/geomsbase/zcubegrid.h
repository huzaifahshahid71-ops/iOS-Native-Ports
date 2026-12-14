#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZCUBEGRID_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZCUBEGRID_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "engine/geomsbase/zrawdata.h"

struct ZSubBoxHeader {
    uint32 m_lVersion;
    uint32 m_lNrSubBoxes;
    V3 m_vSize;
    V3 m_vBaseCubeSize;
};

class ZCubeGrid : public ZSTDOBJ {
public:
    struct ZSubBox {
        uint16 m_lSubBoxNr;
        uint16 m_lEnabled;
        uint16 m_SideSubBoxes[6];
        V3 m_vCenter;
        float m_vCorners[24];
    };

    ZCubeGrid(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZCubeGrid();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    bool IsLocalPointInside(const float *vPoint) const;
    bool CheckPointInsideSubBox(const float *vPoint, const ZSubBox *pSubBox) const;
    void GetThetrasFromSubBox(float *pThetras, const ZSubBox *pSubBox) const;
    bool CheckPointInsideThetra(const float *vPoint, const float *pThetra) const;
    void GetSubBoxes(ZRawData &data);
    void SetSubBoxes(const ZRawData &data);

    V3 m_vSize;                         // 0x10
    V3 m_vCenter;                       // 0x1c
    V3 m_vBaseCubeSize;                 // 0x28
    ZSubBox *m_pSubBoxes;               // 0x34
    uint32 m_lNrSubBoxes;               // 0x38
};

typedef char check_zcubegrid_size[(sizeof(void *) != 4 || (sizeof(ZCubeGrid) == 0x3c)) ? 1 : -1];

#endif
