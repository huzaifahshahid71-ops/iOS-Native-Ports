#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLEEMITTER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLEEMITTER_H

#include "openblood/engine_types.h"
class ZEventBase;
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zmath.h"

inline void fast_sincos(float fAngle, float &fSin, float &fCos) {
    fSin = fast_sin(fAngle);
    fCos = fast_cos(fAngle);
}

namespace RTP { struct ZPropertyInfo; }

struct ZParticleEmitterAnimationHeader {
    int32 iFrameStart;
    int32 iFrameEnd;

    uint8 *Data() { return reinterpret_cast<uint8 *>(this + 1); }
};

typedef char check_zparticleemitteranimationheader_size[sizeof(ZParticleEmitterAnimationHeader) == 8 ? 1 : -1];

class ZParticleEmitter : public ZSTDOBJ {
public:
    ZParticleEmitter(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZParticleEmitter();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;

    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    void FinishInit();
    void UpdateAnimatedParameters();
    bool UpdateAnimatedParameterFloat(int32 iOffset, int iFrame, float *pfDest);
    bool UpdateAnimatedParameterVector(int32 iOffset, int iFrame, float *pfDest);

    void GetbGlobal(bool &b);
    void GetszParticleTemplateName(ZRTString &particle_template_name);
    void SetszParticleTemplateName(const ZRTString &particle_template_name);
    void GetbHide(bool &b);
    void GetbLighting(bool &b);
    void GetbAutoStart(bool &b);
    void GetbDeactivate(bool &b);
    void SetbGlobal(const bool &b);
    void SetbHide(const bool &b);
    void SetbLighting(const bool &b);
    void SetbAutoStart(const bool &b);
    void SetbDeactivate(const bool &b);
    bool GetActive() const { return m_bActive; }

    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

    float m_fLoopActivate;              // 0x10
    V3 m_vRandomPosition;               // 0x14
    short m_lNumParticlesPerEmit;       // 0x20
    V3 m_vRandomRotation;               // 0x24
    float m_fInterval;                  // 0x30
    float m_fDeactivate;                // 0x34
    float m_fInnerConeAngle;            // 0x38
    float m_fOuterConeAngle;            // 0x3c
    V3 m_vSpeed;                        // 0x40
    float m_fSpeedVariation;            // 0x4c
    float m_fSpeedInherit;              // 0x50
    float m_fStartDelay;                // 0x54
    REF m_rParticleTemplate;            // 0x58
    uint32 m_iAnimOffsetEPS;            // 0x5c
    uint32 m_iAnimOffsetSpeed;          // 0x60
    bool m_bLoop;                       // 0x64
    float m_fLoopInterval;              // 0x68
    int m_iLoopCount;                   // 0x6c
    bool m_bExpandBounds;               // 0x70
    bool m_bSquareSpread;               // 0x71
    unsigned short m_msgActivate;       // 0x72
    bool m_bGlobal : 1;                 // 0x74
    bool m_bHide : 1;
    bool m_bLighting : 1;
    bool m_bAutoStart : 1;
    bool m_bDeactivate : 1;
    bool m_bActive : 1;
    bool m_bStarted : 1;
    TIMETYPE m_ttActivationTime;        // 0x78
    TIMETYPE m_ttLastEmitterTime;       // 0x7c
    V3 m_vExplosionSplash;              // 0x80
    REF m_rParticleController;          // 0x8c
    uint32 m_lParticleControllerIndex;  // 0x90
    V3 m_vOldParticlePos;               // 0x94
    float m_fTotalLifeTime;             // 0xa0

    static ZMessageResolver s_msgDeactivate;
    static ZMessageResolver s_msgExplosionSplash;
};

typedef char check_zparticleemitter_size[(sizeof(void *) != 4 || (sizeof(ZParticleEmitter) == 0xa4)) ? 1 : -1];

class ZActivateOnSpaceDebug : public CBaseEvent<ZGEOM> {
public:
    virtual ~ZActivateOnSpaceDebug();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
};

typedef char check_zactivateonspacedebug_size[(sizeof(void *) != 4 || (sizeof(ZActivateOnSpaceDebug) == 0x30)) ? 1 : -1];

#endif
