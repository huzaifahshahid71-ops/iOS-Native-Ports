#include "hitman3/camera/hm3camerapositional.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"

// 0x0030db6c: ZHM3CameraPositional::ZHM3CameraPositional (132 bytes)
ZHM3CameraPositional::ZHM3CameraPositional(ZHM3Camera *pMainCamera)
    : ZHM3CameraBase(pMainCamera) {
    m_pPositionGeom = 0;
    m_pFocusGeom = 0;
    m_iBoneId = 0x3ff;
    vreset(m_vPosition);
    vreset(m_vFocus);
    m_bColiActive = true;
}

// 0x0030dbf0: ZHM3CameraPositional::Activate (8 bytes)
void ZHM3CameraPositional::Activate() {}

// 0x0030dbf8: ZHM3CameraPositional::Deactivate (56 bytes)
void ZHM3CameraPositional::Deactivate() {
    float zero = 0.0f;
    float *position = m_vPosition;
    float *focus = m_vFocus;
    m_pPositionGeom = 0;
    position[2] = zero;
    position[1] = zero;
    m_pFocusGeom = 0;
    position[0] = zero;
    m_iBoneId = 0x3ff;
    focus[2] = zero;
    focus[1] = zero;
    focus[0] = zero;
}

// 0x0030dc30: ZHM3CameraPositional::Update (8 bytes)
void ZHM3CameraPositional::Update() {}

// 0x0030dc38: ZHM3CameraPositional::UpdateCameraPosition (1200 bytes)
void ZHM3CameraPositional::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    if (m_pPositionGeom) {
        if (!m_pFocusGeom && m_iBoneId == 0x3ff) {
            mreset(mCam);
            m_pPositionGeom->GetRootMat(mCam);
            v3copy(vCam, m_vPosition);
            m_pPositionGeom->GetRootPoint(vCam);
            return;
        }
    }
    if (m_pPositionGeom && IsGeomType<ZIKLNKOBJ>(m_pPositionGeom) && !m_pFocusGeom && m_iBoneId != 0x3ff) {
        if (m_pCameraCutsList && m_pCameraCutsList->Count()) {
            int32 idx = m_pCameraCutsList->Count() - 1;
            if (m_pCameraCutsList->GetSortValue(idx) <= m_pBoneAnim->frame) {
                m_bCameraActive = (m_pCameraCutsList->Pop() == ZHM3Camera::ePositionalCamera);
            }
        }
        if (!m_bCameraActive) {
            mcpy(mCam, m_mCameraOld);
            v3copy(vCam, m_vCameraOld);
            return;
        }
        ZIKLNKOBJ *pPositionObj = static_cast<ZIKLNKOBJ *>(m_pPositionGeom);
        pPositionObj->GetIKBoneMatPos(pPositionObj->GetAnimationModel()->m_BoneIdToIndexLookup[m_iBoneId], mCam, vCam);
        M33 m0;
        V3 v0;
        v3copy(v0, &mCam[3]);
        vneg(v0);
        createmat(m0, v0, 0);
        m_pPositionGeom->GetRootMat(m0);
        mcpy(mCam, m0);
        m_pPositionGeom->GetRootPoint(vCam);
        mcpy(m_mCameraOld, mCam);
        v3copy(m_vCameraOld, vCam);
        return;
    }
    if (m_pPositionGeom) {
        if (m_pFocusGeom) {
            V3 p0;
            V3 p1;
            V3 v0;
            v3copy(p0, m_vFocus);
            m_pFocusGeom->GetRootPoint(p0);
            v3copy(p1, m_vPosition);
            m_pPositionGeom->GetRootPoint(p1);
            vsub(v0, p0, p1);
            vnorm(v0);
            createmat(mCam, v0, 0);
            NormalizeMat(mCam);
            if (m_bColiActive && m_CamColi.CheckColi(p0, p1)) {
                V3 v0;
                vsub(v0, p1, p0);
                vsetlen(v0, m_CamColi.GetColiLength());
                vadd(p1, p0, v0);
            }
            v3copy(vCam, p1);
        } else {
            V3 v0;
            v3copy(vCam, m_vPosition);
            vsub(v0, m_vFocus, vCam);
            vnorm(v0);
            createmat(mCam, v0, 0);
            NormalizeMat(mCam);
        }
    } else if (m_pFocusGeom) {
        V3 p0;
        V3 p1;
        V3 v0;
        v3copy(p0, m_vFocus);
        m_pFocusGeom->GetRootPoint(p0);
        v3copy(p1, m_vPosition);
        vsub(v0, p0, p1);
        vnorm(v0);
        createmat(mCam, v0, 0);
        NormalizeMat(mCam);
        v3copy(vCam, p1);
    } else {
        V3 v0;
        v3copy(vCam, m_vPosition);
        vsub(v0, m_vFocus, vCam);
        vnorm(v0);
        createmat(mCam, v0, 0);
        NormalizeMat(mCam);
    }
}

// 0x00462088: ZHM3CameraPositional::~ZHM3CameraPositional (36 bytes)
ZHM3CameraPositional::~ZHM3CameraPositional() {}

// 0x00462110: ZHM3CameraPositional::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraPositional::GetProperties() const {
    return Info;
}

