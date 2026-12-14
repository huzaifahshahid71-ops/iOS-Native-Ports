#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0039de58: ZHM3SegmentedLineColi::ZHM3SegmentedLineColi (64 bytes)
ZHM3SegmentedLineColi::ZHM3SegmentedLineColi() {
    m_pColiGeom = 0;
    m_pWorkColiGeom = 0;
    m_lTryingToHitCount = 0;
    m_bWorkColiStatic = false;
    m_fColiLength = 1.0e38f;
    m_bWorkColiDynamic = true;
    m_fDynamicTestDistance = 4000.0f;
    m_bAlternateDynamicStatic = true;
}

// 0x0039de98: ZHM3SegmentedLineColi::Update (956 bytes)
void ZHM3SegmentedLineColi::Update() {
    m_fDynamicTestDistance = m_fDynamicTestDistance < 4000.0f ? m_fDynamicTestDistance : 4000.0f;
    COLI coli;
    coli.m_bBothSides = true;
    const float fLineMultiply = m_fDynamicTestDistance / 4.0f;
    V3 vLineDir;
    vsub(vLineDir, m_vEnd, m_vStart);
    vsetlen(vLineDir, fLineMultiply);
    v3copy(coli.ln, vLineDir);
    vscalar(vLineDir, static_cast<float>(m_lTryingToHitCount));
    vadd(coli.lp, m_vStart, vLineDir);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, -1, m_bWorkColiStatic, m_bWorkColiDynamic)) {
        v3copy(m_vColiPos, coli.cp);
        m_pWorkColiGeom = ZGEOM::RefToPtr(coli.ColiRef);
        coli.Normal(m_vColiNormal);
        m_pWorkColiGeom->GetRootVect(m_vColiNormal);
        m_lTryingToHitCount = 0;
        if (m_bAlternateDynamicStatic) {
            m_bWorkColiStatic = false;
            m_bWorkColiDynamic = true;
        }
        m_fColiLength = vdist(m_vColiPos, m_vStart);
    } else {
        if (m_bWorkColiStatic || !m_bAlternateDynamicStatic) {
            if (m_lTryingToHitCount == 3) {
                m_lTryingToHitCount = 0;
                m_pWorkColiGeom = 0;
            } else {
                m_lTryingToHitCount++;
            }
        }
        V3 vColiDir;
        vsub(vColiDir, m_vEnd, m_vStart);
        vsetlen(vColiDir, m_fColiLength);
        vadd(m_vColiPos, m_vStart, vColiDir);
        if (m_bAlternateDynamicStatic) {
            m_bWorkColiStatic = !m_bWorkColiStatic;
            m_bWorkColiDynamic = !m_bWorkColiDynamic;
        }
    }
    if (!m_pWorkColiGeom) {
        if (m_lTryingToHitCount == 3) {
            v3copy(m_vColiPos, m_vEnd);
            m_fColiLength = vdist(m_vEnd, m_vStart);
            m_pColiGeom = 0;
        } else {
            V3 vColiDir;
            vsub(vColiDir, m_vEnd, m_vStart);
            vsetlen(vColiDir, m_fColiLength);
            vadd(m_vColiPos, m_vStart, vColiDir);
        }
    } else {
        m_pColiGeom = m_pWorkColiGeom;
    }
    m_fColiUpdateTime = g_pSysInterface->FrameTime;
}

// 0x0039e254: ZHM3SegmentedLineColi::GetColiPos (12 bytes)
const V3 &ZHM3SegmentedLineColi::GetColiPos() const {
    return m_vColiPos;
}

// 0x0039e260: ZHM3SegmentedLineColi::GetColiNormal (12 bytes)
const V3 &ZHM3SegmentedLineColi::GetColiNormal() const {
    return m_vColiNormal;
}

