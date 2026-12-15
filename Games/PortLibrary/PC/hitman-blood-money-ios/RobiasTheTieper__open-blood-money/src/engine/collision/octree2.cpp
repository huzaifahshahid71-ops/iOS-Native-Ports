#include "engine/collision/octree2.h"
#include "engine/shared/v3copy.h"
#include "engine/collision/octreecompiled.h"

// 0x00156d00: ZOctree::SetOrigin (32 bytes)
void ZOctree::SetOrigin(float *vOrigin) {
    CopyV3(m_vOrigin, vOrigin);
}

// 0x00156d20: ZOctree::GetOrigin (32 bytes)
void ZOctree::GetOrigin(float *vOrigin) {
    CopyV3(vOrigin, m_vOrigin);
}

// 0x00156d40: ZOctree::AddMinMax (8 bytes)
COctreeObj *ZOctree::AddMinMax(float *vMin, float *vMax, uint32 iID, COctreeObj *pObject) {
    return 0;
}

// 0x00156d48: ZOctree::Move (8 bytes)
void ZOctree::Move(COctreeObj *pObject, float *vMin, float *vMax) {}

// 0x00156d50: ZOctree::Delete (8 bytes)
void ZOctree::Delete(COctreeObj *pObject, bool isKeep) {}

// 0x00156d58: ZOctree::Compile (8 bytes)
void *ZOctree::Compile(int &iTreeSize) { return 0; }

// 0x0043d6fc: ZOctreeFuskeBaseKlasse::lort (8 bytes)
void ZOctreeFuskeBaseKlasse::lort() {}

