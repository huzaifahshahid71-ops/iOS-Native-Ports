#include "hitman3/camera/hm3cameracoli.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zbasegeom.h"

// 0x00307d7c: ZHM3CameraColi::ZHM3CameraColi (132 bytes)
ZHM3CameraColi::ZHM3CameraColi() : m_fColiLengthTime(0) {
    memset(m_ColiInfo, 0, sizeof(m_ColiInfo));
    m_iCurColi = 0;
    m_iClosestColi = 0;
    m_fColiLength = 0.0f;
    m_fDistWall = 15.0f;
    m_bColi = false;
    m_fColiLengthTimed = 9.99999968e+37f;
    m_fColiLengthTime = 0;
}

// 0x00307e00: ZHM3CameraColi::CalcCollisionParameters (896 bytes)
void ZHM3CameraColi::CalcCollisionParameters(float *vFrom, float *vTo) {
    float fLength;
    M33 mCol;

    v3copy(m_ColiInfo[0].lp, vFrom);
    vsub(m_ColiInfo[0].ln, vTo, vFrom);
    fLength = vnorm(m_ColiInfo[0].ln);
    vsetlen(m_ColiInfo[0].ln, fLength + m_fDistWall);

    V3 vUp = { 0.0f, 1.0f, 0.0f };
    createmat(mCol, m_ColiInfo[0].ln, vUp);

    zmath::vset(m_ColiInfo[1].ln, m_fDistWall, m_fDistWall);
    zmath::vset(m_ColiInfo[2].ln, -m_fDistWall, m_fDistWall);
    zmath::vset(m_ColiInfo[3].ln, -m_fDistWall, -m_fDistWall);
    zmath::vset(m_ColiInfo[4].ln, m_fDistWall, -m_fDistWall);

    vmmul(m_ColiInfo[1].ln, mCol);
    vmmul(m_ColiInfo[2].ln, mCol);
    vmmul(m_ColiInfo[3].ln, mCol);
    vmmul(m_ColiInfo[4].ln, mCol);

    vadd(m_ColiInfo[1].ln, vTo);
    vadd(m_ColiInfo[2].ln, vTo);
    vadd(m_ColiInfo[3].ln, vTo);
    vadd(m_ColiInfo[4].ln, vTo);

    vsub(m_ColiInfo[1].ln, vFrom);
    vsub(m_ColiInfo[2].ln, vFrom);
    vsub(m_ColiInfo[3].ln, vFrom);
    vsub(m_ColiInfo[4].ln, vFrom);

    v3copy(m_ColiInfo[1].lp, m_ColiInfo[0].lp);
    v3copy(m_ColiInfo[2].lp, m_ColiInfo[0].lp);
    v3copy(m_ColiInfo[3].lp, m_ColiInfo[0].lp);
    v3copy(m_ColiInfo[4].lp, m_ColiInfo[0].lp);
}

// 0x00308180: ZHM3CameraColi::CheckColi (1060 bytes)
bool ZHM3CameraColi::CheckColi(float *vFrom, float *vTo) {
    V3 vMin;
    V3 vMax;
    V3 v1;
    int32 iCount;
    M33 m0;
    V3 p0;
    V3 s0;
    char Data[102400];
    ZCollisionBox *pCollisionBox;

    CalcCollisionParameters(vFrom, vTo);

    vadd(v1, m_ColiInfo[0].lp, m_ColiInfo[0].ln);
    v3copy(vMin, m_ColiInfo[0].lp);
    v3copy(vMax, m_ColiInfo[0].lp);
    vmax(vMax, v1);
    vmin(vMax, v1);
    for (iCount = 1; iCount < 5; iCount++) {
        vadd(v1, m_ColiInfo[iCount].lp, m_ColiInfo[iCount].ln);
        vmax(vMax, m_ColiInfo[iCount].lp);
        vmin(vMin, m_ColiInfo[iCount].lp);
        vmax(vMax, v1);
        vmin(vMin, v1);
    }

    mreset(m0);
    vsub(s0, vMax, vMin);
    vscalar(s0, 0.5f);
    vadd(p0, vMin, s0);

    pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
    pCollisionBox->SetBox(m0, p0, s0);
    pCollisionBox->GetStrips(COLIMASK_Hero);

    for (iCount = 0; iCount < 5; iCount++) {
        SExtendedImpactInfo Impact;
        V3 vStart;
        V3 vVect;

        Impact.Reset();
        v3copy(vStart, m_ColiInfo[iCount].lp);
        v3copy(vVect, m_ColiInfo[iCount].ln);

        if (pCollisionBox->CalcLineCollision(&Impact, vStart, vVect, true)) {
            vscalar(m_ColiInfo[iCount].cp, m_ColiInfo[iCount].ln, Impact.fPercent);
            vadd(m_ColiInfo[iCount].cp, m_ColiInfo[iCount].lp);
            m_ColiInfo[iCount].fLength = vdist(m_ColiInfo[iCount].cp, m_ColiInfo[iCount].lp);
            m_ColiInfo[iCount].bColi = true;
            m_ColiInfo[iCount].pBaseGeom = Impact.pBaseGeom;
        } else {
            m_ColiInfo[iCount].pBaseGeom = 0;
            m_ColiInfo[iCount].bColi = false;
            m_ColiInfo[iCount].fLength = 9.99999968e+37f;
        }
        m_ColiInfo[iCount].t = Impact.fPercent;
    }

    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);

    m_fColiLength = 9.99999968e+37f;
    m_bColi = false;
    m_iClosestColi = -1;
    for (int32 i = 0; i < 5; i++) {
        if (m_ColiInfo[i].fLength < m_fColiLength - 0.0001220703125f) {
            m_fColiLength = m_ColiInfo[i].fLength;
            m_bColi = true;
            m_iClosestColi = i;
        }
    }

    UpdateColiLengthTimed();
    return m_bColi;
}

// 0x003085a4: ZHM3CameraColi::UpdateColiLengthTimed (164 bytes)
void ZHM3CameraColi::UpdateColiLengthTimed() {
    if (m_fColiLength + 0.0001220703125f <= m_fColiLengthTimed) {
        m_fColiLengthTimed = m_fColiLength;
        m_fColiLengthTime = g_pSysInterface->FrameTime;
    } else if (m_fColiLengthTimed < m_fColiLength + 0.0001220703125f) {
        TIMETYPE tTimeOut = m_fColiLengthTime + TIMETYPE(5.0f);
        if (g_pSysInterface->FrameTime > tTimeOut) {
            m_fColiLengthTimed = m_fColiLength;
            m_fColiLengthTime = g_pSysInterface->FrameTime;
        }
    }
}

// 0x00461954: ZHM3CameraColi::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraColi::GetProperties() const {
    return Info;
}

// 0x00461960: ZHM3CameraColi::LoadObject (20 bytes)
void ZHM3CameraColi::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x00461974: ZHM3CameraColi::SaveObject (20 bytes)
void ZHM3CameraColi::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

