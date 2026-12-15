#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ORGCARMOVEMODEL_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ORGCARMOVEMODEL_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/basemovemodel.h"
#include "engine/shared/vehicles/zcarmovemodelif.h"
#include "engine/shared/dynamics1d/damper.h"
#include "common/zstl/zstlvector.h"

class ZCar;

template <class T, class T0, class T1, class T2, class T3>
bool PullToValue(T &ResVal, const T0 SrcVal, const T1 DestVal, const T2 Delta, const T3 Epsilon);

typedef std::vector<CDamper, std::allocator<CDamper> > CDamperVector;

class OrgCarMoveModel : public BaseMoveModel, public ZCarMoveModelIF {
public:
    OrgCarMoveModel();
    virtual void Init();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void InitRootTM(const float *mRootMat, const float *vRootPos);
    virtual void FrameUpdate();
    virtual void OnCameraEnter();
    virtual void OnCameraLeave();
    virtual void OnDamage();
    virtual void LocalBoneUpdate();
    virtual void GlobalBoneUpdate();
    virtual void InitDirPos(const float *vHorDir, const float *vPos);
    virtual void ReceiveImpact(float fMomentumFac, V3 &vPos);

private:
    enum EDampers {
        eFRONT_RIGHT = 0,
        eFRONT_LEFT = 1,
        eBACK_LEFT = 2,
        eBACK_RIGHT = 3,
        eBACK_LEFT_2 = 4,
        eBACK_RIGHT_2 = 5,
        _E_WHEEL_DAMPERS_END = 6
    };

    static const int NUMBEROFWHEELS = 4;

    static const float HEAVY_CAR_GRAVITY_ACC_PARAM = 400.0f;
    static const float HEAVY_CAR_GRAVITY_TURN_SPD_PARAM = 1.0471973f;
    static const float HEAVY_CAR_TIME_STEP = 0.005f;
    static const float DAMPER_LEN = 2.0f;

    V3 m_vPos;                                    // 0x44
    M33 m_mMat;                                   // 0x50
    CDamperVector m_Dampers;                      // 0x74
    V3 m_vFrontAxelPosNew;                        // 0x80
    V3 m_vRearAxelPos;                            // 0x8c
    V3 m_vFrontAxelPos;                           // 0x98
    V3 m_vFrontAxelDistance;                      // 0xa4
    V3 m_vRearAxelDistance;                       // 0xb0
    int m_iFrontWheelDistance;                    // 0xbc
    int m_iRearWheelDistance;                     // 0xc0
    float m_fAngle;                               // 0xc4
    V3 m_vOldWheelPos[4];                         // 0xc8
    float m_fWheelRotAngle[4];                    // 0xf8
    bool m_bReversing;                            // 0x108
    float m_fSteerAngle;                          // 0x10c
    float m_fTiltAngle[2];                        // 0x110
    float m_fRollAngle[2];                        // 0x118
    int m_iFrontFindGroundCounter;                // 0x120
    int m_iBackFindGroundCounter;                 // 0x124
    float m_fPreUpdateTime;                       // 0x128
    V3 m_vHorDir;                                 // 0x12c
    V3 m_vOldHorDir;                              // 0x138
    float m_fTurnAngle;                           // 0x144
    float m_fTurnAngleSpd;                        // 0x148
    float m_bDampersAtMinLen;                     // 0x14c
    float m_fGravityAccelParam;                   // 0x150
    float m_fGravityTurnSpdParam;                 // 0x154
    float m_fTimeStep;                            // 0x158
    float m_fLeftRightWheelDistX;                 // 0x15c
    float m_fFrontBackWheelDistZ;                 // 0x160

    void CreateCar();
    void InitGlobalDamperPositions();
    void Update(bool on_screen);
    void UpdateTurnAngleSpd();
    void SetGroundForDampers();
    void UpdateAccelAndTurn();
    void SetGlobalHorizontalDamperPositions();
    void DynamicsFrameUpdate();
    void DynamicsTimeStep();
    void DampersDynamicsTimeStep();
    void UpdateYPos();
    void CalcRollAndTilt();
    void GetMat(M33 &mMat, V3 &vDir, float fRollAngle, float fTiltAngle);
    void CorrectReversedDampers();
    void TurnWheelsLocal();
    void UpdateWheelBonesLocalYPos();
    const float WheelRadius(uint16 iBoneIndex) const;
    void GetWheelOriginalPos(V3 &vPos, uint16 iBoneIndex) const;
    ZCar *Car() const;
};

typedef char check_orgcarmovemodel_size[(sizeof(void *) != 4 || (sizeof(OrgCarMoveModel) == 0x164)) ? 1 : -1];

#endif
