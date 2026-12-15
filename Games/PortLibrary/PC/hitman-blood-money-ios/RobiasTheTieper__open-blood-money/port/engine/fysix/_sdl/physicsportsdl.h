#ifndef OPENBLOOD_PORT_PHYSICSPORTSDL_H
#define OPENBLOOD_PORT_PHYSICSPORTSDL_H

// OPENBLOOD_TRACE_FRAMERATE=1 logs, once a second, the time the ragdolls, rigid
// bodies and cloth took and how often each ran, and how fast the pad pans the
// in-game map (physicstracesdl.cpp). It measures what the launcher's PC physics
// costs (docs/guide/enhancements.md) and shows what the frame-rate fixes do
// (docs/guide/frame-rate.md).
enum EPhysicsTrace {
    PHYSICS_TRACE_RAGDOLL,         // CRagdoll2::Move's simulation (time, calls)
    PHYSICS_TRACE_RIGIDBODY,       // CRigidBody::Move (time, calls)
    PHYSICS_TRACE_CLOTH,           // ZCloth::DrawIt's fixed steps (time, steps)
    PHYSICS_TRACE_RAGDOLL_SKIP,    // frames the ragdoll frame guard skipped
    PHYSICS_TRACE_RAGDOLL_ACTIVATE,
    PHYSICS_TRACE_RAGDOLL_REST,    // ragdolls put to rest by their counters
    PHYSICS_TRACE_RIGIDBODY_REST,  // rigid bodies put to rest by their counters
    PHYSICS_TRACE_COUNT
};

// 0 when tracing is off; otherwise a time stamp for PhysicsTraceEnd.
unsigned long long PhysicsTraceBegin();
void PhysicsTraceEnd(int lTrace, unsigned long long lStart);
void PhysicsTraceCount(int lTrace);
// A rigid body set up with this many collision vertices (CRigidBody::Setup2);
// the trace logs its object's name and ref.
void PhysicsTraceVertices(const char *pszName, unsigned long long lRef, unsigned int lVertices);
// One frame of the pad panning the in-game map (CIngameMap::FrameUpdate): the
// horizontal step in units of the map's scale.
void FrameRateTraceMapPan(float fStep);

// The sub-meshes of a part (a ZBaseGeom with a prim) that the game draws as
// solid: shown, the most detailed level, not blended as light, and not on a bone
// the item hides (a custom weapon's parts its upgrades leave off)
// (rigidbodyoverridesdl.cpp). pfnVisit gets each with the decoded mesh; a rigid
// body's hull and the HUD's item silhouettes (itemsilhouettesdl.cpp) read them.
class ZBaseGeom;
struct SPrimDecodeMesh;
struct SPrimDecodeSubMesh;
typedef void (*PortSolidSubMeshVisit)(const SPrimDecodeMesh &Mesh, const SPrimDecodeSubMesh &Sub, void *pContext);
void PortVisitSolidSubMeshes(const ZBaseGeom *pPart, PortSolidSubMeshVisit pfnVisit, void *pContext);

#endif
