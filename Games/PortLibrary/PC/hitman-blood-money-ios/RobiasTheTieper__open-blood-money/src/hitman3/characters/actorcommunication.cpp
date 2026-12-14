#include "hitman3/characters/actorcommunication.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZBoxPrimitive_ActorCommunication_ClassInfo("ZBoxPrimitive_ActorCommunication", sizeof(ZActorCommunication), 0, "ActorCommunication", "ZBoxPrimitive", 0, 0, 0);
ZFactoryProducer<ZActorCommunication> ZActorCommunication_Producer("ZBoxPrimitive_ActorCommunication", ZBoxPrimitive_ActorCommunication_ClassInfo);
ZFactoryProducer<ZActorCommunication> ZActorCommunication_Producer2("ActorCommunication", ZBoxPrimitive_ActorCommunication_ClassInfo);

// 0x00394e1c: ZActorCommunication::ZActorCommunication (68 bytes)
ZActorCommunication::ZActorCommunication() {
    m_pActorList = 0;
    m_iNrOfRadioUsers = 0;
    memset(m_aRadioUsers, 0, sizeof(m_aRadioUsers));
}

// 0x00394e60: ZActorCommunication::Init (20 bytes)
void ZActorCommunication::Init() {
    GetHM3GameData()->SetActorCommunication(m_Ref);
}

// 0x00394e74: ZActorCommunication::Init2 (16 bytes)
void ZActorCommunication::Init2() {
    m_pActorList = ZLIST::m_TrackLinkObjectsInstance;
}

// 0x00394e84: ZActorCommunication::RegisterRadioUser (108 bytes)
void ZActorCommunication::RegisterRadioUser(REF rUser, int channel) {
    if (m_iNrOfRadioUsers < MAX_RADIO_USERS) {
        m_aRadioUsers[m_iNrOfRadioUsers].rUser = rUser;
        m_aRadioUsers[m_iNrOfRadioUsers].iChannel = channel;
        m_iNrOfRadioUsers++;
        ZGEOM::RefToPtr(rUser)->GetObjectId();
    }
}

// 0x00394ef0: ZActorCommunication::IsReceiverDead (120 bytes)
bool ZActorCommunication::IsReceiverDead(ZGEOM *pGeom) {
    bool bDead;
    if (pGeom) {
        if (IsGeomType<ZHM3Actor>(pGeom)) {
            bDead = static_cast<ZHM3Actor *>(pGeom)->IsDead();
        } else {
            bDead = false;
        }
    } else {
        bDead = true;
    }
    return bDead;
}

// 0x00394f68: ZActorCommunication::CalculateDistances (264 bytes)
void ZActorCommunication::CalculateDistances(REF rSender, int channel, float *senderPos, float *distArray) {
    for (int i = 0; i < m_iNrOfRadioUsers; i++) {
        distArray[i] = -1.0f;
        if (channel == m_aRadioUsers[i].iChannel && rSender != m_aRadioUsers[i].rUser) {
            ZGEOM *pReceiver = ZGEOM::RefToPtr(m_aRadioUsers[i].rUser);
            if (pReceiver && !IsReceiverDead(pReceiver)) {
                float fZero = 0.0f;
                float vReceiverPos[3];
                vReceiverPos[2] = fZero;
                vReceiverPos[1] = fZero;
                vReceiverPos[0] = fZero;
                pReceiver->GetRootPoint(vReceiverPos);
                distArray[i] = vdist(senderPos, vReceiverPos);
            }
        }
    }
}

// 0x00395070: ZActorCommunication::SendRadioMessage (244 bytes)
void ZActorCommunication::SendRadioMessage(REF rSender, int channel, unsigned short msg, void *pData) {
    for (int i = 0; i < m_iNrOfRadioUsers; i++) {
        if (channel == m_aRadioUsers[i].iChannel && rSender != m_aRadioUsers[i].rUser) {
            ZGEOM *pReceiver = ZGEOM::RefToPtr(m_aRadioUsers[i].rUser);
            if (pReceiver && !IsReceiverDead(pReceiver)) {
                pReceiver->SendCommand(msg, pData, 0);
            }
        }
    }
}

// 0x00395164: ZActorCommunication::SendRadioMessageToClosestN (384 bytes)
void ZActorCommunication::SendRadioMessageToClosestN(REF rSender, int channel, int n, unsigned short msg, void *pData) {
    ZGEOM *pSender = ZGEOM::RefToPtr(rSender);
    if (pSender) {
        float vSenderPos[3];
        vreset(vSenderPos);
        float aDistances[MAX_RADIO_USERS];
        pSender->GetRootPoint(vSenderPos);
        CalculateDistances(rSender, channel, vSenderPos, aDistances);
        for (int iSent = 0; iSent < n; iSent++) {
            int iClosest;
            float fClosestDistance = 1.0e20f;
            bool bFound = false;
            for (int i = 0; i < m_iNrOfRadioUsers; i++) {
                if (aDistances[i] != -1.0f && aDistances[i] < fClosestDistance) {
                    fClosestDistance = aDistances[i];
                    bFound = true;
                    iClosest = i;
                }
            }
            if (!bFound) {
                break;
            }
            aDistances[iClosest] = -1.0f;
            ZGEOM::RefToPtr(m_aRadioUsers[iClosest].rUser)->SendCommand(msg, pData, 0);
        }
    }
}

// 0x003952e4: ZActorCommunication::SendRadioMessageToNeededForce (480 bytes)
float ZActorCommunication::SendRadioMessageToNeededForce(REF rSender, int channel, float force, unsigned short msg, void *pData) {
    ZGEOM *pSender = ZGEOM::RefToPtr(rSender);
    float fZero = 0.0f;
    if (pSender) {
        float vSenderPos[3];
        vSenderPos[2] = fZero;
        vSenderPos[1] = fZero;
        vSenderPos[0] = fZero;
        float fForceSent = fZero;
        float aDistances[MAX_RADIO_USERS];
        pSender->GetRootPoint(vSenderPos);
        CalculateDistances(rSender, channel, vSenderPos, aDistances);
        bool bFound = true;
        while (fForceSent < force && bFound) {
            int iClosest;
            float fClosestDistance = 1.0e20f;
            bFound = false;
            for (int i = 0; i < m_iNrOfRadioUsers; i++) {
                if (aDistances[i] != -1.0f && aDistances[i] < fClosestDistance) {
                    fClosestDistance = aDistances[i];
                    bFound = true;
                    iClosest = i;
                }
            }
            if (bFound) {
                aDistances[iClosest] = -1.0f;
                ZGEOM *pReceiver = ZGEOM::RefToPtr(m_aRadioUsers[iClosest].rUser);
                if (IsGeomType<ZHM3Actor>(pReceiver)) {
                    float fStrength = static_cast<ZHM3Actor *>(pReceiver)->GetCombatStrength();
                    if (fStrength != 0.0f) {
                        fForceSent += fStrength;
                        pReceiver->SendCommand(msg, pData, 0);
                    }
                }
            }
        }
        return fForceSent;
    }
    return fZero;
}

// 0x003954c4: ZActorCommunication::SendRangedMessage (388 bytes)
void ZActorCommunication::SendRangedMessage(REF rSender, float range, unsigned short msg, void *pData) {
    ZGEOM *pSender = ZGEOM::RefToPtr(rSender);
    if (pSender) {
        float vSenderPos[3];
        vreset(vSenderPos);
        pSender->GetRootPoint(vSenderPos);
        if (m_pActorList->m_pZList) {
            float vActorPos[3];
            RefRun run;
            m_pActorList->m_pZList->RunInitNxtRef(&run);
            REF rActor = m_pActorList->m_pZList->RunNxtRef(&run);
            while (run._RunPtr) {
                vreset(vActorPos);
                ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
                if (pActor && rActor != rSender && !IsReceiverDead(pActor)) {
                    pActor->GetRootPoint(vActorPos);
                    if (vdist(vSenderPos, vActorPos) < range) {
                        pActor->SendCommand(msg, pData, 0);
                    }
                }
                rActor = m_pActorList->m_pZList->RunNxtRef(&run);
            }
        }
    }
}

// 0x00395648: ZActorCommunication::SendGlobalEvent (220 bytes)
void ZActorCommunication::SendGlobalEvent(REF rSender, unsigned short msg, void *pData) {
    for (int i = 0; i < m_iNrOfRadioUsers; i++) {
        if (rSender != m_aRadioUsers[i].rUser) {
            ZGEOM *pReceiver = ZGEOM::RefToPtr(m_aRadioUsers[i].rUser);
            if (pReceiver && !IsReceiverDead(pReceiver)) {
                pReceiver->SendCommand(msg, pData, 0);
            }
        }
    }
}

// 0x00395724: ZActorCommunication::SendEventToActorsInBox (516 bytes)
void ZActorCommunication::SendEventToActorsInBox(REF rBox, unsigned short msg, void *pData) {
    ZGEOM *pBox = ZGEOM::RefToPtr(rBox);
    if (pBox && IsGeomType<ZBoxPrimitive>(pBox)) {
        static_cast<ZBoxPrimitive *>(pBox)->CalcCenSize();
        V3 vBoxSize;
        vcopy(vBoxSize, pBox->m_pBaseGeom->m_vSize);
        float fRadius = vlen(vBoxSize);
        float vBoxPos[3];
        pBox->GetWorldPosition(vBoxPos);
        PF4::ZLocation kLocation;
        g_pEngineData->m_pPathfinder4Data->MapLocation(vBoxPos, kLocation);
        ZEntityTracker::ZResult aResults[1000];
        ZEntityTracker *pTracker = g_pEngineData->m_pEntityTracker;
        int iActorType = pTracker->ActorType();
        int iHeroType = pTracker->HeroType();
        unsigned int iNrOfResults = pTracker->GetClosest(kLocation, aResults, 1000, fRadius, -1);
        for (unsigned int iResult = 0; iResult < iNrOfResults; iResult++) {
            PF4::ZMetaNode *pNode = aResults[iResult].pNode;
            if (pNode->m_Type == iActorType || pNode->m_Type == iHeroType) {
                ZGEOM *pActor = static_cast<ZGEOM *>(pNode->m_Data);
                if (pActor) {
                    float fZero = 0.0f;
                    float vLocalPos[3];
                    vLocalPos[2] = fZero;
                    vLocalPos[1] = fZero;
                    vLocalPos[0] = fZero;
                    pActor->GetRootPoint(vLocalPos);
                    pBox->GetLocalPoint(vLocalPos);
                    if (static_cast<ZBoxPrimitive *>(pBox)->CheckPointInside(vLocalPos, fZero)) {
                        pActor->SendCommand(msg, pData, 0);
                    }
                }
            }
        }
    }
}

// 0x00395928: ZActorCommunication::SendEventToActorsInBox2 (380 bytes)
void ZActorCommunication::SendEventToActorsInBox2(REF rBox, unsigned short msg, void *pData) {
    ZGEOM *pBox = ZGEOM::RefToPtr(rBox);
    if (pBox && IsGeomType<ZBoxPrimitive>(pBox)) {
        ZLIST *pActorList = g_pGameData->GetTrackLinkObjectList();
        if (pActorList && pActorList->m_pZList) {
            RefRun run;
            pActorList->m_pZList->RunInitNxtRef(&run);
            REF rActor = pActorList->m_pZList->RunNxtRef(&run);
            while (run._RunPtr) {
                ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
                if (pActor) {
                    float fZero = 0.0f;
                    float vLocalPos[3];
                    vLocalPos[2] = fZero;
                    vLocalPos[1] = fZero;
                    vLocalPos[0] = fZero;
                    pActor->GetRootPoint(vLocalPos);
                    pBox->GetLocalPoint(vLocalPos);
                    if (static_cast<ZBoxPrimitive *>(pBox)->CheckPointInside(vLocalPos, fZero)) {
                        pActor->SendCommand(msg, pData, 0);
                    }
                }
                rActor = pActorList->m_pZList->RunNxtRef(&run);
            }
        }
    }
}

// 0x00395aa4: ZActorCommunication::PostLoad (188 bytes)
bool ZActorCommunication::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        for (int i = 0; i < m_iNrOfRadioUsers; i++) {
            stream.Exchange("rUser", m_aRadioUsers[i].rUser);
            stream.Exchange("iChannel", m_aRadioUsers[i].iChannel);
        }
    }
    return bResult;
}

// 0x00395b60: ZActorCommunication::PostSave (168 bytes)
void ZActorCommunication::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        for (int i = 0; i < m_iNrOfRadioUsers; i++) {
            stream.Exchange("rUser", m_aRadioUsers[i].rUser);
            stream.Exchange("iChannel", m_aRadioUsers[i].iChannel);
        }
    }
}

// 0x00395c08: __static_initialization_and_destruction_0 (612 bytes)

// 0x00395e6c: global constructors keyed to ZBoxPrimitive_ActorCommunication_ClassInfo (28 bytes)

// 0x00395e88: global destructors keyed to ZBoxPrimitive_ActorCommunication_ClassInfo (28 bytes)

// 0x004674b4: ZActorCommunication::~ZActorCommunication (36 bytes)
ZActorCommunication::~ZActorCommunication() {
}

// 0x004674d8: ZActorCommunication::~ZActorCommunication (64 bytes)

// 0x00467518: ZActorCommunication::GetProperties (12 bytes)
const ZPropertyInfo &ZActorCommunication::GetProperties() const {
    return Info;
}

// 0x00467524: ZActorCommunication::CopyData (8 bytes)
void ZActorCommunication::CopyData(ZEventBase *pSource) {
}

// 0x0046752c: ZFactoryProducer<ZActorCommunication>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZActorCommunication>::Create(ZROUTCLASSINFO &);
