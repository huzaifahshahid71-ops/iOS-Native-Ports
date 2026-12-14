#include "engine/zstdlib/zcameraspace.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/debugbreak.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

// 0x00126000: CCLIPPLANES::CCLIPPLANES (40 bytes)
CCLIPPLANES::CCLIPPLANES() {
    m_lNrActiveClipPlanes = 0;
    memset(m_ActiveClipPlanes, 0, sizeof(m_ActiveClipPlanes));
}

// 0x00126028: CCLIPPLANES::~CCLIPPLANES (8 bytes)
CCLIPPLANES::~CCLIPPLANES() {}

// 0x00126030: CCLIPPLANES::Init (40 bytes)
void CCLIPPLANES::Init() {
    m_lNrActiveClipPlanes = 0;
    memset(m_ActiveClipPlanes, 0, sizeof(m_ActiveClipPlanes));
}

// 0x00126058: CCLIPPLANES::Add (152 bytes)
void CCLIPPLANES::Add(float *p0, uint32 lClipPlaneNr) {
    if (lClipPlaneNr != m_lNrActiveClipPlanes)
        ZDebugBreak();
    p0[CLIP_PLANE_DISTANCE] *= vnorm(p0);
    uint32 planeIndex = m_lNrActiveClipPlanes;
    m_ActiveClipPlanes[planeIndex + ACTIVE_CLIP_PLANE_FIRST_INDEX] = planeIndex;
    float x = p0[0];
    float y = p0[1];
    float z = p0[2];
    float distance = p0[CLIP_PLANE_DISTANCE];
    float *plane = m_aClipPlanes[planeIndex];
    plane[0] = x;
    plane[1] = y;
    plane[2] = z;
    plane[CLIP_PLANE_DISTANCE] = distance;
    ++m_lNrActiveClipPlanes;
    ++m_ActiveClipPlanes[ACTIVE_CLIP_PLANE_COUNT];
}

// 0x001260f0: CCLIPPLANES::GetClipPlanes (96 bytes)
uint32 CCLIPPLANES::GetClipPlanes(float *pClipPlanes) const {
    for (uint32 index = 0; index != m_ActiveClipPlanes[ACTIVE_CLIP_PLANE_COUNT]; ++index) {
        const float *plane = m_aClipPlanes[m_ActiveClipPlanes[index + ACTIVE_CLIP_PLANE_FIRST_INDEX]];
        float x = plane[0];
        float y = plane[1];
        float z = plane[2];
        float distance = plane[CLIP_PLANE_DISTANCE];
        pClipPlanes[0] = x;
        pClipPlanes[1] = y;
        pClipPlanes[2] = z;
        pClipPlanes[CLIP_PLANE_DISTANCE] = distance;
        pClipPlanes += CLIP_PLANE_COMPONENTS;
    }
    return m_ActiveClipPlanes[ACTIVE_CLIP_PLANE_COUNT];
}

// 0x00126150: ZCameraSpace::operator= (548 bytes)
ZCameraSpace &ZCameraSpace::operator=(const ZCAMERA *pCamera) {
    pCamera->GetRootTM(m_CameraToRoot.m0[0], m_CameraToRoot.p0);
    v3copy(m_vCameraStartPoint, m_CameraToRoot.p0);
    m_fFieldOfView = pCamera->FOV;
    m_fFieldOfViewFirstPerson = pCamera->FOVFirstPerson;
    m_fPers = pCamera->Pers;
    m_fNear = pCamera->Near;
    m_fFar = pCamera->Far;
    m_lNrClipPlanes = 0;
    m_fScaleX = pCamera->m_vScale[0];
    m_fScaleY = pCamera->m_vScale[1];
    m_lNrClipPlanes = pCamera->m_ClipPlanes.GetClipPlanes(m_ClipPlanes);
    pCamera->GetViewport(m_fViewport);
    m_fViewAspect = pCamera->GetViewAspect();
    if (pCamera->CameraCon & CAMERA_FULL_VIEWPORT) {
        m_fViewport[0] = 0.0f;
        m_fViewport[1] = 0.0f;
        m_fViewport[2] = 1.0f;
        m_fViewport[3] = 1.0f;
        m_fViewAspect = 1.0f;
    }
    m_fFogNear = pCamera->m_fFogNear;
    m_fFogFar = pCamera->m_fFogFar;
    m_lFogColor = pCamera->BackCol;
    if (pCamera->CameraCon & CAMERA_FOG_DISABLED) {
        m_fFogNear = pCamera->Far;
        m_fFogFar = pCamera->Far * 2.0f;
    } else {
        m_fFogNear = pCamera->Far * pCamera->m_fFogNear;
        m_fFogFar = pCamera->Far * pCamera->m_fFogFar;
        if (m_fFogFar == 0.0f)
            m_fFogFar = pCamera->Far;
    }
    for (uint32 i = 0; i != m_lNrClipPlanes * CLIP_PLANE_COMPONENTS; i += CLIP_PLANE_COMPONENTS) {
        vneg(&m_ClipPlanes[i]);
        m_ClipPlanes[i + CLIP_PLANE_DISTANCE] = -m_ClipPlanes[i + CLIP_PLANE_DISTANCE];
        m_ClipPlanes[i + CLIP_PLANE_DISTANCE] *= vnorm(&m_ClipPlanes[i]);
    }
    m_bIsMain = (pCamera->CameraCon & CAMERA_HM3_MAIN_CLASS) != 0;
    m_bIsOrthogonal = pCamera->CameraCon & CAMERA_ORTHOGRAPHIC;
    m_bGatesEnabled = !(pCamera->CameraCon & CAMERA_DISABLE_GATES);
    m_bGeomBoundsEnabled = !(pCamera->CameraCon & CAMERA_OVERLAY);
    m_rTopNode = pCamera->m_rCameraRoot;
    return *this;
}

// 0x00126378: ZCameraSpace::FlipXForMatrixAndPlanes (68 bytes)
void ZCameraSpace::FlipXForMatrixAndPlanes() {
    uint32 planeComponents = m_lNrClipPlanes * CLIP_PLANE_COMPONENTS;
    for (uint32 i = 0; i != planeComponents; i += CLIP_PLANE_COMPONENTS) {
        m_ClipPlanes[i] = -m_ClipPlanes[i];
    }
    vneg(m_CameraToRoot.m0[2]);
}

// 0x001263bc: ZCameraSpace::IsMirror (108 bytes)
bool ZCameraSpace::IsMirror() const {
    V3 n0;
    vcross(n0, m_CameraToRoot.m0[2], m_CameraToRoot.m0[0]);
    return ZDot(n0, m_CameraToRoot.m0[1]) > 0.0f;
}

// 0x00126428: ZCameraSpace::IsMain (8 bytes)
bool ZCameraSpace::IsMain() const {
    return m_bIsMain;
}

// 0x00126430: ZCameraSpace::TransformInversMatPos (372 bytes)
void ZCameraSpace::TransformInversMatPos(float *m0, float *p0) const {
    ZMatrixTransform<6>(m0, p0, m0, p0, m_CameraToRoot.m0[0], m_CameraToRoot.p0);
}

// 0x001265a4: ZCameraSpace::Proj3D (84 bytes)
void ZCameraSpace::Proj3D(float *vPosition3D, const float *v0) const {
    float perspectiveScale = m_fPers / vPosition3D[2];
    vPosition3D[0] = v0[0] / perspectiveScale;
    vPosition3D[1] = (-m_fViewAspect * v0[1]) / (perspectiveScale * m_fScaleY);
}

// 0x001265f8: ZCameraSpace::Proj2D (76 bytes)
void ZCameraSpace::Proj2D(float *v0, const float *vPosition3D) const {
    float perspectiveScale = m_fPers / ZMAX(vPosition3D[2], 0.001f);
    v0[0] = vPosition3D[0] * perspectiveScale;
    v0[1] = -vPosition3D[1] * perspectiveScale * m_fScaleY;
}

// 0x00126644: ZCameraSpace::GetViewport (36 bytes)
void ZCameraSpace::GetViewport(float *fViewport) const {
    float fValue;
    fValue = m_fViewport[0];
    fViewport[0] = fValue;
    fValue = m_fViewport[1];
    fViewport[1] = fValue;
    fValue = m_fViewport[2];
    fViewport[2] = fValue;
    fValue = m_fViewport[3];
    fViewport[3] = fValue;
}

// 0x00126668: ZCameraSpace::GetLocalMatPos (116 bytes)
void ZCameraSpace::GetLocalMatPos(float *m0, float *v3Pos) {
    const float *cameraPosition = m_CameraToRoot.p0;
    float x = v3Pos[0];
    float y = v3Pos[1];
    x -= cameraPosition[0];
    v3Pos[0] = x;
    float z = v3Pos[2];
    y -= cameraPosition[1];
    v3Pos[1] = y;
    z -= cameraPosition[2];
    v3Pos[2] = z;
    vmtmul(v3Pos, m_CameraToRoot.m0[0]);
    mmtmul(m0, m_CameraToRoot.m0[0]);
}

