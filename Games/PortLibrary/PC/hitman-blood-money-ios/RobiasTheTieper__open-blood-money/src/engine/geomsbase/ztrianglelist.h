#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZTRIANGLELIST_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZTRIANGLELIST_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

struct ZPackedMaterial {
    char m_MaterialDescName[32];
};

struct ZPackedTriangleMesh {
    uint16 m_lNrTriangles;      // 0x00
    uint8 m_lNrVertices;        // 0x02
    uint8 m_lMaterialId;        // 0x03
    uint32 m_Pad[1];            // 0x04
    float m_VertexScale[3];     // 0x08
    float m_VertexCenter[3];    // 0x14

    uint32 Size() const { return (m_lNrVertices * 6 + m_lNrTriangles * 3 + 15) & ~15; }
    ZPackedTriangleMesh *Next() const {
        return reinterpret_cast<ZPackedTriangleMesh *>(const_cast<uint8 *>(reinterpret_cast<const uint8 *>(this)) + Size()) + 1;
    }
};

typedef char check_zpackedtrianglemesh_size[(sizeof(ZPackedTriangleMesh) == 0x20) ? 1 : -1];

struct ZPackedTriangleListHeader {
    uint32 m_lVersion;
    uint32 m_lNrTriangleMeshes;
    uint32 m_lNrDiffMaterials;
    ZPackedMaterial m_Materials[16];
    uint32 m_Pad[1];

    ZPackedTriangleMesh *GetFirstMesh() { return reinterpret_cast<ZPackedTriangleMesh *>(this + 1); }
};

typedef char check_zpackedtrianglelistheader_size[(sizeof(ZPackedTriangleListHeader) == 0x210) ? 1 : -1];

class ZTriangleList : public ZSTDOBJ {
public:
    ZTriangleList(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZTriangleList();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool DisableParentBoundAdjust();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *);
    virtual void Load2();
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static const float DefaultDirection[3];
    int32 GetTextureIdFromMaterialName(const char *name);

    ZPackedTriangleListHeader *m_pTriangles;    // 0x10
    ZMSG m_msgEditorCalcTable;          // 0x14
    V3 m_vDirection;                    // 0x18
    float m_fAngle;                     // 0x24
    bool m_bOnlyShotColi;               // 0x28
    bool m_bAllMaterials;               // 0x29
    bool m_bOptimize;                   // 0x2a
    bool m_bProject;                    // 0x2b
    float m_fArea;                      // 0x2c
    uint32 m_lNrTriangles;              // 0x30
    V3 m_vSize;                         // 0x34
    V3 m_vCenter;                       // 0x40
    uint32 m_MaterialIdtoTextureId[16]; // 0x4c
};

typedef char check_ztrianglelist_size[(sizeof(void *) != 4 || (sizeof(ZTriangleList) == 0x8c)) ? 1 : -1];

#endif
