#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/zshotactivate.h"
#include "engine/zstdlib/zmessage.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/allocmany.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/eventsbase/coli.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/background/lightflicker.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/background/lightswitch.h"

template <> ZItemWeapon *geom_cast<ZItemWeapon>(ZGEOM *pObj);
template <> ZItemWeapon *ref_cast<ZItemWeapon>(REF ref);

uint32 Link_ZShotActivate;
ZMSG ZShotPenetrate::s_msgCanPenetrate = 0;

ZROUTCLASSINFO ZSTDOBJ_ShotActivate_ClassInfo("ZSTDOBJ_ShotActivate", sizeof(ZShotActivate), 0, "ShotActivate", "ZSTDOBJ", 0, 0, 0);
ZFactoryProducer<ZShotActivate> ZShotActivate_Producer("ZSTDOBJ_ShotActivate",
    ZSTDOBJ_ShotActivate_ClassInfo);
ZFactoryProducer<ZShotActivate> ZShotActivate_Producer2("ShotActivate",
    ZSTDOBJ_ShotActivate_ClassInfo);
ZROUTCLASSINFO ZROOM_RoomShotActivateList_ClassInfo("ZROOM_RoomShotActivateList", sizeof(ZRoomShotActivateList), 0, "RoomShotActivateList", "ZROOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZRoomShotActivateList> ZRoomShotActivateList_Producer("ZROOM_RoomShotActivateList",
    ZROOM_RoomShotActivateList_ClassInfo);
ZFactoryProducer<ZRoomShotActivateList> ZRoomShotActivateList_Producer2("RoomShotActivateList",
    ZROOM_RoomShotActivateList_ClassInfo);

ZMessageResolver ZShotActivate::s_msgProjectileHit("ProjectileHit");
ZMessageResolver ZShotActivate::s_msgCanPenetrate("CanPenetrate");
ZMessageResolver ZShotActivate::s_msgAdjustSoundGraph("MsgAdjustSoundGraph");
ZMessageResolver ZShotActivate::s_msgNotifyDuplicateGeom("MSG_NOTIFYDUPLICATEGEOM");
ZMessageResolver ZShotActivate::s_msgActivate("Activate");
ZMessageResolver ZShotActivate::s_msgExplosionSplash("ExplosionSplash");
ZMessageResolver ZShotActivate::s_msgExplosionSplashDelayed("ExplosionSplashDelayed");
ZMessageResolver ZRoomShotActivateList::m_msgGetList("GetRoomShotActivateList");

ZROUTCLASSINFO ZSTDOBJ_ShotPenetrate_ClassInfo("ZSTDOBJ_ShotPenetrate", sizeof(ZShotPenetrate), 0, "ShotPenetrate", "ZSTDOBJ", 0, 0, 0);
ZFactoryProducer<ZShotPenetrate> ZShotPenetrate_Producer("ZSTDOBJ_ShotPenetrate",
    ZSTDOBJ_ShotPenetrate_ClassInfo);
ZFactoryProducer<ZShotPenetrate> ZShotPenetrate_Producer2("ShotPenetrate",
    ZSTDOBJ_ShotPenetrate_ClassInfo);

// 0x001ef344: ZShotActivate::ZShotActivate (56 bytes)
ZShotActivate::ZShotActivate() : m_pActivate(0), m_pDelete(0) {}

// 0x001ef37c: ZShotActivate::Init (16 bytes)
void ZShotActivate::Init() {
    m_bDoneOnce = false;
    m_rNotifyDuplicateGeom = 0;
    m_iExplosionSplashDelayed = 0;
}

// 0x001ef38c: ZShotActivate::PostInit (24 bytes)
void ZShotActivate::PostInit() {
    RegisterObjectWithRoom(false);
}

// 0x001ef3a4: ZShotActivate::CopyData (8 bytes)
void ZShotActivate::CopyData(ZEventBase *pSource) {}

// 0x001ef3ac: ZShotActivate::RegisterObjectWithRoom (276 bytes)
void ZShotActivate::RegisterObjectWithRoom(bool bRemoveObject) {
    ZGROUP *pParent = m_pBaseGeom->Parent();
    if (!pParent)
        return;
    while (!IsGeomType<ZROOM>(pParent)) {
        pParent = pParent->Parent();
        if (!pParent)
            return;
    }
    ZROOM *pRoom = static_cast<ZROOM *>(pParent);
    if (pRoom == g_pEngineData->m_pRoot)
        return;
    ZEventBase *pList = pRoom->FindEvent("RoomShotActivateList");
    if (!pList) {
        if (bRemoveObject)
            return;
        pList = pRoom->AddEvent("ZROOM_RoomShotActivateList");
        if (!pList)
            return;
    }
    ZRoomShotActivateList *pShotActivateList = static_cast<ZRoomShotActivateList *>(pList);
    if (bRemoveObject)
        pShotActivateList->RemoveObjectFromList(m_pBaseGeom);
    else
        pShotActivateList->AddObjectToList(m_pBaseGeom);
}

// 0x001ef4c0: ZShotActivate::GetrtActivate (12 bytes)
void ZShotActivate::GetrtActivate(REFTAB32 &reftab) {
    ZDebugBreak();
}

// 0x001ef4cc: ZShotActivate::SetrtActivate (176 bytes)
void ZShotActivate::SetrtActivate(const REFTAB32 &reftab) {
    m_iNumActivate = reftab.Count();
    if (m_iNumActivate) {
        REF *pRefs = new REF[m_iNumActivate];
        m_pActivate = pRefs;
        RefRun run;
        reftab.RunInitNxtRef(&run);
        REF rNext = reftab.RunNxtRef(&run);
        while (run._RunPtr) {
            *pRefs++ = rNext;
            rNext = reftab.RunNxtRef(&run);
        }
    } else {
        m_pActivate = 0;
    }
}

// 0x001ef57c: ZShotActivate::GetrtDelete (12 bytes)
void ZShotActivate::GetrtDelete(REFTAB32 &reftab) {
    ZDebugBreak();
}

// 0x001ef588: ZShotActivate::SetrtDelete (176 bytes)
void ZShotActivate::SetrtDelete(const REFTAB32 &reftab) {
    m_iNumDelete = reftab.Count();
    if (m_iNumDelete) {
        REF *pRefs = new REF[m_iNumDelete];
        m_pDelete = pRefs;
        RefRun run;
        reftab.RunInitNxtRef(&run);
        REF rNext = reftab.RunNxtRef(&run);
        while (run._RunPtr) {
            *pRefs++ = rNext;
            rNext = reftab.RunNxtRef(&run);
        }
    } else {
        m_pDelete = 0;
    }
}

// 0x001ef638: ZShotActivate::End (88 bytes)
void ZShotActivate::End() {
    if (m_pActivate) {
        delete[] m_pActivate;
        m_pActivate = 0;
    }
    if (m_pDelete) {
        delete[] m_pDelete;
        m_pDelete = 0;
    }
    RegisterObjectWithRoom(true);
}

// 0x001ef690: ZShotActivate::FrameUpdate (104 bytes)
void ZShotActivate::FrameUpdate() {
    m_iExplosionSplashDelayed--;
    if (m_iExplosionSplashDelayed == 0) {
        DeactivateFrameUpdate();
        SSplashDamageInfo splash;
        splash.fDamage = 10.0f;
        Command(s_msgExplosionSplash, &splash);
    }
}

// 0x001ef6f8: ZShotActivate::Command (1888 bytes)
int32 ZShotActivate::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgCanPenetrate) {
        int32 i = 0;
        REF rThis = m_pBaseGeom->GetRef();
        for (; i < m_iNumDelete; i++) {
            if (m_pDelete[i] == rThis) {
                static_cast<SProjectilePenetrate *>(pData)->bPenetrate = true;
                return 0;
            }
        }
    }
    if (Msg == s_msgExplosionSplashDelayed) {
        m_iExplosionSplashDelayed = 2;
        ActivateFrameUpdate(false);
    } else if ((Msg == s_msgProjectileHit || Msg == s_msgExplosionSplash) && !m_bDoneOnce) {
        ZBaseGeom *pBaseGeom;
        float fDamage = 1.0f;
        float fOpenness;
        if (Msg == s_msgProjectileHit) {
            COLI *pColi = static_cast<SHitInfo *>(pData)->pColi;
            pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pColi->ColiRef);
            ZItemWeapon *pWeapon = ref_cast<ZItemWeapon>(static_cast<SHitInfo *>(pData)->rWeapon);
            if (pWeapon) {
                fDamage =
                    pWeapon->GetWeaponTemplate()->CalcDamage(pWeapon, static_cast<SHitInfo *>(pData)->fRange);
            }
        } else {
            pBaseGeom = m_pBaseGeom->m_pBaseGeom;
            fDamage = static_cast<const SSplashDamageInfo *>(pData)->fDamage;
        }
        if (m_fDamageThreshold < fDamage)
            m_fHitpoints -= fDamage;
        if (m_fHitpoints > 0.0f)
            return 0;
        m_bDoneOnce = true;
        fOpenness = 1.0f;
        m_pBaseGeom->SendCommand(s_msgAdjustSoundGraph, &fOpenness, 0);
        if (!pBaseGeom) {
            Remove();
            return 0;
        }
        ZLightFlicker *pLightFlicker =
            static_cast<ZLightFlicker *>(m_pBaseGeom->FindEvent("LightFlicker"));
        if (!pLightFlicker)
            pLightFlicker =
                static_cast<ZLightFlicker *>(m_pBaseGeom->Parent()->FindEvent("LightFlicker"));
        if (pLightFlicker)
            pLightFlicker->Delete();
        ZAffectedByLightSwitch *pAffectedByLightSwitch =
            static_cast<ZAffectedByLightSwitch *>(m_pBaseGeom->FindEvent("AffectedByLightSwitch"));
        if (!pAffectedByLightSwitch) {
            if (!IsGeomType<ZROOM>(m_pBaseGeom->Parent())) {
                pAffectedByLightSwitch = static_cast<ZAffectedByLightSwitch *>(
                    m_pBaseGeom->Parent()->FindEvent("AffectedByLightSwitch"));
            }
        }
        if (pAffectedByLightSwitch) {
            ZROOM *pRoom = pAffectedByLightSwitch->m_pBaseGeom->m_pBaseGeom->GetOwnerRoom();
            REFTAB &lightSwitches = pRoom->m_LightSwitches;
            REF rLightGeom = lightSwitches.GetRefNr(0);
            pAffectedByLightSwitch->Delete();
            ZGEOM *pLightGeom = ZGEOM::RefToPtr(rLightGeom);
            if (pLightGeom) {
                ZLightSwitch *pLightSwitch =
                    static_cast<ZLightSwitch *>(pLightGeom->FindEvent("LightSwitch"));
                if (pLightSwitch)
                    pLightSwitch->CheckIfAllBroken();
            }
        }
        M33 m0;
        V3 p0;
        int32 i;
        OnActivate();
        ZGROUP *pDestGroup = static_cast<ZGROUP *>(pBaseGeom->m_pParent->m_pExtraGeom);
        pBaseGeom->GetMatPos(m0, p0);
        for (i = 0; i < m_iNumActivate; i++) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_pActivate[i]);
            if (!pGeom)
                continue;
            bool bIsAllocMany = false;
            ZGEOM *pNewGeom;
            if (!IsGeomType<ZAllocMany>(pGeom)) {
                pNewGeom = pGeom;
            } else {
                pNewGeom = pGeom->DuplicateInit(pDestGroup, m0, p0, 0, true);
                if (!pNewGeom)
                    continue;
                bIsAllocMany = true;
            }
            if (m_rNotifyDuplicateGeom) {
                ZGEOM *pNotifyGeom = ZGEOM::RefToPtr(m_rNotifyDuplicateGeom);
                ZMSG msg = g_pEngineData->RegisterZMsg("MSG_NOTIFYZSHOTACTIVCATEGEOM", 0, 0, 0);
                GetBaseGeom()->SendCommand(pNotifyGeom, msg, reinterpret_cast<void *>(pNewGeom->GetRef()));
            }
            REFTAB32 GeomsDynAuto;
            if (IsGeomType<ZGROUP>(pNewGeom)) {
                const ZBaseGeom *pBaseGeom = pNewGeom->m_pBaseGeom;
                while (pBaseGeom) {
                    if ((pBaseGeom->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign)) == (BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign))
                        GeomsDynAuto.Add(reinterpret_cast<REF>(pBaseGeom));
                    pNewGeom->RecurGetNext(&pBaseGeom);
                }
            } else if ((pNewGeom->m_pBaseGeom->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign)) == (BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign)) {
                GeomsDynAuto.Add(reinterpret_cast<REF>(pNewGeom->m_pBaseGeom));
            }
            RefRun RRun;
            GeomsDynAuto.RunInitNxtRef(&RRun);
            REF Ref = GeomsDynAuto.RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZBaseGeom *pDynGeom = reinterpret_cast<ZBaseGeom *>(Ref);
                V3 v;
                M33 m;
                pDynGeom->GetRootTM(m, v);
                g_pEngineData->m_pRoot->AttachGeom(pDynGeom, true);
                pDynGeom->SetRootTM(m, v);
                if (pDynGeom != pNewGeom->m_pBaseGeom) {
                    if (!bIsAllocMany)
                        pDynGeom->m_pExtraGeom->DoInit();
                    pDynGeom->MakeActive();
                    pDynGeom->SendCommandRecursive(s_msgActivate, 0, 0);
                }
                pDynGeom->SendCommand(g_pEngineData->RegisterZMsg("SetPosition", 0, 0, 0), v, 0);
                Ref = GeomsDynAuto.RunNxtRef(&RRun);
            }
            if (!bIsAllocMany)
                pNewGeom->DoInit();
            pNewGeom->MakeActive();
            pNewGeom->SendCommandRecursive(static_cast<ZMSG>(s_msgActivate), 0, 0);
            if (Msg == s_msgExplosionSplash)
                pNewGeom->SendCommandRecursive(s_msgExplosionSplashDelayed, pData, 0);
        }
        bool bDeleteMySelf = false;
        for (i = 0; i < m_iNumDelete; i++) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_pDelete[i]);
            if (!pGeom)
                continue;
            if (pGeom == m_pBaseGeom)
                bDeleteMySelf = true;
            else
                pGeom->Delete();
        }
        if (bDeleteMySelf)
            m_pBaseGeom->Delete();
        else
            Remove();
    } else if (Msg == s_msgNotifyDuplicateGeom) {
        m_rNotifyDuplicateGeom = reinterpret_cast<REF>(pData);
    }
    return 0;
}

// 0x001efe58: ZRoomShotActivateList::ZRoomShotActivateList (60 bytes)
ZRoomShotActivateList::ZRoomShotActivateList() : m_List(4, 0) {}

// 0x001efe94: ZRoomShotActivateList::Command (32 bytes)
int32 ZRoomShotActivateList::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgGetList) {
        *static_cast<REFTAB **>(pData) = &m_List;
    }
    return 0;
}

// 0x001efeb4: ZRoomShotActivateList::AddObjectToList (48 bytes)
void ZRoomShotActivateList::AddObjectToList(ZGEOM *pGeom) {
    m_List.AddUnique(pGeom->GetRef());
}

// 0x001efee4: ZRoomShotActivateList::RemoveObjectFromList (48 bytes)
void ZRoomShotActivateList::RemoveObjectFromList(ZGEOM *pGeom) {
    m_List.RemoveIfExists(pGeom->GetRef());
}

// 0x001eff14: ZShotPenetrate::ZShotPenetrate (100 bytes)
ZShotPenetrate::ZShotPenetrate() {
    s_msgCanPenetrate = g_pEngineData->RegisterZMsg("CanPenetrate", 0, 0, 0);
}

// 0x001eff78: ZShotPenetrate::Command (32 bytes)
int32 ZShotPenetrate::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgCanPenetrate) {
        static_cast<SProjectilePenetrate *>(pData)->bPenetrate = true;
    }
    return 0;
}

// 0x0044920c: ref_cast<ZItemWeapon> (32 bytes)
template <> ZItemWeapon *geom_cast<ZItemWeapon>(ZGEOM *pObj);

template <> ZItemWeapon *ref_cast<ZItemWeapon>(REF ref) {
    return geom_cast<ZItemWeapon>(ZGEOM::RefToPtr(ref));
}

// 0x0044922c: geom_cast<ZItemWeapon> (88 bytes)
template <> ZItemWeapon *geom_cast<ZItemWeapon>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZItemWeapon>(pObj)) {
        return static_cast<ZItemWeapon *>(pObj);
    }
    return 0;
}

// 0x00449284: ZShotActivate::~ZShotActivate (36 bytes)
ZShotActivate::~ZShotActivate() {}

// 0x004492a8: ZShotActivate::~ZShotActivate (64 bytes)

// 0x004492e8: ZShotPenetrate::~ZShotPenetrate (36 bytes)
ZShotPenetrate::~ZShotPenetrate() {}

// 0x0044930c: ZShotPenetrate::~ZShotPenetrate (64 bytes)

// 0x0044934c: ZShotActivate::GetProperties (12 bytes)
const ZPropertyInfo &ZShotActivate::GetProperties() const {
    return Info;
}

// 0x00449358: ZShotActivate::OnActivate (8 bytes)
void ZShotActivate::OnActivate() {}

// 0x00449360: ZRoomShotActivateList::GetProperties (12 bytes)
const ZPropertyInfo &ZRoomShotActivateList::GetProperties() const {
    return Info;
}

// 0x0044936c: ZRoomShotActivateList::~ZRoomShotActivateList (72 bytes)
ZRoomShotActivateList::~ZRoomShotActivateList() {}

// 0x004493b4: ZRoomShotActivateList::~ZRoomShotActivateList (88 bytes)

// 0x0044940c: ZShotPenetrate::GetProperties (12 bytes)
const ZPropertyInfo &ZShotPenetrate::GetProperties() const {
    return Info;
}

// 0x00449418: ZFactoryProducer<ZShotActivate>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZShotActivate>::Create(ZROUTCLASSINFO &);

// 0x00449474: ZFactoryProducer<ZRoomShotActivateList>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZRoomShotActivateList>::Create(ZROUTCLASSINFO &);

// 0x004494d0: ZFactoryProducer<ZShotPenetrate>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZShotPenetrate>::Create(ZROUTCLASSINFO &);

