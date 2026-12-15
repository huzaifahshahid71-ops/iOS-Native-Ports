#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zmath.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

float g_fFirstPersonFOV = 67.5f;
TypeID ZCAMERA::m_Id = 0;
TypeID ZCAMERA::m_Mask = 0;
ZFactoryProducer<ZCAMERA> ZCAMERA_Producer(GEOMCLASS_Camera,
    ZGEOMCLASSINFO("ZCAMERA", sizeof(ZCAMERA), 0, GEOMCLASS_Camera, 0, "ZGEOM",
        ZGeomValidator<ZCAMERA>::SetTypeIDAndMask, &ZCAMERA::m_Id, &ZCAMERA::m_Mask));
ZGEOMCLASSINFO &ZCAMERA::m_OldClassInfo = ZCAMERA_Producer.m_Data;

// 0x001788c4: ZCAMERA::GetViewAspect (8 bytes)
float ZCAMERA::GetViewAspect() const {
    return m_fViewAspect;
}

// 0x00177918: ZCAMERA::GetBackColProperty (28 bytes)
void ZCAMERA::GetBackColProperty(int32 (&back_col)[3]) {
    back_col[0] = (BackCol >> 16) & 0xff;
    back_col[1] = (BackCol >> 8) & 0xff;
    back_col[2] = BackCol & 0xff;
}

// 0x00177934: ZCAMERA::SetBackColProperty (48 bytes)
void ZCAMERA::SetBackColProperty(const int32 (&back_col)[3]) {
    BackCol = ((back_col[0] << 16) & 0xff0000 | (back_col[1] << 8) & 0xff00) + static_cast<uint8>(back_col[2]);
}

// 0x00177964: ZCAMERA::GetFOVProperty (28 bytes)
void ZCAMERA::GetFOVProperty(float &deg_fov) {
    deg_fov = RadToDeg(FOV);
}

// 0x00177980: ZCAMERA::SetFOVProperty (28 bytes)
void ZCAMERA::SetFOVProperty(const float &deg_fov) {
    FOV = DegToRad(deg_fov);
}

// 0x0017799c: ZCAMERA::GetTargetSubWindow (12 bytes)
void ZCAMERA::GetTargetSubWindow(int32 &sub_window) {
    ZDebugBreak();
}

// 0x001779a8: ZCAMERA::SetTargetSubWindow (92 bytes)
void ZCAMERA::SetTargetSubWindow(const int32 &sub_window) {
    int32 remaining = sub_window;
    if (remaining) {
        --remaining;
        m_SubWindow = g_pSysInterface->WindowFirst;
        while (remaining && m_SubWindow) {
            --remaining;
            m_SubWindow = m_SubWindow->Nxt;
        }
    } else {
        m_SubWindow = 0;
    }
}

// 0x00177a04: ZCAMERA::GetWindowListPri (12 bytes)
void ZCAMERA::GetWindowListPri(int32 &wlp) {
    ZDebugBreak();
}

// 0x00177a10: ZCAMERA::SetWindowListPri (72 bytes)
void ZCAMERA::SetWindowListPri(const int32 &wlp) {
    CameraListPri = wlp;
    if (m_SubWindow) {
        m_SubWindow->AddCamera(this, 0, wlp);
    }
}

// 0x00177a58: ZCAMERA::GetAspect (12 bytes)
void ZCAMERA::GetAspect(ZCamAspectParms &aspect) {
    ZDebugBreak();
}

// 0x00177a64: ZCAMERA::SetAspect (580 bytes)
void ZCAMERA::SetAspect(const ZCamAspectParms &aspect) {
    if (aspect == CAMERA_ASPECT_WIDESCREEN) {
        float fBorder = 0.125f;
        if (g_pSysInterface->m_bFullScreen) {
            if (g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen)
                fBorder = 0.01f;
            float fPixelAspect = float(g_pSysInterface->m_lResolution[0]) / float(g_pSysInterface->m_lResolution[1]);
            fPixelAspect = 4.0f / 3.0f / fPixelAspect;
            fBorder *= fPixelAspect;
        }
        float fViewport[4];
        fViewport[0] = 0.0f;
        fViewport[1] = fBorder;
        fViewport[2] = 1.0f;
        fViewport[3] = 1.0f - fBorder * 2.0f;
        SetViewport(fViewport);
        CameraType = 4;
    } else if (aspect == CAMERA_ASPECT_PANAVISION) {
        float fVerBorder = 0.216f;
        if ((g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen) || CComRead(g_pEngineData->GetGlobalCom(), "WideScreen"))
            fVerBorder = 0.122f;
        float fViewport[4];
        fViewport[0] = 0.0f;
        fViewport[1] = fVerBorder;
        fViewport[2] = 1.0f;
        fViewport[3] = 1.0f - fVerBorder * 2.0f;
        SetViewport(fViewport);
        CameraType = 4;
    } else if (aspect == CAMERA_ASPECT_FORCE_4_3) {
        float fHorBorder = 0.0f;
        if ((g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen) || CComRead(g_pEngineData->GetGlobalCom(), "WideScreen"))
            fHorBorder = 0.125f;
        float fViewport[4];
        fViewport[0] = fHorBorder;
        fViewport[1] = 0.0f;
        fViewport[2] = 1.0f - fHorBorder * 2.0f;
        fViewport[3] = 1.0f;
        SetViewport(fViewport);
    }
}

// 0x00177ca8: ZCAMERA::GetFogEnabled (24 bytes)
void ZCAMERA::GetFogEnabled(bool &fog_enabled) {
    fog_enabled = !(CameraCon & CAMERA_FOG_DISABLED);
}

// 0x00177cc0: ZCAMERA::SetFogEnabled (52 bytes)
void ZCAMERA::SetFogEnabled(const bool &fog_enabled) {
    if (fog_enabled)
        CameraCon &= ~CAMERA_FOG_DISABLED;
    else
        CameraCon |= CAMERA_FOG_DISABLED;
}

// 0x00177cf4: ZCAMERA::GetDisableGates (16 bytes)
void ZCAMERA::GetDisableGates(bool &disable_gates) {
    disable_gates = (CameraCon & CAMERA_DISABLE_GATES) != 0;
}

// 0x00177d04: ZCAMERA::SetDisableGates (52 bytes)
void ZCAMERA::SetDisableGates(const bool &disable_gates) {
    if (disable_gates)
        CameraCon |= CAMERA_DISABLE_GATES;
    else
        CameraCon &= ~CAMERA_DISABLE_GATES;
}

// 0x00177d38: ZCAMERA::GetWinPos (12 bytes)
void ZCAMERA::GetWinPos(float (&winpos)[4]) {
    ZDebugBreak();
}

// 0x00177d44: ZCAMERA::SetWinPos (112 bytes)
void ZCAMERA::SetWinPos(const float (&winpos)[4]) {
    float wp[4];
    wp[0] = winpos[0] * m_fViewport[2] + m_fViewport[0] * winpos[2];
    wp[1] = winpos[1] * m_fViewport[3] + m_fViewport[1] * winpos[3];
    wp[2] = winpos[2] * m_fViewport[2];
    wp[3] = winpos[3] * m_fViewport[3];
    SetViewport(wp);
}

// 0x00177db4: ZCAMERA::PostLoad (80 bytes)
bool ZCAMERA::PostLoad(ISerializerStream &stream) {
    if (Near < 1.0f)
        Near = 1.0f;
    if (m_SubWindow)
        g_pEngineData->m_pRoot->SetFogColor(BackCol);
    return true;
}

// 0x00177e04: ZCAMERA::ZCAMERA (304 bytes)
ZCAMERA::ZCAMERA(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
    m_lNrAlwaysDrawGeoms = 0;
    m_pCurrentRoomHint = 0;
    m_pCurrentRoom = g_pEngineData->m_pRoot;
    m_rCameraRoot = 0;
    m_TargetLen = 400.0f;
    Pers = 1.0f;
    FOV = DegToRad(67.0f);
    FOVFirstPerson = DegToRad(30.0f);
    Near = 5.0f;
    Far = 20000.0f;
    m_fFogNear = 0.0f;
    m_fFogFar = 0.0f;
    zmath::vset(m_vScale, 1.0f, 1.0f, 1.0f);
    CameraListPri = 0;
    CameraCon = 0;
    BackCol = 0;
    ScrSize[0] = 0.0f;
    ScrSize[1] = 0.0f;
    CameraType = 0;
    m_fOldLightMultiplier = 1.0f;
    m_fLightMultiplier = 1.0f;
    float fViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    SetViewport(fViewport);
    CameraCon |= CAMERA_ACTIVE;
    m_bWideScreen = false;
}

// 0x00177f34: ZCAMERA::ZCAMERA (304 bytes)

// 0x00178064: ZCAMERA::AddAlwaysDrawGeom (88 bytes)
void ZCAMERA::AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom) {
    for (uint32 i = 0; i < m_lNrAlwaysDrawGeoms; i++) {
        if (m_AlwaysDrawGeoms[i] == pBaseGeom)
            return;
    }
    if (m_lNrAlwaysDrawGeoms >= 2)
        ZDebugBreak();
    m_AlwaysDrawGeoms[m_lNrAlwaysDrawGeoms++] = pBaseGeom;
}

// 0x001780bc: ZCAMERA::RemoveAlwaysDrawGeom (80 bytes)
bool ZCAMERA::RemoveAlwaysDrawGeom(ZBaseGeom *pBaseGeom) {
    for (uint32 i = 0; i != m_lNrAlwaysDrawGeoms; i++) {
        if (m_AlwaysDrawGeoms[i] == pBaseGeom) {
            m_lNrAlwaysDrawGeoms--;
            m_AlwaysDrawGeoms[i] = m_AlwaysDrawGeoms[m_lNrAlwaysDrawGeoms];
            return true;
        }
    }
    return false;
}

// 0x0017810c: ZCAMERA::~ZCAMERA (60 bytes)
ZCAMERA::~ZCAMERA() {}

// 0x00178148: ZCAMERA::~ZCAMERA (60 bytes)

// 0x00178184: ZCAMERA::~ZCAMERA (64 bytes)

// 0x001781c4: ZCAMERA::CopyData (156 bytes)
void ZCAMERA::CopyData(const ZGEOM *Source) {
    const ZCAMERA *pSource = static_cast<const ZCAMERA *>(Source);
    v4copy(m_fViewport, pSource->m_fViewport);
    m_fViewAspect = pSource->m_fViewAspect;
    FOV = pSource->FOV;
    m_TargetLen = pSource->m_TargetLen;
    BackCol = pSource->BackCol;
    CameraType = pSource->CameraType;
    m_rCameraRoot = pSource->m_rCameraRoot;
    CameraListPri = pSource->CameraListPri;
    CameraCon = pSource->CameraCon;
    Near = pSource->Near;
    Far = pSource->Far;
    m_fFogNear = pSource->m_fFogNear;
    m_fFogFar = pSource->m_fFogFar;
    ZGEOM::CopyData(Source);
}

// 0x00178260: ZCAMERA::SetNear (56 bytes)
void ZCAMERA::SetNear(V1 fNear) {
    if (fNear < 1.0f) {
        fNear = 1.0f;
    }
    if (Near != fNear) {
        Near = fNear;
        CameraCon |= CAMERA_PROJECTION_DIRTY;
    }
}

// 0x00178298: ZCAMERA::SetFar (40 bytes)
void ZCAMERA::SetFar(float fFar) {
    if (Far != fFar) {
        Far = fFar;
        CameraCon |= CAMERA_PROJECTION_DIRTY;
    }
}

// 0x001782c0: ZCAMERA::SetBackColor (8 bytes)
// The original stores the packed colour word directly and returns.
void ZCAMERA::SetBackColor(int32 lBackCol) {
    BackCol = lBackCol;
}

// 0x001782c8: ZCAMERA::SetTargetLen (40 bytes)
void ZCAMERA::SetTargetLen(float fTargetLen) {
    if (m_TargetLen != fTargetLen) {
        m_TargetLen = fTargetLen;
        CameraCon |= CAMERA_PROJECTION_DIRTY;
    }
}

// 0x001782f0: ZCAMERA::SetFOV (56 bytes)
void ZCAMERA::SetFOV(V1 fFOV) {
    fFOV = DegToRad(fFOV);
    if (FOV != fFOV) {
        FOV = fFOV;
        CameraCon |= CAMERA_PROJECTION_DIRTY;
    }
}

// 0x00178328: ZCAMERA::GetFOV (24 bytes)
float ZCAMERA::GetFOV() {
    return FOV * 57.295784f;
}

// 0x00178340: ZCAMERA::SetFOVFirstPerson (56 bytes)
void ZCAMERA::SetFOVFirstPerson(V1 fFOV) {
    fFOV = DegToRad(fFOV);
    if (FOVFirstPerson != fFOV) {
        FOVFirstPerson = fFOV;
        CameraCon |= CAMERA_PROJECTION_DIRTY;
    }
}

// 0x00178378: ZCAMERA::GetFOVFirstPerson (24 bytes)
float ZCAMERA::GetFOVFirstPerson() {
    return FOVFirstPerson * 57.295784f;
}

// 0x00178390: ZCAMERA::CalcCenSize (524 bytes)
void ZCAMERA::CalcCenSize() {
    if (IsHidden()) {
        SetCen(0.0f, 0.0f, 0.0f);
        SetSize(0.0f, 0.0f, 0.0f);
        SetRadius(0.0f);
        return;
    }
    V1 FarSize = tanf(FOV * 0.5f) * m_TargetLen;
    V3 Max;
    V3 Min;
    V3 v0;
    zmath::vset(Min, FarSize, FarSize, m_TargetLen);
    __builtin_memcpy(Max, Min, sizeof(Max));
    zmath::vset(Min, -FarSize, -FarSize, 0.0f);
    if (Max[0] < 30.0f)
        Max[0] = 30.0f;
    if (Max[1] < 20.0f)
        Max[1] = 20.0f;
    if (Min[0] > -30.0f)
        Min[0] = -30.0f;
    if (Min[1] > -20.0f)
        Min[1] = -20.0f;
    if (Min[2] > -80.0f)
        Min[2] = -80.0f;
    vadd(v0, Max, Min);
    vscalar(v0, 0.5f);
    SetCen(v0);
    vsub(v0, Max, m_pBaseGeom->Cen());
    SetSize(v0);
    SetRadius(vlen(m_pBaseGeom->Size()) + 1.0f);
}

// 0x0017859c: ZCAMERA::Proj2D (124 bytes)
void ZCAMERA::Proj2D(float *v0, const float *vPosition3D) const {
    if (CameraCon & CAMERA_ORTHOGRAPHIC) {
        v0[0] = vPosition3D[0] * m_vScale[0];
        v0[1] = -vPosition3D[1] * m_vScale[1];
    } else {
        float fFactor = Pers / ZMAX(vPosition3D[2], 0.001f);
        v0[0] = vPosition3D[0] * fFactor;
        v0[1] = -vPosition3D[1] * fFactor * m_vScale[1];
    }
}

// 0x00178618: ZCAMERA::Proj3D (132 bytes)
void ZCAMERA::Proj3D(float *vPosition3D, const float *v0) const {
    if (CameraCon & CAMERA_ORTHOGRAPHIC) {
        vPosition3D[0] = v0[0] / m_vScale[0];
        vPosition3D[1] = -v0[1] / m_vScale[1];
    } else {
        float fFactor = Pers / vPosition3D[2];
        vPosition3D[0] = v0[0] / fFactor;
        vPosition3D[1] = -v0[1] / (fFactor * m_vScale[1]);
    }
}

// 0x0017869c: ZCAMERA::Proj2D3D (188 bytes)
void ZCAMERA::Proj2D3D(float *lp, float *ln) const {
    if (CameraCon & CAMERA_ORTHOGRAPHIC) {
        float x = lp[0] / m_vScale[0];
        float y = lp[1] / m_vScale[1];
        zmath::vset(lp, x, y, 0.0f);
        if (ln) {
            zmath::vset(ln, 0.0f, 0.0f, 1.0f);
        }
    } else {
        float x = lp[0] / Pers;
        float y = lp[1] / (Pers * m_vScale[1]);
        zmath::vset(ln, x, y, 1.0f);
        vsetzero(lp);
    }
}

// 0x00178758: ZCAMERA::SetCamTaget (268 bytes)
void ZCAMERA::SetCamTaget(float *Target, V1 Roll) {
    M33 m0;
    m_pBaseGeom->m_pParent->GetMat(m0);
    vsub(m0, Target, m_pBaseGeom->Pos());
    vnorm(m0);
    if (ZAbs(ZDot(m0, m0 + 3)) == 1.0f)
        m0[3] += 1.0f;
    vcross(m0 + 6, m0 + 3, m0);
    vnorm(m0 + 6);
    vcross(m0 + 3, m0, m0 + 6);
    SetMat(m0);
}

// 0x00178864: ZCAMERA::SetViewport (52 bytes)
void ZCAMERA::SetViewport(const float *fViewport) {
    m_fViewport[0] = fViewport[0];
    m_fViewport[1] = fViewport[1];
    m_fViewport[2] = fViewport[2];
    float fHeight = fViewport[3];
    m_fViewport[3] = fHeight;
    m_fViewAspect = fHeight / m_fViewport[2];
}

// 0x00178898: ZCAMERA::GetViewport (36 bytes)
void ZCAMERA::GetViewport(float *fViewport) const {
    fViewport[0] = m_fViewport[0];
    fViewport[1] = m_fViewport[1];
    fViewport[2] = m_fViewport[2];
    fViewport[3] = m_fViewport[3];
}

// 0x001788bc: ZCAMERA::SetViewAspect (8 bytes)
void ZCAMERA::SetViewAspect(float fAspect) {
    m_fViewAspect = fAspect;
}

// 0x001788cc: ZCAMERA::SetCam6ClipPlanes (1160 bytes)
void ZCAMERA::SetCam6ClipPlanes(V1 FOVX, V1 ZNear, V1 ZFar, int32 SX, int32 SY, float fPixelAspectXY) {
    if (FOVFirstPerson != DegToRad(g_fFirstPersonFOV))
        FOVFirstPerson = DegToRad(g_fFirstPersonFOV);
    V1 XYAspect;
    ZClipPlane nearPlane;
    ZClipPlane farPlane;
    ZClipPlane rightPlane;
    ZClipPlane leftPlane;
    ZClipPlane topPlane;
    ZClipPlane bottomPlane;
    float fViewAspect;
    CameraCon &= ~CAMERA_PROJECTION_DIRTY;
    ScrSize[0] = float(SX);
    ScrSize[1] = float(SY);
    XYAspect = float(SY) * fPixelAspectXY / float(SX);
    fViewAspect = m_fViewAspect;
    if (CameraCon & CAMERA_ORTHOGRAPHIC) {
        FOV = FOVX;
        if (m_vScale[0] == 1.0f)
            m_vScale[0] = 1.0f / (tanf(FOVX * 0.5f) * m_TargetLen * 4.0f);
        m_vScale[1] = m_vScale[0] / XYAspect;
        Pers = 0.0001220703125f;
        V1 Dx = 1.0f / m_vScale[0] * 0.5f;
        V1 Dy = 1.0f / m_vScale[1] * 0.5f;
        vset4(rightPlane, -1.0f, 0.0f, 0.0f, Dx);
        vset4(leftPlane, 1.0f, 0.0f, 0.0f, Dx);
        vset4(topPlane, 0.0f, -1.0f, 0.0f, Dy);
        vset4(bottomPlane, 0.0f, 1.0f, 0.0f, Dy);
    } else {
        V1 XFar;
        V3 ln;
        V1 ResiPers;
        m_vScale[0] = 1.0f;
        m_vScale[1] = 1.0f / XYAspect;
        FOV = FOVX;
        FOVX *= 0.5f;
        XFar = tanf(FOVX) * ZFar;
        Pers = ZFar / XFar * 0.5f;
        rightPlane[CLIP_PLANE_DISTANCE] = 0.0f;
        leftPlane[CLIP_PLANE_DISTANCE] = 0.0f;
        topPlane[CLIP_PLANE_DISTANCE] = 0.0f;
        bottomPlane[CLIP_PLANE_DISTANCE] = 0.0f;
        ResiPers = 1.0f / Pers;
        V3 up = { 0.0f, 1.0f, 0.0f };
        zmath::vset(ln, ResiPers * -0.5f, 0.0f, 1.0f);
        if (g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen)
            ln[0] *= 4.0f / 3.0f;
        vcross(leftPlane, up, ln);
        zmath::vset(ln, ResiPers * 0.5f, 0.0f, 1.0f);
        if (g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen)
            ln[0] *= 4.0f / 3.0f;
        vcross(rightPlane, ln, up);
        V3 side = { 1.0f, 0.0f, 0.0f };
        zmath::vset(ln, 0.0f, ResiPers * fViewAspect * -0.5f / -m_vScale[1], 1.0f);
        vcross(topPlane, side, ln);
        zmath::vset(ln, 0.0f, ResiPers * fViewAspect * 0.5f / -m_vScale[1], 1.0f);
        vcross(bottomPlane, ln, side);
    }
    m_ClipPlanes.Init();
    vset4(nearPlane, 0.0f, 0.0f, 1.0f, -ZNear);
    vset4(farPlane, 0.0f, 0.0f, -1.0f, ZFar);
    m_ClipPlanes.Add(nearPlane, CAMERA_CLIP_NEAR);
    m_ClipPlanes.Add(farPlane, CAMERA_CLIP_FAR);
    m_ClipPlanes.Add(rightPlane, CAMERA_CLIP_RIGHT);
    m_ClipPlanes.Add(leftPlane, CAMERA_CLIP_LEFT);
    m_ClipPlanes.Add(topPlane, CAMERA_CLIP_TOP);
    m_ClipPlanes.Add(bottomPlane, CAMERA_CLIP_BOTTOM);
    m_vScale[2] = 1.0f;
}

// 0x00178d54: ZCAMERA::Init (100 bytes)
void ZCAMERA::Init(ZRender *pRender) {
    ScrSize[0] = pRender->GetSizeX();
    ScrSize[1] = pRender->GetSizeY();
}

// 0x00178db8: ZCAMERA::ActivateCam (92 bytes)
void ZCAMERA::ActivateCam() {
    if (!(CameraCon & CAMERA_ACTIVE)) {
        if (g_pSysInterface->WindowFirst)
            g_pSysInterface->WindowFirst->ForceAllLeave();
        CameraCon |= CAMERA_ACTIVE;
    }
}

// 0x00178e14: ZCAMERA::DeactivateCam (96 bytes)
void ZCAMERA::DeactivateCam() {
    if (CameraCon & CAMERA_ACTIVE) {
        if (g_pSysInterface->WindowFirst)
            g_pSysInterface->WindowFirst->ForceAllLeave();
        CameraCon &= ~CAMERA_ACTIVE;
    }
}

// 0x00178e74: ZCAMERA::SetCameraListPrio (152 bytes)
void ZCAMERA::SetCameraListPrio(float fPrio) {
    CameraListPri = static_cast<int32>(fPrio);
    for (ZRender *pRender = g_pSysInterface->WindowFirst; pRender; pRender = pRender->Nxt) {
        if (pRender->ChkCamera(this))
            pRender->SetCameraPrio(this, fPrio);
    }
}

// 0x00178f0c: ZCAMERA::GetCameraRoot (60 bytes)
ZGROUP *ZCAMERA::GetCameraRoot() {
    ZGROUP *pRoot = 0;
    if (m_rCameraRoot)
        pRoot = static_cast<ZGROUP *>(RefToPtr(m_rCameraRoot));
    if (!pRoot)
        pRoot = g_pEngineData->m_pRoot;
    return pRoot;
}

// 0x00178f48: ZCAMERA::SetCameraRoot (8 bytes)
// The root is held as a REF handle, not a live pointer; GetCameraRoot resolves it.
void ZCAMERA::SetCameraRoot(REF rRoot) {
    m_rCameraRoot = rRoot;
}

// 0x00178f50: ZCAMERA::FindCurrentRoom (204 bytes)
void ZCAMERA::FindCurrentRoom(ZROOM **pRoomList, uint32 lNrRooms) {
    if (lNrRooms == 1) {
        m_pCurrentRoom = pRoomList[0];
    } else {
        ZROOM *pRoomHint = GetCurrentRoomHint();
        if (pRoomHint) {
            for (uint32 a = 0; a != lNrRooms; ++a) {
                ZROOM *pRoom = pRoomList[a];
                if (pRoom == pRoomHint) {
                    m_pCurrentRoom = pRoom;
                    return;
                }
            }
        }
        if (m_pCurrentRoom) {
            for (uint32 a = 0; a != lNrRooms; ++a) {
                if (pRoomList[a] == m_pCurrentRoom)
                    return;
            }
        }
        if (lNrRooms)
            m_pCurrentRoom = pRoomList[0];
    }
}

// 0x0017901c: ZCAMERA::CurrentRoom (32 bytes)
ZROOM *ZCAMERA::CurrentRoom() {
    if (m_pCurrentRoom)
        return m_pCurrentRoom;
    return g_pEngineData->m_pRoot;
}

// 0x0017903c: ZCAMERA::SetCurrentRoomHint (8 bytes)
// The candidate room is only a hint; CurrentRoom still resolves the real room.
void ZCAMERA::SetCurrentRoomHint(ZROOM *pCurrentRoomHint) {
    m_pCurrentRoomHint = pCurrentRoomHint;
}

// 0x00179044: ZCAMERA::GetCurrentRoomHint (8 bytes)
ZROOM *ZCAMERA::GetCurrentRoomHint() {
    return m_pCurrentRoomHint;
}

// 0x0017904c: ZCAMERA::GetScreenSelect (308 bytes)
bool ZCAMERA::GetScreenSelect(SScreenSelect *pSelect, bool bWantRef, uint32 dwColiBits, float fZOffset) {
    COLI Coli;
    zmath::vset(Coli.lp, 0.0f, 0.0f, Near + fZOffset);
    GetRootPoint(Coli.lp);
    zmath::vset(Coli.ln, 0.0f, 0.0f, Far);
    GetRootVect(Coli.ln);
    Coli.m_bBothSides = false;
    if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, dwColiBits, -1, true, true)) {
        if (ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef)) {
            v3copy(pSelect->p0, Coli.cp);
            pSelect->rGeom = Coli.ColiRef;
            return true;
        }
    }
    vadd(pSelect->p0, Coli.lp, Coli.ln);
    return false;
}

// 0x00179180: ZCAMERA::SetWideScreen (44 bytes)
void ZCAMERA::SetWideScreen(const bool bWideScreen) {
    m_bWideScreen = bWideScreen;
    if (bWideScreen)
        FOV = 1.4137164f;
    else
        FOV = 1.1693704f;
}

// 0x001791ac: ZCAMERA::LoadSave (120 bytes)
void ZCAMERA::LoadSave(ISerializerStream &stream, const bool bIsSaving) {
    ZGEOM::LoadSave(stream, bIsSaving);
    stream.Exchange("m_lNrActiveClipPlanes", m_ClipPlanes.m_lNrActiveClipPlanes);
    stream.ExchangeArray("m_ActiveClipPlanes", m_ClipPlanes.m_ActiveClipPlanes, CAMERA_CLIP_PLANE_CAPACITY + 1);
    stream.ExchangeArray("m_ClipPlanes", m_ClipPlanes.m_ClipPlanes, CAMERA_CLIP_PLANE_CAPACITY * CLIP_PLANE_COMPONENTS);
}

// 0x00179224: __static_initialization_and_destruction_0 (340 bytes)

// 0x00179378: global constructors keyed to g_fFirstPersonFOV (28 bytes)

// 0x00179394: global destructors keyed to g_fFirstPersonFOV (28 bytes)

// 0x004400f4: ZCAMERA::GetProperties (12 bytes)
const ZPropertyInfo &ZCAMERA::GetProperties() const {
    return Info;
}

// 0x00440100: ZCAMERA::GetObjectId (12 bytes)
TypeID ZCAMERA::GetObjectId() const {
    return m_Id;
}

// 0x0044010c: ZCAMERA::GetObjectIdAndMask (28 bytes)
void ZCAMERA::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440128: ZCAMERA::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCAMERA::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440134: ZCAMERA::DisableParentBoundAdjust (8 bytes)
bool ZCAMERA::DisableParentBoundAdjust() {
    return true;
}

// 0x0044013c: ZCAMERA::ViewUpdateBegin (8 bytes)
void ZCAMERA::ViewUpdateBegin() {
}

// 0x00440144: ZCAMERA::ViewUpdateEnd (8 bytes)
void ZCAMERA::ViewUpdateEnd() {
}

// 0x0044014c: ZCAMERA::IsActive (16 bytes)
// CameraCon is signed, so the compiler lowers this flag test to the same
// arithmetic shift used by the original build.
bool ZCAMERA::IsActive() const {
    return (CameraCon & CAMERA_ACTIVE) != 0;
}

// 0x0044015c: ZCAMERA::SetCamPrio (8 bytes)
// The base camera ignores the requested priority; camera subclasses override
// this virtual hook to apply their own.
void ZCAMERA::SetCamPrio(int32 Prio) {
}

// 0x00440164: ZGeomValidator<ZCAMERA>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCAMERA>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440178: ZFactoryProducer<ZCAMERA>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCAMERA>::Create(ZGEOMCLASSINFO &);

// 0x004401c0: znew_placement<ZCAMERA, char const*, ZBaseGeom*> (48 bytes)
template ZCAMERA *znew_placement<ZCAMERA, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

