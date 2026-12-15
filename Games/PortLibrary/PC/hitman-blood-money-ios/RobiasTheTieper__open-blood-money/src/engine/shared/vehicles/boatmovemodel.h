#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BOATMOVEMODEL_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BOATMOVEMODEL_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/basemovemodel.h"
#include "engine/shared/vehicles/zboatmovemodelif.h"

class ZBoat;

class ZBoatMoveModel : public BaseMoveModel, public ZBoatMoveModelIF {
public:
    ZBoatMoveModel();

    virtual void Init();
    virtual void InitRootTM(const float *mRootMat, const float *vRootPos);
    virtual void FrameUpdate();
    virtual void OnCameraEnter();
    virtual void OnCameraLeave();
    virtual void OnDamage();
    virtual void LocalBoneUpdate();
    virtual void GlobalBoneUpdate();
    virtual void InitDirPos(const float *vHorDir, const float *vPos);

private:
    void CreateBoat();
    void UpdateTurnAngleSpd();
    void UpdateAccelAndTurn();
    void DynamicsFrameUpdate();
    void DynamicsTimeStep();
    void UpdateYPos();
    void GetMat(M33 &mat, V3 &pos, float fAngle, float fTime);
    void MoveAlongPath();
    ZBoat *Boat() const;

    V3 m_vPos;                                   // 0x18
    M33 m_mMat;                                  // 0x24
    float m_fAngle;                              // 0x48
    bool m_bReversing;                           // 0x4c
    float m_fSteerAngle;                         // 0x50
    int m_iFrontFindGroundCounter;               // 0x54
    int m_iBackFindGroundCounter;                // 0x58
    float m_fPreUpdateTime;                      // 0x5c
    V3 m_vHorDir;                                // 0x60
    V3 m_vOldHorDir;                             // 0x6c
    float m_fTurnAngle;                          // 0x78
    float m_fTurnAngleSpd;                       // 0x7c
    float m_fGravityAccelParam;                  // 0x80
    float m_fGravityTurnSpdParam;                // 0x84
    float m_fTimeStep;                           // 0x88
};

typedef char check_zboatmovemodel_size[(sizeof(void *) != 4 || (sizeof(ZBoatMoveModel) == 0x8c)) ? 1 : -1];

#endif
