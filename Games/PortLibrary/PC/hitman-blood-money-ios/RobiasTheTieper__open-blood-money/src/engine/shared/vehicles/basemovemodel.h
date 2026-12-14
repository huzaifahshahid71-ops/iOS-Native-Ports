#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVEMODEL_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_BASEMOVEMODEL_H

#include "openblood/engine_types.h"

class ISerializerStream;
class ZVehicle;

class BaseMoveModel {
public:
    BaseMoveModel();

    virtual void Init() = 0;
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void InitRootTM(const float *mRootMat, const float *vRootPos) = 0;
    virtual void FrameUpdate() = 0;
    virtual void OnCameraEnter() = 0;
    virtual void OnCameraLeave() = 0;
    virtual void OnDamage() = 0;
    virtual void LocalBoneUpdate() = 0;
    virtual void GlobalBoneUpdate() = 0;
    virtual void InitDirPos(const float *vDir, const float *vPos);

    void Vehicle(ZVehicle *pVehicle) { m_pVehicle = pVehicle; }
    ZVehicle *Vehicle() const { return m_pVehicle; }
    const bool MoveWithPath() const { return m_bMoveWithPath; }
    void MoveWithPath(bool bMoveWithPath) { m_bMoveWithPath = bMoveWithPath; }

private:
    ZVehicle *m_pVehicle;                        // 0x04
    bool m_bMoveWithPath;                        // 0x08
};

typedef char check_basemovemodel_size[(sizeof(void *) != 4 || (sizeof(BaseMoveModel) == 0xc)) ? 1 : -1];

#endif
