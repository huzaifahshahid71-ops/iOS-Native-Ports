#include "engine/audio/soundengine/eventcontroller.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zactor.h"

ZMessageResolver CEVENTCONTROLLER::m_msgEvent("Msg_SoundEvent");

// 0x0015a150: CEVENTCONTROLLER::CEVENTCONTROLLER (120 bytes)
CEVENTCONTROLLER::CEVENTCONTROLLER() {
    m_prtEventList = new REFTAB(32, 11);
    m_prtActorList = new LINKREFTAB(32, 4);
    m_lUpdateCount = 0;
    m_pActors = 0;
    m_pNextOnScreen = 0;
    m_pNextOffScreen = 0;
}

// 0x0015a1c8: CEVENTCONTROLLER::~CEVENTCONTROLLER (88 bytes)
CEVENTCONTROLLER::~CEVENTCONTROLLER() {
    delete m_prtEventList;
    delete m_prtActorList;
}

// 0x0015a220: CEVENTCONTROLLER::Save (176 bytes)
void CEVENTCONTROLLER::Save(IOutputSerializerStream &stream) {
    int32 iCount = m_prtActorList->Count();
    stream.Exchange("ActorCount", iCount);
    if (m_prtActorList) {
        RefRun RRun;
        m_prtActorList->RunInitNxtRef(&RRun);
        for (REF *pCurrent = m_prtActorList->RunNxtRefPtr(&RRun); pCurrent;
            pCurrent = m_prtActorList->RunNxtRefPtr(&RRun)) {
            SActor *pActor = reinterpret_cast<SActor *>(pCurrent);
            REF rTemp = pActor->pActor->GetRef();
            stream.Exchange(ZToken::Void, rTemp);
        }
    }
}

// 0x0015a2d0: CEVENTCONTROLLER::Load (160 bytes)
void CEVENTCONTROLLER::Load(IInputSerializerStream &stream) {
    int32 iCount = 0;
    stream.Exchange("ActorCount", iCount);
    for (uint32 i = 0; i < static_cast<uint32>(iCount); i++) {
        REF rTemp = 0;
        stream.Exchange(ZToken::Void, rTemp);
        ZGEOM *pGeom = ZGEOM::RefToPtr(rTemp);
        if (pGeom)
            AddActor(pGeom);
    }
}

// 0x0015a370: CEVENTCONTROLLER::AddEvent (84 bytes)
CEVENT *CEVENTCONTROLLER::AddEvent() {
    REF *pRef = m_prtEventList->Add(0);
    CEVENT *pEvent = reinterpret_cast<CEVENT *>(pRef - 1);
    pEvent->m_fTime = g_pSysInterface->FrameTime;
    pEvent->m_lFlags = 0;
    return pEvent;
}

// 0x0015a3c4: CEVENTCONTROLLER::GetOldestNotifyTime (228 bytes)
TIMETYPE CEVENTCONTROLLER::GetOldestNotifyTime() {
    TIMETYPE fTime = g_pSysInterface->FrameTime;
    if (m_prtActorList) {
        RefRun RRun;
        m_prtActorList->RunInitNxtRef(&RRun);
        for (REF *pRef = m_prtActorList->RunNxtRefPtr(&RRun); pRef;
            pRef = m_prtActorList->RunNxtRefPtr(&RRun)) {
            SActor *pActor = reinterpret_cast<SActor *>(pRef);
            if (pActor->lType == SACTORTYPE_ACTOR) {
                if (static_cast<ZActor *>(pActor->pActor)->IsScriptPaused())
                    continue;
            }
            if (pActor->vLastCheckTime < fTime)
                fTime = pActor->vLastCheckTime;
        }
    }
    return fTime;
}

// 0x0015a4a8: CEVENTCONTROLLER::FindActor (136 bytes)
SActor *CEVENTCONTROLLER::FindActor(ZGEOM *pActor) {
    if (m_prtActorList) {
        RefRun run;
        m_prtActorList->RunInitNxtRef(&run);
        for (REF *ref = m_prtActorList->RunNxtRefPtr(&run); ref;
            ref = m_prtActorList->RunNxtRefPtr(&run)) {
            SActor *actor = reinterpret_cast<SActor *>(ref);
            if (actor->pActor == pActor)
                return actor;
        }
    }
    return 0;
}

// 0x0015a530: CEVENTCONTROLLER::AddActor (240 bytes)
void CEVENTCONTROLLER::AddActor(ZGEOM *pActor) {
    if (FindActor(pActor))
        return;
    REF *pRef = m_prtActorList->Add(0);
    SActor *pA = reinterpret_cast<SActor *>(pRef - 1);
    if (IsGeomType<ZActor>(pActor))
        pA->lType = SACTORTYPE_ACTOR;
    else
        pA->lType = SACTORTYPE_GEOM;
    pA->pActor = pActor;
    pA->vLastCheckTime = g_pSysInterface->FrameTime;
    pA->m_pPrev = 0;
    pA->m_pNext = 0;
    if (!m_pActors) {
        m_pActors = pA;
        return;
    }
    SActor *pTemp = m_pActors;
    while (pTemp->m_pNext)
        pTemp = pTemp->m_pNext;
    pTemp->m_pNext = pA;
    pA->m_pPrev = pTemp;
}

// 0x0015a620: CEVENTCONTROLLER::RemoveActor (316 bytes)
void CEVENTCONTROLLER::RemoveActor(ZGEOM *pActor) {
    if (m_prtActorList) {
        RefRun run;
        m_prtActorList->RunInitNxtRef(&run);
        for (REF *ref = m_prtActorList->RunNxtRefPtr(&run); ref;
            ref = m_prtActorList->RunNxtRefPtr(&run)) {
            SActor *actor = reinterpret_cast<SActor *>(ref);
            if (actor->pActor == pActor) {
                if (actor == m_pActors) {
                    m_pActors = actor->m_pNext;
                    if (m_pActors)
                        m_pActors->m_pPrev = 0;
                } else if (!actor->m_pNext) {
                    if (actor->m_pPrev)
                        actor->m_pPrev->m_pNext = 0;
                } else {
                    actor->m_pPrev->m_pNext = actor->m_pNext;
                    actor->m_pNext->m_pPrev = actor->m_pPrev;
                }
                if (m_pNextOnScreen == actor) {
                    m_pNextOnScreen = actor->m_pNext;
                    if (!m_pNextOnScreen)
                        m_pNextOnScreen = m_pActors;
                }
                if (m_pNextOffScreen == actor) {
                    m_pNextOffScreen = actor->m_pNext;
                    if (!m_pNextOffScreen)
                        m_pNextOffScreen = m_pActors;
                }
                if (m_pNextOffScreen == actor)
                    m_pNextOffScreen = 0;
                if (m_pNextOnScreen == actor)
                    m_pNextOnScreen = 0;
                if (m_pActors == actor)
                    m_pActors = 0;
                m_prtActorList->RunDelRef(&run);
                return;
            }
        }
    }
}

// 0x0015a75c: CEVENTCONTROLLER::FrameInit (8 bytes)
void CEVENTCONTROLLER::FrameInit() {}

// 0x0015a764: CEVENTCONTROLLER::GetNextActor (184 bytes)
SActor *CEVENTCONTROLLER::GetNextActor(SActor *pActor, bool bOnScreen) {
    if (!pActor)
        pActor = m_pActors;
    SActor *pTemp = pActor;
    if (!pTemp)
        return 0;
    bool bLoopThrough = false;
    for (;;) {
        pActor = pActor->m_pNext;
        if (pActor) {
            if (pActor->lType == SACTORTYPE_ACTOR) {
                if (static_cast<ZActor *>(pActor->pActor)->IsScriptPaused())
                    continue;
            }
        } else {
            pActor = m_pActors;
            if (bLoopThrough)
                break;
            bLoopThrough = true;
        }
        bool bVisible = false;
        if (!(pActor->pActor->m_pBaseGeom->Control() & BASEGEOM_Hidden)) {
            if (pActor->pActor->m_pBaseGeom->Control() & BASEGEOM_InDrawList)
                bVisible = true;
        }
        if (pActor) {
            if (bOnScreen) {
                if (bVisible)
                    return pActor;
            } else {
                if (!bVisible)
                    return pActor;
            }
        }
        if (pTemp == pActor)
            break;
        if (!pActor)
            break;
    }
    return 0;
}

// 0x0015a81c: CEVENTCONTROLLER::NotifyReceivers (284 bytes)
void CEVENTCONTROLLER::NotifyReceivers() {
    m_pNextOnScreen = GetNextActor(m_pNextOnScreen, true);
    m_pNextOffScreen = GetNextActor(m_pNextOffScreen, false);
    m_lUpdateCount = 0;
    NotifyActors(m_pNextOffScreen);
    NotifyActors(m_pNextOnScreen);
    m_lUpdateCount++;
    TIMETYPE fTime = GetOldestNotifyTime();
    if (fTime == g_pSysInterface->FrameTime) {
        m_prtEventList->Clear();
    } else {
        if (m_prtEventList) {
            RefRun RRun;
            m_prtEventList->RunInitNxtRef(&RRun);
            for (REF *pRef = m_prtEventList->RunNxtRefPtr(&RRun); pRef;
                pRef = m_prtEventList->RunNxtRefPtr(&RRun)) {
                CEVENT *pEvent = reinterpret_cast<CEVENT *>(pRef);
                if (pEvent->m_fTime < fTime)
                    m_prtEventList->RunDelRef(&RRun);
            }
        }
    }
}

// 0x0015a938: CEVENTCONTROLLER::NotifyActors (828 bytes)
bool CEVENTCONTROLLER::NotifyActors(SActor *pA) {
    if (!pA)
        return false;
    TIMETYPE fCurrentTime = g_pSysInterface->FrameTime;
    if (!g_pSysInterface->m_pSoundDll->m_pSoundGraph)
        return false;
    ZGEOM *pActor = pA->pActor;
    REFTAB32 pSourceTab;
    REFTAB rtNotifyTab(32, 7);
    ZROOM *pCurrentRoom = pActor->m_pBaseGeom->GetOwnerRoom();
    V3 v3ActorPos;
    M33 m0;
    if (pA->lType == SACTORTYPE_ACTOR) {
        ZActor *pZActor = static_cast<ZActor *>(pActor);
        pZActor->GetIKBoneMatPos(pZActor->HeadBoneIndex(), m0, v3ActorPos);
    } else {
        vsetzero(v3ActorPos);
    }
    pActor->GetRootPoint(v3ActorPos);
    if (pCurrentRoom == 0 || (pCurrentRoom->RoomControl() & ROOMCONTROL_DisableAudioEvents) != 0) {
        pA->vLastCheckTime = fCurrentTime;
        return true;
    }
    REF rActor = pActor->GetRef();
    if (m_prtEventList) {
        RefRun RRun;
        m_prtEventList->RunInitNxtRef(&RRun);
        for (REF *pRef = m_prtEventList->RunNxtRefPtr(&RRun); pRef;
            pRef = m_prtEventList->RunNxtRefPtr(&RRun)) {
            CEVENT *pEvent = reinterpret_cast<CEVENT *>(pRef);
            if (pEvent->m_fTime >= pA->vLastCheckTime && pEvent->m_rSender != rActor && pEvent->m_rSender2 != rActor) {
                V3 v3Dist;
                vsub(v3Dist, pEvent->m_Pos, v3ActorPos);
                V1 len = vlen(v3Dist);
                if (len <= pEvent->m_fDistance) {
                    pSourceTab.Add(reinterpret_cast<REF>(pEvent));
                    pEvent->m_fEventDist = len;
                }
            }
        }
    }
    pA->vLastCheckTime = fCurrentTime;
    if (pSourceTab.Count() != 0) {
        if (pSourceTab.Count() != 0) {
            if (pA->lType == SACTORTYPE_ACTOR)
                TraceSound(pCurrentRoom, &pSourceTab, &rtNotifyTab, v3ActorPos,
                    static_cast<ZActor *>(pActor)->GetAudibleRoomList());
            else
                TraceSound(pCurrentRoom, &pSourceTab, &rtNotifyTab, v3ActorPos, 0);
        }
        if (rtNotifyTab.Count() != 0) {
            if (pA->lType == SACTORTYPE_ACTOR)
                static_cast<ZActor *>(pActor)->OnSound(&rtNotifyTab);
            else
                pActor->SendCommand(static_cast<ZMSG>(m_msgEvent), &rtNotifyTab, 0);
        }
    }
    return true;
}

// 0x0015ac74: CEVENTCONTROLLER::TraceSound (756 bytes)
void CEVENTCONTROLLER::TraceSound(ZROOM *pCurrentRoom, REFTAB *pSourceTab,
    REFTAB *pNotifyTab, float *vListenerPos,
    REFTAB *pRoomList) {
    if (!pSourceTab)
        return;
    RefRun RRun;
    pSourceTab->RunInitNxtRef(&RRun);
    for (;;) {
        REF rCurrent = pSourceTab->RunNxtRef(&RRun);
        if (RRun._RunPtr == 0)
            break;
        CEVENT *pEvent = reinterpret_cast<CEVENT *>(rCurrent);
        ZGEOM *pGeom = ZGEOM::RefToPtr(pEvent->m_rGroup);
        if (!pGeom) {
            pSourceTab->RunDelRef(&RRun);
            continue;
        }
        ZROOM *pRoom = pGeom->m_pBaseGeom->GetOwnerRoom();
        bool bIsInside = false;
        if (pRoomList && pRoomList->Count() != 0) {
            RefRun roomRun;
            pRoomList->RunInitNxtRef(&roomRun);
            REF rRoom = pRoomList->RunNxtRef(&roomRun);
            while (roomRun._RunPtr) {
                ZGEOM *pRoomGeom = ZGEOM::RefToPtr(rRoom);
                V3 TrackPos;
                v3copy(TrackPos, pEvent->m_Pos);
                pRoomGeom->GetLocalPoint(TrackPos);
                if (pRoomGeom->CheckPointInside(TrackPos, 10.0f)) {
                    bIsInside = true;
                    break;
                }
                rRoom = pRoomList->RunNxtRef(&roomRun);
            }
        } else {
            bIsInside = g_pSysInterface->m_pSoundDll->m_pSoundGraph->TestRooms(
                            vListenerPos, pEvent->m_Pos, pCurrentRoom->m_lSoundGraphId,
                            pRoom->m_lSoundGraphId, pEvent->m_lFlags,
                            pEvent->m_fEventDist)
                != 0;
        }
        if (bIsInside) {
            bool bSkip = false;
            if (pNotifyTab) {
                RefRun notifyRun;
                pNotifyTab->RunInitNxtRef(&notifyRun);
                for (;;) {
                    REF *pCurrent = pNotifyTab->RunNxtRefPtr(&notifyRun);
                    if (pCurrent == 0)
                        break;
                    CEVENTINFO *pInfo = reinterpret_cast<CEVENTINFO *>(pCurrent);
                    if (pEvent->m_dwEvent != pInfo->m_dwEvent)
                        continue;
                    if (pEvent->m_rSender != pInfo->m_rOwner)
                        continue;
                    if (pInfo->m_fDistance > pEvent->m_fEventDist) {
                        pInfo->m_dwEvent = pEvent->m_dwEvent;
                        v3copy(pInfo->m_pPos, pEvent->m_Pos);
                        pInfo->m_rOwner = pEvent->m_rSender;
                        pInfo->m_fDistance = pEvent->m_fEventDist;
                        pInfo->m_rEmitter = pEvent->m_rSender2;
                        pInfo->m_dwType = 0;
                    }
                    bSkip = true;
                    break;
                }
            }
            if (!bSkip) {
                CEVENTINFO *pInfo =
                    reinterpret_cast<CEVENTINFO *>(pNotifyTab->Add(0) - 1);
                pInfo->m_dwEvent = pEvent->m_dwEvent;
                v3copy(pInfo->m_pPos, pEvent->m_Pos);
                pInfo->m_rOwner = pEvent->m_rSender;
                pInfo->m_fDistance = pEvent->m_fEventDist;
                pInfo->m_rEmitter = pEvent->m_rSender2;
                pInfo->m_dwType = 0;
            }
        }
    }
}

// 0x0015af68: __static_initialization_and_destruction_0 (120 bytes)

// 0x0015afe0: global constructors keyed to CEVENTCONTROLLER::m_msgEvent (28 bytes)

// 0x0015affc: global destructors keyed to CEVENTCONTROLLER::m_msgEvent (28 bytes)

