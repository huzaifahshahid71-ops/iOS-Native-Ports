#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/zmessage.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/shared/v3copy.h"
#include "engine/animation/streampacker.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zitem.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zscriptc_messages.h"

int g_lShowParticleEmitters;
ZMessageResolver ZParticleEmitter::s_msgDeactivate("Deactivate");
TypeID ZParticleEmitter::m_Id = 0;
TypeID ZParticleEmitter::m_Mask = 0;
ZFactoryProducer<ZParticleEmitter> ZParticleEmitter_Producer(0x2000ff,
    ZGEOMCLASSINFO("ZParticleEmitter", sizeof(ZParticleEmitter), 0, 0x2000ff, 0, "ZSTDOBJ",
        ZGeomValidator<ZParticleEmitter>::SetTypeIDAndMask, &ZParticleEmitter::m_Id, &ZParticleEmitter::m_Mask));
ZGEOMCLASSINFO &ZParticleEmitter::m_OldClassInfo = ZParticleEmitter_Producer.m_Data;
ZMessageResolver ZParticleEmitter::s_msgExplosionSplash("ExplosionSplash");
ZROUTCLASSINFO ZGEOM_ActivateOnSpaceDebug_ClassInfo("ZGEOM_ActivateOnSpaceDebug", sizeof(ZActivateOnSpaceDebug), 0, "ActivateOnSpaceDebug", "ZGEOM", 0,
    ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZActivateOnSpaceDebug> ZActivateOnSpaceDebug_Producer("ZGEOM_ActivateOnSpaceDebug", ZGEOM_ActivateOnSpaceDebug_ClassInfo);
ZFactoryProducer<ZActivateOnSpaceDebug> ZActivateOnSpaceDebug_Producer2("ActivateOnSpaceDebug", ZGEOM_ActivateOnSpaceDebug_ClassInfo);

// 0x0018b0d0: ZParticleEmitter::ZParticleEmitter (164 bytes)
ZParticleEmitter::ZParticleEmitter(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom), m_ttActivationTime(0), m_ttLastEmitterTime(0) {
    m_rParticleTemplate = 0;
    m_ttActivationTime = 0;
    FillV3(m_vOldParticlePos, 0.0f);
    FillV3(m_vExplosionSplash, 0.0f);
    pBaseGeom->SetControl(0, BASEGEOM_ColiBits);
    m_bActive = false;
    m_bStarted = false;
}

// 0x0018b174: ZParticleEmitter::~ZParticleEmitter (36 bytes)
ZParticleEmitter::~ZParticleEmitter() {}

// 0x0018b198: ZParticleEmitter::~ZParticleEmitter (52 bytes)

// 0x0018b1cc: ZParticleEmitter::CopyData (516 bytes)
void ZParticleEmitter::CopyData(const ZGEOM *pZSourceGeom) {
    ZGEOM::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZParticleEmitter *source = static_cast<const ZParticleEmitter *>(pZSourceGeom);
        m_bGlobal = source->m_bGlobal;
        m_bHide = source->m_bHide;
        m_fInterval = source->m_fInterval;
        m_fDeactivate = source->m_fDeactivate;
        m_lNumParticlesPerEmit = source->m_lNumParticlesPerEmit;
        CopyV3(m_vRandomPosition, source->m_vRandomPosition);
        CopyV3(m_vRandomRotation, source->m_vRandomRotation);
        m_fInnerConeAngle = source->m_fInnerConeAngle;
        m_fOuterConeAngle = source->m_fOuterConeAngle;
        CopyV3(m_vSpeed, source->m_vSpeed);
        m_fSpeedVariation = source->m_fSpeedVariation;
        m_fSpeedInherit = source->m_fSpeedInherit;
        m_bLighting = source->m_bLighting;
        m_msgActivate = source->m_msgActivate;
        m_bAutoStart = source->m_bAutoStart;
        m_bDeactivate = source->m_bDeactivate;
        m_fStartDelay = source->m_fStartDelay;
        m_rParticleTemplate = source->m_rParticleTemplate;
        m_rParticleController = source->m_rParticleController;
        m_lParticleControllerIndex = source->m_lParticleControllerIndex;
        m_ttActivationTime = source->m_ttActivationTime;
        CopyV3(m_vOldParticlePos, source->m_vOldParticlePos);
        m_bExpandBounds = source->m_bExpandBounds;
        m_fTotalLifeTime = source->m_fTotalLifeTime;
        m_iAnimOffsetEPS = source->m_iAnimOffsetEPS;
        m_iAnimOffsetSpeed = source->m_iAnimOffsetSpeed;
        FinishInit();
    }
}

// 0x0018b3d0: ZParticleEmitter::GetszParticleTemplateName (12 bytes)
void ZParticleEmitter::GetszParticleTemplateName(ZRTString &particle_template_name) {
    ZDebugBreak();
}

// 0x0018b3dc: ZParticleEmitter::SetszParticleTemplateName (108 bytes)
void ZParticleEmitter::SetszParticleTemplateName(const ZRTString &particle_template_name) {
    char szDebugText[128];
    if (particle_template_name) {
        if (particle_template_name.GetStringData()[0] && !RefToPtr(m_rParticleTemplate))
            m_rParticleTemplate = ZParticleTemplate::FindTemplate(particle_template_name);
    }
}

// 0x0018b448: ZParticleEmitter::ClassInit (156 bytes)
void ZParticleEmitter::ClassInit() {
    CameraMessages(true);
    if (m_fInterval == m_fDeactivate)
        m_fInterval += 0.1f;
    const float radiansPerDegree = 0.01745329052209854f;
    m_fInnerConeAngle *= radiansPerDegree;
    m_fOuterConeAngle *= radiansPerDegree;
    m_vRandomRotation[0] *= radiansPerDegree;
    m_vRandomRotation[1] *= radiansPerDegree;
    m_vRandomRotation[2] *= radiansPerDegree;
}

// 0x0018b4e4: ZParticleEmitter::ClassInit2 (164 bytes)
void ZParticleEmitter::ClassInit2() {
    char szDebugText[128];
    ZGEOM *geom = RefToPtr(m_rParticleTemplate);
    if (geom && IsGeomType<ZParticleTemplate>(geom)) {
        ZParticleTemplate *particleTemplate = static_cast<ZParticleTemplate *>(geom);
        particleTemplate->GetController(&m_rParticleController, &m_lParticleControllerIndex);
        m_fTotalLifeTime = 0.0f;
        do {
            m_fTotalLifeTime += particleTemplate->GetMaxAge();
            particleTemplate = static_cast<ZParticleTemplate *>(RefToPtr(particleTemplate->GetNextTemplate()));
        } while (particleTemplate);
        FinishInit();
    }
}

// 0x0018b588: ZParticleEmitter::UpdateAnimatedParameterFloat (220 bytes)
bool ZParticleEmitter::UpdateAnimatedParameterFloat(int32 iOffset, int iFrame, float *pfDest) {
    bool bHasValidAnim = false;
    int16 idToPosition[1] = { 0 };
    if (iOffset == -1)
        return false;
    ZParticleEmitterAnimationHeader *animation = reinterpret_cast<ZParticleEmitterAnimationHeader *>(g_pEngineData->GetStaticBuffer() + iOffset);
    if (iFrame >= animation->iFrameEnd) {
        iFrame = animation->iFrameEnd - 1;
        StreamPacker::DePackVector(animation->Data(), animation->iFrameEnd - animation->iFrameStart,
            float(iFrame - animation->iFrameStart), idToPosition, pfDest, 0xffff);
        bHasValidAnim = true;
    } else if (iFrame >= animation->iFrameStart) {
        StreamPacker::DePackVector(animation->Data(), animation->iFrameEnd - animation->iFrameStart,
            float(iFrame - animation->iFrameStart), idToPosition, pfDest, 0xffff);
        bHasValidAnim = true;
    }
    return bHasValidAnim;
}

// 0x0018b664: ZParticleEmitter::UpdateAnimatedParameterVector (248 bytes)
bool ZParticleEmitter::UpdateAnimatedParameterVector(int32 iOffset, int iFrame, float *pfDest) {
    bool bHasValidAnim = false;
    int16 idToPosition[3] = { 0, 1, 2 };
    if (iOffset == -1)
        return false;
    ZParticleEmitterAnimationHeader *animation = reinterpret_cast<ZParticleEmitterAnimationHeader *>(g_pEngineData->GetStaticBuffer() + iOffset);
    if (iFrame >= animation->iFrameEnd) {
        iFrame = animation->iFrameEnd - 1;
        StreamPacker::DePackVector(animation->Data(), animation->iFrameEnd - animation->iFrameStart,
            float(iFrame - animation->iFrameStart), idToPosition, pfDest, 0xffff);
        bHasValidAnim = true;
    } else if (iFrame >= animation->iFrameStart) {
        StreamPacker::DePackVector(animation->Data(), animation->iFrameEnd - animation->iFrameStart,
            float(iFrame - animation->iFrameStart), idToPosition, pfDest, 0xffff);
        bHasValidAnim = true;
    }
    return bHasValidAnim;
}

// 0x0018b75c: ZParticleEmitter::UpdateAnimatedParameters (292 bytes)
void ZParticleEmitter::UpdateAnimatedParameters() {
    V3 pUnpackedVector3;
    if (m_iAnimOffsetEPS == -1 && m_iAnimOffsetSpeed == -1)
        return;
    float fElapsedTime = g_pSysInterface->FrameTime - m_ttActivationTime;
    if (fElapsedTime < 0.0f)
        return;
    int iFrame = int(fElapsedTime * 25.0f);
    float pUnpackedFloat;
    if (UpdateAnimatedParameterFloat(m_iAnimOffsetEPS, iFrame, &pUnpackedFloat)) {
        if (pUnpackedFloat < 0.01f)
            m_fInterval = -1.0f;
        else
            m_fInterval = 1.0f / pUnpackedFloat;
    }
    if (UpdateAnimatedParameterVector(m_iAnimOffsetSpeed, iFrame, pUnpackedVector3))
        CopyV3(m_vSpeed, pUnpackedVector3);
}

// 0x0018b880: ZParticleEmitter::ClassFrameUpdate (2552 bytes)
void ZParticleEmitter::ClassFrameUpdate() {
    if (m_bLoop && g_pSysInterface->FrameTime > m_fLoopActivate + m_fLoopInterval) {
        if (m_iLoopCount > 0) {
            m_iLoopCount--;
            SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        }
    }
    if (g_pSysInterface->FrameTime < m_ttActivationTime)
        return;
    if ((m_fDeactivate != 0.0f && m_ttActivationTime + m_fDeactivate < g_pSysInterface->FrameTime) || (m_bLoop && m_iLoopCount == 0)) {
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        m_bActive = false;
        if (!m_bDeactivate)
            Delete();
        return;
    }
    UpdateAnimatedParameters();
    bool bOwnerDraw = (m_pBaseGeom->m_lControl & BASEGEOM_OwnerDraw) != 0;
    TIMETYPE ttCurrentTime = g_pSysInterface->FrameTime;
    if (ttCurrentTime - m_ttLastEmitterTime > m_fTotalLifeTime)
        m_ttLastEmitterTime = ttCurrentTime - m_fTotalLifeTime;
    if (m_ttLastEmitterTime - ttCurrentTime > m_fInterval)
        m_ttLastEmitterTime = ttCurrentTime + m_fInterval;
    float dt = ttCurrentTime - m_ttLastEmitterTime;
    float fTimeElapsed = ttCurrentTime - m_ttActivationTime;
    int iTimeSteps;
    if (!m_bStarted) {
        iTimeSteps = 1;
        m_bStarted = true;
        if (dt < 1.0f / 8192.0f)
            dt = 1.0f / 60.0f;
    } else {
        iTimeSteps = int(dt / m_fInterval);
    }
    if (iTimeSteps <= 0)
        return;
    M33 mRoot;
    V3 vRoot;
    if (bOwnerDraw && IsGeomType<ZItem>(Parent()))
        static_cast<ZItem *>(Parent())->GetMainItemRootTM(mRoot, vRoot);
    else
        GetRootTM(mRoot, vRoot);
    if (vIsZero(m_vOldParticlePos))
        CopyV3(m_vOldParticlePos, vRoot);
    V3 sRoot;
    vsub(sRoot, vRoot, m_vOldParticlePos);
    vscalar(sRoot, m_fSpeedInherit / dt);
    if (vlen2(m_vExplosionSplash) != 0.0f) {
        V3 vNormal;
        vreset(vNormal);
        if (ZAbs(m_vRandomPosition[0]) < 1.0f / 8192.0f)
            CopyV3(vNormal, &mRoot[6]);
        else if (ZAbs(m_vRandomPosition[1]) < 1.0f / 8192.0f)
            CopyV3(vNormal, &mRoot[3]);
        else if (ZAbs(m_vRandomPosition[2]) < 1.0f / 8192.0f)
            CopyV3(vNormal, &mRoot[0]);
        if (ZDot(vNormal, m_vExplosionSplash) > 0.0f)
            vneg(vNormal);
        vaddscalar(sRoot, vNormal, vlen(m_vExplosionSplash));
    }
    ZParticleController *pParticleController = static_cast<ZParticleController *>(RefToPtr(m_rParticleController));
    float fTimePos = 0.0f;
    float fTimeDelta = 1.0f / float(iTimeSteps);
    for (int iTimeStep = 0; iTimeStep < iTimeSteps; iTimeStep++) {
        V3 p;
        vpul(p, m_vOldParticlePos, vRoot, fTimePos);
        for (int32 lParticle = 0; lParticle < m_lNumParticlesPerEmit; lParticle++) {
            M33 m0;
            mcpy(m0, mRoot);
            V3 r;
            r[0] = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
            r[1] = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
            r[2] = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
            vmul(r, m_vRandomRotation);
            mrot(m0, r);
            V3 v;
            if (m_bSquareSpread) {
                v[0] = g_pSysInterface->FRand1(0, 0);
                v[1] = g_pSysInterface->FRand1(0, 0);
                v[2] = g_pSysInterface->FRand1(0, 0);
            } else {
                vrand(v);
            }
            vmul(v, m_vRandomPosition);
            vmmul(v, m0);
            vadd(v, p);
            V3 s;
            zmath::vset(s, 0.0f, 0.0f, vlen(m_vSpeed) * (1.0f - g_pSysInterface->FRand(0, 0) * m_fSpeedVariation));
            M33 m;
            V3 d;
            vmmul(d, m_vSpeed, m0);
            createmat(m, d, 0);
            float fAngle1 = m_fInnerConeAngle;
            float fAngle2 = m_fOuterConeAngle - fAngle1;
            M33 mRot;
            V3 vRot;
            float a0 = 2.0f * g_pSysInterface->FRand(0, 0) * 3.1415927f;
            float a1 = fAngle2 * g_pSysInterface->FRand(0, 0) + fAngle1;
            float fSin0;
            float fCos0;
            float fSin1;
            float fCos1;
            fast_sincos(a0, fSin0, fCos0);
            fast_sincos(a1, fSin1, fCos1);
            zmath::vset(vRot, fSin1 * fCos0, fSin1 * fSin0, fCos1);
            createmat(mRot, vRot, 0);
            vmmul(s, mRot);
            vmmul(s, m);
            vadd(s, sRoot);
            TIMETYPE ttStartTime = m_ttLastEmitterTime + fTimePos * dt;
            if (g_pSysInterface->FrameTime < ttStartTime)
                ttStartTime = g_pSysInterface->FrameTime;
            if (pParticleController)
                pParticleController->CreateParticle(m_lParticleControllerIndex, v, s, ttStartTime);
        }
        fTimePos += fTimeDelta;
    }
    m_ttLastEmitterTime += iTimeSteps * m_fInterval;
    vreset(m_vExplosionSplash);
    CopyV3(m_vOldParticlePos, vRoot);
}

// 0x0018c278: ZParticleEmitter::ClassCommand (540 bytes)
int32 ZParticleEmitter::ClassCommand(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_CamEnterCamera:
        if (!m_bGlobal && m_bActive)
            EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        return 0;
    case ZMSG_CamLeaveCamera:
        if (!m_bGlobal && m_bActive) {
            FillV3(m_vOldParticlePos, 0.0f);
            DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        }
        return 0;
    }
    if (m_msgActivate == Msg) {
        FillV3(m_vOldParticlePos, 0.0f);
        FillV3(m_vExplosionSplash, 0.0f);
        m_ttActivationTime = g_pSysInterface->FrameTime + m_fStartDelay;
        m_ttLastEmitterTime = m_ttActivationTime;
        m_fLoopActivate = g_pSysInterface->FrameTime;
        m_bStarted = false;
        if (m_bGlobal || (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList))
            EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        m_bActive = true;
    } else if (Msg == s_msgDeactivate) {
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        m_bActive = false;
    } else if (Msg == s_msgExplosionSplash) {
        CopyV3(m_vExplosionSplash, static_cast<const SSplashDamageInfo *>(pData)->vDir);
    }
    return 0;
}

// 0x0018c494: ZParticleEmitter::FinishInit (608 bytes)
void ZParticleEmitter::FinishInit() {
    if (m_bHide)
        Hide(true);
    if (m_bAutoStart) {
        m_ttActivationTime = g_pSysInterface->FrameTime + m_fStartDelay;
        m_ttLastEmitterTime = m_ttActivationTime;
        m_fLoopActivate = g_pSysInterface->FrameTime;
        m_bStarted = false;
        if (m_bGlobal)
            EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        m_bActive = true;
    }
    vreset(m_vOldParticlePos);
    if (m_bExpandBounds) {
        M33 m0;
        V3 p0;
        V3 s0;
        V3 c0;
        M33 m1;
        V3 p1;
        ZGROUP *pGroup = Parent();
        pGroup->GetRootTM(m0, p0);
        pGroup->GetCen(c0);
        pGroup->GetSize(s0);
        vmmul(c0, m0);
        vadd(c0, p0);
        SetRadius(vlen(s0) + 1.0f);
        SetSize(s0);
        GetRootTM(m1, p1);
        vsub(c0, p1);
        vmtmul(c0, m1);
        SetCen(c0);
    }
}

// 0x0018c6f4: ZActivateOnSpaceDebug::FrameUpdate (8 bytes)
void ZActivateOnSpaceDebug::FrameUpdate() {}

// 0x0018c6fc: __static_initialization_and_destruction_0 (1092 bytes)

// 0x0018cb40: global constructors keyed to g_lShowParticleEmitters (28 bytes)

// 0x0018cb5c: global destructors keyed to g_lShowParticleEmitters (28 bytes)

// 0x00441344: ZActivateOnSpaceDebug::~ZActivateOnSpaceDebug (36 bytes)
ZActivateOnSpaceDebug::~ZActivateOnSpaceDebug() {}

// 0x00441368: ZActivateOnSpaceDebug::~ZActivateOnSpaceDebug (64 bytes)

// 0x004413a8: ZParticleEmitter::GetProperties (12 bytes)
const ZPropertyInfo &ZParticleEmitter::GetProperties() const {
    return Info;
}

// 0x004413b4: ZParticleEmitter::GetObjectId (12 bytes)
TypeID ZParticleEmitter::GetObjectId() const {
    return m_Id;
}

// 0x004413c0: ZParticleEmitter::GetObjectIdAndMask (28 bytes)
void ZParticleEmitter::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004413dc: ZParticleEmitter::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZParticleEmitter::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004413e8: ZActivateOnSpaceDebug::GetProperties (12 bytes)
const ZPropertyInfo &ZActivateOnSpaceDebug::GetProperties() const {
    return Info;
}

// 0x004413f4: ZActivateOnSpaceDebug::CopyData (8 bytes)
void ZActivateOnSpaceDebug::CopyData(ZEventBase *pSource) {}

// 0x004413fc: ZGeomValidator<ZParticleEmitter>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZParticleEmitter>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441410: ZFactory<ZBaseConRout>::Add (176 bytes)

// 0x004414c0: ZFactory<ZBaseConRout>::Hash (64 bytes)

// 0x00441500: ZFactoryProducer<ZParticleEmitter>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZParticleEmitter>::Create(ZGEOMCLASSINFO &);

template ZBaseConRout *ZFactoryProducer<ZActivateOnSpaceDebug>::Create(ZROUTCLASSINFO &);

// 0x004415ac: znew_placement<ZParticleEmitter, char const*, ZBaseGeom*> (48 bytes)
template ZParticleEmitter *znew_placement<ZParticleEmitter, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template struct CBaseEvent<ZGEOM>;

