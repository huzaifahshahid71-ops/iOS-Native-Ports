#include "hitman3/characters/fightcontroller.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/enginedata/eventbuffer.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/actorcommunication.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/osd.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/pf4interface.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/fightcontroller_changeposition.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"
#include "engine/system/minmaxoperator.h"
#include "engine/eventsbase/scriptc.h"

inline void SendChangePositionMessage(ZGEOM *pGeom, v3 pos) {
    zmsg_fightcontroller_changeposition xmitData;
    xmitData.pos = pos;
    ScriptSendCommand(pGeom, ZFightController::MSG_ChangePosition, &xmitData);
}

ZROUTCLASSINFO ZBoxPrimitive_FightController_ClassInfo("ZBoxPrimitive_FightController", sizeof(ZFightController), 0, "FightController", "ZBoxPrimitive", 0, ZEventBase::ROUTCASE_TimeUpdate, 0);
ZFactoryProducer<ZFightController> ZFightController_Producer("ZBoxPrimitive_FightController", ZBoxPrimitive_FightController_ClassInfo);
ZFactoryProducer<ZFightController> ZFightController_Producer2("FightController", ZBoxPrimitive_FightController_ClassInfo);

// 0x00395ea4: ZFightController::ZFightController (72 bytes)
ZFightController::ZFightController() : pRadio(0) {
    iNrOfEngagedActors = 0;
    m_fLastRequestAssistanceTime = 0.0f;
    m_fTensionCapTime = 0.0f;
}

// 0x00395eec: ZFightController::Init (20 bytes)
void ZFightController::Init() {
    GetHM3GameData()->SetFightController(m_Ref);
}

// 0x00395f00: ZFightController::Init2 (60 bytes)
void ZFightController::Init2() {
    REF rActorCommunication = GetHM3GameData()->GetActorCommunication();
    pRadio = static_cast<ZActorCommunication *>(ZEventBuffer::Instance().ConvEventRefToPtr(rActorCommunication));
}

// 0x00395f3c: ZFightController::TimeUpdate (284 bytes)
void ZFightController::TimeUpdate() {
    if (iNrOfEngagedActors == 0) {
        m_eCurrentAttackStyle = eAttackStyle_AGGRESIVE;
        DeactivateTimeUpdate();
        GetHM3GameData()->GetOSD()->ClampTension(false);
    } else {
        REF rTarget = m_aEngagedActors[0].rTarget;
        int channel = m_aEngagedActors[0].channel;
        BalanceCombatStrength(m_aEngagedActors[0].rActor, channel, rTarget);
        if (g_pSysInterface->FrameTime > m_fTensionCapTime) {
            m_fTensionCapTime = g_pSysInterface->FrameTime + 2.0f;
            REF rDress = GetHM3GameData()->GetHitman()->m_pCurrentSuit->GetRef();
            REF rHitman = GetHM3GameData()->GetHitman()->GetRef();
            if (CountActorsWithTargetAndDress(rHitman, rDress) == 0) {
                GetHM3GameData()->GetOSD()->ClampTension(true);
            } else {
                GetHM3GameData()->GetOSD()->ClampTension(false);
            }
        }
    }
}

// 0x00396058: ZFightController::CountActorsWithTargetAndDress (80 bytes)
int ZFightController::CountActorsWithTargetAndDress(REF rTarget, REF rDress) {
    int count = 0;
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (rTarget == m_aEngagedActors[i].rTarget && rDress == m_aEngagedActors[i].rTargetDress) {
            count++;
        }
    }
    return count;
}

// 0x003960a8: ZFightController::IsActorInList (64 bytes)
int ZFightController::IsActorInList(REF rActor) {
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (rActor == m_aEngagedActors[i].rActor) {
            return i;
        }
    }
    return -1;
}

// 0x003960e8: ZFightController::AddActor (232 bytes)
int ZFightController::AddActor(REF rActor, int channel, eStatus status, REF rTarget) {
    int indx = IsActorInList(rActor);
    if (indx != -1) {
        m_aEngagedActors[indx].status = status;
        return indx;
    }
    m_aEngagedActors[iNrOfEngagedActors].rActor = rActor;
    m_aEngagedActors[iNrOfEngagedActors].channel = channel;
    m_aEngagedActors[iNrOfEngagedActors].status = status;
    m_aEngagedActors[iNrOfEngagedActors].rTarget = rTarget;
    m_aEngagedActors[iNrOfEngagedActors].style = eAttackStyle_NORMAL;
    if (iNrOfEngagedActors == 0) {
        ActivateTimeUpdate(0.0f);
    }
    iNrOfEngagedActors++;
    indx = iNrOfEngagedActors - 1;
    return indx;
}

// 0x003961d0: ZFightController::RemoveActor (140 bytes)
void ZFightController::RemoveActor(REF rActor) {
    int index = IsActorInList(rActor);
    if (index != -1) {
        int last = iNrOfEngagedActors - 1;
        if (index != last) {
            m_aEngagedActors[index].rActor = m_aEngagedActors[iNrOfEngagedActors - 1].rActor;
            m_aEngagedActors[index].channel = m_aEngagedActors[iNrOfEngagedActors - 1].channel;
            m_aEngagedActors[index].status = m_aEngagedActors[iNrOfEngagedActors - 1].status;
        }
        iNrOfEngagedActors--;
    }
}

// 0x0039625c: ZFightController::GetTotalStrength (168 bytes)
float ZFightController::GetTotalStrength(REF rTarget) {
    float fTotalStrength = 0.0f;
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].rTarget == rTarget && static_cast<uint32>(m_aEngagedActors[i].status) < STANDBY) {
            ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(m_aEngagedActors[i].rActor));
            fTotalStrength += pActor->GetCombatStrength();
        }
    }
    return fTotalStrength;
}

// 0x00396304: ZFightController::GetAttackerStrength (164 bytes)
float ZFightController::GetAttackerStrength(REF rTarget) {
    float fTotalStrength = 0.0f;
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].status == ENGAGED && m_aEngagedActors[i].rTarget == rTarget) {
            ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(m_aEngagedActors[i].rActor));
            fTotalStrength += pActor->GetCombatStrength();
        }
    }
    return fTotalStrength;
}

// 0x003963a8: ZFightController::UpdateAttackStyle (172 bytes)
void ZFightController::UpdateAttackStyle(eAttackStyle style, REF rTarget) {
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].style != style && m_aEngagedActors[i].rTarget == rTarget && m_aEngagedActors[i].status == ENGAGED) {
            m_aEngagedActors[i].style = style;
            ZGEOM *pActor = ZGEOM::RefToPtr(m_aEngagedActors[i].rActor);
            eAttackStyle newStyle = style;
            ScriptSendCommand(pActor, MSG_ChangeAttackStyle, &newStyle);
        }
    }
}

// 0x00396454: ZFightController::NotifyAttackersBackupRequested (116 bytes)
void ZFightController::NotifyAttackersBackupRequested() {
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].status == ENGAGED) {
            ScriptSendCommand(ZGEOM::RefToPtr(m_aEngagedActors[i].rActor), MSG_BackupRequested, 0);
        }
    }
}

// 0x003964c8: ZFightController::RequestAssistance (504 bytes)
void ZFightController::RequestAssistance(REF rAttacker, REF rTarget, int channel, float fNeededForce) {
    ZGEOM *pAttacker = ZGEOM::RefToPtr(rAttacker);
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    sPerception perception;
    perception.type = ePerceptionType_FightController_RequestAssistance;
    perception.distance = pTarget->GetDistanceToObject(pAttacker);
    pTarget->GetWorldPosition(&perception.pos.x);
    perception.source = rTarget;
    perception.level = eInterestlevel_Threatening;
    if (pTarget && IsGeomType<ZHitman3>(pTarget)) {
        perception.dress = static_cast<ZHitman3 *>(pTarget)->m_pCurrentSuit->GetRef();
    } else {
        perception.dress = 0;
    }
    perception.info = ePerceptionInfo_NONE;
    perception.time = g_pSysInterface->FrameTime;
    float forceNeeded = fNeededForce;
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].status == STANDBY) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_aEngagedActors[i].rActor);
            fNeededForce -= static_cast<ZLNKWHANDS *>(pGeom)->GetCombatStrength();
            m_aEngagedActors[i].status = HUNTING;
            pGeom = ZGEOM::RefToPtr(m_aEngagedActors[i].rActor);
            if (pGeom) {
                pGeom->SendCommand(MSG_Perception, &perception, 0);
            }
            if (fNeededForce < 0.0f) {
                break;
            }
        }
    }
    if (fNeededForce > 0.0f) {
        fNeededForce -= pRadio->SendRadioMessageToNeededForce(rAttacker, channel, fNeededForce, MSG_Perception, &perception);
    }
    if (fNeededForce < forceNeeded) {
        NotifyAttackersBackupRequested();
    }
}

// 0x003966c0: ZFightController::GetAttackStyle (80 bytes)
eAttackStyle ZFightController::GetAttackStyle(float attackerRating) {
    if (attackerRating > 14.0f) {
        return eAttackStyle_NORMAL;
    }
    if (attackerRating >= 1.0f) {
        return eAttackStyle_NORMAL;
    }
    if (attackerRating > 0.5f) {
        return eAttackStyle_DEFENSIVE;
    }
    return eAttackStyle_RETREAT;
}

// 0x00396710: ZFightController::BalanceCombatStrength (456 bytes)
eAttackStyle ZFightController::BalanceCombatStrength(REF rAttacker, int channel, REF rTarget) {
    ZLNKWHANDS *pTarget = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rTarget));
    if (!pTarget || !IsGeomType<ZLNKWHANDS>(pTarget)) {
        return eAttackStyle_NORMAL;
    }
    float targetSTR = pTarget->GetCombatStrength();
    float attackerRating = GetAttackerStrength(rTarget);
    if (targetSTR == 0.0f) {
        targetSTR = 1.0f;
    }
    attackerRating = attackerRating / targetSTR;
    float totalSTR = GetTotalStrength(rTarget);
    float totalRating = totalSTR / targetSTR;
    if (totalRating < 5.0f && g_pSysInterface->FrameTime - m_fLastRequestAssistanceTime > 5) {
        m_fLastRequestAssistanceTime = g_pSysInterface->FrameTime;
        RequestAssistance(rAttacker, rTarget, channel, targetSTR * 5.0f - totalSTR);
    }
    eAttackStyle newAttackStyle = GetAttackStyle(attackerRating);
    if (newAttackStyle != m_eCurrentAttackStyle) {
        m_eCurrentAttackStyle = newAttackStyle;
        UpdateAttackStyle(newAttackStyle, rTarget);
    }
    return newAttackStyle;
}

// 0x003968d8: ZFightController::AttackingTarget (248 bytes)
int ZFightController::AttackingTarget(REF rAttacker, int channel, REF rTarget) {
    if (iNrOfEngagedActors == 50) {
        return eAttackStyle_AGGRESIVE;
    }
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    if (!pTarget || !IsGeomType<ZLNKWHANDS>(pTarget)) {
        return eAttackStyle_NORMAL;
    }
    int iIndex = AddActor(rAttacker, channel, ENGAGED, rTarget);
    m_aEngagedActors[iIndex].rTargetDress = GetHM3GameData()->GetHitman()->m_pCurrentSuit->GetRef();
    eAttackStyle style = BalanceCombatStrength(rAttacker, channel, rTarget);
    m_aEngagedActors[iIndex].style = style;
    return style;
}

// 0x003969d0: ZFightController::RequestCoverFire (232 bytes)
void ZFightController::RequestCoverFire(REF rAttacker, REF rTarget) {
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    if (pTarget && IsGeomType<ZLNKWHANDS>(pTarget)) {
        for (int i = 0; i < iNrOfEngagedActors; i++) {
            REF rActor = m_aEngagedActors[i].rActor;
            if (rActor != rAttacker && m_aEngagedActors[i].status == ENGAGED && m_aEngagedActors[i].rTarget == rTarget) {
                ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
                zmsg_fightcontroller_requestcoverfire message;
                message.rRequester = rAttacker;
                message.rTarget = rTarget;
                ScriptSendCommand(pActor, MSG_RequestCoverFire, &message);
            }
        }
    }
}

// 0x00396ab8: ZFightController::HuntingTarget (188 bytes)
void ZFightController::HuntingTarget(REF rAttacker, int channel, REF rTarget) {
    if (iNrOfEngagedActors != 50) {
        ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
        if (pTarget && IsGeomType<ZLNKWHANDS>(pTarget)) {
            AddActor(rAttacker, channel, HUNTING, rTarget);
        }
    }
}

// 0x00396b74: ZFightController::Standby (188 bytes)
void ZFightController::Standby(REF rAttacker, int channel, REF rTarget) {
    if (iNrOfEngagedActors != 50) {
        ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
        if (pTarget && IsGeomType<ZLNKWHANDS>(pTarget)) {
            AddActor(rAttacker, channel, STANDBY, rTarget);
        }
    }
}

// 0x00396c30: ZFightController::UpdateTargetInfo (88 bytes)
void ZFightController::UpdateTargetInfo(REF rActor, REF rTarget, REF rDress) {
    int actorIndx = IsActorInList(rActor);
    if (actorIndx != -1) {
        m_aEngagedActors[actorIndx].rTarget = rTarget;
        m_aEngagedActors[actorIndx].rTargetDress = rDress;
    }
}

// 0x00396c88: ZFightController::SignOff (20 bytes)
void ZFightController::SignOff(REF rAttacker) {
    RemoveActor(rAttacker);
}

// 0x00396c9c: ZFightController::QueryTarget (84 bytes)
REF ZFightController::QueryTarget(REF rAttacker, int channel) {
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].rActor == rAttacker && (m_aEngagedActors[i].channel == channel || channel == CHANNEL_Any)) {
            return m_aEngagedActors[i].rTarget;
        }
    }
    return 0;
}

// 0x00396cf0: ZFightController::QueryShouldAttack (168 bytes)
bool ZFightController::QueryShouldAttack(REF rAttacker, REF rTarget) {
    float fTargetStrength = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rTarget))->GetCombatStrength();
    if (fTargetStrength == 0.0f) {
        fTargetStrength = 5.0f;
    }
    fTargetStrength = ZMAX(fTargetStrength, 5.0f);
    return GetTotalStrength(rTarget) / fTargetStrength < 5.0f;
}

// 0x00396d98: ZFightController::RequestNewPosition (304 bytes)
void ZFightController::RequestNewPosition(REF rAttacker) {
    int indx = IsActorInList(rAttacker);
    if (indx == -1) {
        return;
    }
    REF rTarget = m_aEngagedActors[indx].rTarget;
    m_PosManager.Reset();
    m_PosManager.SetTarget(ZGEOM::RefToPtr(rTarget));
    for (int i = 0; i < iNrOfEngagedActors; i++) {
        if (m_aEngagedActors[i].rTarget == rTarget) {
            m_PosManager.AddAttacker(ZGEOM::RefToPtr(m_aEngagedActors[i].rActor));
        }
    }
    V3 pos;
    if (m_PosManager.GetBetterAttackPos(rAttacker, pos)) {
        v3 vPos;
        vPos.x = pos[0];
        vPos.y = pos[1];
        vPos.z = pos[2];
        SendChangePositionMessage(ZGEOM::RefToPtr(rAttacker), vPos);
    }
}

// 0x00396ec8: ZFightController::PostLoad (352 bytes)
bool ZFightController::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        char cAttackStyle;
        stream.Exchange("m_eCurrentAttackStyle", cAttackStyle);
        m_eCurrentAttackStyle = static_cast<eAttackStyle>(cAttackStyle);
        for (int i = 0; i < iNrOfEngagedActors; i++) {
            sAttacker &rAttacker = m_aEngagedActors[i];
            char cStatus = rAttacker.status;
            char cStyle = rAttacker.style;
            stream.Exchange("rActor", rAttacker.rActor);
            stream.Exchange("iChannel", rAttacker.channel);
            stream.Exchange("status", cStatus);
            stream.Exchange("style", cStyle);
            stream.Exchange("rTarget", rAttacker.rTarget);
            stream.Exchange("rTargetDress", rAttacker.rTargetDress);
            rAttacker.status = static_cast<eStatus>(cStatus);
            rAttacker.style = static_cast<eAttackStyle>(cStyle);
        }
    }
    return bResult;
}

// 0x00397028: ZFightController::PostSave (332 bytes)
void ZFightController::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        char cAttackStyle = m_eCurrentAttackStyle;
        stream.Exchange("m_eCurrentAttackStyle", cAttackStyle);
        for (int i = 0; i < iNrOfEngagedActors; i++) {
            sAttacker &rAttacker = m_aEngagedActors[i];
            char cStatus = rAttacker.status;
            char cStyle = rAttacker.style;
            stream.Exchange("rActor", rAttacker.rActor);
            stream.Exchange("iChannel", rAttacker.channel);
            stream.Exchange("status", cStatus);
            stream.Exchange("style", cStyle);
            stream.Exchange("rTarget", rAttacker.rTarget);
            stream.Exchange("rTargetDress", rAttacker.rTargetDress);
            rAttacker.status = static_cast<eStatus>(cStatus);
            rAttacker.style = static_cast<eAttackStyle>(cStyle);
        }
    }
}

// 0x00397174: AttackerPosManager::AttackerPosManager (20 bytes)
AttackerPosManager::AttackerPosManager() {
    m_fDeltaSlice = 0.52359873f;
}

// 0x00397188: AttackerPosManager::Reset (40 bytes)
void AttackerPosManager::Reset() {
    for (int i = 0; i < 12; i++) {
        m_aSlices[i] = 0;
    }
}

// 0x003971b0: AttackerPosManager::SetTarget (52 bytes)
void AttackerPosManager::SetTarget(ZGEOM *pTarget) {
    float *pos = m_vTargetPos;
    vreset(pos);
    pTarget->GetRootPoint(pos);
}

// 0x003971e4: AttackerPosManager::GetSliceIndex (148 bytes)
int AttackerPosManager::GetSliceIndex(ZGEOM *pGeom) {
    V3 pos;
    vreset(pos);
    pGeom->GetRootPoint(pos);
    float *target = m_vTargetPos;
    vsub(pos, target);
    return static_cast<int>(GetAngle(pos[0], pos[2]) / m_fDeltaSlice);
}

// 0x00397278: AttackerPosManager::AddAttacker (56 bytes)
void AttackerPosManager::AddAttacker(ZGEOM *pAttacker) {
    m_aSlices[GetSliceIndex(pAttacker)]++;
}

// 0x003972b0: AttackerPosManager::GetBetterSlice (176 bytes)
int AttackerPosManager::GetBetterSlice(int indx) {
    int right = indx;
    int left = indx;
    int count = m_aSlices[indx];
    for (int step = 1; step < 3; step++) {
        right = (right + 1) % 12;
        left--;
        if (left < 0) {
            left = 11;
        }
        if (m_aSlices[right] < count && !(m_aSlices[left] < m_aSlices[right])) {
            return step;
        }
        if (m_aSlices[left] < count && !(m_aSlices[right] < m_aSlices[left])) {
            return -step;
        }
    }
    return indx;
}

// 0x00397360: AttackerPosManager::GetBetterAttackPos (544 bytes)
bool AttackerPosManager::GetBetterAttackPos(REF rAttacker, float *pos) {
    ZGEOM *pAttacker = ZGEOM::RefToPtr(rAttacker);
    int sliceIndx = GetSliceIndex(pAttacker);
    int newIndx = GetBetterSlice(sliceIndx);
    if (sliceIndx != newIndx) {
        V3 rotAxis;
        float maxDist = 0.0f;
        pos[2] = maxDist;
        pos[1] = maxDist;
        pos[0] = maxDist;
        pAttacker->GetRootPoint(pos);
        vsub(pos, m_vTargetPos);
        zmath::vset(rotAxis, maxDist, -m_fDeltaSlice, maxDist);
        vscalar(rotAxis, newIndx);
        vrot(pos, rotAxis);
        maxDist = vlen(pos);
        PF4::ZLocation location;
        g_pEngineData->m_pPathfinder4Data->MapLocation(m_vTargetPos, location);
        V2 target;
        target[0] = pos[0] + m_vTargetPos[0];
        target[1] = pos[2] + m_vTargetPos[2];
        V3 hitline[2];
        V3 dummy;
        bool bHitWall;
        PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
        float dist = pf->FindWallIntersection(location, target, maxDist, hitline, dummy, bHitWall, 0, 0, 0);
        if (dist > 300.0f || !bHitWall) {
            if (bHitWall) {
                vsetlen(pos, dist);
            }
            vadd(pos, m_vTargetPos);
            return true;
        }
    }
    return false;
}

// 0x00397580: __static_initialization_and_destruction_0 (616 bytes)

// 0x003977e8: global constructors keyed to ZBoxPrimitive_FightController_ClassInfo (28 bytes)

// 0x00397804: global destructors keyed to ZBoxPrimitive_FightController_ClassInfo (28 bytes)

// 0x00467588: ZFightController::~ZFightController (36 bytes)
ZFightController::~ZFightController() {
}

// 0x004675ac: ZFightController::~ZFightController (64 bytes)

// 0x004675ec: ZFightController::GetProperties (12 bytes)
const ZPropertyInfo &ZFightController::GetProperties() const {
    return Info;
}

// 0x004675f8: ZFightController::CopyData (8 bytes)
void ZFightController::CopyData(ZEventBase *pSource) {
}

// 0x00467600: ZFactoryProducer<ZFightController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZFightController>::Create(ZROUTCLASSINFO &);
