#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zgeomparticle.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"

inline void ClearParticleVector(float *vector) {
    vector[0] = 0;
    vector[1] = 0;
    vector[2] = 0;
}

#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/drawing/zprimcontrolbase.h"

ZROUTCLASSINFO ZGEOM_RequireMatPosSpeed_ClassInfo("ZGEOM_RequireMatPosSpeed", sizeof(ZRequireMatPosSpeed), 0, "RequireMatPosSpeed", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZRequireMatPosSpeed> ZRequireMatPosSpeed_Producer("ZGEOM_RequireMatPosSpeed",
    ZGEOM_RequireMatPosSpeed_ClassInfo);
ZFactoryProducer<ZRequireMatPosSpeed> ZRequireMatPosSpeed_Producer2("RequireMatPosSpeed",
    ZGEOM_RequireMatPosSpeed_ClassInfo);
ZROUTCLASSINFO ZGEOM_GeomParticle_ClassInfo("ZGEOM_GeomParticle", sizeof(ZGeomParticle), 0, "GeomParticle", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZGeomParticle> ZGeomParticle_Producer("ZGEOM_GeomParticle",
    ZGEOM_GeomParticle_ClassInfo);
ZFactoryProducer<ZGeomParticle> ZGeomParticle_Producer2("GeomParticle",
    ZGEOM_GeomParticle_ClassInfo);

// 0x001e7b9c: ZRequireMatPosSpeed::PostLoad (100 bytes)
bool ZRequireMatPosSpeed::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    const float degreesToRadians = 0.01745329f;
    vscalar(m_vRotationSpeed, degreesToRadians);
    vscalar(m_vRandomDirection, degreesToRadians);
    return loaded;
}

// 0x001e7c00: ZRequireMatPosSpeed::Command (332 bytes)
int32 ZRequireMatPosSpeed::Command(ZMSG Msg, void *pData) {
    ZDefineMatPosSpeed *definition = static_cast<ZDefineMatPosSpeed *>(pData);
    const ZMSG requireMatPosSpeed = 0x4004;
    if (Msg == requireMatPosSpeed) {
        definition->m_bValid = true;
        m_pBaseGeom->GetMatPos(definition->m_m0, definition->m_p0);
        V3 randomDirection;
        V3 randomPosition;
        vrand(randomDirection);
        vmul(randomDirection, m_vRandomDirection);
        mrot(definition->m_m0, randomDirection);
        vrand(randomPosition);
        vmul(randomPosition, m_vRandomPosition);
        vmmul(randomPosition, definition->m_m0);
        vadd(definition->m_p0, definition->m_p0, randomPosition);
        vcopy(definition->m_vSpeed, m_vSpeed);
        vcopy(definition->m_vRotationSpeed, m_vRotationSpeed);
        vcopy(definition->m_vRotationSpeedMultiplier, m_vRotationSpeedMultiplier);
    }
    return 0;
}

// 0x001e7d4c: ZGeomParticle::ZGeomParticle (96 bytes)
ZGeomParticle::ZGeomParticle() : m_fStartTime(0) {
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
}

// 0x001e7dac: ZGeomParticle::PostLoad (272 bytes)
bool ZGeomParticle::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    m_bRandomDirection = false;
    m_rImpactSound = 0;
    m_rMaterial = 0;
    m_bDeleteEmptyParent = false;
    if (m_fFriction > 1.0f) {
        m_fFriction = 1.0f;
    }
    vcopy(m_vSpeed, m_vOriginalSpeed);
    V3 randomDirection;
    if (m_bRandomDirection) {
        vrand(randomDirection);
        vscalar(randomDirection, 3.1415927410125732f);
        vrot(m_vSpeed, randomDirection);
    }
    m_pBaseGeom->GetMatPos(m_mStartMat, m_vStartPos);
    ClearParticleVector(m_vRotationSpeed);
    ClearParticleVector(m_vRotationSpeedMultiplier);
    m_fStartTime = g_pSysInterface->FrameTime;
    m_bDisabled = false;
    m_rRemColiRef = 0;
    return loaded;
}

// 0x001e7ebc: ZGeomParticle::Init2 (420 bytes)
void ZGeomParticle::Init2() {
    const ZMSG requireMatPosSpeed = 0x4004;
    ZDefineMatPosSpeed DefineMatPosSpeed;
    DefineMatPosSpeed.m_bValid = false;
    vcopy(m_vSpeed, m_vOriginalSpeed);
    vcopy(m_vGravity, m_vOriginalGravity);
    m_pBaseGeom->SendCommand(requireMatPosSpeed, &DefineMatPosSpeed, 0);
    V3 p0;
    M33 m0;
    m_pBaseGeom->GetRootTM(m0, p0);
    if (DefineMatPosSpeed.m_bValid) {
        vcopy(m_vSpeed, DefineMatPosSpeed.m_vSpeed);
        vcopy(m_vRotationSpeed, DefineMatPosSpeed.m_vRotationSpeed);
        vcopy(m_vRotationSpeedMultiplier, DefineMatPosSpeed.m_vRotationSpeedMultiplier);
        vcopy(p0, DefineMatPosSpeed.m_p0);
        mcpy(m0, DefineMatPosSpeed.m_m0);
        m_pBaseGeom->Parent()->GetRootMatPos(m0, p0);
        m_pBaseGeom->SetRootTM(m0, p0);
    }
    vmmul(m_vSpeed, m0);
    ParamParticle.Init(p0, m_vSpeed, m_vGravity, m_fDrag, m_fStartTime);
}

// 0x001e8060: ZGeomParticle::Command (316 bytes)
int32 ZGeomParticle::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivate) {
        vcopy(m_vSpeed, m_vOriginalSpeed);
        m_bDisabled = false;
        vcopy(m_vGravity, m_vOriginalGravity);
        m_fStartTime = g_pSysInterface->FrameTime;
        V3 position;
        vset(position, 0.0f, 0.0f, 0.0f);
        if (!pData) {
            m_pBaseGeom->SetMatPos(m_mStartMat, m_vStartPos);
        }
        m_pBaseGeom->GetRootPoint(position);
        V3 velocity;
        vcopy(velocity, m_vSpeed);
        m_pBaseGeom->GetRootVect(velocity);
        ParamParticle.Init(position, velocity, m_vGravity, m_fDrag, m_fStartTime);
    }
    return 0;
}

// 0x001e819c: ZGeomParticle::FrameUpdate (2864 bytes)
void ZGeomParticle::FrameUpdate() {
    float fFrameTime = g_pSysInterface->FrameTime;
    if (m_fStartTime == fFrameTime)
        return;
    if (m_fTime != 0.0f && m_fStartTime + m_fTime < fFrameTime) {
        if (m_bDeleteEmptyParent && GetBaseGeom()->Parent()->m_NrAttachGeom == 1) {
            GetBaseGeom()->Parent()->Delete();
        } else if (m_bDeactivate) {
            GetBaseGeom()->MakeInactive();
        } else {
            GetBaseGeom()->Delete();
        }
        return;
    }
    if (m_bDisabled)
        return;
    V3 p0;
    V3 p1;
    M33 m0;
    GetBaseGeom()->GetRootTM(m0, p0);
    TIMETYPE t0 = g_pSysInterface->PreFrameTime;
    if (!vIsZero(m_vRotationSpeed)) {
        vmul(m_vRotationSpeed, m_vRotationSpeedMultiplier);
        mrot(m0, m_vRotationSpeed);
    }
    if (!m_bColi) {
        if (!m_bMatrixAllign) {
            ParamParticle.GetPos(p1, fFrameTime);
        } else {
            V3 s0;
            ParamParticle.GetPosVel(p1, s0, fFrameTime);
            V1 fLength = vnorm(s0) * 0.05f;
            V1 fDeltaTime = fFrameTime - t0;
            if (fLength > 1.0f)
                fLength = 1.0f;
            vneg(s0);
            vpul(s0, m0, s0, fLength);
            createmat(m0, s0, m0 + 3);
        }
    } else {
        REF rImpactSound = m_rImpactSound;
        uint32 rMaterial = m_rMaterial;
        int32 lRecursion = m_lRecursion;
        uint32 lControl = GetBaseGeom()->Control();
        GetBaseGeom()->m_pBaseGeom->SetControl(0, 1);
        for (;;) {
            if (!m_bMatrixAllign) {
                ParamParticle.GetPos(p1, fFrameTime);
            } else {
                V3 s0;
                ParamParticle.GetPosVel(p1, s0, fFrameTime);
                V1 fLength = vnorm(s0) * 0.05f;
                V1 fDeltaTime = fFrameTime - t0;
                if (fLength > 1.0f)
                    fLength = 1.0f;
                vneg(s0);
                vpul(s0, m0, s0, fLength);
                createmat(m0, s0, m0 + 3);
            }
            COLI Coli;
            Coli.m_bBothSides = false;
            V3 n0;
            V3 n1;
            bool bCutOff = false;
            ZBaseGeom *pBaseGeom;
            V1 fImpactForce;
            if (m_rRemColiRef && (pBaseGeom = ZBaseGeom::RefToPtr(m_rRemColiRef))) {
                V3 v0;
                vcopy(n0, m_vColiNormal);
                vsub(v0, p1, p0);
                if (ZDot(v0, n0) < 0.0f) {
                    vscalar(n1, n0, ZDot(n0, v0));
                    vsub(v0, n1);
                    if (vlen2(v0) < 0.001f) {
                        m_bDisabled = true;
                        vcopy(p1, p0);
                        break;
                    }
                    vaddscalar(v0, n0, 0.001f);
                    vadd(p1, p0, v0);
                    bCutOff = true;
                } else {
                    m_rRemColiRef = 0;
                }
            }
            vcopy(Coli.lp, p0);
            vsub(Coli.ln, p1, p0);
            if (!g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_All, GEOMCLASS_StdObjMask, true, false)) {
                if (bCutOff)
                    ParamParticle.Init(p1, m_vSpeed, m_vGravity, m_fDrag, fFrameTime);
                break;
            }
            pBaseGeom = ZBaseGeom::RefToPtr(Coli.ColiRef);
            m_rRemColiRef = Coli.ColiRef;
            Coli.Normal(n0);
            pBaseGeom->GetRootVect(n0);
            vcopy(m_vColiNormal, n0);
            t0 = (fFrameTime - t0) * Coli.t + t0;
            ParamParticle.GetVel(m_vSpeed, t0);
            vcopy(p0, Coli.cp);
            float fSpeedOnNormal = ZDot(n0, m_vSpeed);
            vaddscalar(p0, n0, 0.001f);
            vscalar(n1, n0, fSpeedOnNormal);
            vsub(m_vSpeed, n1);
            vscalar(m_vSpeed, m_fFriction);
            vscalar(n1, m_fElasticity);
            vneg(n1);
            vadd(m_vSpeed, n1);
            fImpactForce = (vlen(m_vSpeed) - 5.0f) / 20.0f;
            if (fImpactForce < 0.0f)
                fImpactForce = 0.0f;
            if (fImpactForce > 1.0f)
                fImpactForce = 1.0f;
            if (rImpactSound && fImpactForce != 0.0f) {
                REF rSoundObj = pBaseGeom->GetOwnerRoom()->AddSound3d(m0, Coli.cp, rImpactSound, 0, 0, 0);
                ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSoundObj);
                if (pSound) {
                    pSound->SetVolumeAttenuation(fImpactForce * 0.7f, 0);
                    int32 lPitch = static_cast<int32>((g_pSysInterface->FRand(0, 0) - 0.5f) * 40.0f);
                    pSound->SetDeltaPitch(lPitch - pSound->GetPitch());
                    pSound->SetPitch(lPitch);
                }
                rImpactSound = 0;
            } else if (rMaterial && fImpactForce != 0.0f) {
                uint32 lId = ZCollisionBase::s_pCollisionBase->GetPrimFromStripUniqueId(&Coli.m_HitCache);
                g_pRenderDll->m_pPrimControl->GetTextureFromPrim(lId);
                ZGEOM *pHitGeom = ZGEOM::RefToPtr(Coli.ColiRef);
                if (pHitGeom) {
                    if (g_pSysInterface->m_pSoundDll && pHitGeom->Parent()) {
                        REF rSoundObj = pBaseGeom->GetOwnerRoom()->AddSound3d(m0, Coli.cp, 0, 0, 0, 0);
                        ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSoundObj);
                        if (pSound) {
                            pSound->SetVolumeAttenuation(fImpactForce * 0.7f, 0);
                            int32 lPitch = static_cast<int32>((g_pSysInterface->FRand(0, 0) - 0.5f) * 40.0f);
                            pSound->SetDeltaPitch(lPitch - pSound->GetPitch());
                            pSound->SetPitch(lPitch);
                        }
                    }
                    rMaterial = 0;
                }
            }
            vaddscalar(m_vSpeed, n0, 0.001f);
            if (Coli.t > 0.99f || --lRecursion == 0) {
                vcopy(p1, p0);
                ParamParticle.Init(p0, m_vSpeed, m_vGravity, m_fDrag, fFrameTime);
                break;
            }
            ParamParticle.Init(p0, m_vSpeed, m_vGravity, m_fDrag, t0);
        }
        GetBaseGeom()->m_pBaseGeom->SetControl(lControl, ~lControl);
    }
    GetBaseGeom()->SetRootTM(m0, p1);
}

// 0x001e8ccc: ZGeomParticle::End (8 bytes)
void ZGeomParticle::End() {}

// 0x00448bbc: ZRequireMatPosSpeed::~ZRequireMatPosSpeed (36 bytes)
ZRequireMatPosSpeed::~ZRequireMatPosSpeed() {}

// 0x00448be0: ZRequireMatPosSpeed::~ZRequireMatPosSpeed (64 bytes)

// 0x00448c20: ZGeomParticle::~ZGeomParticle (36 bytes)
ZGeomParticle::~ZGeomParticle() {}

// 0x00448c44: ZGeomParticle::~ZGeomParticle (64 bytes)

// 0x00448c84: ZRequireMatPosSpeed::GetProperties (12 bytes)
const ZPropertyInfo &ZRequireMatPosSpeed::GetProperties() const {
    return Info;
}

// 0x00448c90: ZGeomParticle::GetProperties (12 bytes)
const ZPropertyInfo &ZGeomParticle::GetProperties() const {
    return Info;
}

// 0x00448c9c: ZFactoryProducer<ZRequireMatPosSpeed>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZRequireMatPosSpeed>::Create(ZROUTCLASSINFO &);

// 0x00448d00: ZFactoryProducer<ZGeomParticle>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZGeomParticle>::Create(ZROUTCLASSINFO &);

