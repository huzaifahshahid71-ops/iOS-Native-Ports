#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_MENU3DCAM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_MENU3DCAM_H

#include "openblood/engine_types.h"
#include "engine/shared/moveutils/easein.h"

struct ZCAMERA;
struct IView;
class ZGEOM;
class ZGROUP;

class ZMenu3DCam {
    friend class ZUpgradeInfo;
public:
    enum EState {
        ANIMATE_OUT = 0,
        ANIMATE_IN = 1,
        ANIMATE_IN2 = 2,
        IDLE = 3,
        JOYSTICK = 4
    };

    ZMenu3DCam();
    ZCAMERA *GetCamera() const { return m_pCamera; }
    bool IsReserved() const { return m_bReserved; }
    void SetCamera(ZCAMERA *pCamera);
    void CreateView(int iViewId);
    void SetReserved(bool bReserved);
    void AttachGeomToCamParent(ZGEOM *pGeom);
    void DetachGeom(ZGROUP *pGroup);
    void SetViewPort(float *v2Position, float *v2Size);
    void ClearBackground(bool bClear);
    void ForceRotation(float fAngleY);

private:
    ZCAMERA *m_pCamera;                    // 0x00
    IView *m_pIView;                       // 0x04
    ZGEOM *m_pGeom;                        // 0x08
    TIMETYPE m_LastActualTime;             // 0x0c
    bool m_bReserved;                      // 0x10
    unsigned char unknown_011[0x3];
    ZEaseIn m_AnimateAngleY;               // 0x14
    ZEaseIn m_AnimateAngleZ;               // 0x34
    ZEaseIn m_AnimateCamPos;               // 0x54
    EState m_eState;                       // 0x74
    TIMETYPE m_LastJoystickMove;           // 0x78
    ZGROUP *m_pReleaseGroup;               // 0x7c
    ZGEOM *m_pNextGeom;                    // 0x80
    float m_fDefaultCamPosX;               // 0x84
    float m_DefaultMat[9];                 // 0x88
};

typedef char check_zmenu3dcam_size[(sizeof(void *) != 4 || (sizeof(ZMenu3DCam) == 0xac)) ? 1 : -1];

#endif
