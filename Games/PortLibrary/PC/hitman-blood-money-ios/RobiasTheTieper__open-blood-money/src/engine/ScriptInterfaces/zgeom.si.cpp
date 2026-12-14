#include "engine/ScriptInterfaces/zgeom.si.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/zstdlib/zmath.h"

// 0x0026cdd8: GetGeom (100 bytes)
ZGEOM *GetGeom(REF Ref) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZGEOM>(pGeom))
        pGeom = 0;
    return pGeom;
}

// 0x0026ce3c: Zgeom__Getsize (104 bytes)
v3 Zgeom__Getsize(REF Ref) {
    ZGEOM *pGeom = GetGeom(Ref);
    v3 size;
    if (pGeom)
        pGeom->GetSize(&size.x);
    else {
        size.x = 0.0f;
        size.y = 0.0f;
        size.z = 0.0f;
    }
    return size;
}

// 0x0026cea4: Zgeom__Setposition (100 bytes)
void Zgeom__Setposition(REF Ref, float x, float y, float z) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (pGeom) {
        V3 position;
        position[0] = x;
        position[1] = y;
        position[2] = z;
        pGeom->SetWorldPosition(position);
    }
}

// 0x0026cf08: Zgeom__Getposition (104 bytes)
v3 Zgeom__Getposition(REF Ref) {
    ZGEOM *pGeom = GetGeom(Ref);
    v3 position;
    if (pGeom)
        pGeom->GetWorldPosition(&position.x);
    else {
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
    }
    return position;
}

// 0x0026cf70: Zgeom__Getlocalpoint (64 bytes)
void Zgeom__Getlocalpoint(REF Ref, v3 &pos) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (pGeom)
        pGeom->GetLocalPoint(&pos.x);
}

// 0x0026cfb0: Zgeom__Getposdir (136 bytes)
void Zgeom__Getposdir(REF Ref, v3 &pos, v3 &dir) {
    ZGEOM *pGeomObj = GetGeom(Ref);
    M33 m;
    if (pGeomObj) {
        pGeomObj->GetRootTM(m, &pos.x);
        dir.x = m[0];
        dir.y = m[1];
        dir.z = m[2];
    } else {
        zmath::vset(&dir.x, 0.0f, 0.0f, 1.0f);
        zmath::vset(&pos.x, 0.0f, 0.0f, 0.0f);
    }
}

// 0x0026d038: Zgeom__Setposdir (172 bytes)
void Zgeom__Setposdir(REF Ref, v3 &pos, v3 &dir) {
    ZGEOM *pGeomObj = GetGeom(Ref);
    if (pGeomObj && !IsGeomType<ZActor>(pGeomObj)) {
        M33 m;
        V3 v;
        zmath::vset(v, 0.0f, 1.0f, 0.0f);
        createmat(m, &dir.x, v);
        pGeomObj->SetRootTM(m, &pos.x);
    }
}

// 0x0026d0e4: Zgeom__Getclosestposdirinbox (268 bytes)
unsigned char Zgeom__Getclosestposdirinbox(REF Ref, REF rCage, REF rObj, float dist, v3 &boxPos, v3 &boxDir) {
    ZGEOM *pBoxGeom = GetGeom(rCage);
    ZGEOM *pTarget = GetGeom(rObj);
    unsigned char result = 0;
    if (pTarget != 0 && pBoxGeom != 0) {
        if (!IsGeomType<ZBoxPrimitive>(pBoxGeom))
            return result;
        V3 vTarget;
        vreset(vTarget);
        pTarget->GetRootPoint(vTarget);
        ZBoxPrimitive *pCageGeom = static_cast<ZBoxPrimitive *>(ZGEOM::RefToPtr(rCage));
        pCageGeom->GetLocalPoint(vTarget);
        result = pCageGeom->GetClosestPosDirInBox(vTarget, dist, &boxPos.x, &boxDir.x);
        return result;
    }
    return result;
}

// 0x0026d1f0: Zgeom__Getdistancetoobject (96 bytes)
float Zgeom__Getdistancetoobject(REF Ref, REF rObject) {
    ZGEOM *pGeom = GetGeom(Ref);
    ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
    if (pGeom && pObject)
        return pGeom->GetDistanceToObject(pObject);
    return 0.0f;
}

// 0x0026d250: Zgeom__Getdistancetopos (72 bytes)
float Zgeom__Getdistancetopos(REF Ref, v3 pos) {
    ZGEOM *pGeom = GetGeom(Ref);
    float distance = 0.0f;
    if (pGeom)
        distance = pGeom->GetDistanceToPos(&pos.x);
    return distance;
}

// 0x0026d298: Zgeom__Hascontroller (76 bytes)
unsigned char Zgeom__Hascontroller(REF Ref, const char *name) {
    ZGEOM *pGeom = GetGeom(Ref);
    ZEventBase *pController = 0;
    if (pGeom)
        pController = pGeom->FindEvent(name);
    return pController != 0;
}

// 0x0026d2e4: Zgeom__Getcontroller (84 bytes)
REF Zgeom__Getcontroller(REF Ref, const char *name) {
    ZGEOM *pGeom = GetGeom(Ref);
    ZEventBase *pController = 0;
    if (pGeom)
        pController = pGeom->FindEvent(name);
    REF rController = 0;
    if (pController)
        rController = pController->m_Ref;
    return rController;
}

// 0x0026d338: Zgeom__Getangletoobject (60 bytes)
float Zgeom__Getangletoobject(REF Ref, REF rObj) {
    ZGEOM *pGeom = GetGeom(Ref);
    float angle = 0.0f;
    if (pGeom && rObj)
        angle = pGeom->GetAngleToObject(rObj);
    return angle;
}

// 0x0026d374: Zgeom__Getangletodir (72 bytes)
float Zgeom__Getangletodir(REF Ref, v3 dir) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (!pGeom)
        return 0.0f;
    return pGeom->GetAngleToDir(&dir.x);
}

// 0x0026d3bc: Zgeom__Getangletogeomdir (60 bytes)
float Zgeom__Getangletogeomdir(REF Ref, REF rObj) {
    ZGEOM *pGeom = GetGeom(Ref);
    float angle = 0.0f;
    if (pGeom && rObj)
        angle = pGeom->GetAngleToGeomDir(rObj);
    return angle;
}

// 0x0026d3f8: Zgeom__Copyobjectposdir (112 bytes)
void Zgeom__Copyobjectposdir(REF Ref, REF rSource) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    ZGEOM *pSourceGeom = ZGEOM::RefToPtr(rSource);
    if (pThisGeom && pSourceGeom) {
        M33 m;
        V3 v;
        pSourceGeom->GetRootTM(m, v);
        pThisGeom->SetRootTM(m, v);
    }
}

// 0x0026d468: Zgeom__Copyobjectpos (140 bytes)
void Zgeom__Copyobjectpos(REF Ref, REF rSource) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    ZGEOM *pSourceGeom = ZGEOM::RefToPtr(rSource);
    if (pSourceGeom && pThisGeom) {
        M33 m;
        M33 m1;
        V3 v;
        V3 v1;
        pSourceGeom->GetRootTM(m, v);
        pThisGeom->GetRootTM(m1, v1);
        pThisGeom->SetRootTM(m1, v);
    }
}

// 0x0026d4f4: Zgeom__Copyobjectdir (128 bytes)
void Zgeom__Copyobjectdir(REF Ref, REF rSource) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    ZGEOM *pSourceGeom = ZGEOM::RefToPtr(rSource);
    if (pThisGeom && pSourceGeom) {
        M33 m;
        M33 m1;
        V3 v;
        V3 v1;
        pSourceGeom->GetRootTM(m, v);
        pThisGeom->GetRootTM(m1, v1);
        pThisGeom->SetRootTM(m, v1);
    }
}

// 0x0026d574: Zgeom__Getobjectrelpos (160 bytes)
v3 Zgeom__Getobjectrelpos(REF Ref, float x, float y, float z) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    V3 v0;
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
    if (pThisGeom)
        pThisGeom->GetRootPoint(v0);
    v3 vRet;
    vRet.x = v0[0];
    vRet.y = v0[1];
    vRet.z = v0[2];
    return vRet;
}

// 0x0026d614: Zgeom__Checkworldpointinside (132 bytes)
unsigned char Zgeom__Checkworldpointinside(REF Ref, v3 p) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    V3 v;
    zmath::vset(v, p.x, p.y, p.z);
    pThisGeom->GetLocalPoint(v);
    return pThisGeom->CheckPointInside(v, 0.0f);
}

// 0x0026d698: Zgeom__Isinview (44 bytes)
// The shipped interface leaves the flag in a full word: a one-byte return
// adds an `andi 0xff` narrowing that the reference does not contain.
int Zgeom__Isinview(REF Ref) {
    ZGEOM *pThisGeom = GetGeom(Ref);
    int control = pThisGeom->m_pBaseGeom->m_lControl;
    return (control >> 12) & 1;
}

// 0x0026d6c4: Zgeom__Printname (28 bytes)
// The reference frame carries a 0x80-byte local slot that the shipped code
// never references; pinned GCC retains such a declared array and, because of
// it, emits the normal call instead of a sibling tail call. The original
// local's name and debug purpose are not recoverable.
void Zgeom__Printname(REF Ref) {
    unsigned char unreferencedFrameBuffer[128];
    GetGeom(Ref);
}

// 0x0026d6e0: Zgeom__Getdistancetoitem (124 bytes)
float Zgeom__Getdistancetoitem(REF Ref, REF rItem) {
    ZGEOM *pGeomObj = GetGeom(Ref);
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    float distance = 0.0f;
    if (pGeomObj && pItem) {
        M33 m;
        V3 v;
        pItem->GetMainItemRootTM(m, v);
        pGeomObj->GetLocalPoint(v);
        distance = vdist(v, pGeomObj->m_pBaseGeom->Cen());
    }
    return distance;
}

// 0x0026d75c: Zgeom__Makeinactive (52 bytes)
void Zgeom__Makeinactive(REF Ref) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (pGeom)
        pGeom->MakeInactive();
}

// 0x0026d790: Zgeom__Makeactive (120 bytes)
void Zgeom__Makeactive(REF Ref) {
    ZGROUP *pGroup = static_cast<ZGROUP *>(GetGeom(Ref));
    if (pGroup) {
        if (IsGeomType<ZGROUP>(pGroup))
            pGroup->MakeActiveRecursive();
        else
            pGroup->MakeActive();
    }
}

// 0x0026d808: Zgeom__Hide (68 bytes)
void Zgeom__Hide(REF Ref, unsigned char bValue) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (pGeom)
        pGeom->Hide(bValue);
}

// 0x0026d84c: Zgeom__Getcurrentroom (56 bytes)
REF Zgeom__Getcurrentroom(REF Ref) {
    ZGEOM *pGeom = GetGeom(Ref);
    if (pGeom)
        return pGeom->m_pBaseGeom->GetOwnerRoom()->GetRef();
    return 0;
}

// 0x0026d884: Zgeom__Numberofexitsfromgeomscurrentroom (48 bytes)
int Zgeom__Numberofexitsfromgeomscurrentroom(REF Ref, REF rGeom) {
    ZGEOM *pGeom = GetGeom(rGeom);
    if (pGeom)
        return pGeom->m_pBaseGeom->GetOwnerRoom()->m_lNrExits;
    return 0;
}

