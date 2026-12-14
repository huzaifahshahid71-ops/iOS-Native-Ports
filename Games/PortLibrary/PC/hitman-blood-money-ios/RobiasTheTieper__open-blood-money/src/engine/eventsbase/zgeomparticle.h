#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZGEOMPARTICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZGEOMPARTICLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/paramparticle.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
struct ZDefineMatPosSpeed {
    bool m_bValid;
    V3 m_vSpeed;
    V3 m_vRotationSpeed;
    V3 m_vRotationSpeedMultiplier;
    V3 m_p0;
    M33 m_m0;
};

typedef char check_zdefinematposspeed_size[(sizeof(ZDefineMatPosSpeed) == 0x58) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zdefinematposspeed_speed_offset[((unsigned int)&((ZDefineMatPosSpeed *)0)->m_vSpeed == 0x4) ? 1 : -1];
typedef char check_zdefinematposspeed_rotation_offset[((unsigned int)&((ZDefineMatPosSpeed *)0)->m_vRotationSpeed == 0x10) ? 1 : -1];
typedef char check_zdefinematposspeed_multiplier_offset[((unsigned int)&((ZDefineMatPosSpeed *)0)->m_vRotationSpeedMultiplier == 0x1c) ? 1 : -1];
typedef char check_zdefinematposspeed_position_offset[((unsigned int)&((ZDefineMatPosSpeed *)0)->m_p0 == 0x28) ? 1 : -1];
typedef char check_zdefinematposspeed_matrix_offset[((unsigned int)&((ZDefineMatPosSpeed *)0)->m_m0 == 0x34) ? 1 : -1];
#endif

struct ZGeomParticleLayoutChecks;

class ZGeomParticle : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct ZGeomParticleLayoutChecks;
public:
    ZGeomParticle();
    virtual ~ZGeomParticle();
    bool PostLoad(ISerializerStream &stream);
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void End();
private:
    ZParamParticle ParamParticle;
    int32 m_lStatus;
    V3 m_vStartSpeed;
    V3 m_vStartPos;
    M33 m_mStartMat;
    V1 m_fTime;
    bool m_bColi;
    bool m_bMatrixAllign;
    unsigned char unknown_0a2[2];
    V3 m_vRotationSpeed;
    V3 m_vRotationSpeedMultiplier;
    V3 m_vSpeed;
    V3 m_vGravity;
    float m_fDrag;
    float m_fFriction;
    float m_fElasticity;
    TIMETYPE m_fStartTime;
    int32 m_lRecursion;
    REF m_rRemColiRef;
    V3 m_vColiNormal;
    bool m_bDisabled;
    bool m_bDeleteEmptyParent;
    bool m_bDeactivate;
    unsigned char unknown_0fb[1];
    unsigned int m_rImpactSound;
    ZMSG m_msgActivate;
    unsigned char unknown_102[2];
    unsigned int m_rMaterial;
    V3 m_vOriginalSpeed;
    V3 m_vOriginalGravity;
    bool m_bRandomDirection;
    unsigned char unknown_121[3];
};

#if defined(OPENBLOOD_TARGET_PS2)
struct ZGeomParticleLayoutChecks {
    typedef char check_ParamParticle[((unsigned int)&((ZGeomParticle *)0)->ParamParticle == 0x30) ? 1 : -1];
    typedef char check_m_lStatus[((unsigned int)&((ZGeomParticle *)0)->m_lStatus == 0x5c) ? 1 : -1];
    typedef char check_m_vStartSpeed[((unsigned int)&((ZGeomParticle *)0)->m_vStartSpeed == 0x60) ? 1 : -1];
    typedef char check_m_fTime[((unsigned int)&((ZGeomParticle *)0)->m_fTime == 0x9c) ? 1 : -1];
    typedef char check_m_bColi[((unsigned int)&((ZGeomParticle *)0)->m_bColi == 0xa0) ? 1 : -1];
    typedef char check_m_bMatrixAllign[((unsigned int)&((ZGeomParticle *)0)->m_bMatrixAllign == 0xa1) ? 1 : -1];
    typedef char check_m_bDeactivate[((unsigned int)&((ZGeomParticle *)0)->m_bDeactivate == 0xfa) ? 1 : -1];
    typedef char check_m_vStartPos[((unsigned int)&((ZGeomParticle *)0)->m_vStartPos == 0x6c) ? 1 : -1];
    typedef char check_m_mStartMat[((unsigned int)&((ZGeomParticle *)0)->m_mStartMat == 0x78) ? 1 : -1];
    typedef char check_m_vSpeed[((unsigned int)&((ZGeomParticle *)0)->m_vSpeed == 0xbc) ? 1 : -1];
    typedef char check_m_vGravity[((unsigned int)&((ZGeomParticle *)0)->m_vGravity == 0xc8) ? 1 : -1];
    typedef char check_m_fDrag[((unsigned int)&((ZGeomParticle *)0)->m_fDrag == 0xd4) ? 1 : -1];
    typedef char check_m_fStartTime[((unsigned int)&((ZGeomParticle *)0)->m_fStartTime == 0xe0) ? 1 : -1];
    typedef char check_m_bDisabled[((unsigned int)&((ZGeomParticle *)0)->m_bDisabled == 0xf8) ? 1 : -1];
    typedef char check_m_msgActivate[((unsigned int)&((ZGeomParticle *)0)->m_msgActivate == 0x100) ? 1 : -1];
    typedef char check_m_vOriginalSpeed[((unsigned int)&((ZGeomParticle *)0)->m_vOriginalSpeed == 0x108) ? 1 : -1];
    typedef char check_m_vOriginalGravity[((unsigned int)&((ZGeomParticle *)0)->m_vOriginalGravity == 0x114) ? 1 : -1];
    typedef char check_m_vRotationSpeed[((unsigned int)&((ZGeomParticle *)0)->m_vRotationSpeed == 0xa4) ? 1 : -1];
    typedef char check_m_vRotationSpeedMultiplier[((unsigned int)&((ZGeomParticle *)0)->m_vRotationSpeedMultiplier == 0xb0) ? 1 : -1];
    typedef char check_m_fFriction[((unsigned int)&((ZGeomParticle *)0)->m_fFriction == 0xd8) ? 1 : -1];
    typedef char check_m_rRemColiRef[((unsigned int)&((ZGeomParticle *)0)->m_rRemColiRef == 0xe8) ? 1 : -1];
    typedef char check_m_bDeleteEmptyParent[((unsigned int)&((ZGeomParticle *)0)->m_bDeleteEmptyParent == 0xf9) ? 1 : -1];
    typedef char check_m_rImpactSound[((unsigned int)&((ZGeomParticle *)0)->m_rImpactSound == 0xfc) ? 1 : -1];
    typedef char check_m_rMaterial[((unsigned int)&((ZGeomParticle *)0)->m_rMaterial == 0x104) ? 1 : -1];
    typedef char check_m_bRandomDirection[((unsigned int)&((ZGeomParticle *)0)->m_bRandomDirection == 0x120) ? 1 : -1];
};
typedef char check_zgeomparticle_size[(sizeof(ZGeomParticle) == 0x124) ? 1 : -1];
#endif

class ZGEOM;

class ZRequireMatPosSpeed : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZRequireMatPosSpeed();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    int32 Command(ZMSG Msg, void *pData);
private:
    V3 m_vRandomDirection; // 0x30
    V3 m_vRandomPosition; // 0x3c
    V3 m_vRotationSpeed; // 0x48
    V3 m_vRotationSpeedMultiplier; // 0x54
    V3 m_vSpeed; // 0x60
};

typedef char check_zrequirematposspeed_size[(sizeof(void *) != 4 || (sizeof(ZRequireMatPosSpeed) == 0x6c)) ? 1 : -1];

#endif
