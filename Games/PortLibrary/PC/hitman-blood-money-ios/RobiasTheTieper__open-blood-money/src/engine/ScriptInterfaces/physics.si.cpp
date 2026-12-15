#include "engine/ScriptInterfaces/physics.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "engine/fysix/rigidbody.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"

// 0x0026e784: Physics__Releasebone (220 bytes)
unsigned char Physics__Releasebone(int lRefToBreak, v3 vPos, float fRadius) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(lRefToBreak);
    if (pGeom == 0)
        return 0;

    ZMSG msg = g_pEngineData->RegisterZMsg("Release", 0, 0, 0);
    SBodyGMR data;
    vset(data.dir, 0.0f, 0.0f, 0.0f);
    zmath::vset(data.target, vPos.x, vPos.y, vPos.z);
    data.radius = fRadius;
    pGeom->SendCommand(msg, &data, 0);
    return 1;
}

// 0x0026e860: Physics__Setvelocity (356 bytes)
unsigned char Physics__Setvelocity(int lRefRigidBody, float fXdeg, float fYdeg, float fZdeg, v3 vVelocity) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(lRefRigidBody);
    if (pGeom == 0)
        return 0;

    SRigidBodyVelocity data;
    mreset(data.m_mOldMat);
    vset(data.m_vOldPos, 0.0f, 0.0f, 0.0f);
    zmath::vset(data.m_vPos, vVelocity.x, vVelocity.y, vVelocity.z);
    mreset(data.m_mMat);
    mrotaxis(fXdeg, 1.0f, 0.0f, 0.0f, data.m_mMat);
    mrotaxis(fYdeg, 0.0f, 1.0f, 0.0f, data.m_mMat);
    mrotaxis(fZdeg, 0.0f, 0.0f, 1.0f, data.m_mMat);
    ZMSG msg = g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0);
    pGeom->SendCommand(msg, &data, 0);
    return 1;
}
