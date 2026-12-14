// Actors' and 47's per-frame state at frame rates above 30, kept out of the game
// source (port/overrides.json, docs/development/port/overrides.md;
// docs/guide/frame-rate.md): actors' tension decays, and the point they aim at
// follows 47, as fast per second as on the PS2.
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "engine/system/sysinterface.h"
#include "engine/serializerlib/serializerstream.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/eventsbase/checkvisible.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actoractions.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/geomsbase/zroom.h"
#include "openblood/refcast.h"
#include "engine/geomsextend/allocmany.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/background/furniture.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/globals/globals.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/fysix/ragdoll.h"
#include "engine/fysix/rigidbody.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sqrt.h"
#include "hitman3/characters/hm3actormovesets.h"
#include "openblood/crt.h"
#include "hitman3/background/cuiaction.h"
#include "hitman3/background/hm3hmas.h"
#include "engine/eventsbase/action.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/system/debugbreak.h"
#include "engine/shared/v3copy.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/boids/clients/human.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/audio/soundengine/eventcontroller.h"
#include "hitman3/interfaces/hm3actor.si.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/hm3underfire.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/updatescriptpriority.h"
#include "engine/eventsbase/zshotactivate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/lightbroken.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/togglelightswitchonenterroom.h"
#include "engine/enginedata/geombuffer.h"
#include "hitman3/background/lightswitch.h"
#include "hitman3/background/zelevatorbound.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "hitman3/background/knifethrower.h"
#include "hitman3/gui/osd.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/eventsbase/zattachgeomtobone.h"
#include "hitman3/characters/hm3accessory.h"
#include "hitman3/characters/hm3dialogcontrol.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/system/zassert.h"
#include "hitman3/background/itemwatch.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/system/cconfiguration.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/background/zonecontrol.h"
#include "engine/geomsbase/zlist.h"
#include "hitman3/background/triggerline.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "engine/zstdlib/zbasegeom.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/geomsextend/zmovement.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/zlnkactionqueue.h"
#include "engine/enginedata/gamestats.h"
#include "engine/drawing/watermanager.h"
#include "hitman3/gui/gui.h"
#include "hitman3/background/bodycontainer.h"
#include "hitman3/background/placebomb.h"
#include "hitman3/background/placeitemtopos.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/fysix/fysix_geometry.h"
#include "hitman3/background/inventory.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3camerabase.h"
#include "engine/system/actions_new.h"
#include "engine/fysix/cloth.h"
#include "hitman3/background/trailcontrol.h"
#include "engine/ScriptInterfaces/actor.si.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zpostfilters.h"
#include "hitman3/characters/zhitman3autoaim.h"
#include "engine/audio/audioutils.h"
#include "engine/system/sysinput.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/debug/_sdl/debugserversdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"
// Port copy of ZHM3Actor::ClassFrameUpdate (src/hitman3/characters/hm3actor.cpp, 0x0036b55c).
void ZHM3Actor::ClassFrameUpdate()
{
    if (DebugFreezeAi())
        return;
    // Port: an off-screen actor's script priority is refreshed every 100 PS2
    // frames; the count steps once per 1/30 s.
    if (!(m_pBaseGeom->Control() & BASEGEOM_InDrawList) && PS2FrameTick()) {
        m_iScriptPriorityUpdate += static_cast<int32>(30.0f / g_pSysInterface->m_fFramesPerSecond + 0.5f);
        if (m_iScriptPriorityUpdate > 100) {
            m_iScriptPriorityUpdate = 0;
            SendUpdateScriptPriority(this);
        }
    }
    if (IsScriptPaused() && !flags.bits.m_bAttachToElevator) {
        if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M11)
            return;
    }
    if (m_rActorProperties && flags.bits.m_bIgnoreDisguise)
        flags.bits.m_bIgnoreDisguise = false;
    if (hitmanTrackingFlags.bits.m_bPreFrameUpdateDie) {
        hitmanTrackingFlags.bits.m_bPreFrameUpdateDie = false;
        Die();
    }
    UpdateDragCarry();
    UpdateAttachDetachElevator();
    UpdateElevatorState(false);
    UpdateCollisionSoundAndEffects();
    if (m_fTension > 1.0f && m_bDecayTension) {
        bool bTense = m_fTension >= 30.0f;
        // Port: an actor's tension decays by 0.9998 every 1/30 s. The PS2 (and the
        // PC, 0x63da70) multiply it once a frame, so above 30 frames a second
        // guards calmed down sooner: from 100 to below 30 in 200 s at 30 frames a
        // second, 42 s at 144.
        m_fTension *= PS2FrameDecay(0.9998f);
        if (m_fTension < 30.0f && bTense)
            SetVisionRangeAndFOV(m_fRelaxedVisionRange, m_fRelaxedFOV);
    }
    UpdateNeeds();
    m_PushAnnoyance.Update();
    HandleClothDragActions();
    if (GetActorState() == ACTORSTATE_AWAKE) {
        if (flags.bits.m_bHitmanVisible)
            GetHM3GameData()->GetOSD()->SetVisibilityValue(100.0f);
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(GetRHandWeapon());
        if (pWeapon) {
            if (pWeapon->GetWeaponTemplate()->CanHaveMagazines() && !m_pActionDispatcher->m_pCurrentAction) {
                if (pWeapon->GetProjectilesInMagazine() == 0)
                    Reload(pWeapon);
                else if (!pWeapon->GetBulletInChamber())
                    Chamber(pWeapon);
            }
        }
    } else if (GetActorState() == ACTORSTATE_DEAD) {
        if (!flags.bits.m_bBloodStainDropped) {
            if (!m_bIsInWater && (ShouldActorBleed() || flags.bits.m_bLeaveBloodTrail)) {
                if (!CreateBloodPoolAndCheckRetry())
                    flags.bits.m_bBloodStainDropped = true;
            }
        }
    }
    if (m_tBeganSeeingHitman > 0.0f) {
        float fDist = GetDistanceToObject(GetHM3GameData()->GetHitman());
        CheckHitmanVicinity(fDist);
        if (flags2.bits.m_iLookAtTime != 0 && g_pSysInterface->FrameTime - m_tBeganSeeingHitman > static_cast<float>(flags2.bits.m_iLookAtTime)) {
            flags2.bits.m_iLookAtTime = 0;
            LookAt(0);
        }
        if (m_tBeganSeeingHitmanRunning > 0.0f)
            CheckRunningHitman(fDist);
        if (m_tBeganSeeingHitmanStealthy > 0.0f)
            CheckStealthyHitman(fDist);
        if (hitmanTrackingFlags.bits.m_bCheckIfHitmanIsArmed)
            CheckArmedHitman(fDist);
        if (hitmanTrackingFlags.bits.m_bCheckLockpickingHitman)
            CheckLockpickingHitman(fDist);
    }
    if (m_tFriskBoxIntrusionStartTime > 0.0f && g_pSysInterface->FrameTime > m_tFriskBoxIntrusionStartTime + GetHM3GameData()->GetDifficultySettings().ffriskintrusiondecaytime) {
        hitmanTrackingFlags.bits.m_bHitmanIntrudedFriskBox = false;
        m_tFriskBoxIntrusionStartTime = 0;
    }
    ZActor::ClassFrameUpdate();
    if (flags.bits.m_iRagdollAtNextFrame == 2) {
        if (!flags2.bits.m_bDoNotMoveHipOutOfGeometry)
            MoveHipOutOfGeometry();
        flags2.bits.m_bDoNotMoveHipOutOfGeometry = false;
        if (!ActivateRagdoll(true, true, false)) {
            const bool bak = flags.bits.m_bUseRigidBodyOnPush;
            flags.bits.m_bUseRigidBodyOnPush = true;
            ActivateRagdollOrAnim();
            flags.bits.m_bUseRigidBodyOnPush = bak;
            RemovePath(PATH_CANCELED, eREQUEST, false);
        }
        flags.bits.m_iRagdollAtNextFrame = 0;
    }
    if (flags.bits.m_iRagdollAtNextFrame == 1) {
        InitRagdoll();
        flags.bits.m_iRagdollAtNextFrame++;
    }
    ZROOM *pRoom = m_pBaseGeom->GetOwnerRoom();
    if (pRoom != m_pCurrentRoom) {
        m_pCurrentRoom = pRoom;
        OnRoomChange(pRoom);
    }
    bool bOnScreen = !(m_pBaseGeom->Control() & BASEGEOM_Hidden) && (m_pBaseGeom->Control() & BASEGEOM_InDrawList);
    if (bOnScreen)
        m_fLeaveScreenTime = 0.0f;
    else if (m_bOnScreenLastFrame)
        m_fLeaveScreenTime = g_pSysInterface->RealTime();
    m_bOnScreenLastFrame = bOnScreen;
    if (GetActorState() != ACTORSTATE_DEAD) {
        if (GetHM3GameData()->GetLevelControl() && GetHM3GameData()->GetLevelControl()->GetBreathEmitter()) {
            if (m_bIsInOutsideLocation) {
                if (!bOnScreen) {
                    if (static_cast<float>(g_pSysInterface->RealTime() - m_fLeaveScreenTime) > 2.0f) {
                        if (m_pBreathEmitter)
                            FreeBreathEmitter();
                    }
                } else {
                    if (!m_pBreathEmitter)
                        AllocBreathEmitter();
                    if (m_pBreathEmitter && !m_pBreathEmitter->GetActive())
                        m_pBreathEmitter->SendCommand(ZMSG(s_msgActivate), 0, 0);
                }
            } else {
                if (m_pBreathEmitter)
                    FreeBreathEmitter();
            }
        }
    }
    UpdateMouthEmitters();
    UpdateDoorUse();
    if (flags2.bits.m_bRigidBodyInUse) {
        if (ActivateRagdoll(true, true, false)) {
            flags2.bits.m_bRigidBodyInUse = false;
            SetUpdatePosition(false);
            SetUpdatePosition(true);
            ZEventBase *pEvent = m_pBaseGeom->ParentGroup()->FindEvent("QRigidBody");
            if (pEvent)
                pEvent->Call(ZEventBase::ROUTCASE_Command, 0, g_pEngineData->RegisterZMsg("Remove", 0, 0, 0));
        }
    }
}

// Port copy of ZHitman3::UpdateActorAimOffset (src/hitman3/characters/zhitman3.cpp, 0x00319fc0).
void ZHitman3::UpdateActorAimOffset()
{
    V3 vRootPoint;
    vreset(vRootPoint);
    float *pAimPoint = m_ActorAimPoint;
    GetRootPoint(vRootPoint);
    // Port: the point the actors aim at follows 47 by a fifth of the way every
    // 1/30 s. ZHM3Actor's shots add the lag (m_ActorAimOffset, less on harder
    // difficulties) to their target, so a point that followed once a frame let
    // them hit a moving 47 more often above 30 frames a second.
    vpul(pAimPoint, pAimPoint, vRootPoint, PS2FrameLerp(0.2f));
    float *pAimOffset = m_ActorAimOffset;
    m_ActorAimOffset[0] = m_ActorAimPoint[0] - vRootPoint[0];
    pAimOffset[1] = pAimPoint[1] - vRootPoint[1];
    pAimOffset[2] = pAimPoint[2] - vRootPoint[2];
}
