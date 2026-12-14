#include "engine/ScriptInterfaces/item_si_helper.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/system/debugbreak.h"
#include "engine/fysix/rigidbody.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/background/Cigs.h"

// 0x00267d04: GetValidItem (100 bytes)
ZItem *GetValidItem(REF rItem) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZItem>(pGeom))
        pGeom = 0;
    return static_cast<ZItem *>(pGeom);
}

// 0x00267d68: GetValidIKLnkObj (100 bytes)
ZLNKWHANDS *GetValidIKLnkObj(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZLNKWHANDS>(pGeom))
        pGeom = 0;
    return static_cast<ZLNKWHANDS *>(pGeom);
}

// 0x00267dcc: SlipItemFromHand (836 bytes)
bool SlipItemFromHand(ZLNKWHANDS *pActor, ZItem *pItem, bool bNoImpactEvent) {
    if (pItem == pActor->GetLHandItem())
        pActor->AttachLHandItem(0);
    else if (pItem == pActor->GetRHandItem())
        pActor->AttachRHandItem(0);
    else {
        ZDebugBreak();
        return false;
    }

    M33 mat;
    V3 pos;
    ZItemTemplate *pItemTemplate;
    uint32 Material[1];
    ZEventBase *pEvent;
    bool bSendImpactEvent[1];
    SRigidBodyVelocity vel;

    if (IsGeomType<ZCigs>(pItem->Parent()))
        return true;
    pItem->GetRootTM(mat, pos);
    pItem->SetItemOwner(0, pActor->GetOwner(false), true, true);
    pItem->SetRootTM(mat, pos);
    pItem->BaseGeom()->CalcMaxMin();
    pItemTemplate = pItem->GetItemTemplate();
    if (pItemTemplate)
        Material[0] = pItemTemplate->GetMaterial();
    pEvent = pItem->AddEvent("ZGEOM_QRigidBody");
    if (pItemTemplate)
        pEvent->Call(ZEventBase::ROUTCASE_Command, Material,
            g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
    if (!bNoImpactEvent)
        bSendImpactEvent[0] = pItemTemplate ? pItemTemplate->GetSendImpactEvent() : 1;
    else
        bSendImpactEvent[0] = false;
    if (!bSendImpactEvent[0])
        pEvent->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent,
            g_pEngineData->RegisterZMsg("SendImpactEvent", 0, 0, 0));
    pItem->GetRootTM(vel.m_mOldMat, vel.m_vOldPos);
    mcpy(vel.m_mMat, vel.m_mOldMat);
    vcopy(vel.m_vPos, vel.m_vOldPos);
    float fTime = g_pSysInterface->FrameTime - g_pSysInterface->PreFrameTime;
    float fFallTime = fTime * fTime;
    vel.m_fTime = fFallTime;
    V3 down;
    vsetzero(down);
    down[1] = -4.9f;
    vaddscalar(vel.m_vPos, down, fFallTime);
    pEvent->Call(ZEventBase::ROUTCASE_Command, &vel,
        g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
    pEvent->Call(ZEventBase::ROUTCASE_Command, 0,
        g_pEngineData->RegisterZMsg("Activate", 0, 0, 0));
    return true;
}

