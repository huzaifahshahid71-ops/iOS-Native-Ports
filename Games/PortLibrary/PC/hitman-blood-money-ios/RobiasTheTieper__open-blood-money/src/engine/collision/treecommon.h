#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_TREECOMMON_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_TREECOMMON_H

#include "openblood/engine_types.h"

struct SExtendedImpactInfo;
struct SOctreeChk;
typedef bool ChkFunction(uint32 lID, SOctreeChk *pDat);

struct SOctreeChk {
    float fResT;
    ChkFunction *pChkFunc;
    void *pUserData;
};

struct SRecurseInfoCompiled : SOctreeChk {
    SRecurseInfoCompiled();
    SRecurseInfoCompiled(SExtendedImpactInfo *pImp);

    void *pxBasePtrNodes;
    void *pxBasePtrObjects;
    int iMinX;
    int iMinY;
    int iMinZ;
    int iMaxX;
    int iMaxY;
    int iMaxZ;
    int iDepth;
    float *pA;
    float *pB;
    V3 vDir;
    V3 vInvDir;
    int vPos[3];
};

struct REFTAB;
class ZBaseGeom;

struct STreeGetAll : SRecurseInfoCompiled {
    STreeGetAll();

    REFTAB *Geoms;
};

// Octree query state of the geometry bound-cube checks. GeomConOn is the
// collision mask the caller wants and the callback appends every geometry that
// is on for it to pGeomList, up to pGeomListEnd.
struct SGeomBoundCubeChk : SRecurseInfoCompiled {
    uint32 GeomConOn;               // 0x5c
    ZBaseGeom **pGeomList;          // 0x60
    ZBaseGeom **pGeomListEnd;       // 0x64
    uint32 lNrGeomsInList;          // 0x68
};

bool TreeGetAllCallBack(uint32 lID, SOctreeChk *pDat);
bool TreeGetRightTypeCallBack(uint32 lID, SOctreeChk *pDat);

// The all-geometry query hands TreeGetAllCallBack to the tree walk, which calls
// it once per geometry it finds.
inline STreeGetAll::STreeGetAll() : SRecurseInfoCompiled() {
    pChkFunc = TreeGetAllCallBack;
}

typedef char check_streegetall_size[(sizeof(void *) != 4 || (sizeof(STreeGetAll) == 0x60)) ? 1 : -1];
typedef char check_sgeomboundcubechk_size[(sizeof(void *) != 4 || (sizeof(SGeomBoundCubeChk) == 0x6c)) ? 1 : -1];
typedef char check_soctreechk_size[(sizeof(void *) != 4 || (sizeof(SOctreeChk) == 0xc)) ? 1 : -1];
typedef char check_srecurseinfocompiled_size[(sizeof(void *) != 4 || (sizeof(SRecurseInfoCompiled) == 0x5c)) ? 1 : -1];

#endif
