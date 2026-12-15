#include "engine/ScriptInterfaces/scene.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/boids/clients/human.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"

// Data the "FriskAccessDenied" command exchanges with the frisk box.
struct sQuery {
    REF rTarget;
    int32 iDenied;
};

// 0x0026b208: Scene__Setobjectposition (100 bytes)
void Scene__Setobjectposition(REF rObj, float x, float y, float z) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rObj);
    if (pObject) {
        V3 position;
        position[0] = x;
        position[1] = y;
        position[2] = z;
        pObject->SetWorldPosition(position);
    }
}

// 0x0026b26c: Scene__Setobjectpositionv3 (76 bytes)
void Scene__Setobjectpositionv3(REF rObj, v3 pos) {
    ZGEOM *pGeomObj = ZGEOM::RefToPtr(rObj);
    if (pGeomObj != 0)
        pGeomObj->SetWorldPosition(&pos.x);
}

// 0x0026b2b8: Scene__Getobjectposition (108 bytes)
v3 Scene__Getobjectposition(REF rObj) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rObj);
    v3 worldPosition;
    if (pObject == 0) {
        worldPosition.x = 0.0f;
        worldPosition.y = 0.0f;
        worldPosition.z = 0.0f;
    } else {
        pObject->GetWorldPosition(&worldPosition.x);
    }
    return worldPosition;
}

// 0x0026b324: Scene__Getgeomsinsidebox (332 bytes)
int Scene__Getgeomsinsidebox(REF rBox, REF &GeomArray, int capacity, unsigned char bStatic, unsigned char bDynamic) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rBox);
    if (pGeom == 0 || !IsGeomType<ZBoxPrimitive>(pGeom))
        return 0;
    ZBoxPrimitive *pBox = static_cast<ZBoxPrimitive *>(pGeom);
    V3 vPos;
    V3 vSize;
    M33 mat;
    pBox->GetRootTM(mat, vPos);
    pBox->GetSize(vSize);
    ZBaseGeom *pBaseGeoms[32];
    int iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        pBaseGeoms, pBaseGeoms + 32, GT_StdObjs, mat, vPos, vSize, BASEGEOM_ColiBits, bStatic != 0, bDynamic != 0, true);
    int limit = capacity;
    if (iNumGeoms < capacity)
        limit = iNumGeoms;
    for (int indx = 0; indx < limit; indx++)
        (&GeomArray)[indx] = pBaseGeoms[indx]->GetRef();
    return limit;
}

// 0x0026b470: Scene__Getactorsinbox (396 bytes)
int Scene__Getactorsinbox(REF rBox, REF &ActorArray, int capacity) {
    if (capacity <= 0)
        return 0;
    ZBoxPrimitive *pBox = static_cast<ZBoxPrimitive *>(ZGEOM::RefToPtr(rBox));
    if (!pBox || !IsGeomType<ZBoxPrimitive>(pBox))
        return 0;
    ZLIST *pList = g_pGameData->GetTrackLinkObjectList();
    if (!pList)
        return 0;
    int indx = 0;
    if (pList->m_pZList) {
        RefRun RRun;
        pList->m_pZList->RunInitNxtRef(&RRun);
        for (REF rActor = pList->m_pZList->RunNxtRef(&RRun); RRun._RunPtr; rActor = pList->m_pZList->RunNxtRef(&RRun)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
            if (pGeom) {
                V3 pos;
                vset(pos, 0.0f, 0.0f, 0.0f);
                pGeom->GetRootPoint(pos);
                pBox->GetLocalPoint(pos);
                if (pBox->CheckPointInside(pos, 0.0f)) {
                    (&ActorArray)[indx] = rActor;
                    indx++;
                    if (indx == capacity)
                        break;
                }
            }
        }
    }
    return indx;
}

// 0x0026b5fc: Scene__Isbox (88 bytes)
unsigned char Scene__Isbox(REF rBox) {
    ZGEOM *pGeomObj = ZGEOM::RefToPtr(rBox);
    return pGeomObj != 0 && IsGeomType<ZBoxPrimitive>(pGeomObj);
}

// 0x0026b654: Scene__Isposinsidebox (164 bytes)
unsigned char Scene__Isposinsidebox(REF rBox, v3 pos) {
    ZGEOM *pGeomObj = ZGEOM::RefToPtr(rBox);
    if (pGeomObj == 0)
        return false;
    if (!IsGeomType<ZBoxPrimitive>(pGeomObj))
        return false;
    pGeomObj->GetLocalPoint(&pos.x);
    return pGeomObj->CheckPointInside(&pos.x, 0.0f);
}

// 0x0026b6f8: Scene__Getposinbox (228 bytes)
v3 Scene__Getposinbox(REF rBox) {
    v3 r;
    ZGEOM *pGeomObj = ZGEOM::RefToPtr(rBox);
    V3 pos;
    if (pGeomObj == 0) {
        r.x = 0.0f;
        r.y = 0.0f;
        r.z = 0.0f;
        return r;
    }
    if (IsGeomType<ZBoxPrimitive>(pGeomObj))
        static_cast<ZBoxPrimitive *>(pGeomObj)->CalcPositionInBox(pos);
    else
        pGeomObj->GetWorldPosition(pos);
    r.x = pos[0];
    r.y = pos[1];
    r.z = pos[2];
    return r;
}

// 0x0026b7dc: Scene__Setscale (152 bytes)
void Scene__Setscale(REF rBox, float x, float y, float z) {
    ZGEOM *pGeomObj = ZGEOM::RefToPtr(rBox);
    if (pGeomObj != 0 && IsGeomType<ZBoxPrimitive>(pGeomObj))
        static_cast<ZBoxPrimitive *>(pGeomObj)->Setscale(x, y, z);
}

// 0x0026b874: Scene__Objecthascontroller (76 bytes)
unsigned char Scene__Objecthascontroller(REF geom, const char *name) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(geom);
    ZEventBase *pController = 0;
    if (pGeom)
        pController = pGeom->FindEvent(name);
    return pController != 0;
}

// 0x0026b8c0: Scene__Getcontrolleronobject (84 bytes)
REF Scene__Getcontrolleronobject(REF geom, const char *name) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(geom);
    ZEventBase *pController = 0;
    if (pGeom)
        pController = pGeom->FindEvent(name);
    REF rController = 0;
    if (pController)
        rController = pController->m_Ref;
    return rController;
}

// 0x0026b914: Scene__Getdistancebetweenobjects (164 bytes)
float Scene__Getdistancebetweenobjects(REF object1, REF object2) {
    ZGEOM *pGeom1 = ZGEOM::RefToPtr(object1);
    if (pGeom1 == 0)
        return 1e38f;
    ZGEOM *pGeom2 = ZGEOM::RefToPtr(object2);
    if (pGeom2 == 0)
        return 1e38f;
    V3 v1;
    V3 v2;
    vset(v1, 0.0f, 0.0f, 0.0f);
    vset(v2, 0.0f, 0.0f, 0.0f);
    pGeom1->GetRootPoint(v1);
    pGeom2->GetRootPoint(v2);
    return vdist(v1, v2);
}

// 0x0026b9b8: Scene__Getdistbetweenobjectandpos (292 bytes)
float Scene__Getdistbetweenobjectandpos(REF object1, v3 vPos) {
    V3 v1;
    V3 v2;
    ZGEOM *pGeom1 = ZGEOM::RefToPtr(object1);
    if (pGeom1 == 0)
        return 1e38f;
    vset(v1, 0.0f, 0.0f, 0.0f);
    pGeom1->GetRootPoint(v1);
    if (IsGeomType<ZActor>(pGeom1)) {
        ZHumanBoid *pBoid = static_cast<ZActor *>(pGeom1)->m_pkBoid;
        if (pBoid->m_Weight != 0.0f && pBoid->m_Weight != 2.0f) {
            v1[0] -= pBoid->m_Displacement[0];
            v1[2] -= pBoid->m_Displacement[1];
        }
    }
    vcopy(v2, &vPos.x);
    return vdist(v1, v2);
}

// 0x0026badc: Scene__Getdistbetweenobjectandpos2D (152 bytes)
float Scene__Getdistbetweenobjectandpos2D(REF object1, v3 vPos) {
    V3 v1;
    V3 v2;
    ZGEOM *pGeom1 = ZGEOM::RefToPtr(object1);
    if (pGeom1 == 0)
        return 1e38f;
    vset(v1, 0.0f, 0.0f, 0.0f);
    vcopy(v2, &vPos.x);
    pGeom1->GetRootPoint(v1);
    v1[1] = v2[1];
    return vdist(v1, v2);
}

// 0x0026bb74: Scene__Getnumofaccessdenies (144 bytes)
int Scene__Getnumofaccessdenies(REF rFriskBox, REF rFriskTarget) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rFriskBox);
    if (pGeom == 0)
        return 0;
    sQuery q;
    q.rTarget = rFriskTarget;
    q.iDenied = 0;
    pGeom->SendCommand(g_pEngineData->RegisterZMsg("FriskAccessDenied", 0, 0, 0), &q, 0);
    return q.iDenied;
}

// 0x0026bc04: Scene__Makeinactive (44 bytes)
void Scene__Makeinactive(REF rObj) {
    ZGEOM::RefToPtr(rObj)->MakeInactive();
}

// 0x0026bc30: Scene__Makeactive (44 bytes)
void Scene__Makeactive(REF rObj) {
    ZGEOM::RefToPtr(rObj)->MakeActive();
}

// 0x0026bc5c: Scene__Getdoorstatus (132 bytes)
int Scene__Getdoorstatus(REF rDoor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rDoor);
    int status = -1;
    if (pGeom != 0)
        pGeom->SendCommand(g_pEngineData->RegisterZMsg("DoorStatus", 0, 0, 0), &status, 0);
    return status;
}

// 0x0026bce0: Scene__Getparent (56 bytes)
REF Scene__Getparent(REF rGeom) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
    if (pGeom == 0) {
        return 0;
    }
    return pGeom->m_pBaseGeom->ParentGroup()->GetRef();
}

// 0x0026bd18: Scene__Isshattered (164 bytes)
unsigned char Scene__Isshattered(REF rShatterGroup) {
    ZGEOM *pTemp = ZGEOM::RefToPtr(rShatterGroup);
    if (pTemp != 0 && IsGeomType<ZGROUP>(pTemp)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rShatterGroup);
        if (pGeom != 0) {
            ZGEOM *pDelete = static_cast<ZGROUP *>(pGeom)->FindGeom("Delete", 0);
            if (pDelete != 0) {
                return pDelete->m_pBaseGeom->IsHidden();
            }
        }
    }
    return false;
}

// 0x0026bdbc: Scene__Isground (80 bytes)
unsigned char Scene__Isground(REF rGeom) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
    return pGeom != 0 && striwcmp(pGeom->Name(), "*Ground*") == 0;
}

// 0x0026be0c: Scene__Setnoiselevel (116 bytes)
unsigned char Scene__Setnoiselevel(REF rRoom, int iNoiseLevel) {
    ZROOM *pRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(rRoom));
    if (pRoom == 0 || !IsGeomType<ZROOM>(pRoom))
        return false;
    pRoom->m_eNoiseLevel = static_cast<ENoiseLevel>(iNoiseLevel);
    return true;
}

// 0x0026be80: Scene__Getnoiselevel (96 bytes)
int Scene__Getnoiselevel(REF rRoom) {
    ZROOM *pRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(rRoom));
    if (pRoom == 0 || !IsGeomType<ZROOM>(pRoom))
        return -1;
    return pRoom->m_eNoiseLevel;
}

// 0x0026bee0: Scene__Getisinoutsidelocation (64 bytes)
unsigned char Scene__Getisinoutsidelocation(REF rGeom) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
    if (pGeom != 0) {
        ZROOM *pRoom = pGeom->m_pBaseGeom->GetOwnerRoom();
        if (pRoom != 0) {
            return pRoom->m_eLocationState == eOUTSIDE;
        }
    }
    return false;
}

