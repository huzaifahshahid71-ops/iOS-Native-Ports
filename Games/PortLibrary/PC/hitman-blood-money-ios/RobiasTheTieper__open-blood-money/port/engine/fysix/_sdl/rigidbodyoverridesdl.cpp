// The rigid bodies' port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md):
// - above 30 frames a second, the counters CRigidBody::FrameUpdate and Move step
//   once a frame (the rest test, the timeout, the speed average) count per 1/30 s
//   (docs/guide/frame-rate.md);
// - with the launcher's PC physics, the PC version's 4 relaxation passes in Move
//   and up to 500 real mesh vertices per body instead of the 8 corners of each
//   bounding box (docs/guide/enhancements.md).
#include "engine/system/_ps2/dot.h"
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
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/geomsextend/zlnkobj.h"
#include <SDL3/SDL.h>

namespace {
// CRigidBody::AddVertex and GetVertices keep at most 80 vertices on the PS2 and
// 500 on the PC (0x5728a0, 0x5740b0).
const uint32 PS2_RIGIDBODY_VERTICES = 80;
const uint32 PC_RIGIDBODY_VERTICES = 500;

uint32 RigidBodyMaxVertices()
{
    return Settings().bPcPhysics ? PC_RIGIDBODY_VERTICES : PS2_RIGIDBODY_VERTICES;
}

// ZCollisionPS2::GetStripsFromPrim's float VerticesUnpack[2048]: four floats a
// vertex.
const uint32 STRIPS_UNPACK_VERTICES = 2048 / 4;

// Whether GetStripsFromPrim can read LPRIM: it has prim data, and every
// sub-prim unpacks into the function's buffer.
bool PrimStripsFitUnpackBuffer(uint32 lPrim)
{
    const ZPrimControlBase *pControl = g_pRenderDll->m_pPrimControl;
    // A shard (ZShatter) can have no prim; GetStripsFromPrim would read through
    // the null pointer GetPrimData gives for it.
    const SPrimStripsPS2 *pStrips = lPrim ? static_cast<const SPrimStripsPS2 *>(pControl->GetPrimData(lPrim)) : 0;
    if (!pStrips)
        return false;
    if (pStrips->lType != PRIMTYPE_STRIPS && pStrips->lType != PRIMTYPE_STRIPS_DOT3)
        return true;
    while (pStrips) {
        const ZPrimChunk *pPrimChunks = static_cast<const ZPrimChunk *>(pControl->GetPrimData(pStrips->lPrimChunks));
        uint32 lElems = 0;
        for (uint32 a = 0; a != pStrips->lNrChunks; a++)
            lElems += pPrimChunks[a].m_lNrElems;
        if (lElems > STRIPS_UNPACK_VERTICES || pStrips->lNrEntries > STRIPS_UNPACK_VERTICES)
            return false;
        pStrips = pStrips->lNextPrim
            ? static_cast<const SPrimStripsPS2 *>(pControl->GetPrimData(pStrips->lNextPrim))
            : 0;
    }
    return true;
}

} // namespace

void PortVisitSolidSubMeshes(const ZBaseGeom *pPart, PortSolidSubMeshVisit pfnVisit, void *pContext)
{
    const uint32 lPrim = pPart->GetPrimHandle();
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQuery(lPrim, &Sizes) || !Sizes.lNrSubMeshes || !Sizes.lNrVertices || !Sizes.lNrIndices)
        return;
    SPrimDecodeMesh Mesh;
    SDL_zero(Mesh);
    Mesh.Capacity = Sizes;
    Mesh.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(SDL_calloc(Sizes.lNrSubMeshes, sizeof(SPrimDecodeSubMesh)));
    Mesh.pVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(Sizes.lNrVertices, sizeof(SPrimDecodeVertex)));
    Mesh.pIndices = static_cast<uint16 *>(SDL_calloc(Sizes.lNrIndices, sizeof(uint16)));
    Mesh.pKeyVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(Sizes.lNrKeyVertices ? Sizes.lNrKeyVertices : 1, sizeof(SPrimDecodeVertex)));
    uint32 lHiddenBones = 0;
    ZGEOM *pGeom = pPart->GetGeom();
    if (pGeom && IsGeomType<ZLNKOBJ>(pGeom)) {
        ZBoneModifyBase *pBones = static_cast<ZLNKOBJ *>(pGeom)->GetBoneModifier();
        lHiddenBones = pBones ? pBones->GetHiddenBoneIds() : 0;
    }
    if (Mesh.pSubMeshes && Mesh.pVertices && Mesh.pIndices && Mesh.pKeyVertices && PrimDecode(lPrim, &Mesh)) {
        for (uint32 s = 0; s != Mesh.Used.lNrSubMeshes; s++) {
            const SPrimDecodeSubMesh &Sub = Mesh.pSubMeshes[s];
            if ((Sub.lFlags & PRIMDECODE_HIDDEN) || !(Sub.lLODControl & 1u))
                continue;
            // Light rather than matter: a laser's beam and dot, a lens's
            // glint.
            if (Sub.lDrawMode & (PRIMDRAWMODE_ADDITIVE | PRIMDRAWMODE_UNLIT_ADDITIVE | PRIMDRAWMODE_SUBTRACTIVE | PRIMDRAWMODE_MULTIPLY))
                continue;
            if ((Sub.lFlags & PRIMDECODE_RIGID_BONE) && Sub.lRigidBoneId < 32 && (lHiddenBones & (1u << Sub.lRigidBoneId)))
                continue;
            pfnVisit(Mesh, Sub, pContext);
        }
    }
    SDL_free(Mesh.pSubMeshes);
    SDL_free(Mesh.pVertices);
    SDL_free(Mesh.pIndices);
    SDL_free(Mesh.pKeyVertices);
}

namespace {
struct SBoneStripPoints {
    float *pPoints;
    uint32 lNrPoints;
};

void BoneStripPointsVisit(const SPrimDecodeMesh &Mesh, const SPrimDecodeSubMesh &Sub, void *pContext)
{
    SBoneStripPoints *pOut = static_cast<SBoneStripPoints *>(pContext);
    if (!pOut->pPoints)
        pOut->pPoints = static_cast<float *>(SDL_malloc(Mesh.Capacity.lNrVertices * 3 * sizeof(float)));
    if (!pOut->pPoints)
        return;
    for (uint32 v = 0; v != Sub.lNrVertices && Sub.lFirstVertex + v < Mesh.Used.lNrVertices; v++) {
        vcopy(&pOut->pPoints[pOut->lNrPoints * 3], Mesh.pVertices[Sub.lFirstVertex + v].vPosition);
        pOut->lNrPoints++;
    }
}

// The vertices of the solid sub-meshes of a bone-strip part
// (PortVisitSolidSubMeshes), in the part's frame; SDL_free them.
float *BoneStripPoints(const ZBaseGeom *pPart, uint32 *plNrPoints)
{
    SBoneStripPoints Out;
    Out.pPoints = 0;
    Out.lNrPoints = 0;
    PortVisitSolidSubMeshes(pPart, BoneStripPointsVisit, &Out);
    *plNrPoints = Out.lNrPoints;
    if (!Out.lNrPoints) {
        SDL_free(Out.pPoints);
        return 0;
    }
    return Out.pPoints;
}
} // namespace

// Port copy of CRigidBody::Setup2 (src/engine/fysix/rigidbody.cpp, 0x00248fa4).
void CRigidBody::Setup2()
{
    // Port: room for the PC version's 500 vertices (its stack buffer is 0x1770
    // bytes); the PS2 has V3 vertices[80].
    V3 vertices[PC_RIGIDBODY_VERTICES];
    m_Status &= ~RIGIDBODY_Initialized;
    bool bUseBBox = true;
    if (Settings().bPcPhysics) {
        // Port: PC physics, as CRigidBody::Setup2 on the PC (0x574f00): the elevator
        // state first, then the body's real mesh vertices unless it rides an
        // elevator or its group holds an actor.
        UpdateElevatorState();
        bUseBBox = m_rContainingElevator != 0;
        if (IsGeomType<ZGROUP>(GetBaseGeom())) {
            for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(GetBaseGeom())->m_pGroupFirst; pBaseGeom;
                pBaseGeom = pBaseGeom->Next()) {
                if (IsGeomType<ZHM3Actor>(pBaseGeom))
                    bUseBBox = true;
            }
        }
        // PC 0x574fb0: coins set RIGIDBODY_StatusBit5 so they use strip mask 2
        // and pass through water collision surfaces.
        if (IsGeomType<ZItem>(GetBaseGeom())) {
            const char *pszName = m_pBaseGeom->Name();
            if (pszName && stristr(pszName, "Item_Coin"))
                m_Status |= RIGIDBODY_StatusBit5;
        }
    }
    m_nNumVertices = GetVertices(vertices, bUseBBox);
    PhysicsTraceVertices(m_pBaseGeom->Name(), m_pBaseGeom->GetRef(), m_nNumVertices);
    if (m_nNumVertices) {
        InitCentroid(vertices);
        InitParticles();
        InitVertexReps(vertices);
        m_pBaseGeom->m_pBaseGeom->SetControl(0, 32);
        m_Status |= RIGIDBODY_Initialized;
    }
}

// Port copy of CRigidBody::AddVertex (src/engine/fysix/rigidbody.cpp, 0x002492c0).
bool CRigidBody::AddVertex(V3 *pVertices, const float *v0, uint32 &lNumVertices, float fPrecision) const
{
    // Port: 500 with PC physics, as the PC (0x5728a0).
    const uint32 lMaxVertices = RigidBodyMaxVertices();
    if (lNumVertices < lMaxVertices) {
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
    return lNumVertices <= lMaxVertices;
}

// Port copy of CRigidBody::AddVertices (src/engine/fysix/rigidbody.cpp, 0x002493a4).
bool CRigidBody::AddVertices(const ZBaseGeom *pBaseGeom, V3 *pVertices, uint32 &lNumVertices) const
{
    bool res = true;
    // Port: the PC data draws its weapons with bone strips, which
    // GetStripsFromPrim cannot read (it takes plain and dot3 strips only), so a
    // dropped weapon fell back to the bounding box of its part. A rifle dropped
    // muzzle down then stood on the box's end (32 by 28 units under 104 for
    // M01's Custom_AssaultRifle) and stayed standing. The bone strips are
    // decoded instead; their meshes are far over the 500 vertices (7,321 for
    // that rifle), so the body takes the mesh's extreme points in 124
    // directions, an outline of its hull on which the rifle falls over.
    const uint32 lPrim = pBaseGeom->GetPrimHandle();
    const SPrims *pPrim = lPrim ? static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrim)) : 0;
    if (pPrim && pPrim->lType == PRIMTYPE_BONE_STRIPS) {
        uint32 lNrPoints;
        float *pPoints = BoneStripPoints(pBaseGeom, &lNrPoints);
        if (!pPoints)
            return false;
        for (uint32 i = 0; i != lNrPoints; i++) {
            pBaseGeom->GetRootPoint(&pPoints[i * 3]);
            m_pBaseGeom->GetLocalPoint(&pPoints[i * 3]);
        }
        for (int32 x = -2; x <= 2 && res; x++) {
            for (int32 y = -2; y <= 2 && res; y++) {
                for (int32 z = -2; z <= 2 && res; z++) {
                    if (!x && !y && !z)
                        continue;
                    uint32 lBest = 0;
                    float fBest = -1e38f;
                    for (uint32 i = 0; i != lNrPoints; i++) {
                        const float *p = &pPoints[i * 3];
                        const float fAlong = p[0] * x + p[1] * y + p[2] * z;
                        if (fAlong > fBest) {
                            fBest = fAlong;
                            lBest = i;
                        }
                    }
                    res = AddVertex(pVertices, &pPoints[lBest * 3], lNumVertices, 0.001f);
                }
            }
        }
        SDL_free(pPoints);
        return res;
    }
    // Port: the PS2 never reads a body's mesh (Setup2 always asks for the
    // bounding boxes), and ZCollisionPS2::GetStripsFromPrim unpacks each sub-prim
    // into a stack buffer of 512 vertices, which a larger mesh overruns. A mesh
    // that does not fit counts as too large, as one over the vertex limit does.
    if (!PrimStripsFitUnpackBuffer(pBaseGeom->GetPrimHandle()))
        return false;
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

// Port copy of CRigidBody::GetVertices (src/engine/fysix/rigidbody.cpp, 0x00249548).
uint32 CRigidBody::GetVertices(V3 *pVertices, bool bUseBBox) const
{
    uint32 nNumVertices = 0;
    // Port: 500 with PC physics, as the PC (0x5740b0).
    const uint32 lMaxVertices = RigidBodyMaxVertices();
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
                    if (IsGeomType<ZSTDOBJ>(pBaseGeom) && !AddVertices(pBaseGeom, pVertices, nNumVertices)) {
                        nNumVertices = 0;
                        break;
                    }
                }
            } else {
                for (ZBaseGeom *pBaseGeom = GetBaseGeom()->m_pBaseGeom; pBaseGeom;
                    GetBaseGeom()->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                    if (IsGeomType<ZSTDOBJ>(pBaseGeom) && !AddVertices(pBaseGeom, pVertices, nNumVertices)) {
                        nNumVertices = 0;
                        break;
                    }
                }
            }
        }
        if (nNumVertices && nNumVertices <= lMaxVertices)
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
    return nNumVertices <= lMaxVertices ? nNumVertices : 0;
}

// Port copy of CRigidBody::FrameUpdate (src/engine/fysix/rigidbody.cpp, 0x0024a0f0).
void CRigidBody::FrameUpdate()
{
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
    // Port: the PS2 averages the speed once a frame, and Move's speed is the
    // distance of a step over its length squared, so it grows with the frame
    // rate. Above 30 frames a second the sample is scaled back to a 1/30 s frame
    // and the average decays by 0.925 per 1/30 s, so it settles where the PS2's
    // does. The body rests after 17 PS2 frames (0.57 s) of little energy change,
    // which the PS2 measures per frame: the change allowed per frame shrinks
    // with the frame, and the count steps once per 1/30 s.
    const float fFraction = PS2FrameFraction();
    if (PS2FrameRate()) {
        m_fWeightedSpeed *= 0.925f;
        m_fWeightedSpeed += fSpeed;
    } else {
        const float fDecay = PS2FrameDecay(0.925f);
        m_fWeightedSpeed = m_fWeightedSpeed * fDecay + fSpeed * fFraction * ((1.0f - fDecay) / (1.0f - 0.925f));
    }
    const float nrg = KineticEnergy(0);
    if (ZAbs(m_fLastNrg - nrg) < 0.05f * fFraction) {
        if (nrg < 2.0f) {
            if (PS2FrameTick() && ++m_iStopCount >= 17) {
                m_Status &= ~RIGIDBODY_Enabled;
                PhysicsTraceCount(PHYSICS_TRACE_RIGIDBODY_REST);
            }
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

// Port copy of CRigidBody::Move (src/engine/fysix/rigidbody.cpp, 0x0024ad50).
float CRigidBody::Move(float fTimeStep)
{
    const unsigned long long lTraceStart = PhysicsTraceBegin();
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
        // Port: the timeout (1000 PS2 frames, 33 s) counts once per 1/30 s.
        if (PS2FrameTick())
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

    // Port: PC physics relaxes the constraints and collisions 4 times, as the PC
    // (0x575250: iVar8 = 4; do { ... } while (--iVar8)); the PS2 3 times.
    const uint32 lPasses = Settings().bPcPhysics ? 4 : 3;
    for (uint32 ii = 0; ii < lPasses; ii++) {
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
    PhysicsTraceEnd(PHYSICS_TRACE_RIGIDBODY, lTraceStart);
    return fSpeed;
}
