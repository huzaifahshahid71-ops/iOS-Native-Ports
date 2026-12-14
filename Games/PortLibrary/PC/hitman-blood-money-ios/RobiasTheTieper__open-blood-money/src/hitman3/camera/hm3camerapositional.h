#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAPOSITIONAL_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAPOSITIONAL_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/hm3cameracoli.h"
#include "hitman3/camera/hm3cameraspring.h"

class ZGEOM;
namespace Animation { struct ActiveAnimation; }
using Animation::ActiveAnimation;

typedef ZStackArrayInsert<5, int, float> ZStackArrayCameraCuts;

class ZHM3CameraPositional : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3CameraPositional(ZHM3Camera *pMainCamera);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual ~ZHM3CameraPositional();
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void SetPositionGeom(ZGEOM *pGeom) { m_pPositionGeom = pGeom; }
    void SetFocusGeom(ZGEOM *pGeom) { m_pFocusGeom = pGeom; }
    void SetPositionPos(V3 &p0) {
        float x = p0[0];
        float y = p0[1];
        float z = p0[2];
        float *dst = m_vPosition;
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
    void SetFocusPos(V3 &p0) {
        float x = p0[0];
        float y = p0[1];
        float z = p0[2];
        float *dst = m_vFocus;
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
    void SetPositionalBone(int32 iBoneId) { m_iBoneId = iBoneId; }
    void SetCameraCutsList(ZStackArrayCameraCuts *pCameraCutsList) { m_pCameraCutsList = pCameraCutsList; }
    void SetBoneAnim(Animation::ActiveAnimation *pBoneAnim) { m_pBoneAnim = pBoneAnim; }

private:
    ZGEOM *m_pPositionGeom;                      // 0x20
    ZGEOM *m_pFocusGeom;                         // 0x24
    int32 m_iBoneId;                             // 0x28
    V3 m_vPosition;                              // 0x2c
    V3 m_vFocus;                                 // 0x38
    M33 m_mCameraOld;                            // 0x44
    V3 m_vCameraOld;                             // 0x68
    ZHM3CameraSpring m_CamSpring;                // 0x74
    ZHM3CameraColi m_CamColi;                    // 0xa0
    bool m_bCameraActive;                        // 0x1c4
    bool m_bColiActive;                          // 0x1c5
    unsigned char unknown_1c6[0x2];
    Animation::ActiveAnimation *m_pBoneAnim;     // 0x1c8
    ZStackArrayCameraCuts *m_pCameraCutsList;    // 0x1cc
};

typedef char check_zhm3camerapositional_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraPositional) == 0x1d0)) ? 1 : -1];

#endif
