#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYCAMERA_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYCAMERA_H

class ZGEOM;
class ZLNKOBJ;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

enum eCameraState {
    CS_OFFLINE = 0,
    CS_TURNING = 1,
    CS_WAIT = 2
};

class ZSecurityCamera : public CBaseEvent<ZGEOM> {
public:
    struct SBodyInfo {
        ZGEOM *pBody;
        int16 oldpos[3];
        bool bNude;
        void LoadSave(ISerializerStream &stream);
        void SetOldPos(const V3 &pos) {
            oldpos[0] = static_cast<int16>(pos[0]);
            oldpos[1] = static_cast<int16>(pos[1]);
            oldpos[2] = static_cast<int16>(pos[2]);
        }
        void GetOldPos(V3 &pos) const {
            pos[0] = static_cast<float>(oldpos[0]);
            pos[1] = static_cast<float>(oldpos[1]);
            pos[2] = static_cast<float>(oldpos[2]);
        }
    };

    ZSecurityCamera();
    virtual ~ZSecurityCamera();
    bool PostLoad(ISerializerStream &stream);
    void LoadSave(ISerializerStream &stream, const bool saving);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual REF GetFuseBox();
    void GetFootPoint(float *vTarget);
    bool SetFootPoint();
    uint32 GetDeadBodyFlags(ZLNKOBJ *pActor);
    void RegisterDeadBody(REF rActor);
    void OnObjectVisible(ZMSG Msg, void *pData);
    void SendSoundMessage();
    void CheckSoundState();
    void SetupPictureInPicture();

    static ZPropertyInfo Info;

public:
    ZMSG m_msgActivate;
    ZMSG m_msgDeactivate;
    ZMSG msg_ProjectileHit;
    ZMSG msg_ObjectVisible;
    ZMSG msg_ObjectNotVisible;
    ZMSG msg_ObjectVisibleUpdate;
    M33 m_mBaseLocalMat_M33;
    V3 m_vBasePos;
    V3 m_vFootPoint;
    eCameraState m_eLastMode;
    float m_fTurnRange;
    float m_fTurnTime;
    float m_fWaitTime;
    float m_fStartDelay;
    float m_fRange;
    float m_fFOV;
    float m_fTiltAngle;
    float m_fHeadingAngle;
    int m_iRadioChannel;
    REF m_rHeadObject;
    REF m_rLEDObject;
    REF m_rFuseBox;
    REF m_rSound;
    REF m_rSound_PIP;
    eCameraState m_eCurrentState;
    float m_fCurrentAngle;
    float m_fWaitStart;
    float m_fCamDir;
    ZGEOM *m_pHeadGeom;
    ZGEOM *m_pLEDGeom;
    REF m_rTargetDisplay;
    SBodyInfo m_BodyArray[30];
    uint32 m_iMaxBody;
    uint32 m_iStoreBody;
    int32 m_iPIPId;
    float m_ttLastPictureInPictureActivateTime;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_securitycamera_bodyinfo_size[(sizeof(ZSecurityCamera::SBodyInfo) == 0xc) ? 1 : -1];

typedef char check_zsecuritycamera_size[(sizeof(ZSecurityCamera) == 0x248) ? 1 : -1];
typedef char check_zsecuritycamera_align[(__alignof__(ZSecurityCamera) == 4) ? 1 : -1];
typedef char check_zsecuritycamera_fusebox_offset[((unsigned int)&((ZSecurityCamera *)0)->m_rFuseBox == 0xa8) ? 1 : -1];
#endif

#endif
