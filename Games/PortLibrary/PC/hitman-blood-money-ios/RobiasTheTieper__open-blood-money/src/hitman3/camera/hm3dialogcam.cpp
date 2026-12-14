#include "hitman3/camera/hm3dialogcam.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "hitman3/characters/zhitman3.h"

// 0x0030ef2c: ZHM3CameraDialog::ZHM3CameraDialog (64 bytes)
ZHM3CameraDialog::ZHM3CameraDialog(ZHM3Camera *pMainCamera) : ZHM3CameraBase(pMainCamera) {
    m_rObj2 = 0;
    m_rObj1 = 0;
}

// 0x0030ef6c: ZHM3CameraDialog::Activate (48 bytes)
void ZHM3CameraDialog::Activate() {
    m_bActive = true;
    MainCamera()->PushCameraFov(81.0f);
}

// 0x0030ef9c: ZHM3CameraDialog::Deactivate (48 bytes)
void ZHM3CameraDialog::Deactivate() {
    MainCamera()->PopCameraFov();
    m_bActive = false;
}

// 0x0030efcc: ZHM3CameraDialog::Setup (60 bytes)
void ZHM3CameraDialog::Setup(REF rFrom, REF rTo) {
    m_rObj1 = rFrom;
    m_rObj2 = rTo;
    CalcCameraPoses();
    m_t1 = 0.0f;
    m_t2 = 0.0f;
    m_t3 = 0.0f;
    m_t4 = 0.0f;
}

// 0x0030f008: ZHM3CameraDialog::Setup (152 bytes)
void ZHM3CameraDialog::Setup(float *vFrom, float *vTo) {
    V3 v;
    m_t1 = 0.0f;
    m_t2 = 0.0f;
    m_t3 = 0.0f;
    m_t4 = 0.0f;
    vcopy(m_vCamera1, vFrom);
    vsub(v, vTo, vFrom);
    vnorm(v);
    createmat(m_mCamera1, v, 0);
}

// 0x0030f0a0: ZHM3CameraDialog::UpdateCameraPosition (60 bytes)
void ZHM3CameraDialog::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    const float *position = m_vCamera1;
    const float x = position[0];
    const float y = position[1];
    const float z = position[2];
    vCam[0] = x;
    vCam[1] = y;
    vCam[2] = z;
    mcpy(mCam, m_mCamera1);
}

// 0x0030f0dc: ZHM3CameraDialog::CalcCameraPoses (1364 bytes)
void ZHM3CameraDialog::CalcCameraPoses() {
    ZIKLNKOBJ *m_pObj1 = static_cast<ZIKLNKOBJ *>(ZGEOM::RefToPtr(m_rObj1));
    ZIKLNKOBJ *m_pObj2 = static_cast<ZIKLNKOBJ *>(ZGEOM::RefToPtr(m_rObj2));
    if (m_pObj1 == 0)
        return;
    if (m_pObj2 == 0)
        return;
    V3 vObj1;
    V3 vObj2;
    M33 m1;
    M33 m2;
    float *vp;
    ZHitman3 *pHM;
    V3 vOfs1;
    V3 vOfs2;
    V3 v;
    M33 m;
    float f01;
    float f02;
    V3 vCamera1[2];
    M33 mCamera1[2];
    float f1;
    float f2;
    float fWorst1;
    V3 vCamera2[2];
    M33 mCamera2[2];
    float f3;
    float f4;
    float fWorst2;

    m_pObj1->GetIKBoneMatPos(m_pObj1->NeckBoneIndex(), m1, vObj1);
    m_pObj2->GetIKBoneMatPos(m_pObj2->NeckBoneIndex(), m2, vObj2);
    vp = 0;
    pHM = 0;
    if (IsGeomType<ZHitman3>(m_pObj1)) {
        vp = vObj1;
        pHM = static_cast<ZHitman3 *>(m_pObj1);
    }
    if (IsGeomType<ZHitman3>(m_pObj2)) {
        vp = vObj2;
        pHM = static_cast<ZHitman3 *>(m_pObj2);
    }
    if (vp != 0 && pHM != 0) {
        if (pHM->IsFirstPersonCamera() || (pHM->m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) != 0) {
            vp[0] = -1.0f;
            vp[2] = -1.0f;
            vp[1] = 154.0f;
            if ((pHM->m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) != 0)
                pHM->m_CurrentStatusExtended &= ~STATUSEXT_CrouchSneaking;
        }
    }
    zmath::vset(vOfs1, 0.0f, 10.0f, 0.0f);
    zmath::vset(vOfs2, 0.0f, 10.0f, 0.0f);
    vadd(vObj1, vOfs1);
    vadd(vObj2, vOfs2);
    m_pObj1->GetRootPoint(vObj1);
    f01 = 0.0f;
    f02 = 0.0f;
    m_pObj2->GetRootPoint(vObj2);
    vsub(v, vObj2, vObj1);
    createmat(m, v, 0);
    vcopy(v, vObj1);
    if (ZDot(v, &m[6]) < 0.0f)
        f01 = -0.5f;
    else
        f02 = -0.5f;
    f1 = CalcCamPos(vCamera1[0], mCamera1[0], vObj1, vObj2, true);
    f2 = CalcCamPos(vCamera1[1], mCamera1[1], vObj2, vObj1, false);
    fWorst1 = f1;
    if (f2 < fWorst1)
        fWorst1 = f2;
    f3 = CalcCamPos(vCamera2[0], mCamera2[0], vObj1, vObj2, false);
    f4 = CalcCamPos(vCamera2[1], mCamera2[1], vObj2, vObj1, true);
    fWorst2 = f3;
    if (f4 < fWorst2)
        fWorst2 = f4;
    if (fWorst1 < 0.0f && fWorst2 < 0.0f) {
        V3 v;
        vcopy(m_vCamera1, vObj2);
        vsub(v, vObj1, vObj2);
        createmat(m_mCamera1, v, 0);
        vscalar(v, m_mCamera1, 20.0f);
        vadd(m_vCamera1, v);
        vcopy(m_vCamera2, vObj1);
        vsub(v, vObj2, vObj1);
        createmat(m_mCamera2, v, 0);
        vscalar(v, m_mCamera2, 20.0f);
        vadd(m_vCamera2, v);
    } else {
        fWorst1 += f01;
        fWorst2 += f02;
        if (fWorst2 < fWorst1) {
            vcopy(m_vCamera1, vCamera1[0]);
            vcopy(m_vCamera2, vCamera1[1]);
            mcpy(m_mCamera1, mCamera1[0]);
            mcpy(m_mCamera2, mCamera1[1]);
        } else {
            vcopy(m_vCamera1, vCamera2[0]);
            vcopy(m_vCamera2, vCamera2[1]);
            mcpy(m_mCamera1, mCamera2[0]);
            mcpy(m_mCamera2, mCamera2[1]);
        }
    }
}

// 0x0030f630: ZHM3CameraDialog::CalcCamPos (924 bytes)
float ZHM3CameraDialog::CalcCamPos(float *vRes, float *mRes, float *vObj1, float *vObj2, bool bRightShoulder) {
    V3 m_vFromPos;
    V3 m_vToPos;
    V3 m_vCamPos;
    M33 m_mCamMat;
    V3 vAdjust;
    V3 vTmp;
    V3 v1;
    V3 v2;
    V3 v3;
    V3 vD;
    int32 a;

    vcopy(m_vFromPos, vObj1);
    vcopy(m_vToPos, vObj2);
    vsub(vAdjust, m_vToPos, m_vFromPos);
    createmat(m_mCamMat, vAdjust, 0);
    vcopy(vAdjust, &m_mCamMat[6]);
    if (bRightShoulder)
        vscalar(vAdjust, 60.0f);
    else
        vscalar(vAdjust, -60.0f);
    vadd(m_vCamPos, m_vFromPos, vAdjust);
    vcopy(vAdjust, &m_mCamMat[0]);
    vscalar(vAdjust, -40.0f);
    vadd(m_vCamPos, vAdjust);
    float fAngle = MainCamera()->GetCameraGeom()->FOV * 0.25f;
    vAdjust[0] = 0.0f;
    vAdjust[2] = 0.0f;
    vAdjust[1] = fAngle;
    if (bRightShoulder)
        vAdjust[1] = -vAdjust[1];
    vsub(vTmp, m_vToPos, m_vCamPos);
    vrot(m_vToPos, vTmp, vAdjust);
    vcopy(v1, m_vCamPos);
    vadd(v2, m_vToPos, v1);
    vsub(v3, v2, v1);
    vcopy(m_vToPos, v2);
    createmat(mRes, v3, 0);
    vcopy(vRes, v1);
    vcopy(vD, mRes);
    vscalar(vD, 10.0f);
    a = 0;
    while (a != 5) {
        V3 v;
        float fHitTime1 = ChkFatLine(v, vRes, vObj1, 10.0f);
        float fHitTime2 = ChkFatLine(v, vRes, vObj2, 10.0f);
        if (fHitTime1 == 1.0f && fHitTime2 == 1.0f)
            break;
        a++;
        vadd(vRes, vD);
    }
    return (50.0f - static_cast<float>(a * 10)) * 0.02f;
}

// 0x0030f9cc: ZHM3CameraDialog::ChkFatLine (1016 bytes)
float ZHM3CameraDialog::ChkFatLine(float *vRes, float *v1, float *v2, float fRadius) {
    V3 vLn;
    float fLen;
    V3 vBoxSize;
    M33 mBoxMat;
    V3 vBoxCen;
    ZCollisionBox *pCollisionBox;
    V3 vFollow;
    V3 vDX;
    V3 vDY;
    char Data[51200];
    SExtendedImpactInfo Impact;

    vsub(vLn, v2, v1);
    fLen = vlen(vLn) + fRadius;
    vsetlen(vLn, fLen);
    vBoxSize[0] = fRadius;
    vBoxSize[1] = fRadius;
    vBoxSize[2] = fLen * 0.5f;
    createmat(mBoxMat, vLn, 0);
    vscalar(vBoxCen, vLn, 0.5f);
    vadd(vBoxCen, v1);
    vcopy(vFollow, v1);
    vscalar(vDX, &mBoxMat[6], fRadius);
    vscalar(vDY, &mBoxMat[3], fRadius);
    pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, 0xc800);
    pCollisionBox->SetBox(mBoxMat, vBoxCen, vBoxSize);
    pCollisionBox->GetStrips(COLIMASK_Sight);
    Impact.Reset();
    pCollisionBox->CalcLineCollision(&Impact, vFollow, vLn, true);
    float fHitTime1 = Impact.fPercent;
    vadd(vFollow, vDX);
    pCollisionBox->CalcLineCollision(&Impact, vFollow, vLn, true);
    vsub(vFollow, vDX);
    vsub(vFollow, vDX);
    pCollisionBox->CalcLineCollision(&Impact, vFollow, vLn, true);
    vadd(vFollow, vDX);
    vadd(vFollow, vDY);
    pCollisionBox->CalcLineCollision(&Impact, vFollow, vLn, true);
    vsub(vFollow, vDY);
    vsub(vFollow, vDY);
    pCollisionBox->CalcLineCollision(&Impact, vFollow, vLn, true);
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    vadd(vFollow, vDY);
    float rt = Impact.fPercent;
    float fHitTime = rt;
    if (fHitTime1 == rt)
        fHitTime = rt - fRadius / fLen;
    vscalar(vLn, fHitTime);
    vadd(vRes, v1, vLn);
    return rt;
}

// 0x0030fdc4: ZHM3CameraDialog::Switch (56 bytes)
void ZHM3CameraDialog::Switch(bool bFast) {
    REF rTemp = m_rObj1;
    m_rObj1 = m_rObj2;
    m_rObj2 = rTemp;
    if (bFast) {
        CalcCameraPoses();
    }
}

// 0x00462200: ZHM3CameraDialog::~ZHM3CameraDialog (28 bytes)
ZHM3CameraDialog::~ZHM3CameraDialog() {}

// 0x00462278: ZHM3CameraDialog::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraDialog::GetProperties() const {
    return Info;
}

// 0x0046229c: ZHM3CameraDialog::Update (8 bytes)
void ZHM3CameraDialog::Update() {}

