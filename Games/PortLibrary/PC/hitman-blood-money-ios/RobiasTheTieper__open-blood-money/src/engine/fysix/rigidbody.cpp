#include "engine/system/_ps2/dot.h"
#include "openblood/replaceable.h"
#include "engine/system/debugbreak.h"
#include "engine/fysix/rigidbody.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_algebra.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/eventsbase/coli.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsextend/zitem.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/system/abs.h"
#include "engine/system/minmax.h"
#include "engine/enginedata/geombuffer.h"
#include "openblood/refcast.h"
#include "openblood/crt.h"
#include "hitman3/background/zelevatorbound.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/minmaxoperator.h"
#include "engine/ScriptInterfaces/audioevent.h"

uint32 LinkRigidBody = 0;
const char *CRigidBody::NAME = "QRigidBody";

ZROUTCLASSINFO ZGEOM_QRigidBody_ClassInfo("ZGEOM_QRigidBody", sizeof(CRigidBody), 0, "QRigidBody", "ZGEOM", 0,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CRigidBody> CRigidBody_Producer("ZGEOM_QRigidBody", ZGEOM_QRigidBody_ClassInfo);
ZFactoryProducer<CRigidBody> CRigidBody_Producer2("QRigidBody", ZGEOM_QRigidBody_ClassInfo);
TAudioPropertyID CRigidBody::m_MaterialProperty_SoundMaterial(0);
ZMessageResolver CRigidBody::m_msgProjectileHit("ProjectileHit");
ZMessageResolver CRigidBody::m_msgExplodeBomb("ExplodeBomb");
ZMessageResolver CRigidBody::m_msgIKBomb_Explode("IKBomb_Explode");
ZMessageResolver CRigidBody::m_msgActivate("Activate");
ZMessageResolver CRigidBody::m_msgSetPos("SetPosition");
ZMessageResolver CRigidBody::m_msgSetVelocity("SetVelocity");
ZMessageResolver CRigidBody::m_msgSetMaterial("SetMaterial");
ZMessageResolver CRigidBody::m_msgSendImpactEvent("SendImpactEvent");
ZMessageResolver CRigidBody::m_msgFreeze("Freeze");
ZMessageResolver CRigidBody::m_msgThaw("Thaw");
ZMessageResolver CRigidBody::m_msgCollision("Collision");
ZMessageResolver CRigidBody::m_msgRemove("Remove");
ZMessageResolver CRigidBody::m_msgRequestDeltaY("RequestDeltaY");
ZMessageResolver CRigidBody::m_msgGetElevBound("GETELEVBOUND");
ZMessageResolver CRigidBody::m_msgGetHatch("GetHatchGeom");
static TMaterialDescID WaterMaterialDescID(0);

static float fBombStrength = 5.0f;
static float fBlowDist2 = 250000.0f;
static float fForce = 50.0f;

// TIMETYPE keeps its time in 1/1024 second ticks. The engine header declares
// the class without arithmetic operators, so the unit supplies the two the
// original inlined here.
// 0x00248d90: CRigidBody::CRigidBody (196 bytes)
CRigidBody::CRigidBody()
    : m_id(0xFFFF), m_Particles(3, 5), m_fLastHitTime(0) {
    m_Status = RIGIDBODY_RemoveAfterUse | RIGIDBODY_SendImpactEvent;
    m_rMaterial = 0;
    m_nNumVertices = 0;
    m_nTimeOut = 1000;
    m_pHitAnything = 0;
    m_pVertexReps = 0;
    m_iImpactNum = 0;
    m_fWeightedSpeed = 1600.0f;
    m_fThreshold = 400.0f;
    m_fLastHitTime = TIMETYPE(0);
    m_bDoNotAddSoundEvent = false;
    m_rContainingElevator = 0;
    m_MaterialProperty_SoundMaterial = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("SoundMaterial");
}

// 0x00248e54: CRigidBody::GetRemoveAfterUse (12 bytes)
void CRigidBody::GetRemoveAfterUse(bool &) {
    ZDebugBreak();
}

// 0x00248e60: CRigidBody::SetRemoveAfterUse (32 bytes)
void CRigidBody::SetRemoveAfterUse(const bool &bRemoveAfterUse) {
    if (bRemoveAfterUse)
        m_Status |= RIGIDBODY_RemoveAfterUse;
    else
        m_Status &= ~RIGIDBODY_RemoveAfterUse;
}

// 0x00248e80: CRigidBody::GetFrozen (12 bytes)
void CRigidBody::GetFrozen(bool &) {
    ZDebugBreak();
}

// 0x00248e8c: CRigidBody::SetFrozen (32 bytes)
void CRigidBody::SetFrozen(const bool &frozen) {
    if (frozen)
        m_Status |= RIGIDBODY_Frozen;
    else
        m_Status &= ~RIGIDBODY_Frozen;
}

// 0x00248eac: CRigidBody::Setup (96 bytes)
void CRigidBody::Setup() {
    m_pBaseGeom->m_pBaseGeom->SetControl(0, 1);
    m_pBaseGeom->SetMoving(true);
    m_pBaseGeom->CreateExData();
    DeactivateFrameUpdate();
}

// 0x00248f0c: CRigidBody::PostLoad (104 bytes)
bool CRigidBody::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    bool savedGame = stream.IsSavedGame();
    if (savedGame)
        Setup2();
    return loaded;
}

// 0x00248f74: CRigidBody::CopyData (28 bytes)
void CRigidBody::CopyData(ZEventBase *pSource) {
    CRigidBody *pBody = static_cast<CRigidBody *>(pSource);
    m_rMaterial = pBody->m_rMaterial;
    m_Status = pBody->m_Status;
    m_rContainingElevator = pBody->m_rContainingElevator;
}

// 0x00248f90: CRigidBody::Init (20 bytes)
void CRigidBody::Init() {
    Setup();
}

// 0x00248fa4: CRigidBody::Setup2 (132 bytes)
OBM_FN void CRigidBody::Setup2() {
    V3 vertices[80];
    char szDebugText[128];
    m_Status &= ~RIGIDBODY_Initialized;
    m_nNumVertices = GetVertices(vertices, true);
    if (m_nNumVertices) {
        InitCentroid(vertices);
        InitParticles();
        InitVertexReps(vertices);
        m_pBaseGeom->m_pBaseGeom->SetControl(0, 32);
        m_Status |= RIGIDBODY_Initialized;
    }
}

// 0x00249028: CRigidBody::InitVertexReps (624 bytes)
void CRigidBody::InitVertexReps(V3 *pVertices) {
    V3 offset;
    V3 coefficients;
    V3 first;
    V3 second;
    V3 third;
    V3 fourth;
    float basis[3][3];
    V3 oldPosition;
    M33 oldMatrix;
    Tetrahedron(first, second, third, fourth);
    vsub(basis[0], second, first);
    vsub(basis[1], third, first);
    vsub(basis[2], fourth, first);
    if (m_pVertexReps)
        delete[] m_pVertexReps;
    m_pVertexReps = new SVertexRep[m_nNumVertices];
    for (uint32 vertex = 0; vertex < m_nNumVertices; vertex++) {
        vsub(offset, pVertices[vertex], m_LocalCentroid);
        vsub(offset, offset, first);
        Solve3x3System(basis[0], offset, coefficients);
        m_pVertexReps[vertex].c[0] = 1.0f - coefficients[0] - coefficients[1] - coefficients[2];
        m_pVertexReps[vertex].c[1] = coefficients[0];
        m_pVertexReps[vertex].c[2] = coefficients[1];
        m_pVertexReps[vertex].c[3] = coefficients[2];
        m_pVertexReps[vertex].fQuadSum = m_pVertexReps[vertex].c[0] * m_pVertexReps[vertex].c[0] + m_pVertexReps[vertex].c[1] * m_pVertexReps[vertex].c[1] + m_pVertexReps[vertex].c[2] * m_pVertexReps[vertex].c[2] + m_pVertexReps[vertex].c[3] * m_pVertexReps[vertex].c[3];
    }
    ZGEOM *geometry = m_pBaseGeom;
    geometry->GetMatPos(oldMatrix, oldPosition);
    m_pBaseGeom->GetRootPoint(oldPosition);
    SetMatPosFromTetrahedron();
    if (m_pBaseGeom->m_pBaseGeom->ParentGroup()) {
        m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetLocalPoint(m_QPos);
        m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetLocalVect(&m_QMat[6]);
        m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetLocalVect(&m_QMat[3]);
        m_pBaseGeom->m_pBaseGeom->ParentGroup()->GetLocalVect(&m_QMat[0]);
    }
    SetMatPosFromTetrahedron();
}

// 0x00249298: CRigidBody::Init2 (40 bytes)
void CRigidBody::Init2() {
    UpdateElevatorState();
    Setup2();
}

// 0x002492c0: CRigidBody::AddVertex (228 bytes)
OBM_FN bool CRigidBody::AddVertex(V3 *pVertices, const float *v0, uint32 &lNumVertices, float fPrecision) const {
    if (lNumVertices < 80) {
        for (uint32 i = 0; i < lNumVertices; i++, pVertices++) {
            V3 vDiff;
            vsub(vDiff, *pVertices, v0);
            if (vlen2(vDiff) < fPrecision) {
                return true;
            }
        }
        vcopy(*pVertices, v0);
    }
    lNumVertices++;
    return lNumVertices <= 80;
}

// 0x002493a4: CRigidBody::AddVertices (420 bytes)
OBM_FN bool CRigidBody::AddVertices(const ZBaseGeom *pBaseGeom, V3 *pVertices, uint32 &lNumVertices) const {
    bool res = true;
    STempStrips *pStrips = ZCollisionBase::s_pCollisionBase->GetStripsFromPrim(pBaseGeom->GetPrimHandle());
    if (!pStrips) {
        return false;
    }
    float *pStripVertices = pStrips->pVertices;
    for (uint32 i = 0; i < pStrips->lNrStrips; i++) {
        for (uint32 j = 0; j < pStrips->pLengths[i]; j++) {
            V3 p1;
            vcopy(p1, &pStripVertices[j * 3]);
            pBaseGeom->GetRootPoint(p1);
            m_pBaseGeom->GetLocalPoint(p1);
            if (!AddVertex(pVertices, p1, lNumVertices, 0.001f)) {
                res = false;
                break;
            }
        }
        pStripVertices += pStrips->pLengths[i] * 3;
    }
    while (pStrips) {
        STempStrips *pTemp = pStrips->pNext;
        delete pStrips->pVertices;
        delete pStrips->pLengths;
        delete pStrips->pUniqueId;
        delete pStrips;
        pStrips = pTemp;
    }
    return res;
}

// 0x00249548: CRigidBody::GetVertices (1224 bytes)
OBM_FN uint32 CRigidBody::GetVertices(V3 *pVertices, bool bUseBBox) const {
    uint32 nNumVertices = 0;
    V3 vSize;
    V3 vCenter;
    if (!bUseBBox) {
        if (IsGeomType<ZSTDOBJ>(GetBaseGeom())) {
            if (!AddVertices(GetBaseGeom()->m_pBaseGeom, pVertices, nNumVertices))
                nNumVertices = 0;
        } else if (IsGeomType<ZGROUP>(GetBaseGeom())) {
            if (IsGeomType<ZItemContainer>(GetBaseGeom())) {
                for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(GetBaseGeom())->m_pGroupLast;
                    ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
                    if (IsGeomType<ZSTDOBJ>(pBaseGeom)
                        && !AddVertices(pBaseGeom, pVertices, nNumVertices)) {
                        nNumVertices = 0;
                        break;
                    }
                }
            } else {
                for (ZBaseGeom *pBaseGeom = GetBaseGeom()->m_pBaseGeom; pBaseGeom;
                    GetBaseGeom()->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                    if (IsGeomType<ZSTDOBJ>(pBaseGeom)
                        && !AddVertices(pBaseGeom, pVertices, nNumVertices)) {
                        nNumVertices = 0;
                        break;
                    }
                }
            }
        }
        if (nNumVertices && nNumVertices <= 80)
            return nNumVertices;
    }
    nNumVertices = 0;
    if (IsGeomType<ZGROUP>(GetBaseGeom())) {
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(GetBaseGeom())->m_pGroupFirst; pBaseGeom;
            pBaseGeom = pBaseGeom->Next()) {
            if (IsGeomType<ZLNKOBJ>(pBaseGeom)) {
                ZLNKOBJ *pLinkObj = geom_cast<ZLNKOBJ>(pBaseGeom->m_pExtraGeom);
                pLinkObj->GetBonesCenSize(vCenter, vSize);
                TransformBox(pLinkObj->m_pBaseGeom->m_mMat, vSize);
                vmmul(vCenter, pLinkObj->m_pBaseGeom->m_mMat);
                vadd(vCenter, pLinkObj->m_pBaseGeom->m_vPos);
                AddBBox(pVertices, nNumVertices, vCenter, vSize);
            } else if (IsGeomType<ZSTDOBJ>(pBaseGeom)) {
                pBaseGeom->GetCen(vCenter);
                pBaseGeom->GetSize(vSize);
                TransformBox(pBaseGeom->m_mMat, vSize);
                vmmul(vCenter, pBaseGeom->m_mMat);
                vadd(vCenter, pBaseGeom->m_vPos);
                AddBBox(pVertices, nNumVertices, vCenter, vSize);
            }
        }
    } else if (IsGeomType<ZLNKOBJ>(GetBaseGeom())) {
        ZLNKOBJ *pLinkObj = geom_cast<ZLNKOBJ>(GetBaseGeom());
        pLinkObj->GetBonesCenSize(vCenter, vSize);
        AddBBox(pVertices, nNumVertices, vCenter, vSize);
    } else if (IsGeomType<ZSTDOBJ>(GetBaseGeom())) {
        GetBaseGeom()->GetCen(vCenter);
        GetBaseGeom()->GetSize(vSize);
        AddBBox(pVertices, nNumVertices, vCenter, vSize);
    }
    return nNumVertices <= 80 ? nNumVertices : 0;
}

// 0x00249a10: CRigidBody::AddBBox (396 bytes)
void CRigidBody::AddBBox(V3 *pVertices, uint32 &lNumVertices, const float *center, const float *size) const {
    V3 x;
    for (uint32 i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            vset(x, center[0] + size[0], center[1] + size[1], center[2] + size[2]);
            break;
        case 1:
            vset(x, center[0] + size[0], center[1] + size[1], center[2] - size[2]);
            break;
        case 2:
            vset(x, center[0] + size[0], center[1] - size[1], center[2] + size[2]);
            break;
        case 3:
            vset(x, center[0] + size[0], center[1] - size[1], center[2] - size[2]);
            break;
        case 4:
            vset(x, center[0] - size[0], center[1] + size[1], center[2] + size[2]);
            break;
        case 5:
            vset(x, center[0] - size[0], center[1] + size[1], center[2] - size[2]);
            break;
        case 6:
            vset(x, center[0] - size[0], center[1] - size[1], center[2] + size[2]);
            break;
        case 7:
            vset(x, center[0] - size[0], center[1] - size[1], center[2] - size[2]);
            break;
        }
        AddVertex(pVertices, x, lNumVertices, 0.001f);
    }
}

// 0x00249b9c: CRigidBody::SetupTransform (80 bytes)
void CRigidBody::SetupTransform() {
    vcopy(m_Centroid, m_LocalCentroid);
    m_pBaseGeom->GetRootPoint(m_Centroid);
    InitParticles();
}

// 0x00249bec: CRigidBody::End (56 bytes)
void CRigidBody::End() {
    if (m_pVertexReps)
        delete[] m_pVertexReps;
    m_pVertexReps = 0;
}

// 0x00249c24: CRigidBody::Command (376 bytes)
int32 CRigidBody::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgProjectileHit) {
        if (pData) {
            HandleHit(static_cast<const SHitInfo *>(pData));
        }
    } else if (Msg == m_msgExplodeBomb || Msg == m_msgIKBomb_Explode) {
        if (pData) {
            HandleExplodeBomb(static_cast<const SExplosion *>(pData));
        }
    } else if (Msg == m_msgActivate) {
        SetupTransform();
        Enable();
    } else if (Msg == m_msgSetPos) {
        SetPos(static_cast<const float *>(pData));
    } else if (Msg == m_msgSetVelocity) {
        SetVelocity(*static_cast<const SRigidBodyVelocity *>(pData));
    } else if (Msg == m_msgSetMaterial) {
        m_rMaterial = *static_cast<const AUDIOREF *>(pData);
    } else if (Msg == m_msgSendImpactEvent) {
        if (*static_cast<const bool *>(pData)) {
            m_Status |= RIGIDBODY_SendImpactEvent;
        } else {
            m_Status &= ~RIGIDBODY_SendImpactEvent;
        }
    } else if (Msg == m_msgFreeze) {
        m_Status |= RIGIDBODY_Frozen;
    } else if (Msg == m_msgThaw) {
        m_Status &= ~RIGIDBODY_Frozen;
        SetupTransform();
    } else if (Msg == m_msgRemove) {
        DisableRemove(true);
    }
    return 0;
}

// 0x00249d9c: CRigidBody::SetMatPosFromTetrahedron (600 bytes)
void CRigidBody::SetMatPosFromTetrahedron() {
    V3 x1;
    V3 x2;
    V3 x3;
    V3 x4;
    V3 guide;
    V3 t;
    m_Particles.GetParticlePos(1, x1);
    m_Particles.GetParticlePos(2, x2);
    m_Particles.GetParticlePos(3, x3);
    m_Particles.GetParticlePos(4, x4);
    vsub(&m_QMat[6], x1, x2);
    vnorm(&m_QMat[6]);
    vadd(guide, x1, x2);
    vscalar(guide, 0.5f);
    vsub(guide, x3);
    vcross(&m_QMat[3], &m_QMat[6], guide);
    vnorm(&m_QMat[3]);
    vcross(&m_QMat[0], &m_QMat[6], &m_QMat[3]);
    vadd(m_QPos, x1, x2);
    vadd(m_QPos, x3);
    vadd(m_QPos, x4);
    vscalar(m_QPos, 0.25f);
    vmmul(t, m_LocalCentroid, m_QMat);
    vsub(m_QPos, t);
}

// 0x00249ff4: CRigidBody::KineticEnergy (252 bytes)
float CRigidBody::KineticEnergy(float *avgvel) const {
    float nrg = 0.0f;
    if (avgvel) {
        vzero(avgvel);
    }
    for (uint16 n = 1; n < 5; n++) {
        float m;
        V3 v;
        V3 tmp;
        m_Particles.GetParticleValues(n, tmp, v, m);
        if (avgvel) {
            vadd(avgvel, v);
        }
        nrg += m * vlen2(v);
    }
    nrg *= 0.125f;
    if (avgvel) {
        vscalar(avgvel, 0.25f);
    }
    return nrg;
}

// 0x0024a0f0: CRigidBody::FrameUpdate (652 bytes)
OBM_FN void CRigidBody::FrameUpdate() {
    if (!Activated())
        return;
    UpdateElevatorState();
    if (!m_nNumVertices)
        return;
    float fMaxStep = 0.05f;
    float fTimeStep = g_pSysInterface->DeltaFrameTime;
    float fTimeLeft = fTimeStep > fMaxStep ? fMaxStep : fTimeStep;
    float fSpeed = 0.0f;
    while (fTimeLeft > 0.0f) {
        if (fTimeLeft > fMaxStep) {
            fSpeed = Move(fMaxStep);
            fTimeLeft -= fMaxStep;
            if (fTimeLeft < 0.025f)
                break;
        } else {
            fSpeed = Move(fTimeLeft);
            break;
        }
    }
    m_fWeightedSpeed *= 0.925f;
    m_fWeightedSpeed += fSpeed;
    const float nrg = KineticEnergy(0);
    if (ZAbs(m_fLastNrg - nrg) < 0.05f) {
        if (nrg < 2.0f) {
            if (++m_iStopCount >= 17)
                m_Status &= ~RIGIDBODY_Enabled;
        } else {
            m_iStopCount = 0;
        }
    } else {
        m_iStopCount = 0;
    }
    m_fLastNrg = nrg;
    if (!Activated() || m_fWeightedSpeed < m_fThreshold)
        DisableRemove(false);
    m_fThreshold *= powf(1.002f, fTimeStep / 0.05f);
    if (!m_pHitAnything)
        return;
    COLI coli;
    coli.ColiRef = ZGeomBuffer::m_Instance->GeomPtrToRef(m_pHitAnything);
    coli.t = KineticEnergy(coli.lp);
    vsub(coli.ln, m_QPos, m_OldPos);
    coli.m_iColiMaterialDescId = m_iColiMaterialDescId;
    vcopy(coli.cp, m_QPos);
    m_pHitAnything->SendCommand(m_msgCollision, &coli, 0);
    m_pBaseGeom->SendCommand(m_msgCollision, &coli, 0);
}

// 0x0024a37c: CRigidBody::~CRigidBody (92 bytes)
CRigidBody::~CRigidBody() {
    delete[] m_pVertexReps;
}

// 0x0024a444: CRigidBody::InitCentroid (268 bytes)
void CRigidBody::InitCentroid(V3 *pVertices) {
    vset(m_Centroid, 0, 0, 0);
    for (uint32 vertex = 0; vertex < m_nNumVertices; vertex++)
        vadd(m_Centroid, m_Centroid, pVertices[vertex]);
    vscalar(m_Centroid, 1.0f / m_nNumVertices);
    vcopy(m_LocalCentroid, m_Centroid);
    m_pBaseGeom->GetRootPoint(m_Centroid);
}

// 0x0024a550: CRigidBody::Tetrahedron (628 bytes)
void CRigidBody::Tetrahedron(float *x1, float *x2, float *x3, float *x4) {
    V3 size;
    m_pBaseGeom->GetSize(size);
    vscalar(size, 0.01f);
    size[0] = ZMAX(size[0], 0.25f);
    size[1] = ZMAX(size[1], 0.25f);
    size[2] = ZMAX(size[2], 0.25f);
    V3 tmp;
    vcopy(tmp, size);
    float ratio = tmp[0] / ((tmp[1] + tmp[2]) * 0.5f);
    if (ratio < 0.33333f) {
        size[0] *= 0.33333f / ratio;
    }
    ratio = tmp[1] / ((tmp[0] + tmp[2]) * 0.5f);
    if (ratio < 0.33333f) {
        size[1] *= 0.33333f / ratio;
    }
    ratio = tmp[2] / ((tmp[0] + tmp[1]) * 0.5f);
    if (ratio < 0.33333f) {
        size[2] *= 0.33333f / ratio;
    }
    vset(x1, 50.0f, -20.412413f, -28.867512f);
    vset(x2, -50.0f, -20.412413f, -28.867512f);
    x3[0] = 0.0f;
    x3[1] = -20.412413f;
    x3[2] = 57.735023f;
    x4[0] = 0.0f;
    x4[1] = 61.237244f;
    x4[2] = 0.0f;
    x1[0] *= size[0];
    x1[1] *= size[1];
    x1[2] *= size[2];
    x2[0] *= size[0];
    x2[1] *= size[1];
    x2[2] *= size[2];
    x3[0] *= size[0];
    x3[1] *= size[1];
    x3[2] *= size[2];
    x4[0] *= size[0];
    x4[1] *= size[1];
    x4[2] *= size[2];
}

// 0x0024a7c4: CRigidBody::InitParticles (580 bytes)
void CRigidBody::InitParticles() {
    V3 x1;
    V3 x2;
    V3 x3;
    V3 x4;
    V3 v;
    float mass = 1.0f;
    Tetrahedron(x1, x2, x3, x4);
    vadd(x1, m_LocalCentroid);
    vadd(x2, m_LocalCentroid);
    vadd(x3, m_LocalCentroid);
    vadd(x4, m_LocalCentroid);
    GetBaseGeom()->GetRootPoint(x1);
    GetBaseGeom()->GetRootPoint(x2);
    GetBaseGeom()->GetRootPoint(x3);
    GetBaseGeom()->GetRootPoint(x4);
    vsetzero(v);
    m_Particles.InitParticle(1, x1, v, mass);
    m_Particles.InitParticle(2, x2, v, mass);
    m_Particles.InitParticle(3, x3, v, mass);
    m_Particles.InitParticle(4, x4, v, mass);
    m_Particles.InitConstraint(0, 4, 1);
    m_Particles.InitConstraint(1, 4, 2);
    m_Particles.InitConstraint(2, 4, 3);
    m_Particles.InitConstraint(3, 1, 2);
    m_Particles.InitConstraint(4, 1, 3);
    m_Particles.InitConstraint(5, 2, 3);
    m_Particles.SetNumConstraints(6);
}

// 0x0024aa08: CRigidBody::HandleHit (148 bytes)
void CRigidBody::HandleHit(const SHitInfo *pData) {
    if (m_Status & RIGIDBODY_Frozen) {
        return;
    }
    V3 force;
    vnorm(force, pData->pColi->ln);
    const float dt = g_pSysInterface->DeltaFrameTime;
    const float fStrength = dt * fForce * 128.0f;
    vscalar(force, fStrength);
    Impact(pData->pColi->cp, force);
    Enable();
}

// 0x0024aa9c: CRigidBody::HandleExplodeBomb (192 bytes)
void CRigidBody::HandleExplodeBomb(const SExplosion *pData) {
    if (m_Status & RIGIDBODY_Frozen) {
        return;
    }
    V3 pos;
    vzero(pos);
    m_pBaseGeom->GetRootPoint(pos);
    V3 diff;
    vsub(diff, pData->poi, pos);
    const float len2 = vlen2(diff);
    if (len2 > fBlowDist2) {
        return;
    }
    m_Particles.BlowBomb(pData->poi, fBombStrength * pData->strength);
    Enable();
}

// 0x0024ab5c: CRigidBody::Enable (288 bytes)
void CRigidBody::Enable() {
    bool bInactive = (m_Status ^ RIGIDBODY_Initialized) & RIGIDBODY_Initialized;
    if (bInactive) {
        return;
    }
    m_Status |= RIGIDBODY_Enabled;
    m_nTimeOut = 1000;
    m_fWeightedSpeed = 1600.0f;
    m_fThreshold = 400.0f;
    m_iImpactNum = 3;
    if (IsGeomType<ZItem>(m_pBaseGeom)) {
        static_cast<ZItem *>(m_pBaseGeom)->OnMoving();
    }
    m_pBaseGeom->MakeDynamic(true);
    m_pBaseGeom->SetAutoRoomAssign(true);
    ActivateFrameUpdate(false);
    if (m_Status & RIGIDBODY_StatusBit5) {
        for (ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom; pBaseGeom;
            m_pBaseGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
            pBaseGeom->SetControl(0, 2);
        }
    }
    m_iStopCount = 0;
    m_fLastNrg = 0.0f;
}

// 0x0024ac7c: CRigidBody::Disable (212 bytes)
void CRigidBody::Disable() {
    bool bInactive = (m_Status ^ RIGIDBODY_Initialized) & RIGIDBODY_Initialized;
    if (bInactive) {
        return;
    }
    m_Status &= ~RIGIDBODY_Enabled;
    if (IsGeomType<ZItem>(m_pBaseGeom)) {
        static_cast<ZItem *>(m_pBaseGeom)->OnMoved();
    }
    if (m_Status & RIGIDBODY_StatusBit5) {
        for (ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom; pBaseGeom;
            m_pBaseGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
            pBaseGeom->SetControl(2, 0);
        }
    }
    DeactivateFrameUpdate();
}

// 0x0024ad50: CRigidBody::Move (2496 bytes)
OBM_FN float CRigidBody::Move(float fTimeStep) {
    if (!Activated())
        return 0.0f;
    float fDeltaY = 0.0f;
    if (m_rContainingElevator)
        fDeltaY = GetElevatorDeltaY();
    if (ZAbs(fDeltaY) > 0.0f) {
        for (uint32 i = 1; i < 5; i++) {
            V3 v0;
            m_Particles.GetParticlePos(i, v0);
            v0[1] += fDeltaY;
            m_Particles.SetParticlePos(i, v0);
            m_Particles.GetParticleOKPos(i, v0);
            v0[1] += fDeltaY;
            m_Particles.SetParticleOKPos(i, v0);
            m_Particles.GetParticleOldPos(i, v0);
            v0[1] += fDeltaY;
            m_Particles.SetParticleOldPos(i, v0);
            if (fDeltaY > 0.0f)
                m_Centroid[1] += fDeltaY;
        }
    }
    if (m_nTimeOut) {
        m_nTimeOut--;
        if (!m_nTimeOut) {
            m_Status &= ~RIGIDBODY_Enabled;
            return 0.0f;
        }
    }

    V3 x1;
    V3 v1;
    V3 oldx1;
    float m1;
    V3 x2;
    V3 v2;
    V3 oldx2;
    float m2;
    V3 x3;
    V3 v3;
    V3 oldx3;
    float m3;
    V3 x4;
    V3 v4;
    V3 oldx4;
    float m4;
    V3 x5;
    V3 oldx5;
    V3 vMin;
    V3 vMax;
    SVertexRep *pVertexRep;

    m_pBaseGeom->GetRootTM(m_QMat, m_QPos);
    m_Particles.MoveRigidBody(fTimeStep);
    m_Particles.GetParticleValues(1, x1, v1, m1, oldx1);
    m_Particles.GetParticleValues(2, x2, v2, m2, oldx2);
    m_Particles.GetParticleValues(3, x3, v3, m3, oldx3);
    m_Particles.GetParticleValues(4, x4, v4, m4, oldx4);
    if (x1[1] < -10000.0f) {
        m_Status &= ~RIGIDBODY_Enabled;
        return 0.0f;
    }

    pVertexRep = m_pVertexReps;
    zmath::vset(vMin, 1e10f, 1e10f, 1e10f);
    zmath::vset(vMax, -1e10f, -1e10f, -1e10f);
    for (uint32 i = 0; i < m_nNumVertices; i++) {
        vscalar(x5, x1, pVertexRep->c[0]);
        vaddscalar(x5, x2, pVertexRep->c[1]);
        vaddscalar(x5, x3, pVertexRep->c[2]);
        vaddscalar(x5, x4, pVertexRep->c[3]);
        vscalar(oldx5, oldx1, pVertexRep->c[0]);
        vaddscalar(oldx5, oldx2, pVertexRep->c[1]);
        vaddscalar(oldx5, oldx3, pVertexRep->c[2]);
        vaddscalar(oldx5, oldx4, pVertexRep->c[3]);
        ZMaxTo(vMax[0], vMax[0], x5[0]);
        ZMaxTo(vMax[1], vMax[1], x5[1]);
        ZMaxTo(vMax[2], vMax[2], x5[2]);
        ZMinTo(vMin[0], vMin[0], x5[0]);
        ZMinTo(vMin[1], vMin[1], x5[1]);
        ZMinTo(vMin[2], vMin[2], x5[2]);
        ZMaxTo(vMax[0], vMax[0], oldx5[0]);
        ZMaxTo(vMax[1], vMax[1], oldx5[1]);
        ZMaxTo(vMax[2], vMax[2], oldx5[2]);
        ZMinTo(vMin[0], vMin[0], oldx5[0]);
        ZMinTo(vMin[1], vMin[1], oldx5[1]);
        ZMinTo(vMin[2], vMin[2], oldx5[2]);
        pVertexRep++;
    }

    V3 c0;
    V3 s0;
    M33 I;
    char Data[65536];
    ZCollisionBox *pCollisionBox;
    vadd(c0, vMin, vMax);
    vscalar(c0, 0.5f);
    vsub(s0, vMax, vMin);
    vscalar(s0, 0.6f);
    m_pHitAnything = 0;
    mreset(I);
    pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
    pCollisionBox->SetBox(I, c0, s0);
    pCollisionBox->GetStrips((m_Status & RIGIDBODY_StatusBit5) ? 2 : 0x20);

    for (uint32 ii = 0; ii < 3; ii++) {
        m_Particles.ProjectConstraints2(4);
        for (uint32 n = 1; n < 5; n++) {
            V3 x;
            V3 v;
            V3 ox;
            float m;
            m_Particles.GetParticleValues(n, x, v, m, ox);
            vsub(v, x, ox);
            m_Particles.SetParticleVel(n, v);
        }
        CheckCollision4a(pCollisionBox);
        for (uint32 n = 1; n < 5; n++) {
            V3 x;
            V3 v;
            V3 ox;
            float m;
            m_Particles.GetParticleValues(n, x, v, m, ox);
            vsub(ox, x, v);
            m_Particles.SetParticleValues(n, x, v, m, ox);
        }
        m_Particles.ProjectConstraints2(4);
    }

    CheckCollision4b(pCollisionBox);
    M33 cmat33;
    V3 cpos;
    V3 vCentroid;
    V3 vOldCentroid;
    float fSpeed;
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    m_pBaseGeom->GetRootTM(cmat33, cpos);
    SetMatPosFromTetrahedron();
    m_pBaseGeom->SetRootTM(m_QMat, m_QPos);
    fSpeed = 0.25f;
    v3copy(m_OldPos, cpos);
    vadd(vCentroid, x1, x2);
    vadd(vCentroid, x3);
    vadd(vCentroid, x4);
    vadd(vOldCentroid, oldx1, oldx2);
    vadd(vOldCentroid, oldx3);
    vadd(vOldCentroid, oldx4);
    vscalar(vCentroid, fSpeed);
    vscalar(vOldCentroid, fSpeed);
    fSpeed = vdist(vCentroid, vOldCentroid) / (fTimeStep * fTimeStep * 50.0f);

    for (uint32 n = 1; n < 5; n++) {
        V3 x;
        V3 v;
        V3 ox;
        float m;
        m_Particles.GetParticleValues(n, x, v, m, ox);
        vsub(v, x, ox);
        vscalar(v, 0.02f / fTimeStep);
        m_Particles.SetParticleVel(n, v);
    }
    return fSpeed;
}

// 0x0024b710: CRigidBody::DisableRemove (260 bytes)
void CRigidBody::DisableRemove(bool bForceRemoval) {
    Disable();
    if ((m_Status & RIGIDBODY_RemoveAfterUse) || bForceRemoval) {
        m_pBaseGeom->m_pBaseGeom->SetControl(0x21, 0);
        Remove();
        if (m_id != 0xFFFF)
            ZRigidBodyPoolManager::Instance().Remove(m_id);
    }
    if (m_pHitAnything && (m_pHitAnything->m_lControl & BASEGEOM_HasDynamicParent)) {
        M33 mRoot;
        V3 vRoot;
        ZGROUP *pParent = m_pHitAnything->ParentGroup();
        m_pBaseGeom->GetRootTM(mRoot, vRoot);
        m_pBaseGeom->MakeDynamic(false);
        pParent->AttachGeom(m_pBaseGeom, true);
        m_pBaseGeom->SetRootTM(mRoot, vRoot);
    }
}

// 0x0024b814: CRigidBody::SetPos (48 bytes)
void CRigidBody::SetPos(const float *vPos) {
    vcopy(m_Centroid, vPos);
    InitParticles();
}

// 0x0024b844: CRigidBody::SetVelocity (368 bytes)
void CRigidBody::SetVelocity(const SRigidBodyVelocity &rVel) {
    V3 diff;
    vsub(diff, rVel.m_vOldPos, rVel.m_vPos);
    vadd(diff, m_Centroid);
    for (uint16 n = 1; n < 5; n++) {
        V3 x;
        V3 ox;
        m_Particles.GetParticlePos(n, x);
        vsub(x, m_Centroid);
        vmtmul(ox, x, rVel.m_mMat);
        vmmul(ox, rVel.m_mOldMat);
        vadd(ox, diff);
        m_Particles.SetParticleOldPos(n, ox);
    }
    Enable();
}

// 0x0024b9b4: CRigidBody::Impact (240 bytes)
void CRigidBody::Impact(const float *f, const float *c, float sum) {
    V3 x;
    V3 v;
    V3 old;
    float m;
    for (uint32 i = 0; i < 4; i++) {
        m_Particles.GetParticleValues(i + 1, x, v, m, old);
        vaddscalar(v, f, c[i]);
        vaddscalar(old, f, -c[i]);
        m_Particles.SetParticleValues(i + 1, x, v, m, old);
    }
}

// 0x0024baa4: CRigidBody::Impact (364 bytes)
void CRigidBody::Impact(const float *p0, const float *f) {
    V3 x1;
    V3 x2;
    V3 x3;
    V3 x4;
    V3 p;
    M33 base;
    float c[4];
    m_Particles.GetParticlePos(1, x1);
    m_Particles.GetParticlePos(2, x2);
    m_Particles.GetParticlePos(3, x3);
    m_Particles.GetParticlePos(4, x4);
    vsub(&base[0], x2, x1);
    vsub(&base[3], x3, x1);
    vsub(&base[6], x4, x1);
    vsub(p, p0, x1);
    Solve3x3System(base, p, &c[1]);
    c[0] = 1.0f - c[1] - c[2] - c[3];
    Impact(f, c, 0.0f);
}

// 0x0024bc10: CRigidBody::PlaySound (568 bytes)
void CRigidBody::PlaySound() {
    if (g_pSysInterface->m_pSoundDll && m_pHitAnything) {
        TIMETYPE fHitTime = g_pSysInterface->FrameTime;
        if (m_iImpactNum && fHitTime - m_fLastHitTime > 0.15f) {
            int32 lResourceIdx = 0;
            if (m_rMaterial && m_MaterialProperty_SoundMaterial.Value() > 0) {
                TMaterialDescID m_ContactMaterialDescID(m_iColiMaterialDescId ? m_iColiMaterialDescId : 1);
                lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(m_rMaterial,
                    BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(
                        m_ContactMaterialDescID, m_MaterialProperty_SoundMaterial));
            }
            M33 m;
            V3 v;
            mreset(m);
            vzero(v);
            m_pBaseGeom->GetWorldPosition(v);
            m_pHitAnything->GetOwnerRoom()->GetRootPoint(v);
            if ((m_Status & RIGIDBODY_SendImpactEvent) && m_iImpactNum == 3) {
                REF rSender = m_pBaseGeom->GetRef();
                m_pHitAnything->GetOwnerRoom()->AddSound3d(m, v, lResourceIdx,
                    m_bDoNotAddSoundEvent ? eAudioEvent_NONE : eAudioEvent_DISTRACTION,
                    rSender, 0);
            } else {
                REF rSender = m_pBaseGeom->GetRef();
                m_pHitAnything->GetOwnerRoom()->AddSound3d(m, v, lResourceIdx, eAudioEvent_NONE, rSender, 0);
            }
            m_iImpactNum--;
        }
        m_fLastHitTime = g_pSysInterface->FrameTime;
    }
}

// 0x0024be48: CRigidBody::CheckCollision4a (1292 bytes)
void CRigidBody::CheckCollision4a(ZCollisionBox *pCollisionBox) {
    V3 x1;
    V3 v1;
    V3 oldx1;
    float m1;
    V3 x2;
    V3 v2;
    V3 oldx2;
    float m2;
    V3 x3;
    V3 v3;
    V3 oldx3;
    float m3;
    V3 x4;
    V3 v4;
    V3 oldx4;
    float m4;
    V3 x5;
    V3 newx5;
    V3 vOldCentroid;
    V3 vOldCentroid_local;
    V3 n;
    V3 diff_local;
    V3 x5_local;
    V3 vP1_global;
    V3 vDiff2;
    SExtendedImpactInfo Impact;
    SVertexRep *pVertexRep;

    m_Particles.GetParticleValues(1, x1, v1, m1, oldx1);
    m_Particles.GetParticleValues(2, x2, v2, m2, oldx2);
    m_Particles.GetParticleValues(3, x3, v3, m3, oldx3);
    m_Particles.GetParticleValues(4, x4, v4, m4, oldx4);
    vOldCentroid[0] = oldx1[0] + oldx2[0] + oldx3[0] + oldx4[0];
    vOldCentroid[1] = oldx1[1] + oldx2[1] + oldx3[1] + oldx4[1];
    vOldCentroid[2] = oldx1[2] + oldx2[2] + oldx3[2] + oldx4[2];
    vscalar(vOldCentroid, 0.25f);
    pCollisionBox->GetLocalPoint(vOldCentroid_local, vOldCentroid);
    Impact.m_HitCache.lIdHi = 0;
    Impact.m_HitCache.lIdLo = 0;
    Impact.m_iColiMaterialDescId = 0;
    Impact.fPercent = 1.0f;
    pVertexRep = m_pVertexReps;
    for (uint32 i = 0; i < m_nNumVertices; i++) {
        V3 edge1;
        V3 edge2;
        vscalar(x5, x1, pVertexRep->c[0]);
        vaddscalar(x5, x2, pVertexRep->c[1]);
        vaddscalar(x5, x3, pVertexRep->c[2]);
        vaddscalar(x5, x4, pVertexRep->c[3]);
        pCollisionBox->GetLocalPoint(x5_local, x5);
        vsub(diff_local, x5_local, vOldCentroid_local);
        if (pCollisionBox->CalcLineCollisionLocal(&Impact, vOldCentroid_local, diff_local, false)) {
            if (Impact.fPercent >= 0.0f) {
                if (Impact.fPercent <= 1.0f) {
                    if (!(m_Status & RIGIDBODY_StatusBit5) || Impact.m_iColiMaterialDescId != WaterMaterialDescID.Value()) {
                        vsub(edge1, Impact.vP2, Impact.vP1);
                        vsub(edge2, Impact.vP3, Impact.vP1);
                        vcross(n, edge2, edge1);
                        if (vnorm(n) < 0.99999f) {
                            zmath::vset(n, 0.0f, 1.0f, 0.0f);
                        }
                        pCollisionBox->GetRootVect(n);
                        pCollisionBox->GetRootPoint(vP1_global, Impact.vP1);
                        vsub(vDiff2, vP1_global, x5);
                        vaddscalar(newx5, x5, n, ZDot(vDiff2, n));
                        AdjustFace2(x1, v1, m1, x2, v2, m2, x3, v3, m3, x4, v4, m4, x5, newx5,
                            pVertexRep->c[0], pVertexRep->c[1], pVertexRep->c[2], pVertexRep->c[3],
                            pVertexRep->fQuadSum);
                    }
                    m_pHitAnything = Impact.pBaseGeom;
                    m_iColiMaterialDescId = Impact.m_iColiMaterialDescId;
                    PlaySound();
                }
            }
        }
        pVertexRep++;
    }
    Particle *pParticles = m_Particles.GetParticles();
    vcopy(pParticles[1].x, x1);
    vcopy(pParticles[1].v, v1);
    vcopy(pParticles[2].x, x2);
    vcopy(pParticles[2].v, v2);
    vcopy(pParticles[3].x, x3);
    vcopy(pParticles[3].v, v3);
    vcopy(pParticles[4].x, x4);
    vcopy(pParticles[4].v, v4);
}

// 0x0024c354: CRigidBody::CheckCollision4b (988 bytes)
void CRigidBody::CheckCollision4b(ZCollisionBox *pCollisionBox) {
    V3 x1;
    V3 v1;
    V3 oldx1;
    float m1;
    V3 x2;
    V3 v2;
    V3 oldx2;
    float m2;
    V3 x3;
    V3 v3;
    V3 oldx3;
    float m3;
    V3 x4;
    V3 v4;
    V3 oldx4;
    float m4;
    V3 vCentroid;
    V3 vCentroid_local;
    V3 centroid_ok_local;
    V3 diff_local;
    SExtendedImpactInfo Impact;
    V3 diff;

    m_Particles.GetParticleValues(1, x1, v1, m1, oldx1);
    m_Particles.GetParticleValues(2, x2, v2, m2, oldx2);
    m_Particles.GetParticleValues(3, x3, v3, m3, oldx3);
    m_Particles.GetParticleValues(4, x4, v4, m4, oldx4);
    vCentroid[0] = x1[0] + x2[0] + x3[0] + x4[0];
    vCentroid[1] = x1[1] + x2[1] + x3[1] + x4[1];
    vCentroid[2] = x1[2] + x2[2] + x3[2] + x4[2];
    vscalar(vCentroid, 0.25f);
    pCollisionBox->GetLocalPoint(vCentroid_local, vCentroid);
    Impact.fPercent = 1.0f;
    Impact.m_HitCache.lIdHi = 0;
    Impact.m_HitCache.lIdLo = 0;
    Impact.m_iColiMaterialDescId = 0;
    pCollisionBox->GetLocalPoint(centroid_ok_local, m_Centroid);
    vsub(diff_local, vCentroid_local, centroid_ok_local);
    if (pCollisionBox->CalcLineCollisionLocal(&Impact, centroid_ok_local, diff_local, false)) {
        if (Impact.fPercent >= 0.0f && Impact.fPercent <= 1.0f) {
            if (!(m_Status & RIGIDBODY_StatusBit5) || Impact.m_iColiMaterialDescId != WaterMaterialDescID.Value()) {
                vsub(diff, m_Centroid, vCentroid);
                vadd(x1, diff);
                vadd(x2, diff);
                vadd(x3, diff);
                vadd(x4, diff);
                Particle *pParticles = m_Particles.GetParticles();
                vcopy(pParticles[1].x, x1);
                vcopy(pParticles[1].v, v1);
                vcopy(pParticles[2].x, x2);
                vcopy(pParticles[2].v, v2);
                vcopy(pParticles[3].x, x3);
                vcopy(pParticles[3].v, v3);
                vcopy(pParticles[4].x, x4);
                vcopy(pParticles[4].v, v4);
            }
            m_pHitAnything = Impact.pBaseGeom;
            m_iColiMaterialDescId = Impact.m_iColiMaterialDescId;
            PlaySound();
        }
    } else {
        vcopy(m_Centroid, vCentroid);
    }
}

// 0x0024c730: CRigidBody::AdjustFace2 (804 bytes)
void CRigidBody::AdjustFace2(float *x1, float *v1, float m1, float *x2, float *v2, float m2,
    float *x3, float *v3, float m3, float *x4, float *v4, float m4, float *x5, float *dest,
    float c1, float c2, float c3, float c4, float fQuadSum) const {
    V3 diff;
    V3 proj_global_norm;
    V3 v5;
    float diff_v_proj;
    V3 v5_norm;
    float v5len;

    vsub(diff, dest, x5);
    vnorm(proj_global_norm, diff);
    vaddscalar(x1, diff, c1 / fQuadSum);
    vaddscalar(x2, diff, c2 / fQuadSum);
    vaddscalar(x3, diff, c3 / fQuadSum);
    vaddscalar(x4, diff, c4 / fQuadSum);
    vscalar(v5, v1, c1);
    vaddscalar(v5, v2, c2);
    vaddscalar(v5, v3, c3);
    vaddscalar(v5, v4, c4);
    diff_v_proj = -ZDot(proj_global_norm, v5);
    if (diff_v_proj > 0.0f) {
        vaddscalar(v1, proj_global_norm, diff_v_proj * c1 / fQuadSum);
        vaddscalar(v2, proj_global_norm, diff_v_proj * c2 / fQuadSum);
        vaddscalar(v3, proj_global_norm, diff_v_proj * c3 / fQuadSum);
        vaddscalar(v4, proj_global_norm, diff_v_proj * c4 / fQuadSum);
        vscalar(v5, v1, c1);
        vaddscalar(v5, v2, c2);
        vaddscalar(v5, v3, c3);
        vaddscalar(v5, v4, c4);
        v5len = vnorm(v5_norm, v5) * -0.5f;
        vaddscalar(v1, v5_norm, v5len * c1 / fQuadSum);
        vaddscalar(v2, v5_norm, v5len * c2 / fQuadSum);
        vaddscalar(v3, v5_norm, v5len * c3 / fQuadSum);
        vaddscalar(v4, v5_norm, v5len * c4 / fQuadSum);
    }
}

// 0x0024ca54: CRigidBody::UpdateElevatorState (588 bytes)
void CRigidBody::UpdateElevatorState() {
    REF rClosestElev = GetHM3GameData()->FindClosestElevator(
        m_pBaseGeom->GetRef(), 1000.0f);
    if (!rClosestElev) {
        m_rContainingElevator = 0;
        return;
    }
    ZGROUP *pElevGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rClosestElev));
    V3 s0;
    V3 v0;
    V3 v1;
    V3 v2;
    M33 m0;
    M33 m1;
    ZELEVATORBOUND *pBound = 0;
    pElevGroup->SendCommand(m_msgGetElevBound, &pBound, 0);
    if (pBound) {
        pBound->GetSize(s0);
        pBound->GetRootTM(m0, v0);
        pBound->GetCen(v0);
        pBound->GetRootPoint(v0);
        s0[1] += 50.0f;
    } else {
        pElevGroup->GetSize(s0);
        pElevGroup->GetRootTM(m0, v0);
        v0[1] += s0[1];
    }
    REF rHatch = 0;
    pElevGroup->SendCommand(m_msgGetHatch, &rHatch, 0);
    if (rHatch && !pBound)
        s0[1] += 100.0f;
    if (m_rContainingElevator && ZAbs(GetElevatorDeltaY()) > 0.0f) {
        s0[0] += 20.0f;
        s0[2] += 20.0f;
    }
    m_pBaseGeom->GetRootTM(m1, v1);
    vsub(v2, v1, v0);
    vmtmul(v2, v2, m0);
    if (ZAbs(v2[0]) <= s0[0] && ZAbs(v2[1]) <= s0[1] && ZAbs(v2[2]) <= s0[2])
        m_rContainingElevator = rClosestElev;
    else
        m_rContainingElevator = 0;
}

// 0x0024cca0: CRigidBody::GetElevatorDeltaY (100 bytes)
float CRigidBody::GetElevatorDeltaY() {
    float deltaY = 0;
    if (m_rContainingElevator) {
        ZGEOM *elevator = ZGEOM::RefToPtr(m_rContainingElevator);
        if (elevator)
            m_pBaseGeom->SendCommand(elevator, m_msgRequestDeltaY, &deltaY);
    }
    return deltaY;
}

// 0x0024cd04: __static_initialization_and_destruction_0 (1880 bytes)

// 0x0024d45c: global constructors keyed to LinkRigidBody (28 bytes)

// 0x0024d478: global destructors keyed to LinkRigidBody (28 bytes)

// 0x004517e4: CRigidBody::GetProperties (12 bytes)
const ZPropertyInfo &CRigidBody::GetProperties() const {
    return Info;
}

// 0x004517f0: ZFactoryProducer<CRigidBody>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CRigidBody>::Create(ZROUTCLASSINFO &);

