#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABASE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABASE_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/rtp.h"
#include "engine/geomsbase/zpropertyinfo.h"

struct ZHM3Camera;
class ZGEOM;
class ZCAMERA;
class ZHitman3;
class IInputSerializerStream;
class IOutputSerializerStream;

class ZHM3CameraBaseFunc {
    friend struct cProperties;
public:
    ZHM3CameraBaseFunc();
    virtual ZCAMERA *CameraGeom() const = 0;
    virtual void CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll);
    virtual void GetCameraRotVector(V3 &v0);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void GetCameraPos(V3 &p0);
    void SetCameraPosDir(const float *p0, const float *v0);
    void SetCameraPosLookPos(const float *p0, const float *p1);
    void CalcCameraMatFromDir(M33 &m0, const V3 &v0);
    void CalcCameraMatFromPosPos(M33 &m0, const V3 &p0, const V3 &p1);
    void SetCameraMatPos(const float *m0, const float *p0);
    float GetYaw() const { return m_fAngleYaw; }
    float GetPitch() const { return m_fAnglePitch; }
    float GetRoll() const { return m_fAngleRoll; }

protected:
    float m_fAngleYaw;                           // 0x04
    float m_fAnglePitch;                         // 0x08
    float m_fAngleRoll;                          // 0x0c
};

typedef char check_zhm3camerabasefunc_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraBaseFunc) == 0x10)) ? 1 : -1];

class ZHM3CameraBase : public ZHM3CameraBaseFunc, public RTP::cBase {
    friend struct cProperties;
public:
    ZHM3CameraBase(ZHM3Camera *pMainCamera);
    virtual ZCAMERA *CameraGeom() const;
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual void Update() = 0;
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam) = 0;
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual void AddPoseOffset(V3 &p0);
    virtual ~ZHM3CameraBase() {}
    virtual const ZPropertyInfo &GetProperties() const;
    ZGEOM *FollowGeom();
    ZHitman3 *Hitman() const;
    ZHM3Camera *MainCamera() const;
    ZCAMERA *BaseCamera() const;
    void ReadTurnInput(float *vInput);
    void GetCameraFocalPoint(V3 &p0, bool bUseFocalFilter);
    V3 &GetPoseOffset() { return m_vPoseOffset; }
    static ZPropertyInfo Info;

private:
    static ZHM3Camera *m_pMainCamera;

protected:
    V3 m_vPoseOffset;                            // 0x14
};

typedef char check_zhm3camerabase_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraBase) == 0x20)) ? 1 : -1];

#endif
