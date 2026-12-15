#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/characters/hm3actoractions.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/abs.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/eventsbase/coli.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/interfaces/hm3actor.si.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levelcontrolm04.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/background/inventory.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/boids/clients/human.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/rigidbody.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/doorclose.h"
#include "hitman3/gui/osd.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

// Actor message ids recovered from the call sites; 0x946 has no recovered name
// and is only sent when a pushed actor is released without falling far.
static const ZMSG MSG_ActorPushed = 0x92b;
static const ZMSG MSG_ActorPushFinished = 0x946;

// 0x0037c5bc: ZHM3ActorPunch::ZHM3ActorPunch (48 bytes)
ZHM3ActorPunch::ZHM3ActorPunch(ZHM3Actor *pActor, bool bIsRight, Animation::Header *pAnimPunch, int iCallBackFrame)
    : ZLnkAction(ACTORACTION_Punch) {
    m_pAnimPunch = pAnimPunch;
    m_pActor = pActor;
    m_bIsRight = bIsRight;
    m_iCallBackFrame = iCallBackFrame;
}

// 0x0037c5ec: ZHM3ActorPunch::ZHM3ActorPunch (32 bytes)
ZHM3ActorPunch::ZHM3ActorPunch(ZHM3Actor *pActor) : ZLnkAction(ACTORACTION_Punch) {
    m_pActor = pActor;
}

// 0x0037c60c: ZHM3ActorPunch::Terminate (8 bytes)
void ZHM3ActorPunch::Terminate() {}

// 0x0037c614: ZHM3ActorPunch::Execute (200 bytes)
bool ZHM3ActorPunch::Execute() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && pHitman->IsInCutsequence())
        return false;
    int animControl = ANIMCON_StopMatching;
    if (m_bIsRight)
        animControl |= ANIMCON_Mirror;
    Animation::ActiveAnimation *pAnim = m_pActor->ActivateAnimSegment(m_pAnimPunch, animControl, 0.0f, m_pAnimPunch->m_Frames - 1, 1.0f);
    if (pAnim) {
        pAnim->AddCallBackAlways(m_iCallBackFrame, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        return true;
    }
    return false;
}

// 0x0037c6dc: ZHM3ActorPunch::SendDamageMessage (248 bytes)
void ZHM3ActorPunch::SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart) {
    ZHM3Damage hm3Damage;
    hm3Damage.m_eDamageType = CLOSECOMBAT;
    hm3Damage.m_fBaseDamage = 5.0f;
    hm3Damage.m_BodyPart = iBodyPart;
    m_pActor->SendCommand(pGeom, g_pEngineData->RegisterZMsg("BiteAttack", 0, 0, 0), &hm3Damage);
}

// 0x0037c7d4: ZHM3ActorPunch::CallBack (364 bytes)
bool ZHM3ActorPunch::CallBack() {
    M33 mMat;
    V3 vPos;
    V3 vSize = { 10.0f, 10.0f, 10.0f };
    // Present in the original: a collision record built and then left unused.
    COLI coli;
    ZActor *pActors[4];
    int iBone = m_bIsRight ? m_pActor->RHandBoneIndex() : m_pActor->LHandBoneIndex();
    m_pActor->GetIKBoneMatPos(iBone, mMat, vPos);
    m_pActor->GetRootMatPos(mMat, vPos);
    uint32 nActors = ZHM3Actor::GetListOfActorsWithinBox(pActors, pActors + 4, mMat, vPos, vSize);
    for (uint32 i = 0; i != nActors; i++) {
        if (pActors[i] == m_pActor)
            continue;
        uint32 iBodyPart = pActors[i]->CheckBoxCollision(mMat, vPos, vSize);
        if (!iBodyPart)
            continue;
        PlayPunchSound();
        SendDamageMessage(pActors[i], iBodyPart);
    }
    return false;
}

// 0x0037c940: ZHM3ActorPunch::PlayPunchSound (236 bytes)
void ZHM3ActorPunch::PlayPunchSound() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!g_pSysInterface->m_pSoundDll)
        return;
    if (!m_pActor)
        return;
    if (!pHitman)
        return;
    int32 lBodyPartMaterial = m_pActor->GetMaterialDef().GetSoundFromEnumIndex(ZLNKWHANDS::eLefthand);
    uint32 lItemMaterial = pHitman->GetMaterialDef().GetSoundFromEnumIndex(ZLNKWHANDS::eTorsosurface);
    int32 lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lItemMaterial, lBodyPartMaterial);
    if (!lResourceIdx)
        return;
    V3 p0;
    vset(p0, 0.0f, 0.0f, 0.0f);
    ZBaseGeom *pBaseGeom = pHitman->m_pBaseGeom;
    ZGROUP *pGroup = pBaseGeom->ParentGroup();
    REF rSender = m_pActor->GetRef();
    pGroup->AddSound3d(pBaseGeom->m_mMat, p0, lResourceIdx, eAudioEvent_SHOT_SILENCED1, rSender, 0);
}

// 0x0037ca2c: ZHM3ActorPunch::Save (8 bytes)
void ZHM3ActorPunch::Save(ZSaveGame &SaveGame) {}

// 0x0037ca34: ZHM3ActorPunch::Load (8 bytes)
void ZHM3ActorPunch::Load(ZLoadGame &LoadGame) {}

// 0x0037ca3c: ZHM3ActorPunch::LoadSave (152 bytes)
void ZHM3ActorPunch::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZHM3Actor *>(pActor);
    stream.Exchange("m_pAnimPunch", m_pAnimPunch);
    stream.Exchange("m_bIsRight", m_bIsRight);
    stream.Exchange("m_iCallBackFrame", m_iCallBackFrame);
}

// 0x0037cad4: ZHM3ActorActionPushed::ZHM3ActorActionPushed (196 bytes)
ZHM3ActorActionPushed::ZHM3ActorActionPushed(ZHM3Actor *pActor, Animation::Header *pSpecialAnim) : ZLnkAction(ACTORACTION_Pushed) {
    m_pAnimPushed = pSpecialAnim;
    m_bSpecialAnim = false;
    m_bUseMirroredAnim = false;
    m_bPushedFromHSMode = false;
    m_pActor = pActor;
    m_pBoneAnim = 0;
    m_iNrOfFrames = 0;
    m_bUnconsciousOnExit = false;
    m_AnimId = 0;
    m_ePushedFrom = eFromFront;
    m_fAssailantAngle = 0.0f;
    m_bFallFar = false;
    m_bHitRail = false;
    m_bStopCheckingForCollision = false;
    m_pPushOverRailAnim = 0;
    mreset(m_mPushOverRailMat);
    vreset(m_vPushOverRailPos);
    mreset(m_mColiBoxMat);
    vreset(m_vColiBoxPos);
    vreset(m_vColiBoxSize);
}

// 0x0037cb98: ZHM3ActorActionPushed::Execute (1012 bytes)
bool ZHM3ActorActionPushed::Execute() {
    int32 nFrame;
    int32 animMode;
    m_ePushedFrom = DeterminePushedFromDirection(GetHM3GameData()->GetHitman());
    if (m_ePushedFrom == eFromRight)
        m_bUseMirroredAnim = true;
    m_bFallFar = IsGoingToFallFar(m_ePushedFrom);
    if (IsCollidingWithBackground()) {
        if (m_pAnimPushed) {
            V3 v;
            vreset(v);
            v3copy(m_pActor->m_vLastHitPos, v);
            v3copy(m_pActor->m_vLastHitDir, v);
            m_pActor->m_fLastHitForce = 0.0f;
            m_pActor->SendCommand(ZMSG_ActorUnconscious, 0, 0);
        }
        m_bFallFar = false;
        return false;
    }
    if (m_bFallFar) {
        m_pActor->flags2.bits.m_bDoNotMoveHipOutOfGeometry = true;
        m_pActor->SendCommand(static_cast<ZMSG>(MSG_ActorPushedFalling), 0, 0);
    } else {
        m_pActor->SendCommand(MSG_ActorPushed, 0, 0);
    }
    m_bSpecialAnim = false;
    if (!m_pAnimPushed) {
        m_pAnimPushed = SelectPushedAnimation(m_ePushedFrom, m_bFallFar);
    } else {
        m_bSpecialAnim = true;
        m_pAnimPushed = SelectPushedAnimation(m_ePushedFrom, true);
    }
    if (!m_pAnimPushed)
        return true;
    m_iNrOfFrames = m_pAnimPushed->m_Frames - 1;
    m_pActor->StopAllAnims(false);
    animMode = ANIMCON_StopMatching;
    if (m_bUseMirroredAnim)
        animMode |= ANIMCON_Mirror;
    if (m_bSpecialAnim) {
        nFrame = Animation::manager->GetFrameFromMetaValue(m_pAnimPushed->m_MetaDataOffset, 1, 0);
        if (nFrame == -1)
            nFrame = 0;
        m_pBoneAnim = m_pActor->ActivateAnimSegment(m_pAnimPushed, animMode, nFrame, m_iNrOfFrames, 1.0f);
    } else {
        nFrame = Animation::manager->GetFrameFromMetaValue(m_pAnimPushed->m_MetaDataOffset, 0xe, 0);
        if (nFrame == -1)
            nFrame = 0;
        m_pBoneAnim = m_pActor->ActivateAnimSegment(m_pAnimPushed, animMode, nFrame, m_iNrOfFrames, 1.0f);
        if (m_bPushedFromHSMode) {
            V3 v0;
            V3 v1;
            M33 m0;
            zmath::vset(v1, 0.0f, 0.0f, 40.0f);
            GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootVect(v1);
            GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
            vadd(v0, v1);
            m_pActor->SetActiveAnimDestination(m0, v0, 2.0f);
        }
    }
    if (!m_pBoneAnim)
        return false;
    m_AnimId = m_pBoneAnim->sequenceId;
    PlayTargetPushedSound();
    if (m_bFallFar || m_ePushedFrom == eFromBack || m_bSpecialAnim) {
        nFrame = Animation::manager->GetFrameFromMetaValue(m_pAnimPushed->m_MetaDataOffset, 5, 0);
        if (nFrame == -1)
            nFrame = 0;
        if (m_pActor->IsOnStairs() && nFrame >= 3) {
            if (m_bSpecialAnim)
                nFrame -= 3;
        }
        m_pBoneAnim->AddCallBack(nFrame, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, 0, 0);
    }
    return true;
}

// 0x0037cf8c: ZHM3ActorActionPushed::Terminate (636 bytes)
void ZHM3ActorActionPushed::Terminate() {
    if ((m_bUnconsciousOnExit && m_ePushedFrom == eFromBack) || m_bSpecialAnim) {
        float fFrame = 0.0f;
        if (m_pBoneAnim)
            fFrame = m_pBoneAnim->frame;
        m_pActor->StopAllAnims(false);
        // Operand order is significant: it reproduces the original c.olt.s/bc1t pair.
        if (m_bSpecialAnim || 11.0f < fFrame || m_pActor->GetHitpoints() < 5.0f || m_pActor->IsInElevator()) {
            V3 vNoDirection;
            vreset(vNoDirection);
            v3copy(m_pActor->m_vLastHitPos, vNoDirection);
            v3copy(m_pActor->m_vLastHitDir, vNoDirection);
            m_pActor->m_fLastHitForce = 0.0f;
            m_pActor->SendCommand(ZMSG_ActorUnconscious, 0, 0);
            return;
        }
        V3 pos;
        M33 mat;
        m_pActor->GetRootTM(mat, pos);
        V3 vActorPos;
        v3copy(vActorPos, m_pActor->m_Entity.GetPosition());
        if (vdist(pos, vActorPos) > 0.0f) {
            m_pActor->MoveToMatPos(mat, vActorPos);
        } else {
            vaddscalar(pos, pos, mat, 20.0f);
            m_pActor->MoveToMatPos(mat, pos);
        }
        m_pActor->TakeDamage(4.0f);
        const char *szAnimPostStun = "/CloseCombat/Pacify_Ambient_01";
        m_pActor->SendCommand(ZMSG_ActorHurt, &szAnimPostStun, 0);
    } else {
        if (m_bFallFar) {
            m_pActor->ActivateRagdollNextFrame();
        } else {
            m_pActor->StopAllAnims(false);
            m_pActor->SendCommand(MSG_ActorPushFinished, 0, 0);
        }
    }
}

// 0x0037d208: ZHM3ActorActionPushed::CallBack (96 bytes)
bool ZHM3ActorActionPushed::CallBack() {
    if (m_bSpecialAnim || (m_ePushedFrom == eFromBack && !m_bFallFar)) {
        if (!m_bStopCheckingForCollision) {
            m_bStopCheckingForCollision = true;
            return true;
        }
    }
    if (m_bFallFar) {
        if (m_bHitRail) {
            return true;
        }
    }
    return false;
}

// 0x0037d268: ZHM3ActorActionPushed::Update (472 bytes)
bool ZHM3ActorActionPushed::Update() {
    if (!m_pActor->IsAnimationRunning(m_AnimId))
        return false;
    V3 vPos;
    M33 mMat;
    if (!m_bStopCheckingForCollision) {
        m_pActor->GetActorRootTM(mMat, vPos);
        if (!m_bFallFar) {
            float fOldY = vPos[1];
            m_pActor->SetShootIntoGround(true);
            m_pActor->ShootIntoGround(vPos, true, true);
            if (vPos[1] - fOldY < 30.0f)
                m_pActor->SetActorRootTM(mMat, vPos);
        }
        m_bUnconsciousOnExit = IsCollidingWithBackground();
        if (m_bHitRail && (m_bUnconsciousOnExit || vdist(vPos, m_vPushOverRailPos) < 30.0f)) {
            int animControl = ANIMCON_StopMatching;
            if (m_bUseMirroredAnim)
                animControl |= ANIMCON_Mirror;
            m_bStopCheckingForCollision = true;
            m_pBoneAnim = m_pActor->ActivateAnimSegment(m_pPushOverRailAnim, animControl, 0.0f, m_pPushOverRailAnim->m_Frames - 1, 1.0f);
            m_pActor->SetActiveAnimDestination(m_mPushOverRailMat, m_vPushOverRailPos, 8.0f);
            if (m_pBoneAnim) {
                m_AnimId = m_pBoneAnim->sequenceId;
                m_bUnconsciousOnExit = false;
            }
            return true;
        }
        return !m_bUnconsciousOnExit;
    }
    if (m_bSpecialAnim) {
        m_bUnconsciousOnExit = true;
        m_ePushedFrom = eFromBack;
        return false;
    }
    return true;
}

// 0x0037d440: ZHM3ActorActionPushed::PlayTargetPushedSound (104 bytes)
void ZHM3ActorActionPushed::PlayTargetPushedSound() {
    m_pActor->StopSpeech(false);
    if (m_bFallFar)
        m_pActor->PlaySpeech(eAudioType_PAIN, eAudioEvent_PAIN, true);
    else
        m_pActor->PlaySpeech(eAudioType_PUSHED, eAudioEvent_HITMAN_THREATENING, true);
}

// 0x0037d4a8: ZHM3ActorActionPushed::SetupPushedOverRailAnimation (244 bytes)
void ZHM3ActorActionPushed::SetupPushedOverRailAnimation(float *vRailPos, float *vRailNormal, EDirection ePushedFrom) {
    const char *pAnimName;
    switch (ePushedFrom) {
    case eFromLeft:
        pAnimName = "/Push/Left_Off_Rail";
        break;
    case eFromRight:
        pAnimName = "/Push/Left_Off_Rail";
        break;
    case eFromBack:
        pAnimName = "/Push/Back_Off_Rail";
        break;
    case eFromFront:
        pAnimName = "/Push/Front_Off_Rail";
        break;
    }
    float vRootPos[3];
    m_pActor->GetRootTM(m_mPushOverRailMat, vRootPos);
    v3copy(m_vPushOverRailPos, vRailPos);
    vaddscalar(m_vPushOverRailPos, m_vPushOverRailPos, vRailNormal, -25.0f);
    m_pPushOverRailAnim = m_pActor->GetAnimHeaderFromVariation(m_pActor->GetAnimVariationHandle(pAnimName));
}

// 0x0037d59c: ZHM3ActorActionPushed::SelectPushedAnimation (172 bytes)
Animation::Header *ZHM3ActorActionPushed::SelectPushedAnimation(EDirection ePushedFrom, bool bFallFar) const {
    const char *pAnim;
    switch (ePushedFrom) {
    case eFromLeft:
        pAnim = bFallFar ? "/Push/Trip_Left" : "/Push/StepBack_Left";
        break;
    case eFromRight:
        pAnim = bFallFar ? "/Push/Trip_Left" : "/Push/StepBack_Left";
        break;
    case eFromFront:
        pAnim = bFallFar ? "/Push/Trip_Front" : "/Push/StepBack_Front";
        break;
    case eFromBack:
        pAnim = "/Push/Trip_Back";
        break;
    }
    ZAnimVariationHandle hAnimVariation(m_pActor->GetAnimVariationHandle(pAnim));
    return m_pActor->GetAnimHeaderFromVariation(hAnimVariation);
}

// 0x0037d648: ZHM3ActorActionPushed::DeterminePushedFromDirection (132 bytes)
ZHM3ActorActionPushed::EDirection ZHM3ActorActionPushed::DeterminePushedFromDirection(ZLNKOBJ *pAttacker) const {
    if (m_bPushedFromHSMode)
        return eFromBack;
    float fAssailantAngle = 0.0f;
    if (pAttacker)
        fAssailantAngle = m_pActor->GetAngleToObject(pAttacker);
    float fAbsAngle = ZAbs(fAssailantAngle);
    if (fAbsAngle < 45.0f)
        return eFromFront;
    if (fAbsAngle > 135.0f)
        return eFromBack;
    if (fAssailantAngle <= 135.0f) {
        if (fAssailantAngle >= 45.0f)
            return eFromRight;
        return eFromLeft;
    }
    return eFromLeft;
}

// 0x0037d6cc: ZHM3ActorActionPushed::IsGoingToFallFar (1616 bytes)
bool ZHM3ActorActionPushed::IsGoingToFallFar(EDirection ePushedFrom) {
    M33 mMat;
    V3 vPos;
    float fDistance;
    float fSideDistance;
    V3 vStart;
    M33 mBox;
    V3 vBox;
    V3 vUp;
    V3 dir;
    V3 s;
    float l;
    mreset(mMat);
    fDistance = 230.0f;
    fSideDistance = 200.0f;
    m_pActor->GetMatPos(mMat, vPos);
    v3copy(vStart, vPos);
    switch (ePushedFrom) {
    case eFromBack:
        vPos[2] -= fDistance;
        break;
    case eFromFront:
        vPos[2] += fDistance;
        break;
    case eFromLeft:
        vPos[0] -= fSideDistance;
        break;
    case eFromRight:
        vPos[0] += fSideDistance;
        break;
    }
    m_pActor->GetRootMatPos(mMat, vPos);
    m_pActor->GetRootPoint(vStart);
    vPos[1] += 140.0f;
    vStart[1] += 140.0f;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    vsub(dir, vPos, vStart);
    createmat(mBox, dir, vUp);
    vscalar(dir, 0.5f);
    l = vnorm(dir) - 5.0f;
    zmath::vset(s, 30.0f, 35.0f, l + 5.0f);
    vscalar(dir, l);
    vadd(vBox, vStart, dir);
    v3copy(m_vColiBoxPos, vBox);
    m_vColiBoxPos[1] -= 40.0f;
    v3copy(m_vColiBoxSize, s);
    m_vColiBoxSize[1] = 100.0f;
    mcpy(m_mColiBoxMat, mBox);
    if (IsCollidingWithBackground(mBox, vBox, s)) {
        m_bHitRail = false;
        return false;
    }
    vStart[1] -= 80.0f;
    vscalar(dir, 2.0f);
    COLI coli;
    v3copy(coli.ln, dir);
    v3copy(coli.lp, vStart);
    m_bHitRail = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
    ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
    if (m_bHitRail) {
        if (striwcmp(pGeom->Name(), "*Rail*") != 0)
            m_bHitRail = false;
    }
    V3 railPos;
    if (m_bHitRail) {
        V3 railNormal;
        vaddscalar(railPos, coli.lp, coli.ln, coli.t);
        coli.Normal(railNormal);
        pGeom->GetRootVect(railNormal);
        vnorm(dir);
        if (ZDot(dir, railNormal) > 0.0f)
            vneg(railNormal);
        vaddscalar(vBox, railPos, dir, 50.0f);
        zmath::vset(s, 15.0f, 50.0f, 15.0f);
        if (IsCollidingWithBackground(mBox, vBox, s)) {
            m_bHitRail = false;
            return false;
        }
        v3copy(coli.lp, railPos);
        zmath::vset(dir, 0.0f, -100.0f, 0.0f);
        coli.t = 1.0f;
        v3copy(coli.ln, dir);
        vaddscalar(coli.lp, railNormal, 1.0f);
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
            vaddscalar(railPos, coli.lp, coli.ln, coli.t);
        } else {
            V3 actorPos;
            vreset(actorPos);
            m_pActor->GetRootPoint(actorPos);
            railPos[1] = actorPos[1];
        }
        SetupPushedOverRailAnimation(railPos, railNormal, ePushedFrom);
        return true;
    }
    V3 vArrow;
    zmath::vset(vArrow, 0.0f, -180.0f, 0.0f);
    coli.t = 1.0f;
    v3copy(coli.ln, vArrow);
    v3copy(coli.lp, vPos);
    return !g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
}

// 0x0037dd1c: ZHM3ActorActionPushed::IsCollidingWithBackground (384 bytes)
bool ZHM3ActorActionPushed::IsCollidingWithBackground() {
    V3 vPos;
    V3 vSize;
    V3 vBonePos;
    V3 vBoneSize;
    M33 mBone;
    V3 vBox;
    V3 vBoxSize;
    M33 mBox;
    m_pActor->GetIKBoneMatPos(m_pActor->GetBoneNrFromId(PELVIS), mBone, vPos);
    m_pActor->GetRootMatPos(mBone, vPos);
    m_pActor->GetBoneSize(m_pActor->GetBoneNrFromId(PELVIS), vSize);
    m_pActor->GetIKBonePos(m_pActor->GetBoneNrFromId(HEAD), vBonePos);
    m_pActor->GetRootPoint(vBonePos);
    m_pActor->GetBoneSize(m_pActor->GetBoneNrFromId(HEAD), vBoneSize);
    CalcBoxMatPosSize(mBox, vBox, vBoxSize, vPos, vSize, vBonePos, vBoneSize, mBone);
    return IsCollidingWithBackground(mBox, vBox, vBoxSize);
}

// 0x0037de9c: ZHM3ActorActionPushed::IsCollidingWithBackground (256 bytes)
bool ZHM3ActorActionPushed::IsCollidingWithBackground(float *m0, float *p0, float *s0) {
    char pMemBuffer[0x6000];
    ZCollisionBox *pBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(pMemBuffer, 0x6000);
    pBox->SetBox(m_mColiBoxMat, m_vColiBoxPos, m_vColiBoxSize);
    uint32 lControl = (m_pActor->m_pBaseGeom->m_lControl & COLIMASK_All) | COLIMASK_Background | COLIMASK_Shot;
    m_pActor->m_pBaseGeom->SetControl(0, lControl);
    pBox->GetStrips(COLIMASK_Sight);
    m_pActor->m_pBaseGeom->SetControl(lControl, 0);
    bool bCollision = pBox->CheckBoxCollision(m0, p0, s0);
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pBox);
    return bCollision;
}

// 0x0037df9c: ZHM3ActorActionPushed::CalcBoxMatPosSize (448 bytes)
void ZHM3ActorActionPushed::CalcBoxMatPosSize(float *mBox, float *vBox, float *vBoxSize, float *p0, float *s0, float *p1, float *s1, float *vUp) const {
    V3 center;
    V3 displacement;
    V3 size;
    M33 orientation;
    const float fMinSize = 15.0f;
    float dx = p1[0] - p0[0];
    float dy = p1[1] - p0[1];
    float dz = p1[2] - p0[2];
    displacement[0] = dx;
    displacement[1] = dy;
    displacement[2] = dz;
    vscalar(center, displacement, 0.5f);
    createmat(orientation, center, vUp);
    size[0] = ZMAX(ZMAX(s1[0], s0[0]), fMinSize);
    size[1] = ZMAX(ZMAX(s1[1], s0[1]), fMinSize);
    size[2] = vlen(center) + 20.0f;
    if (m_pActor->IsOnStairs())
        size[2] += 20.0f;
    vadd(center, p0);
    mcpy(mBox, orientation);
    v3copy(vBox, center);
    v3copy(vBoxSize, size);
}

// 0x0037e15c: ZHM3ActorActionPushed::LoadSave (496 bytes)
void ZHM3ActorActionPushed::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZHM3Actor *>(pActor);
    SaveLnkActionActiveAnim(stream, saving, m_pActor, &m_pBoneAnim);
    int iPushedFrom = m_ePushedFrom;
    stream.Exchange("dir", iPushedFrom);
    m_ePushedFrom = static_cast<EDirection>(iPushedFrom);
    stream.Exchange("m_pAnimPushed", m_pAnimPushed);
    stream.Exchange("m_bSpecialAnim", m_bSpecialAnim);
    stream.Exchange("m_bUseMirroredAnim", m_bUseMirroredAnim);
    stream.Exchange("m_bPushedFromHSMode", m_bPushedFromHSMode);
    stream.Exchange("m_iNrOfFrames", m_iNrOfFrames);
    stream.Exchange("m_bUnconsciousOnExit", m_bUnconsciousOnExit);
    stream.Exchange("m_AnimId", m_AnimId);
    stream.Exchange("m_fAssailantAngle", m_fAssailantAngle);
    stream.Exchange("m_bFallFar", m_bFallFar);
    stream.Exchange("m_bHitRail", m_bHitRail);
    stream.Exchange("m_bStopCheckingForCollision", m_bStopCheckingForCollision);
    stream.Exchange("m_pPushOverRailAnim", m_pPushOverRailAnim);
    stream.Exchange("m_mPushOverRailMat", m_mPushOverRailMat);
    stream.Exchange("m_vPushOverRailPos", m_vPushOverRailPos);
    stream.Exchange("m_mColiBoxMat", m_mColiBoxMat);
    stream.Exchange("m_vColiBoxPos", m_vColiBoxPos);
    stream.Exchange("m_vColiBoxSize", m_vColiBoxSize);
}

// 0x0037e34c: ZHM3ActorStrangleInElevator::ZHM3ActorStrangleInElevator (160 bytes)
ZHM3ActorStrangleInElevator::ZHM3ActorStrangleInElevator(ZHM3Actor *pActor) : ZLnkAction(ACTORACTION_StrangleInElevator) {
    m_pActor = pActor;
    m_pHeadAnim = 0;
    m_pFeetAnim = 0;
    m_nCounter = 0;
    m_fTimer = -1.0f;
    vreset(m_vLHItemPos);
    vreset(m_vRHItemPos);
    mreset(m_mLHItemMat);
    mreset(m_mRHItemMat);
    m_pLHItem = 0;
    m_pRHItem = 0;
    m_pElevator = 0;
    m_bItemsDropped = false;
    m_pHatch = 0;
}

// 0x0037e3ec: ZHM3ActorStrangleInElevator::Execute (608 bytes)
bool ZHM3ActorStrangleInElevator::Execute() {
    m_pHeadAnim = m_pActor->GetAnimHeaderFromHandleName("/Die/Garotte_01");
    m_pFeetAnim = m_pActor->GetAnimHeaderFromHandleName("/Die/Die_Elevator");
    m_pActor->SetMovePoolWeight(0.0f);
    Animation::ActiveAnimation *pBoneAnim = m_pActor->ActivateAnimSegment(m_pHeadAnim, ANIMCON_StopMatching, 15.0f, 30.0f, 1.0f);
    if (!pBoneAnim)
        return false;
    m_pActor->SetBeingKilled(true);
    ZCheckVisible::Instance().AddSeeableActor(m_pActor, SEEABLE_Actor);
    pBoneAnim->AddCallBackAlways(30.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    CalcHeadCamera(m_vFrom, m_vTo);
    GetHM3GameData()->GetHitman()->CameraControl()->SetAndActivatePositionalCamera(m_vFrom, m_vTo);
    GetHM3GameData()->GetHitman()->DisableControls(0);
    m_pLHItem = m_pActor->GetLHandItem();
    m_pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_pActor->IsInElevator()));
    if (!m_pElevator)
        return false;
    if (m_pLHItem) {
        m_pLHItem->GetItemRootTM(m_mLHItemMat, m_vLHItemPos);
        m_pElevator->GetLocalMatPos(m_mLHItemMat, m_vLHItemPos);
        if (HolsterSmallItems(m_pLHItem, false))
            m_pLHItem = 0;
    }
    m_pRHItem = m_pActor->GetRHandItem();
    if (m_pRHItem) {
        m_pRHItem->GetItemRootTM(m_mRHItemMat, m_vRHItemPos);
        m_pElevator->GetLocalMatPos(m_mRHItemMat, m_vRHItemPos);
        if (HolsterSmallItems(m_pRHItem, true))
            m_pRHItem = 0;
    }
    return true;
}

// 0x0037e64c: ZHM3ActorStrangleInElevator::CallBack (704 bytes)
bool ZHM3ActorStrangleInElevator::CallBack() {
    int iStep = m_nCounter++;
    if (iStep == 0) {
        Animation::ActiveAnimation *pAnim = m_pActor->ActivateAnimSegment(m_pFeetAnim, ANIMCON_StopMatching, 0.0f,
            m_pFeetAnim->m_Frames - 1, 1.0f);
        pAnim->AddCallBackAlways(m_pFeetAnim->m_Frames - 1,
            static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        CalcFeetCamera(m_vFrom, m_vTo);
        V3 vFrom;
        V3 vTo;
        UpdateFeetCamera(vFrom, vTo);
        GetHM3GameData()->GetHitman()->m_pCameraControl->SetPositionalCameraPositionPos(vFrom);
        GetHM3GameData()->GetHitman()->m_pCameraControl->SetPositionalCameraFocusPos(vTo);
    } else if (iStep == 1) {
        m_pActor->flags.bits.m_bIsBeingKilled = false;
        ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(m_pActor);
        ZGEOM *pElevator = ZGEOM::RefToPtr(m_pActor->IsInElevator());
        M33 mat;
        V3 pos;
        m_pActor->GetActorRootTM(mat, pos);
        V3 vBodyPos;
        vreset(vBodyPos);
        REF rBodyPos = 0;
        pElevator->SendCommand(g_pEngineData->RegisterZMsg("GetBodyPosGeom", 0, 0, 0), &rBodyPos, 0);
        if (rBodyPos)
            ZGEOM::RefToPtr(rBodyPos)->GetRootPoint(vBodyPos);
        else
            GetHM3GameData()->GetHitman()->GetRootPoint(vBodyPos);
        vBodyPos[1] += m_pActor->GetElevatorDeltaY();
        m_pActor->SetActorRootTM(mat, vBodyPos);
        ZVector3f &vTrackerPos = m_pActor->m_pkBoid->m_Tracker;
        vTrackerPos = ZVector3f(vBodyPos[0], vBodyPos[1], vBodyPos[2]);
        m_pActor->SetShootIntoGround(false);
        m_pActor->ActivateRagdoll(true, true, false);
        m_pActor->SetForceOnScreen(true);
    }
    return true;
}

// 0x0037e90c: ZHM3ActorStrangleInElevator::Update (304 bytes)
bool ZHM3ActorStrangleInElevator::Update() {
    V3 to, from;
    if (m_nCounter == 0)
        CalcHeadCamera(from, to);
    else
        UpdateFeetCamera(from, to);
    GetHM3GameData()->GetHitman()->m_pCameraControl->SetPositionalCameraPositionPos(from);
    GetHM3GameData()->GetHitman()->m_pCameraControl->SetPositionalCameraFocusPos(to);
    if (m_nCounter >= 2) {
        if (m_fTimer == -1.0f) {
            m_fTimer = 0.0f;
        } else {
            m_fTimer += g_pSysInterface->DeltaFrameTime;
            if (m_fTimer > 0.5f && !m_bItemsDropped) {
                if (m_pRHItem)
                    DropItemInElevator(m_pRHItem, true);
                if (m_pLHItem)
                    DropItemInElevator(m_pLHItem, false);
                m_bItemsDropped = true;
            }
            if (m_fTimer > 2.0f)
                return false;
        }
    }
    return true;
}

// 0x0037ea3c: ZHM3ActorStrangleInElevator::Terminate (252 bytes)
void ZHM3ActorStrangleInElevator::Terminate() {
    float vhitlocationx = 0.0f;
    int idamage = 1000;
    const char *shitanim = "";
    int idamagetype = STRANGLE_IN_ELEVATOR;
    int ianimmode = 1;
    REF rowner = GetHM3GameData()->m_rHitman;
    zmsg_actordamage damage;
    damage.vhitlocationx = vhitlocationx;
    damage.vhitlocationy = vhitlocationx;
    damage.vhitlocationz = vhitlocationx;
    damage.vhitdirectionx = vhitlocationx;
    damage.vhitdirectiony = vhitlocationx;
    damage.vhitdirectionz = vhitlocationx;
    damage.idamage = idamage;
    damage.rowner = rowner;
    damage.shitanim = shitanim;
    damage.ihitlink = 0;
    damage.idamagetype = idamagetype;
    damage.ibigforce = 0;
    damage.rweapon = 0;
    damage.ianimmode = ianimmode;
    m_pActor->SendCommand(MSG_ActorDamage, &damage, 0);
    m_pActor->flags2.bits.m_bForceDisableDragAction = true;
    m_pActor->flags2.bits.m_bDoNotAddActorToVisionSystem = true;
    m_pActor->flags2.bits.m_bDisableRagdollForShots = true;
    GetHM3GameData()->GetHitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    GetHM3GameData()->GetHitman()->EnableControls();
}

// 0x0037eb38: ZHM3ActorStrangleInElevator::Save (8 bytes)
void ZHM3ActorStrangleInElevator::Save(ZSaveGame &SaveGame) {}

// 0x0037eb40: ZHM3ActorStrangleInElevator::Load (8 bytes)
void ZHM3ActorStrangleInElevator::Load(ZLoadGame &LoadGame) {}

// 0x0037eb48: ZHM3ActorStrangleInElevator::CalcHeadCamera (132 bytes)
void ZHM3ActorStrangleInElevator::CalcHeadCamera(float *vFrom, float *vTo) {
    zmath::vset(vFrom, 0.0f, 140.0f, -50.0f);
    m_pActor->GetRootPoint(vFrom);
    M33 boneMatrix;
    m_pActor->GetBoneMatPos(boneMatrix, vTo, SPINE_1);
    m_pActor->GetRootMatPos(boneMatrix, vTo);
}

// 0x0037ebcc: ZHM3ActorStrangleInElevator::CalcFeetCamera (748 bytes)
void ZHM3ActorStrangleInElevator::CalcFeetCamera(float *vFrom, float *vTo) {
    float t = 0.0f;
    ZGROUP *pElevGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_pActor->IsInElevator()));
    zmath::vset(vFrom, t, 35.0f, -100.0f);
    m_pActor->GetRootPoint(vFrom);
    zmath::vset(vTo, t, 20.0f, t);
    m_pActor->GetRootPoint(vTo);
    COLI coli;
    coli.m_bBothSides = true;
    v3copy(coli.lp, vTo);
    vsub(coli.ln, vFrom, vTo);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight | COLIMASK_Hero, -1, true, true)) {
        t = coli.t;
        coli.t = 1.0f;
        zmath::vset(vFrom, 0.0f, 35.0f, 100.0f);
        m_pActor->GetRootPoint(vFrom);
        v3copy(coli.lp, vTo);
        vsub(coli.ln, vFrom, vTo);
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true)) {
            if (coli.t < t) {
                zmath::vset(vFrom, 0.0f, 35.0f, -100.0f);
            } else {
                t = coli.t;
                zmath::vset(vFrom, 0.0f, 35.0f, 100.0f);
            }
            m_pActor->GetRootPoint(vFrom);
            vsub(coli.ln, vFrom, vTo);
            vscalar(coli.ln, t - 0.0001220703125f);
            vadd(vFrom, vTo, coli.ln);
        } else {
            zmath::vset(vFrom, 0.0f, 35.0f, 100.0f);
            m_pActor->GetRootPoint(vFrom);
        }
    }
    if (pElevGroup) {
        pElevGroup->GetLocalPoint(vFrom);
        pElevGroup->GetLocalPoint(vTo);
    }
}

// 0x0037eeb8: ZHM3ActorStrangleInElevator::UpdateFeetCamera (204 bytes)
void ZHM3ActorStrangleInElevator::UpdateFeetCamera(float *vFrom, float *vTo) {
    ZGEOM *elevator = ZGEOM::RefToPtr(m_pActor->IsInElevator());
    v3copy(vFrom, m_vFrom);
    v3copy(vTo, m_vTo);
    if (elevator) {
        elevator->GetRootPoint(vFrom);
        elevator->GetRootPoint(vTo);
    }
}

// 0x0037ef84: ZHM3ActorStrangleInElevator::DropItemInElevator (956 bytes)
void ZHM3ActorStrangleInElevator::DropItemInElevator(ZItem *pItem, bool bRight) {
    V3 v0;
    M33 m0;
    if (bRight) {
        v3copy(v0, m_vRHItemPos);
        mcpy(m0, m_mRHItemMat);
        m_pActor->AttachRHandItem(0);
    } else {
        v3copy(v0, m_vLHItemPos);
        mcpy(m0, m_mLHItemMat);
        m_pActor->AttachLHandItem(0);
    }
    pItem->SetState(IS_NORMAL, 0);
    pItem->SetItemOwner(0, m_pElevator, true, true);
    m_pElevator->GetRootMatPos(m0, v0);
    pItem->SetRootTM(m0, v0);
    m_pActor->OnReleaseItemFromHands(pItem);
    uint32 Material[1];
    Material[0] = pItem->GetItemTemplate()->GetMaterial();
    ZEventBase *pEvent = pItem->AddEvent("ZGEOM_QRigidBody");
    pEvent->Call(ZEventBase::ROUTCASE_Command, Material, g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
    bool bSendImpactEvent[1];
    bSendImpactEvent[0] = pItem->GetItemTemplate()->GetSendImpactEvent();
    if (!bSendImpactEvent[0]) {
        pEvent->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent, g_pEngineData->RegisterZMsg("SetImpactEvent", 0, 0, 0));
    }
    SRigidBodyVelocity vel;
    pItem->GetRootTM(vel.m_mOldMat, vel.m_vOldPos);
    if (IsGeomType<ZItemWeapon>(pItem)) {
        M33 m;
        zmath::vset(&m[6], 1.0f, 0.0f, 0.0f);
        zmath::vset(&m[3], 0.0f, 0.0f, -1.0f);
        zmath::vset(&m[0], 0.0f, 1.0f, 0.0f);
        mcpy(vel.m_mMat, m);
        mcpy(vel.m_mOldMat, m);
        pItem->SetRootTM(vel.m_mOldMat, vel.m_vOldPos);
    } else {
        mcpy(vel.m_mMat, vel.m_mOldMat);
    }
    v3copy(vel.m_vPos, vel.m_vOldPos);
    float fDt = g_pSysInterface->FrameTime - g_pSysInterface->PreFrameTime;
    vel.m_fTime = fDt * fDt;
    V3 down;
    zmath::vset(down, 0.0f, -0.1f, 0.0f);
    vaddscalar(vel.m_vPos, down, vel.m_fTime);
    pEvent->Call(ZEventBase::ROUTCASE_Command, &vel, g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
    pEvent->Call(ZEventBase::ROUTCASE_Command, 0, g_pEngineData->RegisterZMsg("Activate", 0, 0, 0));
}

// 0x0037f340: ZHM3ActorStrangleInElevator::HolsterSmallItems (432 bytes)
bool ZHM3ActorStrangleInElevator::HolsterSmallItems(ZItem *pItem, bool bRight) {
    if (IsGeomType<ZItemWeapon>(pItem)) {
        ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(pItem->GetItemTemplate());
        if (!pTemplate)
            return false;
        WEAPONTYPE wt = pTemplate->GetWeaponType();
        if (static_cast<unsigned int>(wt) >= WT_MACHINEGUN && wt != WT_CLOSECOMBAT)
            return false;
    } else if (pItem->GetItemTemplate()->GetItemSize() != ITEMSIZE_SMALL) {
        return false;
    }
    CInventory *pInventory = 0;
    ZEventBase *pEvent = m_pActor->FindEvent("Inventory");
    if (!pEvent)
        pEvent = m_pActor->AddEvent("ZGEOM_Inventory");
    if (pEvent)
        pInventory = static_cast<CInventory *>(pEvent);
    if (!pInventory)
        return false;
    if (bRight)
        m_pActor->AttachRHandItem(0);
    else
        m_pActor->AttachLHandItem(0);
    pItem->SetState(IS_HIDE, 0);
    bool bExists = false;
    pInventory->IsItemInInventory(pItem->GetRef(), &bExists);
    if (!bExists)
        pInventory->AddItem(pItem->GetRef());
    return true;
}

// 0x0037f4f0: ZHM3ActorStrangleInElevator::LoadSave (448 bytes)
void ZHM3ActorStrangleInElevator::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZHM3Actor *>(pActor);
    ZGEOM *pItem = m_pLHItem;
    stream.Exchange("pItem", pItem);
    m_pLHItem = static_cast<ZItem *>(pItem);
    pItem = m_pRHItem;
    stream.Exchange("pItem", pItem);
    m_pRHItem = static_cast<ZItem *>(pItem);
    ZGEOM *pGroup = m_pElevator;
    stream.Exchange("pGroup", pGroup);
    m_pElevator = static_cast<ZGROUP *>(pGroup);
    stream.Exchange("m_pHeadAnim", m_pHeadAnim);
    stream.Exchange("m_pFeetAnim", m_pFeetAnim);
    stream.Exchange("m_nCounter", m_nCounter);
    stream.Exchange("m_fTimer", m_fTimer);
    stream.Exchange("m_vFrom", m_vFrom);
    stream.Exchange("m_vTo", m_vTo);
    stream.Exchange("m_vLHItemPos", m_vLHItemPos);
    stream.Exchange("m_vRHItemPos", m_vRHItemPos);
    stream.Exchange("m_mLHItemMat", m_mLHItemMat);
    stream.Exchange("m_mRHItemMat", m_mRHItemMat);
    stream.Exchange("m_bItemsDropped", m_bItemsDropped);
    stream.Exchange("m_pHatch", m_pHatch);
}

// 0x0037f6b0: ZHM3ActorBite::ZHM3ActorBite (104 bytes)
ZHM3ActorBite::ZHM3ActorBite(ZLNKWHANDS *pActor, Animation::Header *pAnimBite, float *m, float *p, float fCallbackFrame, float fDamage) : ZLnkAction(ACTORACTION_Bite) {
    m_pActor = pActor;
    m_pAnimBite = pAnimBite;
    m_fDamage = fDamage;
    m_fCallbackFrame = fCallbackFrame;
    v3copy(m_vPos, p);
    mcpy(m_mMat, m);
}

// 0x0037f718: ZHM3ActorBite::ZHM3ActorBite (88 bytes)
ZHM3ActorBite::ZHM3ActorBite(ZLNKWHANDS *pActor) : ZLnkAction(ACTORACTION_Bite) {
    m_pActor = pActor;
    m_pAnimBite = 0;
    m_fDamage = 0.0f;
    m_fCallbackFrame = 0.0f;
    vreset(m_vPos);
    mreset(m_mMat);
}

// 0x0037f770: ZHM3ActorBite::Execute (156 bytes)
bool ZHM3ActorBite::Execute() {
    Animation::ActiveAnimation *pAnim = m_pActor->ActivateAnimSegment(m_pAnimBite, ANIMCON_StopMatching, 0.0f, m_pAnimBite->m_Frames - 1, 1.0f);
    pAnim->AddCallBackAlways(m_fCallbackFrame, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pActor->SetActiveAnimDestination(m_mMat, m_vPos, m_fCallbackFrame);
    return true;
}

// 0x0037f80c: ZHM3ActorBite::SendDamageMessage (240 bytes)
void ZHM3ActorBite::SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart) {
    ZHM3Damage hm3Damage;
    hm3Damage.m_eDamageType = CLOSECOMBAT;
    hm3Damage.m_fBaseDamage = m_fDamage;
    hm3Damage.m_BodyPart = iBodyPart;
    m_pActor->SendCommand(pGeom, g_pEngineData->RegisterZMsg("BiteAttack", 0, 0, 0), &hm3Damage);
}

// 0x0037f8fc: ZHM3ActorBite::CallBack (324 bytes)
bool ZHM3ActorBite::CallBack() {
    M33 mMat;
    V3 vPos;
    V3 vSize = { 40.0f, 10.0f, 10.0f };
    ZActor *pActors[4];
    m_pActor->GetIKBoneMatPos(m_pActor->HeadBoneIndex(), mMat, vPos);
    vPos[0] -= 15.0f;
    m_pActor->GetRootMatPos(mMat, vPos);
    uint32 nActors = ZHM3Actor::GetListOfActorsWithinBox(pActors, pActors + 4, mMat, vPos, vSize);
    for (uint32 i = 0; i != nActors; i++) {
        if (pActors[i] == m_pActor)
            continue;
        uint32 iBodyPart = pActors[i]->CheckBoxCollision(mMat, vPos, vSize);
        if (iBodyPart)
            SendDamageMessage(pActors[i], iBodyPart);
    }
    return false;
}

// 0x0037fa40: ZHM3ActorBite::Save (8 bytes)
void ZHM3ActorBite::Save(ZSaveGame &SaveGame) {}

// 0x0037fa48: ZHM3ActorBite::Load (8 bytes)
void ZHM3ActorBite::Load(ZLoadGame &LoadGame) {}

// 0x0037fa50: ZHM3ActorBite::LoadSave (192 bytes)
void ZHM3ActorBite::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    stream.Exchange("m_pAnimBite", m_pAnimBite);
    stream.Exchange("m_fDamage", m_fDamage);
    stream.Exchange("m_fCallbackFrame", m_fCallbackFrame);
    stream.Exchange("m_vPos", m_vPos);
    stream.Exchange("m_mMat", m_mMat);
}

// 0x0037fb10: ZHM3WardenRemovesCIAAgent::ZHM3WardenRemovesCIAAgent (84 bytes)
ZHM3WardenRemovesCIAAgent::ZHM3WardenRemovesCIAAgent(ZHM3Actor *pCIA) : ZLnkAction(ACTORACTION_WardenRemovesCIAAgent) {
    m_pCIA = pCIA;
    m_nCounter = 0;
    m_nEvCamId = 0;
    m_pWarden = 0;
    m_pBed = 0;
    m_pCellDoor = 0;
    m_pElevatorDoor = 0;
    m_pEvCamPos1 = 0;
    m_pEvCamPos2 = 0;
    m_pObstacle = 0;
    m_pRemoveAgent1 = 0;
    m_pRemoveAgent2 = 0;
    m_pCIAAnim1 = 0;
    m_pCIAAnim2 = 0;
}

// 0x0037fb64: ZHM3WardenRemovesCIAAgent::SetActionParams (32 bytes)
void ZHM3WardenRemovesCIAAgent::SetActionParams(ZHM3Actor *pWarden, ZGEOM *pBed, ZGEOM *pCDoor, ZGEOM *pElevDoor,
    ZGEOM *pCam1, ZGEOM *pCam2, PF4::ZDynamicObstacle *pObstacle) {
    m_pWarden = pWarden;
    m_pBed = pBed;
    m_pCellDoor = pCDoor;
    m_pElevatorDoor = pElevDoor;
    m_pEvCamPos1 = pCam1;
    m_pEvCamPos2 = pCam2;
    m_pObstacle = pObstacle;
}

// 0x0037fb84: ZHM3WardenRemovesCIAAgent::SetActionAnims (20 bytes)
void ZHM3WardenRemovesCIAAgent::SetActionAnims(Animation::Header *pWardenAnim1, Animation::Header *pWardenAnim2,
    Animation::Header *pCIAAnim1, Animation::Header *pCIAAnim2) {
    m_pRemoveAgent1 = pWardenAnim1;
    m_pRemoveAgent2 = pWardenAnim2;
    m_pCIAAnim1 = pCIAAnim1;
    m_pCIAAnim2 = pCIAAnim2;
}

// 0x0037fb98: ZHM3WardenRemovesCIAAgent::Terminate (64 bytes)
void ZHM3WardenRemovesCIAAgent::Terminate() {
    if (m_nEvCamId != -1) {
        GetHM3GameData()->GetEventCamera()->PopEvent(m_nEvCamId);
    }
}

// 0x0037fbd8: ZHM3WardenRemovesCIAAgent::Execute (1152 bytes)
bool ZHM3WardenRemovesCIAAgent::Execute() {
    V3 vUp;
    V3 vDir;
    V3 vZA;
    V3 a0;
    M33 m0;
    M33 mb;
    V3 sb;
    Animation::ActiveAnimation *pBoneAnim;
    zmath::vset(m_vPosWarden1, -6217.0f, -500.0f, -2252.0f);
    zmath::vset(m_vPosCIA1, -6341.0f, -500.0f, -2136.0f);
    zmath::vset(m_vPosWarden2, -6700.0f, -500.0f, -2433.0f);
    zmath::vset(m_vPosCIA2, -6645.0f, -500.0f, -2382.0f);
    m_pWarden->SetMovePoolWeight(0.0f);
    m_pCIA->SetMovePoolWeight(0.0f);
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
    zmath::vset(a0, 0.0f, 2.356194019317627f, 0.0f);
    vrot(vZA, vDir, a0);
    vnorm(vZA);
    vneg(vZA);
    v3copy(m0, vZA);
    m0[3] = vUp[0];
    m0[4] = vUp[1];
    m0[5] = vUp[2];
    vcross(&m0[6], vUp, vZA);
    m_pWarden->SetActorRootTM(m0, m_vPosWarden1);
    mreset(mb);
    zmath::vset(sb, 10.0f, 10.0f, 10.0f);
    m_pWarden->GetBoid()->TeleportPosition(ZVector3f(m_vPosWarden1[0], m_vPosWarden1[1], m_vPosWarden1[2]));
    mreset(m0);
    zmath::vset(a0, 0.0f, 2.443460464477539f, 0.0f);
    vrot(vZA, vDir, a0);
    vnorm(vZA);
    vneg(vZA);
    v3copy(m0, vZA);
    m0[3] = vUp[0];
    m0[4] = vUp[1];
    m0[5] = vUp[2];
    vcross(&m0[6], vUp, vZA);
    m_pCIA->SetActorRootTM(m0, m_vPosCIA1);
    m_pCIA->GetBoid()->TeleportPosition(ZVector3f(m_vPosCIA1[0], m_vPosCIA1[1], m_vPosCIA1[2]));
    m_pWarden->ActivateAnimSegment(m_pRemoveAgent1, ANIMCON_StopMatching | ANIMCON_NoBlend, 0.0f, 110.0f, 1.0f);
    pBoneAnim = m_pCIA->ActivateAnimSegment(m_pCIAAnim1, ANIMCON_StopMatching | ANIMCON_NoBlend, 0.0f, 110.0f, 1.0f);
    pBoneAnim->AddCallBackAlways(110.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_nCounter++;
    m_pBed->MakeDynamic(true);
    m_pBed->SetAutoRoomAssign(true);
    if (m_pCellDoor) {
        zmsg_dooropen _xmit_data;
        _xmit_data.roperator = 0;
        m_pCellDoor->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
    }
    if (m_pEvCamPos1) {
        m_nEvCamId = GetHM3GameData()->GetEventCamera()->PushEvent(
            m_pEvCamPos1, eEventCameraType_AttachToGeom, 0, 0, 0, EventCamera::eDefault);
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD)
            pOSD->AddInfo("M04/Info/AgentOutOfCell", false);
    }
    m_pWarden->SetShootIntoGround(false);
    m_pWarden->flags2.bits.m_bUpdateElevatorState = false;
    m_pCIA->flags2.bits.m_bUpdateElevatorState = false;
    return true;
}

// 0x00380058: ZHM3WardenRemovesCIAAgent::CallBack (1112 bytes)
bool ZHM3WardenRemovesCIAAgent::CallBack() {
    if (m_nCounter == 1) {
        V3 vUp;
        V3 vDir;
        V3 vZA;
        V3 a0;
        M33 m0;
        zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
        zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
        zmath::vset(a0, 0.0f, DegToRad(43.0f), 0.0f);
        vrot(vZA, vDir, a0);
        vnorm(vZA);
        vneg(vZA);
        v3copy(m0, vZA);
        m0[3] = vUp[0];
        m0[4] = vUp[1];
        m0[5] = vUp[2];
        vcross(&m0[6], vUp, vZA);
        m_pWarden->SetActorRootTM(m0, m_vPosWarden2);
        m_pWarden->GetBoid()->TeleportPosition(ZVector3f(m_vPosWarden2[0], m_vPosWarden2[1], m_vPosWarden2[2]));
        mreset(m0);
        zmath::vset(a0, 0.0f, DegToRad(49.0f), 0.0f);
        vrot(vZA, vDir, a0);
        vnorm(vZA);
        vneg(vZA);
        v3copy(m0, vZA);
        m0[3] = vUp[0];
        m0[4] = vUp[1];
        m0[5] = vUp[2];
        vcross(&m0[6], vUp, vZA);
        m_pCIA->SetActorRootTM(m0, m_vPosCIA2);
        m_pCIA->GetBoid()->TeleportPosition(ZVector3f(m_vPosCIA2[0], m_vPosCIA2[1], m_vPosCIA2[2]));
        Animation::ActiveAnimation *pBoneAnim = m_pCIA->ActivateAnimSegment(m_pCIAAnim2, ANIMCON_StopMatching, 0.0f, 199.0f, 1.0f);
        pBoneAnim->AddCallBackAlways(12.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        pBoneAnim->AddCallBackAlways(72.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        pBoneAnim->AddCallBackAlways(199.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_nCounter++;
        if (m_pCellDoor) {
            zmsg_dooropen _xmit_data;
            _xmit_data.roperator = 0;
            m_pCellDoor->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
        }
    } else if (m_nCounter == 2) {
        if (m_pEvCamPos2 && m_nEvCamId)
            GetHM3GameData()->GetEventCamera()->ModifyCameraPosAttachGeom(m_nEvCamId, m_pEvCamPos2);
        m_nCounter++;
    } else if (m_nCounter == 3) {
        m_pWarden->ActivateAnimSegment(m_pRemoveAgent2, ANIMCON_StopMatching | ANIMCON_NoBlend, 0.0f, 127.0f, 1.0f);
        m_nCounter++;
        if (m_pCellDoor) {
            zmsg_doorclose _xmit_data;
            _xmit_data.roperator = 0;
            m_pCellDoor->SendCommand(ZMSG_RequestDoorClose, &_xmit_data, 0);
        }
        if (m_pElevatorDoor) {
            zmsg_dooropen _xmit_data;
            _xmit_data.roperator = 0;
            m_pElevatorDoor->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
        }
    } else if (m_nCounter == 4) {
        GetHM3GameData()->GetEventCamera()->PopEvent(m_nEvCamId);
        m_nEvCamId = -1;
        GetHM3GameData()->GetLevelControl()->Command(g_pEngineData->RegisterZMsg("StartSplineMoving", 0, 0, 0), 0);
        return false;
    }
    return true;
}

// 0x003804b0: ZHM3WardenRemovesCIAAgent::Update (288 bytes)
bool ZHM3WardenRemovesCIAAgent::Update() {
    V3 v0;
    M33 m0;
    M33 m1;
    V3 vUp;
    V3 vZA;
    V3 a;
    m_pCIA->GetIKBoneMatPos(1, m0, v0);
    m_pCIA->GetRootMatPos(m0, v0);
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    v3copy(vZA, m0);
    v3copy(m1, vZA);
    m1[3] = vUp[0];
    m1[4] = vUp[1];
    m1[5] = vUp[2];
    vcross(&m1[6], vUp, vZA);
    zmath::vset(a, 0.0f, DegToRad(105.0f), 0.0f);
    mrot(m1, a);
    v0[1] = -500.0f;
    m_pBed->SetRootTM(m1, v0);
    UpdateObstacle();
    return true;
}

// 0x003805d0: ZHM3WardenRemovesCIAAgent::UpdateObstacle (220 bytes)
void ZHM3WardenRemovesCIAAgent::UpdateObstacle() {
    if (!m_pObstacle)
        m_pObstacle = static_cast<ZHM3LevelControlM04 *>(
            GetHM3GameData()->GetLevelControl())
                          ->m_pDynObstacle;
    if (m_pObstacle) {
        PF4::ZInterface *pPathfinder = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
        V3 vPos;
        V3 vSize;
        M33 mRoot;
        m_pBed->GetRootTM(mRoot, vPos);
        m_pBed->GetSize(vSize);
        vSize[0] += 30.0f;
        vSize[2] += 30.0f;
        V3 vDir;
        v3copy(vDir, mRoot);
        m_pObstacle->m_Dir[0] = vDir[0];
        m_pObstacle->m_Dir[1] = vDir[2];
        pPathfinder->MoveObstacle(m_pObstacle, vPos);
    }
}

// 0x003806ac: ZHM3WardenRemovesCIAAgent::Save (8 bytes)
void ZHM3WardenRemovesCIAAgent::Save(ZSaveGame &SaveGame) {}

// 0x003806b4: ZHM3WardenRemovesCIAAgent::Load (8 bytes)
void ZHM3WardenRemovesCIAAgent::Load(ZLoadGame &LoadGame) {}

// 0x003806bc: ZHM3WardenRemovesCIAAgent::LoadSave (440 bytes)
void ZHM3WardenRemovesCIAAgent::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pWarden;
    stream.Exchange("pActor", pActor);
    m_pWarden = static_cast<ZHM3Actor *>(pActor);
    pActor = m_pCIA;
    stream.Exchange("pActor", pActor);
    m_pCIA = static_cast<ZHM3Actor *>(pActor);
    m_pObstacle = 0;
    stream.Exchange("m_pBed", m_pBed);
    stream.Exchange("m_pCellDoor", m_pCellDoor);
    stream.Exchange("m_pElevatorDoor", m_pElevatorDoor);
    stream.Exchange("m_pEvCamPos1", m_pEvCamPos1);
    stream.Exchange("m_pEvCamPos2", m_pEvCamPos2);
    stream.Exchange("m_nEvCamId", m_nEvCamId);
    stream.Exchange("m_pRemoveAgent1", m_pRemoveAgent1);
    stream.Exchange("m_pRemoveAgent2", m_pRemoveAgent2);
    stream.Exchange("m_pCIAAnim1", m_pCIAAnim1);
    stream.Exchange("m_pCIAAnim2", m_pCIAAnim2);
    stream.Exchange("m_vPosWarden1", m_vPosWarden1);
    stream.Exchange("m_vPosWarden2", m_vPosWarden2);
    stream.Exchange("m_vPosCIA1", m_vPosCIA1);
    stream.Exchange("m_vPosCIA2", m_vPosCIA2);
    stream.Exchange("m_nCounter", m_nCounter);
}

// 0x00380874: ZHM3ActorRepairUtilBox::ZHM3ActorRepairUtilBox (108 bytes)
ZHM3ActorRepairUtilBox::ZHM3ActorRepairUtilBox(ZHM3Actor *pActor) : ZLnkAction(ACTORACTION_RepairUtilBox) {
    m_pActor = pActor;
    m_pUtilBoxLid = 0;
    m_bAntennaBox = false;
    m_nCounter = 0;
    m_fAnimTime = 0.0f;
    m_bLidOpen = false;
    m_bEffectShot = false;
    m_fOpenLidTime = 1.5199999f;
    m_fCloseLidTime = 1.28f;
    m_AnimId = 0;
}

// 0x003808e0: ZHM3ActorRepairUtilBox::Execute (756 bytes)
bool ZHM3ActorRepairUtilBox::Execute() {
    ZBaseGeom *pBasegeom = static_cast<ZGROUP *>(m_pUtilBox)->m_pGroupFirst;
    while (pBasegeom) {
        if (pBasegeom->m_pExtraGeom->FindEvent("MatPosAnim")) {
            m_pUtilBoxLid = pBasegeom->m_pExtraGeom;
            break;
        }
        pBasegeom = pBasegeom->Next();
    }

    for (pBasegeom = static_cast<ZGROUP *>(m_pUtilBoxLid)->m_pGroupFirst; pBasegeom; pBasegeom = pBasegeom->Next()) {
        if (stristr(pBasegeom->m_pExtraGeom->Name(), "Power") || stristr(pBasegeom->m_pExtraGeom->Name(), "Antenna")) {
            if (pBasegeom->m_pExtraGeom->Active() && stristr(pBasegeom->m_pExtraGeom->Name(), "Antenna"))
                m_bAntennaBox = true;
        }
    }

    CHUNKFILE *pChunk = m_pUtilBoxLid->GetChunkData('KEYS');
    m_MatPosAnim.Create(pChunk, 0, false, 25.0f);
    CheckSetLidOpeness();
    M33 m0;
    V3 v0;
    CalcActorPosAndOrientation(m0, v0);
    if (m_bLidOpen) {
        m_pBoneAnim = m_pActor->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 27.0f, 226.0f, 1.0f);
        m_pActor->SetActiveAnimDestination(m0, v0, 32.0f);
        m_nCounter++;
    } else {
        m_pBoneAnim = m_pActor->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBack(13.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, 0, 0);
        m_pActor->SetActiveAnimDestination(m0, v0, 5.0f);
    }
    if (!m_pBoneAnim)
        return false;
    m_AnimId = m_pBoneAnim->sequenceId;
    m_pBoneAnim->AddCallBack(190.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, 0, 0);
    m_pBoneAnim->AddCallBack(226.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, 0, 0);
    return true;
}

// 0x00380bd4: ZHM3ActorRepairUtilBox::CallBack (100 bytes)
bool ZHM3ActorRepairUtilBox::CallBack() {
    if (m_nCounter == 0) {
        m_fAnimTime = m_fCloseLidTime;
        m_nCounter = 1;
        return true;
    } else if (m_nCounter == 1) {
        ActivateSign();
        m_fAnimTime = m_fOpenLidTime;
        m_nCounter++;
        return true;
    }
    return false;
}

// 0x00380c38: ZHM3ActorRepairUtilBox::Update (728 bytes)
bool ZHM3ActorRepairUtilBox::Update() {
    M33 m0;
    V3 v0;
    if (!m_pActor->IsAnimationRunning(m_AnimId))
        return false;
    if (m_nCounter == 1 && m_fAnimTime != 0.0f) {
        m_bLidOpen = true;
        m_MatPosAnim.Run(TIMETYPE(m_fAnimTime), m0, v0, -1.0f);
        m_pUtilBoxLid->SetMatPos(m0, v0);
        m_fAnimTime += g_pSysInterface->DeltaFrameTime;
        if (m_fAnimTime >= m_fOpenLidTime) {
            m_fAnimTime = 0.0f;
            m_pActor->SendCommand(ZMSG_UtilBoxLidOpened, 0, 0);
        }
    }
    if (m_nCounter == 2 && m_fAnimTime != 0.0f) {
        m_bLidOpen = false;
        m_MatPosAnim.Run(TIMETYPE(m_fAnimTime), m0, v0, -1.0f);
        m_pUtilBoxLid->SetMatPos(m0, v0);
        m_fAnimTime -= g_pSysInterface->DeltaFrameTime;
        if (m_fAnimTime <= m_fCloseLidTime)
            m_fAnimTime = 0.0f;
    }
    if (m_pBoneAnim && m_pBoneAnim->frame > 120.0f && !m_bEffectShot) {
        m_bEffectShot = true;
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pUtilBox)->m_pGroupFirst; pBaseGeom;
            pBaseGeom = pBaseGeom->Next()) {
            if (IsGeomType<ZParticleEmitter>(pBaseGeom) || pBaseGeom->m_pExtraGeom->FindEvent("ParamAnim")) {
                ZGEOM *pExtraGeom = pBaseGeom->m_pExtraGeom;
                pExtraGeom->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
            }
        }
    }
    return true;
}

// 0x00380f10: ZHM3ActorRepairUtilBox::Terminate (228 bytes)
void ZHM3ActorRepairUtilBox::Terminate() {
    if (m_nCounter == 1) {
        ForceOpenLid();
        return;
    }
    if (m_nCounter < 2)
        return;
    ForceCloseLid();
    m_pUtilBox->SendCommand(g_pEngineData->RegisterZMsg("ActionShow", 0, 0, 0), 0, 0);
    ZHM3Actor *pActor = m_pActor;
    REF rUtilBox = m_pUtilBox->GetRef();
    pActor->SendCommand(ZMSG_UtilBoxRepaired, &rUtilBox, 0);
    GetHM3GameData()->GetLevelControl()->OnUtilBoxRepaired(m_pUtilBox);
}

// 0x00380ff4: ZHM3ActorRepairUtilBox::Save (8 bytes)
void ZHM3ActorRepairUtilBox::Save(ZSaveGame &SaveGame) {}

// 0x00380ffc: ZHM3ActorRepairUtilBox::Load (8 bytes)
void ZHM3ActorRepairUtilBox::Load(ZLoadGame &LoadGame) {}

// 0x00381004: ZHM3ActorRepairUtilBox::CalcActorPosAndOrientation (392 bytes)
void ZHM3ActorRepairUtilBox::CalcActorPosAndOrientation(float *m0, float *v0) {
    V3 vPos;
    V3 vCen;
    M33 m1;
    V3 vActorPos;
    vreset(vActorPos);
    m_pActor->GetRootPoint(vActorPos);
    m_pUtilBox->GetRootTM(m1, vPos);
    m_pUtilBox->GetCen(vCen);
    m_pUtilBox->GetRootPoint(vCen);
    zmath::vset(v0, 0.0f, 0.0f, -77.0f);
    if (m_bLidOpen)
        v0[2] = -87.0f;
    m_pUtilBox->GetRootPoint(v0);
    V3 vZA;
    vZA[0] = vCen[0] - v0[0];
    vZA[1] = 0.0f;
    vZA[2] = vCen[2] - v0[2];
    vnorm(vZA);
    vneg(vZA);
    v0[1] = vActorPos[1];
    v3copy(m0, vZA);
    V3 vUp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    v3copy(&m0[3], vUp);
    vcross(&m0[6], vUp, vZA);
    if (m_bLidOpen) {
        V3 a;
        zmath::vset(a, 0.0f, -0.5235987f, 0.0f);
        mrot(m0, a);
    }
}

// 0x0038118c: ZHM3ActorRepairUtilBox::ForceCloseLid (140 bytes)
void ZHM3ActorRepairUtilBox::ForceCloseLid() {
    M33 m0;
    V3 v0;
    m_MatPosAnim.Run(m_fCloseLidTime, m0, v0, -1.0f);
    m_pUtilBoxLid->SetMatPos(m0, v0);
    m_bLidOpen = false;
}

// 0x00381218: ZHM3ActorRepairUtilBox::ForceOpenLid (140 bytes)
void ZHM3ActorRepairUtilBox::ForceOpenLid() {
    M33 m0;
    V3 v0;
    m_MatPosAnim.Run(m_fOpenLidTime, m0, v0, -1.0f);
    m_pUtilBoxLid->SetMatPos(m0, v0);
    m_bLidOpen = false;
}

// 0x003812a4: ZHM3ActorRepairUtilBox::CheckSetLidOpeness (412 bytes)
void ZHM3ActorRepairUtilBox::CheckSetLidOpeness() {
    M33 m0;
    M33 m1;
    M33 m2;
    V3 v0;
    V3 v1;
    V3 v2;
    m_pUtilBoxLid->GetMatPos(m0, v0);
    m_MatPosAnim.Run(m_fCloseLidTime, m1, v1, -1.0f);
    m_MatPosAnim.Run(m_fOpenLidTime, m2, v2, -1.0f);
    v3copy(v0, &m0[6]);
    v3copy(v1, &m1[6]);
    v3copy(v2, &m2[6]);
    vnorm(v0);
    vnorm(v1);
    vnorm(v2);
    V1 fDotClosed = ZDot(v0, v1);
    V1 fDotOpen = ZDot(v0, v2);
    if (fDotOpen < fDotClosed)
        m_bLidOpen = false;
    else
        m_bLidOpen = true;
}

// 0x00381440: ZHM3ActorRepairUtilBox::ActivateSign (260 bytes)
void ZHM3ActorRepairUtilBox::ActivateSign() {
    const char *szOff;
    const char *szOn;
    if (m_bAntennaBox) {
        szOff = "Antenna_OFF";
        szOn = "Antenna_ON";
    } else {
        szOff = "Power_OFF";
        szOn = "Power_ON";
    }
    for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pUtilBoxLid)->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        if (stristr(pBaseGeom->m_pExtraGeom->Name(), szOn))
            pBaseGeom->m_pExtraGeom->MakeActive();
        if (stristr(pBaseGeom->m_pExtraGeom->Name(), szOff))
            pBaseGeom->m_pExtraGeom->MakeInactive();
    }
}

// 0x00381544: ZHM3ActorRepairUtilBox::LoadSave (440 bytes)
void ZHM3ActorRepairUtilBox::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZHM3Actor *>(pActor);
    SaveLnkActionActiveAnim(stream, saving, m_pActor, &m_pBoneAnim);
    stream.Exchange("m_pUtilBoxLid", m_pUtilBoxLid);
    if (saving) {
        m_MatPosAnim.SaveObject(static_cast<IOutputSerializerStream &>(stream));
    } else {
        CHUNKFILE *pChunk = m_pUtilBoxLid->GetChunkData('KEYS');
        m_MatPosAnim.Create(pChunk, TIMETYPE(0), false, 25.0f);
        m_MatPosAnim.LoadObject(static_cast<IInputSerializerStream &>(stream));
    }
    stream.Exchange("m_pAnim", m_pAnim);
    stream.Exchange("m_pUtilBox", m_pUtilBox);
    stream.Exchange("m_bAntennaBox", m_bAntennaBox);
    stream.Exchange("m_nCounter", m_nCounter);
    stream.Exchange("m_fAnimTime", m_fAnimTime);
    stream.Exchange("m_fOpenLidTime", m_fOpenLidTime);
    stream.Exchange("m_fCloseLidTime", m_fCloseLidTime);
    stream.Exchange("m_bLidOpen", m_bLidOpen);
    stream.Exchange("m_bEffectShot", m_bEffectShot);
    stream.Exchange("m_AnimId", m_AnimId);
}

// 0x003816fc: ZHM3ActorMoveChair::ZHM3ActorMoveChair (44 bytes)
ZHM3ActorMoveChair::ZHM3ActorMoveChair(ZHM3Actor *pActor) : ZLnkAction(ACTORACTION_MoveChair) {
    m_pActor = pActor;
    m_pAnim = 0;
    m_pChair = 0;
    m_bReset = false;
}

// 0x00381728: ZHM3ActorMoveChair::Execute (216 bytes)
bool ZHM3ActorMoveChair::Execute() {
    V3 vActorPos;
    V3 vChairPos;
    vreset(vActorPos);
    m_pActor->GetRootPoint(vActorPos);
    vreset(vChairPos);
    m_pChair->GetRootPoint(vChairPos);
    vsub(m_vPosOffset, vChairPos, vActorPos);
    Animation::ActiveAnimation *pAnim = m_pActor->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    pAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x00381800: ZHM3ActorMoveChair::CallBack (88 bytes)
bool ZHM3ActorMoveChair::CallBack() {
    if (m_bReset) {
        m_pChair->SetWorldPosition(m_vChairResetPos);
    }
    ScriptSendCommand(m_pActor, MSG_MoveChairFinished, 0);
    return false;
}

// 0x00381858: ZHM3ActorMoveChair::Update (136 bytes)
bool ZHM3ActorMoveChair::Update() {
    V3 vPos;
    vreset(vPos);
    m_pActor->GetRootPoint(vPos);
    vadd(vPos, m_vPosOffset);
    m_pChair->SetWorldPosition(vPos);
    return true;
}

// 0x003818e0: ZHM3ActorMoveChair::Save (8 bytes)
void ZHM3ActorMoveChair::Save(ZSaveGame &SaveGame) {}

// 0x003818e8: ZHM3ActorMoveChair::Load (8 bytes)
void ZHM3ActorMoveChair::Load(ZLoadGame &LoadGame) {}

// 0x003818f0: ZHM3ActorMoveChair::LoadSave (192 bytes)
void ZHM3ActorMoveChair::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pGeom = m_pActor;
    stream.Exchange("pGeom", pGeom);
    m_pActor = static_cast<ZHM3Actor *>(pGeom);
    stream.Exchange("m_pAnim", m_pAnim);
    stream.Exchange("m_pChair", m_pChair);
    stream.Exchange("m_bReset", m_bReset);
    stream.Exchange("m_vChairResetPos", m_vChairResetPos);
    stream.Exchange("m_vPosOffset", m_vPosOffset);
}

// 0x003819b0: ZHM3ActorAttackWithStunGun::ZHM3ActorAttackWithStunGun (40 bytes)
ZHM3ActorAttackWithStunGun::ZHM3ActorAttackWithStunGun(ZHM3Actor *pActor) : ZLnkAction(ACTORACTION_AttackWithStunGun) {
    m_pAnim = 0;
    m_pActor = pActor;
    m_bHitHitman = false;
}

// 0x003819d8: ZHM3ActorAttackWithStunGun::Terminate (60 bytes)
void ZHM3ActorAttackWithStunGun::Terminate() {
    bool bHitHitman = m_bHitHitman;
    m_pActor->SendCommand(MSG_StunGunAttackFinished, &bHitHitman, 0);
}

// 0x00381a14: ZHM3ActorAttackWithStunGun::Execute (168 bytes)
bool ZHM3ActorAttackWithStunGun::Execute() {
    ZHM3GameData *pGameData = GetHM3GameData();
    ZHitman3 *pHitman = pGameData->GetHitman();
    if (pHitman && pHitman->IsInCutsequence())
        return false;
    if (!m_pActor)
        return false;
    Animation::ActiveAnimation *pBoneAnim = m_pActor->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    if (!pBoneAnim)
        return false;
    pBoneAnim->AddCallBackAlways(14.0f, static_cast<ZGEOM::ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x00381abc: ZHM3ActorAttackWithStunGun::CallBack (388 bytes)
bool ZHM3ActorAttackWithStunGun::CallBack() {
    M33 m0;
    V3 p0;
    V3 s0 = { 10.0f, 10.0f, 10.0f };
    int iBone = m_pActor->RHandBoneIndex();
    COLI coli;
    ZActor *pActors[4];
    m_pActor->GetIKBoneMatPos(iBone, m0, p0);
    m_pActor->GetRootMatPos(m0, p0);
    uint32 iNumTargets = ZHM3Actor::GetListOfActorsWithinBox(pActors, pActors + 4, m0, p0, s0);
    for (uint32 i = 0; i != iNumTargets; i++) {
        if (pActors[i] == m_pActor)
            continue;
        uint32 iBodyPart = pActors[i]->CheckBoxCollision(m0, p0, s0);
        if (!iBodyPart)
            continue;
        if (IsGeomType<ZHitman3>(pActors[i]))
            m_bHitHitman = true;
        SendDamageMessage(pActors[i], iBodyPart);
    }
    return false;
}

// 0x00381c40: ZHM3ActorAttackWithStunGun::SendDamageMessage (248 bytes)
void ZHM3ActorAttackWithStunGun::SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart) {
    ZHM3Damage hm3Damage;
    hm3Damage.m_eDamageType = CLOSECOMBAT;
    hm3Damage.m_fBaseDamage = 5.0f;
    hm3Damage.m_BodyPart = iBodyPart;
    m_pActor->SendCommand(pGeom, g_pEngineData->RegisterZMsg("BiteAttack", 0, 0, 0), &hm3Damage);
}

// 0x00381d38: ZHM3ActorAttackWithStunGun::LoadSave (132 bytes)
void ZHM3ActorAttackWithStunGun::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZHM3Actor *>(pActor);
    stream.Exchange("m_pAnim", m_pAnim);
    stream.Exchange("m_bHitHitman", m_bHitHitman);
}

// 0x00465060: ZHM3ActorPunch::~ZHM3ActorPunch (16 bytes)
ZHM3ActorPunch::~ZHM3ActorPunch() {}

// 0x0046509c: ZHM3ActorActionPushed::~ZHM3ActorActionPushed (16 bytes)
ZHM3ActorActionPushed::~ZHM3ActorActionPushed() {}

// 0x004650d8: ZHM3ActorStrangleInElevator::~ZHM3ActorStrangleInElevator (16 bytes)
ZHM3ActorStrangleInElevator::~ZHM3ActorStrangleInElevator() {}

// 0x00465114: ZHM3ActorBite::~ZHM3ActorBite (16 bytes)
ZHM3ActorBite::~ZHM3ActorBite() {}

// 0x00465150: ZHM3WardenRemovesCIAAgent::~ZHM3WardenRemovesCIAAgent (16 bytes)
ZHM3WardenRemovesCIAAgent::~ZHM3WardenRemovesCIAAgent() {}

// 0x0046518c: ZHM3ActorRepairUtilBox::~ZHM3ActorRepairUtilBox (16 bytes)
ZHM3ActorRepairUtilBox::~ZHM3ActorRepairUtilBox() {}

// 0x004651c8: ZHM3ActorMoveChair::~ZHM3ActorMoveChair (16 bytes)
ZHM3ActorMoveChair::~ZHM3ActorMoveChair() {}

// 0x00465204: ZHM3ActorAttackWithStunGun::~ZHM3ActorAttackWithStunGun (16 bytes)
ZHM3ActorAttackWithStunGun::~ZHM3ActorAttackWithStunGun() {}

// 0x00465240: ZHM3ActorPunch::Name (12 bytes)
const char *ZHM3ActorPunch::Name() const {
    return "ZHM3ActorPunch";
}

// 0x0046524c: ZHM3ActorPunch::SupportsLoadSave (112 bytes)
bool ZHM3ActorPunch::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_Punch && !strcmp(Name(), "ZHM3ActorPunch");
}

// 0x004652bc: ZHM3ActorActionPushed::Name (12 bytes)
const char *ZHM3ActorActionPushed::Name() const {
    return "ZHM3ActorActionPushed";
}

// 0x004652c8: ZHM3ActorActionPushed::SupportsLoadSave (112 bytes)
bool ZHM3ActorActionPushed::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_Pushed && !strcmp(Name(), "ZHM3ActorActionPushed");
}

// 0x00465338: ZHM3ActorStrangleInElevator::Name (12 bytes)
const char *ZHM3ActorStrangleInElevator::Name() const {
    return "ZHM3ActorStrangleInElevator";
}

// 0x00465344: ZHM3ActorStrangleInElevator::SupportsLoadSave (112 bytes)
bool ZHM3ActorStrangleInElevator::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_StrangleInElevator && !strcmp(Name(), "ZHM3ActorStrangleInElevator");
}

// 0x004653b4: ZHM3ActorBite::Name (12 bytes)
const char *ZHM3ActorBite::Name() const {
    return "ZHM3ActorBite";
}

// 0x004653c0: ZHM3ActorBite::SupportsLoadSave (112 bytes)
bool ZHM3ActorBite::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_Bite && !strcmp(Name(), "ZHM3ActorBite");
}

// 0x00465430: ZHM3WardenRemovesCIAAgent::Name (12 bytes)
const char *ZHM3WardenRemovesCIAAgent::Name() const {
    return "ZHM3WardenRemovesCIAAgent";
}

// 0x0046543c: ZHM3WardenRemovesCIAAgent::SupportsLoadSave (112 bytes)
bool ZHM3WardenRemovesCIAAgent::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_WardenRemovesCIAAgent && !strcmp(Name(), "ZHM3WardenRemovesCIAAgent");
}

// 0x004654ac: ZHM3ActorRepairUtilBox::Name (12 bytes)
const char *ZHM3ActorRepairUtilBox::Name() const {
    return "ZHM3ActorRepairUtilBox";
}

// 0x004654b8: ZHM3ActorRepairUtilBox::SupportsLoadSave (112 bytes)
bool ZHM3ActorRepairUtilBox::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_RepairUtilBox && !strcmp(Name(), "ZHM3ActorRepairUtilBox");
}

// 0x00465528: ZHM3ActorMoveChair::Name (12 bytes)
const char *ZHM3ActorMoveChair::Name() const {
    return "ZHM3ActorMoveChair";
}

// 0x00465534: ZHM3ActorMoveChair::SupportsLoadSave (112 bytes)
bool ZHM3ActorMoveChair::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_MoveChair && !strcmp(Name(), "ZHM3ActorMoveChair");
}

// 0x004655a4: ZHM3ActorAttackWithStunGun::Name (12 bytes)
const char *ZHM3ActorAttackWithStunGun::Name() const {
    return "ZHM3ActorAttackWithStunGun";
}

// 0x004655b0: ZHM3ActorAttackWithStunGun::SupportsLoadSave (112 bytes)
bool ZHM3ActorAttackWithStunGun::SupportsLoadSave() const {
    return GetActionId() == ACTORACTION_AttackWithStunGun && !strcmp(Name(), "ZHM3ActorAttackWithStunGun");
}

