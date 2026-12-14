#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTENDPOOL_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTENDPOOL_H

#include "openblood/engine_types.h"
#include "engine/fysix/boneextend.h"
#include "engine/system/sysmem.h"

// One pool of bone extenders per registered body system. The debug line table
// places the pool lookup this class inlines for its users in this header.
class ZBoneExtendPool : public ZComponentSingleton<ZBoneExtendPool, ZRuntimeComponentBase> {
public:
    ZBoneExtendPool() : m_pBXPool(0), m_wCount(0) {}
    ~ZBoneExtendPool();
    bool Create(uint16 total);
    ZBoneExtend *Get(uint16 wSystem) { return &m_pBXPool[wSystem]; }

private:
    ZBoneExtend *m_pBXPool;   // 0x10
    uint16 m_wCount;          // 0x14
};

typedef char check_zboneextendpool_size[(sizeof(void *) != 4 || (sizeof(ZBoneExtendPool) == 0x18)) ? 1 : -1];

#endif
