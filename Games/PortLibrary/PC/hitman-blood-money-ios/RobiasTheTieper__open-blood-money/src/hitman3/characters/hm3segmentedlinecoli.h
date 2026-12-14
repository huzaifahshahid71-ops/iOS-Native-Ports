#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3SEGMENTEDLINECOLI_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3SEGMENTEDLINECOLI_H

#include "openblood/engine_types.h"

class ZGEOM;

struct ZHM3SegmentedLineColiLayoutCheck;

class ZHM3SegmentedLineColi {
    friend struct ZHM3SegmentedLineColiLayoutCheck;
    friend struct ZHM3WeaponsControl;

public:
    ZHM3SegmentedLineColi();
    void Update();
    const V3 &GetColiPos() const;
    const V3 &GetColiNormal() const;
    const TIMETYPE GetLastUpdateTime() const { return m_fColiUpdateTime; }
    ZGEOM *GetColiGeom() const { return m_pColiGeom; }

private:
    TIMETYPE m_fColiUpdateTime;  // 0x00
    float m_fDynamicTestDistance;  // 0x04
    bool m_bWorkColiStatic;   // 0x08
    bool m_bWorkColiDynamic;  // 0x09
    bool m_bAlternateDynamicStatic;  // 0x0a
    int32 m_lTryingToHitCount;  // 0x0c
    V3 m_vStart;    // 0x10
    V3 m_vEnd;    // 0x1c
    float m_fColiLength;   // 0x28
    V3 m_vColiPos;    // 0x2c
    V3 m_vColiNormal;   // 0x38
    ZGEOM *m_pColiGeom;   // 0x44
    ZGEOM *m_pWorkColiGeom;   // 0x48
};

typedef char check_zhm3segmentedlinecoli_size[(sizeof(void *) != 4 || (sizeof(ZHM3SegmentedLineColi) == 0x4c)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3SegmentedLineColiLayoutCheck {
    typedef char check_zhm3segmentedlinecoli_bworkcolistatic_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_bWorkColiStatic) == 0x8) ? 1 : -1];
    typedef char check_zhm3segmentedlinecoli_tryingtohit_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_lTryingToHitCount) == 0xc) ? 1 : -1];
    typedef char check_zhm3segmentedlinecoli_colilength_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_fColiLength) == 0x28) ? 1 : -1];
    typedef char check_zhm3segmentedlinecoli_colipos_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_vColiPos) == 0x2c) ? 1 : -1];
    typedef char check_zhm3segmentedlinecoli_colinormal_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_vColiNormal) == 0x38) ? 1 : -1];
    typedef char check_zhm3segmentedlinecoli_coligeom_offset[((unsigned int)&(((ZHM3SegmentedLineColi *)0)->m_pColiGeom) == 0x44) ? 1 : -1];
};
#endif

#endif
