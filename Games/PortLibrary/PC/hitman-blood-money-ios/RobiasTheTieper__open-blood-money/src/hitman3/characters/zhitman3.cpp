#include "engine/system/zassert.h"
#include "openblood/replaceable.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/background/itemwatch.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/background/zonecontrol.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/enginedata/locale.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/geomsbase/zlist.h"
#include "engine/boids/clients/human.h"
#include "hitman3/background/zelevatorbound.h"
#include "hitman3/background/triggerline.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "hitman3/characters/hm3accessory.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zbasegeom.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/geomsextend/zmovement.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/gui/osd.h"
#include "hitman3/characters/zlnkactionqueue.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamestats.h"
#include "engine/drawing/watermanager.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "hitman3/gui/gui.h"
#include "hitman3/background/bodycontainer.h"
#include "hitman3/background/placebomb.h"
#include "hitman3/background/placeitemtopos.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "hitman3/background/inventory.h"
#include "engine/system/abs.h"
#include "engine/system/minmaxoperator.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/eventsbase/checkvisible.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3camerabase.h"
#include "engine/system/actions_new.h"
#include "engine/fysix/cloth.h"
#include "hitman3/background/trailcontrol.h"
#include "openblood/refcast.h"
#include "engine/ScriptInterfaces/actor.si.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zpostfilters.h"
#include "hitman3/characters/zhitman3autoaim.h"
#include "engine/audio/audioutils.h"
#include "engine/system/sysinput.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

TypeID ZHitman3::m_Id = 0;
float g_1PPelvis = -23.0f;
float g_PelvisFrontBack = -10.0f;
float g_PelvisLeftRight = 4.0f;
int g_PelvisOverride = 0;
float g_PelvisUpDown = -35.0f;
int g_lEnableAutoAim = 0;

TypeID ZHitman3::m_Mask = 0;
ZFactoryProducer<ZHitman3> ZHitman3_Producer(0x2003e8,
    ZGEOMCLASSINFO("ZHitman3", sizeof(ZHitman3), 0, 0x2003e8, 0, "ZPlayer",
        ZGeomValidator<ZHitman3>::SetTypeIDAndMask, &ZHitman3::m_Id, &ZHitman3::m_Mask));
ZGEOMCLASSINFO &ZHitman3::m_OldClassInfo = ZHitman3_Producer.m_Data;
Action::ZHandle a_CopyClothes("CopyClothes");
ZAnimVariationHandle HitAnimHandle_HeadFront;
ZAnimVariationHandle HitAnimHandle_TorsoFront;
ZAnimVariationHandle HitAnimHandle_TorsoBack;
ZAnimVariationHandle HitAnimHandle_LeftShoulderFront;
ZAnimVariationHandle HitAnimHandle_LeftShoulderBack;
ZAnimVariationHandle HitAnimHandle_RightShoulderFront;
ZAnimVariationHandle HitAnimHandle_RightShoulderBack;
ZAnimVariationHandle HitAnimHandle_LeftLegFront;
ZAnimVariationHandle HitAnimHandle_LeftLegBack;
ZAnimVariationHandle HitAnimHandle_RightLegFront;
ZAnimVariationHandle HitAnimHandle_RightLegBack;
ZMSG ZHitman3::g_msgHitmanAboutToDie = 0;

int g_iEnableTimeEffects = 0;
int32 g_iEnableFirstPersonMode = 1;
int g_iEnableTripWireBomb = 0;

inline ZHM3Actor *ZHitman3::GetNearestFrontEnemy() const {
    return static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rNearestFrontEnemy));
}

// A suitcase entry paired with the inventory item the level linking made of it.
struct sWeaponStackElement {
    sSuitcaseItem SuitCaseItem; // 0x00
    ZItem *pItem;               // 0x20
};

// The original expands this query inline at every use site, so it lives as a
// file-local helper rather than a second out-of-line copy of IsDoingItemActions.
static inline bool IsItemActionQueued(ZHitman3 *pHitman) {
    bool bQueued;
    if (pHitman->CheckActionQueueForId(LNKACTION_PickupItem) || pHitman->CheckActionQueueForId(LNKACTION_PickupItemAlt) || pHitman->CheckActionQueueForId(LNKACTION_PutItem) || pHitman->CheckActionQueueForId(LNKACTION_PutItemAlt) || pHitman->CheckActionQueueForId(LNKACTION_GetItem) || pHitman->CheckActionQueueForId(LNKACTION_GetItemAlt) || pHitman->CheckActionQueueForId(LNKACTION_DropItem) || pHitman->CheckActionQueueForId(LNKACTION_DropItemAlt) || pHitman->CheckActionQueueForId(LNKACTION_SwapItems) || pHitman->CheckActionQueueForId(HITMANACTION_PlaceItem) || pHitman->CheckActionQueueForId(HITMANACTION_PlaceItemAlt) || pHitman->CheckActionQueueForId(HITMANACTION_RetrieveItem) || pHitman->CheckActionQueueForId(HITMANACTION_RetrieveItemAlt) || pHitman->CheckActionQueueForId(HITMANACTION_UseKeyCard)) {
        bQueued = true;
    } else {
        bQueued = false;
    }
    return bQueued;
}

struct SObjectVisibleUpdate {
    // A 32-bit REF slot: the spectators read the three words of the PlayStation
    // 2 payload, so a pointer-sized REF here would shift the flags natively.
    endian_REF rHitman;
    uint32 iObjectVisibleFlags[2];
};

enum StatusBufferSlot {
    STATUS_BUFFER_Newest = 14
};

enum MotionStatusMask {
    STATUS_MASK_Motion = PLAYER_STATUS_Walking | PLAYER_STATUS_Running | PLAYER_STATUS_Backward | PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight | PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight,
    STATUSEXT_MASK_Motion = STATUSEXT_MASK_Turn | 0xc
};

// 0x003133e0: ZHitman3::ZHitman3 (416 bytes)
ZHitman3::ZHitman3(const char *Name, ZBaseGeom *pBaseGeom)
    : ZPlayer(Name, pBaseGeom), m_bIsInWater(false), m_pFootPrints(0), m_pBloodTrails(0), m_ttDamageGraceTime(-999), m_iNumAccessoryGeoms(0), m_pAttachedRHandItem(0), m_bDeathSequenceActive(false), m_fDeathSequenceTimeMultiplier(0.2f), m_fDeathSequenceTimeToDie(2.0f), m_iDeathSequenceNrKills(0), m_fDeathSequenceNrKillsAbortSequence(3.0f), m_bDiePostfilterEnabled(false), m_AudioEffect_Dying(0), m_AudioEffect_Sneaking(0) {
    Initialize();
}

// 0x00313580: ZHitman3::Initialize (1700 bytes)
void ZHitman3::Initialize() {
    EnableFootStepSounds(true);
    EnableFootStepEvents(true);
    SetFootStepEvent(8);
    m_PelvisUpDown = g_PelvisUpDown;
    m_PelvisFrontBack = g_PelvisFrontBack;
    m_PelvisLeftRight = g_PelvisLeftRight;
    m_DontAnimateAttachers = 0;
    m_msgProjectileHit = g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0);
    m_msgBite = g_pEngineData->RegisterZMsg("BiteAttack", 0, 0, 0);
    m_msgDoorLocked = g_pEngineData->RegisterZMsg("DoorLocked", 0, 0, 0);
    m_msgOperateObject = g_pEngineData->RegisterZMsg("MSG_OPERATEOBJECT", 0, 0, 0);
    m_msgReloadWeapon = g_pEngineData->RegisterZMsg("MSG_RELOADWEAPON", 0, 0, 0);
    m_msgCanOperateObject = g_pEngineData->RegisterZMsg("CanOperateObject", 0, 0, 0);
    m_msgAction_GetActionList = g_pEngineData->RegisterZMsg("Action_GetActionList", 0, 0, 0);
    m_msgRequestKeyholePos = g_pEngineData->RegisterZMsg("MSG_REQUESTKEYHOLEPOS", 0, 0, 0);
    m_msgPickLockReqeust = g_pEngineData->RegisterZMsg("MSG_PICKLOCKREQUEST", 0, 0, 0);
    m_msgGetCombineWithItemTemplate = g_pEngineData->RegisterZMsg("GetCombineWithItem", 0, 0, 0);
    m_msgCombineItems = g_pEngineData->RegisterZMsg("CombineItems", 0, 0, 0);
    m_msgRequestDeltaY = g_pEngineData->RegisterZMsg("RequestDeltaY", 0, 0, 0);
    m_msgForceDie = g_pEngineData->RegisterZMsg("ForceDie", 0, 0, 0);
    m_msgActivateObject = g_pEngineData->RegisterZMsg("ActivateObject", 0, 0, 0);
    m_msgGrab = g_pEngineData->RegisterZMsg("Grab", 0, 0, 0);
    m_msgRelease = g_pEngineData->RegisterZMsg("Release", 0, 0, 0);
    g_msgHitmanAboutToDie = g_pEngineData->RegisterZMsg("HitmanAboutToDie", 0, 0, 0);
    m_lCurrentDefIndex = 3;
    m_bPostInit = false;
    m_ttDeathCutsequenceTime = 0;
    m_ttStartBreathTime = 0;
    m_fBreathTime = 0.0f;
    m_bBreathIn = true;
    m_pBreathEmitter = 0;
    m_bIsInOutsideLocation = false;
    m_fTurnSpeed = 0.0f;
    m_bLastCutsequence = IsInCutSequence();
    m_bVisibleToCameraUpdate = true;
    m_ttLastAttackTime = 0;
    m_fHitpointsMax = 60.0f;
    m_fHitpoints = 60.0f;
    m_fAdrenalineHitpoints = 0.0f;
    m_fAdrenalineTimer = 0.0f;
    m_ttLastHitAnimTime = 0;
    m_ttLastUpdateActionControl = 0;
    m_bFirstPersonModeBones = false;
    m_bCameraToggleAllowed = true;
    m_bSuitcasePackUnpackActive = false;
    m_bSuitcasePackUnpackInitialPosReached = false;
    m_bPackSuitcase = false;
    m_CurrentStatusExtended = 0;
    m_iOnFirstPersonModeForceThirdPersonModeCount = 0;
    m_ttCrouchSneakStartTime = 0;
    m_bUseItemUBAnim = true;
    m_bNightVisionEnabled = false;
    m_bBinocularsEnabled = false;
    m_bFacingEnabled = true;
    m_pLastUseAnims[0] = m_pLastUseAnims[1] = 0;
    m_bPlayedReverse = false;
    m_bAnimSoundStartet = false;
    memset(&m_ActionState, 0, sizeof(m_ActionState));
    memset(&m_MovementLast, 0, sizeof(m_MovementLast));
    memset(m_CurrentStatusBuffer, 0, sizeof(m_CurrentStatusBuffer));
    memset(m_CurrentStatusExtendedBuffer, 0, sizeof(m_CurrentStatusExtendedBuffer));
    memset(m_aAccessoryGeoms, 0, sizeof(m_aAccessoryGeoms));
    m_pCurrentSuit = 0;
    m_pDualWeaponsPickupItem = 0;
    m_pHumanShieldTarget = 0;
    m_pCurrentVictim = 0;
    m_pCloset = 0;
    m_pPickLockDoor = 0;
    m_iKnifeCount = 0;
    m_iStrangleCount = 0;
    m_PlantedBombs.Clear();
    m_bBloodyDress = false;
    m_pTie = 0;
    GetHM3GameData()->SetHitman(this);
    m_pTimeMultEffectControl = new ZTimeMultEffectControl();
    m_pMovementGuideList = new ZHM3MovementGuideList();
    m_pAutoAim = new ZHitman3AutoAim();
    m_bAutoAimEnabled = g_pSysInterface->GetConfiguration()->GetGenericBool("AutoAim", true);
    m_pGrab = 0;
    m_BoneGrabIndex = -1;
    m_pCurrentRoom = 0;
    m_eRoomZone = eZoneUNDEFINED;
    m_eCustomZone = eZoneUNDEFINED;
    m_bZoneClear = true;
    m_bRequestZoneValidate = true;
    m_pBackdropRoom = 0;
    m_pRequiredHeadwear = 0;
    m_pRequiredAttachedItem = 0;
    m_pLastCloseCombatStunTarget = 0;
    m_pHeadWear = 0;
    m_pAttachedItem = 0;
    m_rContainingElevator = 0;
    m_pElevatorStrangleTarget = 0;
    m_bHMIsOnTopOfElevator = false;
    m_fOldMovePoolWeight = 0.0f;
    m_fLastEnterClosetTime = 0.0f;
    m_fLastExitClosetTime = 0.0f;
    m_bMatPosForced = false;
    mreset(m_mForceMat);
    vreset(m_vForcePos);
    m_pChuteColiGeom = 0;
    m_pBedGeom = 0;
    vreset(m_ActorAimPoint);
    GetRootPoint(m_ActorAimPoint);
    m_ForceFlags.m_bForceCrouch = false;
    m_ForceFlags.m_bDragPosForced = false;
    vreset(m_ActorAimOffset);
    m_fLightMultiplier = 0.5f;
    m_fVisionRangeMultiplier = 1.0f;
    m_bIsInValidComponent = true;
    vreset(m_vLastValidPFPos);
    GetRootPoint(m_vLastValidPFPos);
    m_pLastDoor = 0;
    m_bLandingOnLedge = false;
    m_bTighteningFiberWire = false;
    m_bMountingWallFromBelow = false;
    m_bAutoCrouchWhenTighteningFiberWire = g_pSysInterface->GetConfiguration()->GetGenericBool("AutoCrouchWhenTighteningFiberWire", true);
    m_bOneHandReloading = false;
    m_pLastPlaceBombGeom = 0;
    m_bFakeScopeMode = false;
    bSwapBack = false;
    m_fLastHeadShotTime = 0.0f;
    m_bRightDualWeaponUnequipInProgress = false;
    m_bLeftDualWeaponUnequipInProgress = false;
    m_eHideState = eHideNone;
    m_eHideAnimState = eHideNone;
    fLastTransTime = 0.0f;
}

// 0x00313c24: ZHitman3::SetAutoAimEnabled (12 bytes)
void ZHitman3::SetAutoAimEnabled(bool bOnOff) {
    m_bAutoAimEnabled = bOnOff;
}

template ZArray<Animation::Header *>::~ZArray();

// 0x00313c30: ZHitman3::~ZHitman3 (276 bytes)
ZHitman3::~ZHitman3() {
    delete m_pTimeMultEffectControl;
    if (m_pMovementGuideList) {
        delete m_pMovementGuideList;
    }
    if (m_pAutoAim) {
        delete m_pAutoAim;
    }
}

// 0x00313d44: ZHitman3::~ZHitman3 (280 bytes)

// 0x00313e5c: ZHitman3::GetSortPriority (20 bytes)
uint8 ZHitman3::GetSortPriority() {
    uint8 priority = 7;
    if (m_bFirstPersonModeBones) {
        priority = 9;
    }
    return priority;
}

// 0x00313e70: ZHitman3::WantViewPrimHide (88 bytes)
bool ZHitman3::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    if (m_bVisibleToCameraUpdate) {
        if (m_bFirstPersonModeBones) {
            if (!bFirstPersonCamera) {
                return WantViewPrimHideMirrors(lLODControl);
            }
            return (lLODControl >> 7) ^ 1;
        }
        return !(lLODControl & 1);
    }
    return true;
}

// 0x00313ec8: ZHitman3::WantViewPrimHideMirrors (40 bytes)
bool ZHitman3::WantViewPrimHideMirrors(uint8 lLODControl) const {
    if (m_CurrentStatusExtended & STATUSEXT_InCloset) {
        return true;
    }
    return !(lLODControl & 1);
}

// 0x00313ef0: ZHitman3::GetHideInThisView (12 bytes)
bool ZHitman3::GetHideInThisView() const {
    return !m_bVisibleToCameraUpdate;
}

// 0x00313efc: ZHitman3::LoadObject (1264 bytes)
void ZHitman3::LoadObject(IInputSerializerStream &stream) {
    ZPlayer::LoadObject(stream);
    if (stream.IsSavedGame()) {
        bool bAction;
        bool bEnabled;
        bool bMovement;
        bool bForce;
        uint8 iZone;
        V3 p0;
        stream.Exchange("m_bChangingClothes", bAction);
        m_ActionState.m_bChangingClothes = bAction;
        stream.Exchange("m_bChangingClothesAllowed", bAction);
        m_ActionState.m_bChangingClothesAllowed = bAction;
        stream.Exchange("m_bSneaking", bAction);
        m_ActionState.m_bSneaking = bAction;
        stream.Exchange("m_bStrangulating", bAction);
        m_ActionState.m_bStrangulating = bAction;
        stream.Exchange("m_bInjecting", bAction);
        m_ActionState.m_bInjecting = bAction;
        stream.Exchange("m_bPunching", bAction);
        m_ActionState.m_bPunching = bAction;
        stream.Exchange("m_bPushing", bAction);
        m_ActionState.m_bPushing = bAction;
        stream.Exchange("m_bClimbingHatch", bAction);
        m_ActionState.m_bClimbingHatch = bAction;
        stream.Exchange("m_fInjectingTime", m_ActionState.m_fInjectingTime);
        stream.Exchange("m_bLockPicking", m_ActionState.m_bLockPicking);
        stream.Exchange("m_bNightVisionEnabled", bEnabled);
        m_bNightVisionEnabled = bEnabled;
        stream.Exchange("m_bBinocularsEnabled", bEnabled);
        m_bBinocularsEnabled = bEnabled;
        stream.Exchange("m_bFacingEnabled", bEnabled);
        m_bFacingEnabled = bEnabled;
        stream.Exchange("m_bIsInMotion", bMovement);
        m_MovementLast.m_bIsInMotion = bMovement;
        stream.Exchange("m_bIsWalking", bMovement);
        m_MovementLast.m_bIsWalking = bMovement;
        stream.Exchange("m_bIsRunning", bMovement);
        m_MovementLast.m_bIsRunning = bMovement;
        stream.Exchange("m_bIsCrouching", bMovement);
        m_MovementLast.m_bIsCrouching = bMovement;
        stream.Exchange("m_bIsSneaking", bMovement);
        m_MovementLast.m_bIsSneaking = bMovement;
        stream.Exchange("m_bIsCrouchSneaking", bMovement);
        m_MovementLast.m_bIsCrouchSneaking = bMovement;
        stream.Exchange("m_bIsOnLadder", bMovement);
        m_MovementLast.m_bIsOnLadder = bMovement;
        stream.Exchange("m_bIsOnDrainPipe", bMovement);
        m_MovementLast.m_bIsOnDrainPipe = bMovement;
        stream.Exchange("m_bIsOnGuide", bMovement);
        m_MovementLast.m_bIsOnGuide = bMovement;
        stream.Exchange("m_bForceCrouch", bForce);
        m_ForceFlags.m_bForceCrouch = bForce;
        stream.Exchange("m_bDragPosForced", bForce);
        m_ForceFlags.m_bDragPosForced = bForce;
        stream.Exchange("m_eRoomZone", iZone);
        m_eRoomZone = static_cast<ESecurityZone>(iZone);
        stream.Exchange("m_eCustomZone", iZone);
        m_eCustomZone = static_cast<ESecurityZone>(iZone);
        REF rRef;
        stream.Exchange("m_RailInfo.pRailGeom", rRef);
        m_RailInfo.pRailGeom = ZGEOM::RefToPtr(rRef);
        stream.Exchange("m_RailInfo.vP1", p0);
        {
            float y = p0[1];
            float x = p0[0];
            float *destination = m_RailInfo.vP1;
            destination[0] = x;
            float z = p0[2];
            destination[1] = y;
            destination[2] = z;
        }
        stream.Exchange("m_RailInfo.vP2", p0);
        {
            float y = p0[1];
            float x = p0[0];
            float *destination = m_RailInfo.vP2;
            destination[0] = x;
            float z = p0[2];
            destination[1] = y;
            destination[2] = z;
        }
        stream.Exchange("m_RailInfo.vP3", p0);
        {
            float y = p0[1];
            float x = p0[0];
            float *destination = m_RailInfo.vP3;
            destination[0] = x;
            float z = p0[2];
            destination[1] = y;
            destination[2] = z;
        }
        stream.Exchange("m_RailInfo.vColiPt", p0);
        {
            float y = p0[1];
            float x = p0[0];
            float *destination = m_RailInfo.vColiPt;
            destination[0] = x;
            float z = p0[2];
            destination[1] = y;
            destination[2] = z;
        }
        ZHM3MovementControl::LoadObject(stream);
        ZHM3InputControl::LoadObject(stream);
        ZHM3WeaponsControl::LoadObject(stream);
        ZHM3ActionControl::LoadObject(stream);
        m_pTimeMultEffectControl->LoadObject(stream);
        bool hasAimTargetCallBack = m_AimTarget.GetCallBack() == static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition);
        stream.Exchange("hasAimTargetCallBack", hasAimTargetCallBack);
        if (hasAimTargetCallBack)
            m_AimTarget.SetCallBack(this, static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition));
    }
}

// 0x003143ec: ZHitman3::SaveObject (1772 bytes)
template <class T> static inline void SaveProperty(IOutputSerializerStream &stream, const char *name, const T &value) {
    stream.Exchange(stream.GetToken(name), const_cast<T &>(value));
}

template <> inline void SaveProperty<V3>(IOutputSerializerStream &stream, const char *name, const V3 &value) {
    stream.ExchangeArray(stream.GetToken(name), const_cast<float *>(value), 3);
}

void ZHitman3::SaveObject(IOutputSerializerStream &stream) {
    ZPlayer::SaveObject(stream);
    if (stream.IsSavedGame()) {
        SaveProperty(stream, "m_bChangingClothes", m_ActionState.m_bChangingClothes);
        SaveProperty(stream, "m_bChangingClothesAllowed", m_ActionState.m_bChangingClothesAllowed);
        SaveProperty(stream, "m_bSneaking", m_ActionState.m_bSneaking);
        SaveProperty(stream, "m_bStrangulating", m_ActionState.m_bStrangulating);
        SaveProperty(stream, "m_bInjecting", m_ActionState.m_bInjecting);
        SaveProperty(stream, "m_bPunching", m_ActionState.m_bPunching);
        SaveProperty(stream, "m_bPushing", m_ActionState.m_bPushing);
        SaveProperty(stream, "m_bClimbingHatch", m_ActionState.m_bChangingClothes);
        SaveProperty(stream, "m_fInjectingTime", m_ActionState.m_fInjectingTime);
        SaveProperty(stream, "m_bLockPicking", m_ActionState.m_bLockPicking);
        SaveProperty(stream, "m_bNightVisionEnabled", m_bNightVisionEnabled);
        SaveProperty(stream, "m_bBinocularsEnabled", m_bBinocularsEnabled);
        SaveProperty(stream, "m_bFacingEnabled", m_bFacingEnabled);
        SaveProperty(stream, "m_bIsInMotion", m_MovementLast.m_bIsInMotion);
        SaveProperty(stream, "m_bIsWalking", m_MovementLast.m_bIsWalking);
        SaveProperty(stream, "m_bIsRunning", m_MovementLast.m_bIsRunning);
        SaveProperty(stream, "m_bIsCrouching", m_MovementLast.m_bIsCrouching);
        SaveProperty(stream, "m_bIsSneaking", m_MovementLast.m_bIsSneaking);
        SaveProperty(stream, "m_bIsCrouchSneaking", m_MovementLast.m_bIsCrouchSneaking);
        SaveProperty(stream, "m_bIsOnLadder", m_MovementLast.m_bIsOnLadder);
        SaveProperty(stream, "m_bIsOnDrainPipe", m_MovementLast.m_bIsOnDrainPipe);
        SaveProperty(stream, "m_bIsOnGuide", m_MovementLast.m_bIsOnGuide);
        SaveProperty(stream, "m_bForceCrouch", m_ForceFlags.m_bForceCrouch);
        SaveProperty(stream, "m_bDragPosForced", m_ForceFlags.m_bDragPosForced);
        SaveProperty(stream, "m_eRoomZone", *reinterpret_cast<uint8 *>(&m_eRoomZone));
        SaveProperty(stream, "m_eCustomZone", *reinterpret_cast<uint8 *>(&m_eCustomZone));
        REF rRef = m_RailInfo.pRailGeom->GetRef();
        SaveProperty(stream, "m_RailInfo.pRailGeom", rRef);
        SaveProperty(stream, "m_RailInfo.vP1", m_RailInfo.vP1);
        SaveProperty(stream, "m_RailInfo.vP2", m_RailInfo.vP2);
        SaveProperty(stream, "m_RailInfo.vP3", m_RailInfo.vP3);
        SaveProperty(stream, "m_RailInfo.vColiPt", m_RailInfo.vColiPt);
        ZHM3MovementControl::SaveObject(stream);
        ZHM3InputControl::SaveObject(stream);
        ZHM3WeaponsControl::SaveObject(stream);
        ZHM3ActionControl::SaveObject(stream);
        m_pTimeMultEffectControl->SaveObject(stream);
    }
    if (stream.IsSavedGame()) {
        bool hasAimTargetCallBack = m_AimTarget.GetCallBack() == static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition);
        stream.Exchange("hasAimTargetCallBack", hasAimTargetCallBack);
    }
}

// 0x00314ad8: ZHitman3::ClassInit (620 bytes)
void ZHitman3::ClassInit() {
    ZPlayer::ClassInit();
    ZHM3ActionControl::Init();
    ZHM3WeaponsControl::Init();
    ZHM3MovementControl::Init();
    m_pAutoAim->Init();
    ZGEOM *pCurrentSuit = Parent()->Parent()->FindGeom("HitmanTemplate", 0);
    m_pCurrentSuit = static_cast<ZHM3HmAs *>(pCurrentSuit);
    m_pHMAsHM = static_cast<ZHM3HmAs *>(pCurrentSuit);
    if (g_pSysInterface->WindowFirst && g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->SetCameraListener(*ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
    }
    HitAnimHandle_HeadFront = GetAnimVariationHandle("/Hit/HeadFrontBig");
    HitAnimHandle_TorsoFront = GetAnimVariationHandle("/Hit/TorsoFront");
    HitAnimHandle_TorsoBack = GetAnimVariationHandle("/Hit/TorsoBack");
    HitAnimHandle_LeftShoulderFront = GetAnimVariationHandle("/Hit/LeftShoulderFrontBig");
    HitAnimHandle_LeftShoulderBack = GetAnimVariationHandle("/Hit/LeftShoulderBackBig");
    HitAnimHandle_RightShoulderFront = GetAnimVariationHandle("/Hit/RightShoulderFrontBig");
    HitAnimHandle_RightShoulderBack = GetAnimVariationHandle("/Hit/RightShoulderBackBig");
    HitAnimHandle_LeftLegFront = GetAnimVariationHandle("/Hit/LeftLegFrontBig");
    HitAnimHandle_LeftLegBack = GetAnimVariationHandle("/Hit/LeftLegBackBig");
    HitAnimHandle_RightLegFront = GetAnimVariationHandle("/Hit/RightLegFrontBig");
    HitAnimHandle_RightLegBack = GetAnimVariationHandle("/Hit/RightLegBackBig");
    ZBaseGeomRoomList *pRoomList = m_pBaseGeom->m_pParent->GetRoomListPtr();
    m_pBackdropRoom = 0;
    for (int i = 0; i < pRoomList->m_cNrRooms; i++) {
        ZROOM *pRoom = pRoomList->GetRoom(i);
        if (stristr(pRoom->Name(), "backdrop")) {
            m_pBackdropRoom = pRoom;
        }
    }
}

// 0x00314d44: ZHitman3::ClassInit2 (840 bytes)
void ZHitman3::ClassInit2() {
    ZPlayer::ClassInit2();
    m_rThis = GetRef();
    ZActionController *pController = ZActionController::GetCurrentController(true);
    pController->AddEvaluator(GetRef());
    ZHM3Camera *pCamera = m_pCameraControl;
    if (pCamera) {
        pCamera->SetFollowGeom(GetRef());
    }
    m_pZoneControl = g_pEngineData->m_pRoot->FindGeom("ZoneControl", 0);
    m_bPostInit = true;
    sDifficultySettings difficultysettings = GetHM3GameData()->GetDifficultySettings();
    m_bAllowHeadShotsAgainstHitman = difficultysettings.bheadshotsagainsthitman != 0;
    m_fFallingDamageMultiplier = difficultysettings.ffallingdamagemultiplier;
    m_fLockPickTimeMultiplier = difficultysettings.flockpicktimemultiplier;
    m_fAdrenalineHitpoints = 0.0f;
    m_iHitmanHitpoints = difficultysettings.ihitmanhitpoints;
    m_fHitpointsMax = difficultysettings.ihitmanhitpoints;
    m_fHitpoints = difficultysettings.ihitmanhitpoints;
    m_fAdrenalineTimer = 0.0f;
    ZHM3Inventory::Init2();
    m_pMovementGuideList->Init2();
    m_BoneGrabIndex = HeadBoneIndex();
    m_GrabData.radius = 50.0f;
    m_pBloodTrails = static_cast<ZBloodTrails *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rBloodTrails")));
    m_pFootPrints = reinterpret_cast<ZFootPrints *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rFootPrints")));
    m_pSuitcaseUnpackSniper = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "HitmanUnpackSniper")));
    m_pSuitcasePackSniper = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "HitmanPackSniper")));
    m_pPackFlightCase = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "PackFlightCase")));
    m_pUnPackFlightCase = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "UnPackFlightCase")));
    m_pHitmanDeathSequenceIngame = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "HeroDieSequenceIngame")));
    m_pPostFilterAnimDeathSequence = static_cast<ZPostFilterAnimEvent *>(FindEvent("PostFilterAnim"));
    if (m_pPostFilterAnimDeathSequence) {
        m_fDeathSequencePostFilterNrFrames = m_pPostFilterAnimDeathSequence->FindLength();
    }
    m_fMapClosedTime = 0.0f;
}

// 0x0031508c: ZHitman3::PostClassInit (316 bytes)
void ZHitman3::PostClassInit() {
    if (!g_pEngineData->m_LoadingGame) {
        InitializeLevelLinking();
    }
    if (!(m_CurrentStatusExtended & STATUSEXT_InCloset)) {
        ZCheckVisible::m_pCheckVisible->AddSeeableActor(this, SEEABLE_Player);
    }
    if (g_pSysInterface->GetOption("DisableAutoCrouch", 0)) {
        m_bAutoCrouchWhenTighteningFiberWire = false;
    }
    ZGROUP *pHero = Parent();
    if (pHero) {
        const ZBaseGeom *pBaseGeom = 0;
        for (pBaseGeom = pHero->m_pBaseGeom; pBaseGeom; pHero->RecurGetNext(&pBaseGeom)) {
            if (IsGeomType<ZTie>(pBaseGeom)) {
                m_pTie = static_cast<ZTie *>(pBaseGeom->m_pExtraGeom);
            }
        }
    }
    m_pBaseGeom->SetControl(BASEGEOM_LightDirty | BASEGEOM_UpdateLight, 0);
}

// 0x003151c8: ZHitman3::OnBoidPushing (8 bytes)
void ZHitman3::OnBoidPushing(ZLNKWHANDS *pOther) {}

// 0x003151d0: ZHitman3::InitializeLevelLinking (2656 bytes)
void ZHitman3::InitializeLevelLinking() {
    GetHM3GameData()->GiveDefaultWeapons();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZMSG msgRemItemFromInv = g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0);
    ZMSG msgAddItemToInv = g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0);
    if (!pLevelLinking) {
        return;
    }
    ZWeaponUpgradeUtils weaponUpgrades;
    EUpgradeType upgradeType = UT_Dummy;
    sSuitcaseItem suitcaseItem;
    bool bFirst = true;
    bool bItemAttachedToHand = false;
    while ((bFirst && pLevelLinking->GetFirstSuitcaseItem(suitcaseItem, true, false)) || pLevelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
        if (suitcaseItem.ItemType == eHM3ItemVestKevlar) {
            continue;
        }
        ZStackArray<3, sWeaponStackElement> WeaponsArray;
        ZHM3ItemWeapon *pDualRight = 0;
        ZHM3ItemWeapon *pDualLeft = 0;
        ZItem *pItem;
        ZItem *pOrigItem;
        bool bDualWWasCreatedInThisCycle;
        bool bDualLeftInit;
        bool bInsertedIntoSuitcase;
        int i;
        AddItemToInventory(suitcaseItem.ItemType, false);
        pOrigItem = pItem = GetItemInInventory(suitcaseItem.ItemType);
        bDualWWasCreatedInThisCycle = false;
        bDualLeftInit = false;
        bInsertedIntoSuitcase = false;
        if (suitcaseItem.ItemType == eHM3RemoteBomb) {
            if (GetHM3GameData()->GetLevelControl()) {
                GetHM3GameData()->GetLevelControl()->BombAddedToHitman(pItem);
            }
            if (suitcaseItem.lUpgradeMask & (1 << IU_EXTRA_BOMB)) {
                ZItem *pBomb2 = AddItemToInventory(suitcaseItem.ItemType, true);
                if (GetHM3GameData()->GetLevelControl()) {
                    GetHM3GameData()->GetLevelControl()->BombAddedToHitman(pBomb2);
                }
            }
        }
        if (pItem) {
            sWeaponStackElement elem1;
            sWeaponStackElement elem2;
            sWeaponStackElement elem3;
            elem1.pItem = pItem;
            elem1.SuitCaseItem = suitcaseItem;
            WeaponsArray.Add(elem1);
            if (IsDualWeaponPickup(pItem)) {
                ZHM3ItemTemplateWeapon *pMaster = DualWeaponsGetMasterWeaponTemplate(static_cast<ZHM3ItemTemplateWeapon *>(pItem->GetItemTemplate()));
                DualWeaponsCreateWeapons(pMaster, &pDualRight, &pDualLeft);
                elem2.SuitCaseItem = elem3.SuitCaseItem = elem1.SuitCaseItem;
                elem2.pItem = pDualRight;
                elem3.pItem = pDualLeft;
                WeaponsArray.Add(elem2);
                WeaponsArray.Add(elem3);
                bDualWWasCreatedInThisCycle = true;
            }
        }
        for (i = 0; i < WeaponsArray.Count(); i++) {
            bDualLeftInit = bDualWWasCreatedInThisCycle && i == 2;
            bInsertedIntoSuitcase = false;
            sWeaponStackElement elem = WeaponsArray[i];
            suitcaseItem = elem.SuitCaseItem;
            pItem = elem.pItem;
            if (!pItem) {
                continue;
            }
            if (IsGeomType<ZHM3ItemWeaponCustom>(pItem)) {
                if (suitcaseItem.lUpgradeMask) {
                    bFirst = true;
                    while (weaponUpgrades.GetNextEnabledUpgrade(suitcaseItem.ItemType, upgradeType, bFirst)) {
                        bFirst = false;
                        static_cast<ZHM3ItemWeaponCustom *>(pItem)->AddUpgrade(upgradeType);
                    }
                }
                bool bAddEffect = true;
                if (IsDualWeaponPickup(pItem) || bDualLeftInit) {
                    bAddEffect = false;
                }
                static_cast<ZHM3ItemWeaponCustom *>(pItem)->ApplyUpgrades(bAddEffect);
                ZGROUP *pParentGroup = pItem->Parent();
                ZBaseGeom *pBaseGeom = pItem->BaseGeom();
                pParentGroup->DetachGeom(pBaseGeom, false);
                pParentGroup->AttachGeom(pBaseGeom, true);
                if (suitcaseItem.ItemType == eHM3CustomSniper || suitcaseItem.ItemType == eHM3SniperRifle_Browning_01 || suitcaseItem.ItemType == eHM3SniperRifle_Dragunov_01 || suitcaseItem.ItemType == eHM3SniperRifle_SakoTRG_01) {
                    AddItemToInventory(eHM3ContainerSuitcaseSniper01, false);
                    ZItem *pItemContainer = GetItemInInventory(eHM3ContainerSuitcaseSniper01);
                    if (pItemContainer && IsGeomType<ZHM3ItemContainer>(pItemContainer)) {
                        pItem->SetItemOwner(0, 0, true, true);
                        static_cast<ZHM3ItemContainer *>(pItemContainer)->InsertItem(pItem->GetRef(), true);
                        ForceLHandItem(pItemContainer, true);
                        bInsertedIntoSuitcase = true;
                    }
                }
            }
            if (IsGeomType<ZItemWeapon>(pItem) && !IsDualWeaponPickup(pItem)) {
                ZItemTemplateAmmo *pItemTemplateAmmo = static_cast<ZItemWeapon *>(pItem)->GetAmmoTemplate();
                if (pItemTemplateAmmo) {
                    ZItemAmmo *pAmmo = GetInventoryAmmo(pItemTemplateAmmo);
                    if (!pAmmo) {
                        pAmmo = static_cast<ZItemAmmo *>(pItemTemplateAmmo->CreateItem(pItem, ITEM_RESOURCE_ID, false, false));
                        SendCommand(msgAddItemToInv, reinterpret_cast<void *>(pAmmo->GetRef()), 0);
                        pAmmo->Hide(true);
                    }
                    if (IsGeomType<ZHM3ItemWeaponCustom>(pItem)) {
                        int iNumOfClips = 1;
                        if (suitcaseItem.ItemType == eHM3CustomHardballer || bDualWWasCreatedInThisCycle) {
                            iNumOfClips = 4;
                        } else if (suitcaseItem.ItemType == eHM3CustomSG) {
                            iNumOfClips = 2;
                        }
                        if (suitcaseItem.lUpgradeMask & ((uint64)1 << UT_ClipX4)) {
                            iNumOfClips += 3;
                        } else if (suitcaseItem.lUpgradeMask & ((uint64)1 << UT_ClipX3)) {
                            iNumOfClips += 2;
                        } else if (suitcaseItem.lUpgradeMask & ((uint64)1 << UT_ClipX2)) {
                            iNumOfClips++;
                        }
                        if (suitcaseItem.ItemType == eHM3CustomSniper && (suitcaseItem.lUpgradeMask & ((uint64)1 << UT_BoltAction))) {
                            int32 ammo;
                            if (iNumOfClips == 1) {
                                ammo = 5;
                            } else {
                                ammo = iNumOfClips * 6 + 5;
                            }
                            pAmmo->SetNrProjectiles(ammo);
                        } else if (bDualLeftInit) {
                            pAmmo->SetNrProjectiles(pAmmo->GetNrProjectiles() + pDualRight->GetProjectilesPerMagazine() * iNumOfClips);
                            pDualLeft->SetProjectilesInMagazine(pDualRight->GetProjectilesInMagazine());
                        } else {
                            pAmmo->SetNrProjectiles(static_cast<ZItemWeapon *>(pItem)->GetProjectilesPerMagazine() * iNumOfClips);
                        }
                    } else {
                        pAmmo->SetNrProjectiles(pItemTemplateAmmo->GetDefaultProjectilesPerMagazine() * 2);
                    }
                }
            } else if (!IsDualWeaponPickup(pItem)) {
                for (int i = 1; i < suitcaseItem.lNumAmmo; i++) {
                    AddItemToInventory(suitcaseItem.ItemType, true);
                }
            }
        }
        if (bDualWWasCreatedInThisCycle) {
            ZHM3ItemTemplateWeapon *pMaster = DualWeaponsGetMasterWeaponTemplate(static_cast<ZHM3ItemTemplateWeapon *>(pOrigItem->GetItemTemplate()));
            DualWeaponsSetAmmoForWeapon(pMaster, pDualRight);
            DualWeaponsSetAmmoForWeapon(pMaster, pDualLeft);
            GetInventoryAmmo(pMaster->GetAmmoTemplate(0));
            static_cast<ZItemWeapon *>(pOrigItem)->SetProjectilesInMagazine(pDualLeft->GetProjectilesInMagazine() + pDualRight->GetProjectilesInMagazine());
            pDualRight->SetProjectilesInMagazine(0);
            pDualLeft->SetProjectilesInMagazine(0);
            DualWeaponsDestroyWeapons(pMaster, false);
        }
        if (pOrigItem && IsGeomType<ZHM3ItemWeapon>(pOrigItem) && !bInsertedIntoSuitcase) {
            ZItemTemplate *pTemplate = pOrigItem->GetItemTemplate();
            if (pTemplate->GetItemSize() == ITEMSIZE_LARGE) {
                if (GetHM3GameData()->GetLevelControl()->HitmanWeaponStorageExists(true)) {
                    SendCommand(msgRemItemFromInv, reinterpret_cast<void *>(pOrigItem->GetRef()), 0);
                    pOrigItem->SetItemOwner(0, 0, true, true);
                    pOrigItem->SetState(IS_NORMAL, 0);
                    GetHM3GameData()->GetLevelControl()->AddWeaponToHitmanWeaponStorage(static_cast<ZHM3ItemWeapon *>(pOrigItem), true);
                } else if (!bItemAttachedToHand) {
                    AttachRHandItem(pOrigItem->GetRef());
                    m_pAttachedRHandItem = pOrigItem;
                    bItemAttachedToHand = true;
                }
            }
        }
        bFirst = false;
    }
    pLevelLinking->ReassignButtons();
}

// 0x00315c30: ZHitman3::SendCommandToSpectators (180 bytes)
void ZHitman3::SendCommandToSpectators(ZMSG Msg, void *pData) {
    ZGEOM *spectators[64];
    uint32 num = ZCheckVisible::m_pCheckVisible->GetCurrentSpectators(this, spectators, 64);
    for (uint32 i = 0; i < num; i++) {
        spectators[i]->SendCommand(Msg, pData, this);
    }
}

// 0x00315ce4: ZHitman3::SendObjectVisibleUpdate (100 bytes)
void ZHitman3::SendObjectVisibleUpdate() {
    SObjectVisibleUpdate update;
    update.rHitman = GetHM3GameData()->GetHitman()->GetRef();
    update.iObjectVisibleFlags[0] = m_iObjectVisibleFlags[0];
    update.iObjectVisibleFlags[1] = m_iObjectVisibleFlags[1];
    SendCommandToSpectators(ZMSG_ObjectVisibleUpdate, &update);
    m_iLastObjectVisibleFlags[0] = m_iObjectVisibleFlags[0];
    m_iLastObjectVisibleFlags[1] = m_iObjectVisibleFlags[1];
}

// 0x00315d48: ZHitman3::IsInCutsequence (80 bytes)
bool ZHitman3::IsInCutsequence() {
    bool bRenderCutSequence = g_pSysInterface->WindowFirst->m_lInCutSequence != 0;
    return bRenderCutSequence | IsInCutSequence() | GetDialog();
}

// 0x00315d98: ZHitman3::ActOnAction (56 bytes)
void ZHitman3::ActOnAction(ZAction *pAction) {
    if (pAction->GetActionName()) {
        OperateObject(pAction);
    }
}

// 0x00315dd0: ZHitman3::GetNearestActionObject (960 bytes)
ZAction *ZHitman3::GetNearestActionObject() {
    REFTAB *pNearItems;
    M33 mMat;
    V3 vPos;
    float fMaxScore;
    ZAction *pNearestAction;
    memset(&mMat, 0, sizeof(mMat));
    vreset(vPos);
    GetRootCenter(mMat, vPos);
    pNearItems = GetNearItems();
    if (!pNearItems) {
        return 0;
    }
    fMaxScore = -1.0e38f;
    pNearestAction = 0;
    RefRun RRun;
    pNearItems->RunInitNxtRef(&RRun);
    for (REF rObject = pNearItems->RunNxtRef(&RRun); RRun._RunPtr; rObject = pNearItems->RunNxtRef(&RRun)) {
        ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
        if (!pObject) {
            pNearItems->RunDelRef(&RRun);
            continue;
        }
        if (GetRHandItem() == pObject) {
            continue;
        }
        if (GetLHandItem() == pObject) {
            continue;
        }
        if (pObject->m_pBaseGeom->m_lControl & BASEGEOM_Hidden) {
            continue;
        }
        ActionArray *pActions = 0;
        pObject->SendCommand(m_msgAction_GetActionList, &pActions, this);
        if (!pActions) {
            continue;
        }
        V3 vObjPos;
        M33 m0;
        V3 p0;
        ZItem *pZItem;
        pObject->GetCen(vObjPos);
        pObject->GetRootPoint(vObjPos);
        vsub(vObjPos, vPos);
        vneg(vObjPos);
        float fDist = vlen(vObjPos) + 0.000000001f;
        float fDev = ZDot(vObjPos, mMat) / fDist;
        if (IsGeomType<ZItem>(pObject)) {
            pZItem = static_cast<ZItem *>(pObject);
            pZItem->GetMainMatPos(m0, p0, 25);
            pZItem->GetRootMatPos(m0, p0);
        } else if (pObject->Parent() && IsGeomType<ZItem>(pObject->Parent())) {
            pZItem = static_cast<ZItem *>(pObject->Parent());
            pZItem->GetMainMatPos(m0, p0, 25);
            pZItem->GetRootMatPos(m0, p0);
        }
        uint32 iNumActions = pActions->Count();
        for (uint32 i = 0; i < iNumActions; i++) {
            ZAction *pAction = (*pActions)[i];
            if (!pAction) {
                continue;
            }
            if (pAction->GetActionControl() & (ACTIONCONTROL_Hidden | ACTIONCONTROL_OutOfRange | ACTIONCONTROL_Disabled)) {
                continue;
            }
            if (pAction->GetType() == AT_PICKUP || pAction->GetType() == AT_CLOTHES) {
                continue;
            }
            float fScore = (fDev * static_cast<float>(pAction->GetPriority())) / fDist;
            if (fMaxScore < fScore) {
                fMaxScore = fScore;
                pNearestAction = pAction;
            }
        }
    }
    return pNearestAction;
}

// 0x00316190: ZHitman3::ForceCloseLastHitmanDoor (112 bytes)
void ZHitman3::ForceCloseLastHitmanDoor() {
    if (m_pLastDoor) {
        ZMSG msgDoorForceClose = g_pEngineData->RegisterZMsg("DoorForceClose", 0, 0, 0);
        SendCommand(m_pLastDoor, msgDoorForceClose, 0);
    }
}

// 0x00316200: ZHitman3::IsDoorInRange (288 bytes)
bool ZHitman3::IsDoorInRange(ZGEOM *pDoor, float fDistanceMult) const {
    if (IsGeomType<ZGROUP>(pDoor)) {
        for (ZBaseGeom *pPart = static_cast<ZGROUP *>(pDoor)->m_pGroupFirst; pPart; pPart = pPart->Next()) {
            if (IsGeomType<ZGROUP>(pPart->m_pExtraGeom)) {
                for (ZBaseGeom *pSubPart = static_cast<ZGROUP *>(pPart->m_pExtraGeom)->m_pGroupFirst; pSubPart; pSubPart = pSubPart->Next()) {
                    if (IsDoorPartInRange(pSubPart->m_pExtraGeom, fDistanceMult)) {
                        return true;
                    }
                }
            } else if (IsDoorPartInRange(pPart->m_pExtraGeom, fDistanceMult)) {
                return true;
            }
        }
        return false;
    }
    return IsDoorPartInRange(pDoor, fDistanceMult);
}

// 0x00316320: ZHitman3::IsDoorPartInRange (440 bytes)
bool ZHitman3::IsDoorPartInRange(ZGEOM *pDoor, float fDistanceMult) const {
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 s1;
    V3 s0;
    V3 p2;
    pDoor->GetRootTM(m1, p1);
    pDoor->GetCen(p0);
    pDoor->GetSize(s1);
    s1[1] += 20.0f;
    vmmul(p0, m1);
    vadd(p1, p0);
    GetRootCenter(m0, p0);
    vcopy(p2, p1);
    GetLocalPoint(p2);
    bool bInFront = p2[2] < 0.0f;
    if (bInFront) {
        zmath::vset(s0, 90.0f, 40.0f, 90.0f);
    } else {
        zmath::vset(s0, 30.0f, 40.0f, 40.0f);
    }
    vscalar(s0, fDistanceMult);
    return rectBoxColi(m0, p0, s0, m1, p1, s1) != false;
}

// 0x003164d8: ZHitman3::IsBalconyJumpable (336 bytes)
bool ZHitman3::IsBalconyJumpable(ZGEOM *pBJStartPos) {
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 s1;
    V3 p2;
    pBJStartPos->GetRootTM(m1, p1);
    pBJStartPos->GetCen(p0);
    pBJStartPos->GetSize(s1);
    s1[1] += 20.0f;
    vmmul(p0, m1);
    vadd(p1, p0);
    GetRootCenter(m0, p0);
    vcopy(p2, p1);
    GetLocalPoint(p2);
    bool bInFront = p2[2] < 0.0f;
    if (bInFront && vlen(p2) < 100.0f) {
        return true;
    }
    return false;
}

// 0x00316628: ZHitman3::IsItemActionInsideHMSphere (728 bytes)
bool ZHitman3::IsItemActionInsideHMSphere(ZAction *pAction) const {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    ZItem *pZItem;
    M33 m0;
    V3 p0;
    mreset(m0);
    if (IsGeomType<ZItem>(pObject)) {
        pZItem = static_cast<ZItem *>(pObject);
        pZItem->GetCen(p0);
        pZItem->GetRootPoint(p0);
    } else if (pObject->Parent() && IsGeomType<ZItem>(pObject->Parent())) {
        pZItem = static_cast<ZItem *>(pObject->Parent());
        pZItem->GetCen(p0);
        pZItem->GetRootPoint(p0);
    } else {
        pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
        if (pZItem) {
            zmath::vset(p0, 0.0f, 0.0f, 0.0f);
            mreset(m0);
            if (IsGeomType<ZIKLNKOBJ>(pObject)) {
                ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pObject);
                pLnkObj->GetIKBoneMatPos(pLnkObj->PelvisBoneIndex(), m0, p0);
                if (IsGeomType<ZHM3Actor>(pObject) && static_cast<ZHM3Actor *>(pObject)->m_eBodyPosition == ZHM3Actor::eLyingDown) {
                    p0[1] += 20.0f;
                }
            }
            pObject->GetRootMatPos(m0, p0);
            pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
        }
    }
    if (!pZItem) {
        return false;
    }
    ZItemTemplate *pTemplate = IsGeomType<ZItemTemplate>(pZItem) ? reinterpret_cast<ZItemTemplate *>(pZItem) : pZItem->GetItemTemplate();
    bool bCheck = true;
    if (pAction->GetType() == AT_PICKUP) {
        if (!pTemplate || !pTemplate->GetItemHands()) {
            bCheck = false;
        }
    }
    if (bCheck) {
        GetLocalPoint(p0);
        const float fRadius = 30.0f;
        if (ZAbs(p0[2]) <= fRadius && ZAbs(p0[0]) <= fRadius && 0.0f < p0[1] && p0[1] < GetCenterHeight() * 2.0f - fRadius) {
            return true;
        }
    }
    return false;
}

// 0x00316900: ZHitman3::IsItemActionInRange (1732 bytes)
OBM_FN bool ZHitman3::IsItemActionInRange(ZAction *pAction, int iRadius) const {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    ZItem *pZItem;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 v0;
    bool bCheck;
    mreset(m0);
    if (IsGeomType<ZItem>(pObject)) {
        pZItem = static_cast<ZItem *>(pObject);
        pZItem->GetCen(p0);
        pZItem->GetRootPoint(p0);
    } else if (pObject->Parent() && IsGeomType<ZItem>(pObject->Parent())) {
        pZItem = static_cast<ZItem *>(pObject->Parent());
        pZItem->GetCen(p0);
        pZItem->GetRootPoint(p0);
    } else if (ZGEOM::RefToPtr(pAction->UserData)) {
        vsetzero(p0);
        mreset(m0);
        if (IsGeomType<ZIKLNKOBJ>(pObject)) {
            ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pObject);
            pLnkObj->GetIKBoneMatPos(pLnkObj->PelvisBoneIndex(), m0, p0);
            if (IsGeomType<ZHM3Actor>(pObject) && static_cast<ZHM3Actor *>(pObject)->m_eBodyPosition == ZHM3Actor::eLyingDown) {
                p0[1] += 20.0f;
            }
        }
        pObject->GetRootMatPos(m0, p0);
        pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
    } else {
        return false;
    }
    if (!pZItem) {
        return false;
    }
    ZItemTemplate *pTemplate = IsGeomType<ZItemTemplate>(pZItem) ? reinterpret_cast<ZItemTemplate *>(pZItem) : pZItem->GetItemTemplate();
    bCheck = true;
    if (pAction->GetType() == AT_PICKUP) {
        if (!pTemplate || !pTemplate->GetItemHands()) {
            bCheck = false;
        }
    }
    if (!bCheck) {
        return false;
    }
    if (!IsFirstPersonCamera()) {
        GetIKBoneMatPos(PelvisBoneIndex(), m1, p1);
        GetRootMatPos(m1, p1);
    } else {
        GetRootCenter(m1, p1);
    }
    GetRootTM(m1, v0);
    V3 vTmp;
    vTmp[0] = v0[0] - p0[0];
    vTmp[1] = 0.0f;
    vTmp[2] = v0[2] - p0[2];
    vnorm(vTmp);
    vscalar(vTmp, 10.0f);
    vadd(p0, vTmp);
    vsub(v0, p0, p1);
    vmtmul(v0, m1);
    if (-120.0f < v0[1] && v0[1] < 155.0f) {
        v0[1] = 0.0f;
        if (vlen2(v0) < static_cast<float>(iRadius * iRadius)) {
            COLI Coli;
            Coli.m_bBothSides = true;
            Coli.ColiRef = 0;
            if (!IsFirstPersonCamera()) {
                GetIKBonePos(HeadBoneIndex(), Coli.lp);
                GetRootPoint(Coli.lp);
            } else {
                vreset(Coli.lp);
                GetRootPoint(Coli.lp);
                Coli.lp[1] += GetCenterHeight() * 2.0f - 20.0f;
            }
            vsub(Coli.ln, p0, Coli.lp);
            float d0 = vlen(Coli.ln);
            vsetlen(Coli.ln, d0 - 5.0f < 0.0001220703125f ? 0.0001220703125f : d0 - 5.0f);
            g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false);
            ZBaseGeom *pHit = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef);
            if (pHit == 0 || pHit == pObject->BaseGeom()) {
                return true;
            }
            Coli.ColiRef = 0;
            Coli.t = 1.0f;
            Coli.m_bBothSides = true;
            if (!IsFirstPersonCamera()) {
                GetIKBonePos(PelvisBoneIndex(), Coli.lp);
                GetRootPoint(Coli.lp);
            } else {
                vreset(Coli.lp);
                GetRootPoint(Coli.lp);
                Coli.lp[1] += GetCenterHeight();
            }
            vsub(Coli.ln, p0, Coli.lp);
            d0 = vlen(Coli.ln);
            vsetlen(Coli.ln, d0 - 5.0f < 0.0001220703125f ? 0.0001220703125f : d0 - 5.0f);
            g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false);
            pHit = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef);
            if (pHit == 0 || pHit == pObject->BaseGeom()) {
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x00316fc4: ZHitman3::IsItemActionInFront (412 bytes)
bool ZHitman3::IsItemActionInFront(ZAction *pAction, float fAngle) const {
    V3 p0;
    V3 p1;
    V3 p2;
    vzero(p0);
    pAction->m_pBaseGeom->GetRootPoint(p0);
    vzero(p1);
    GetRootPoint(p1);
    vsub(p0, p1);
    p0[1] = 0.0f;
    vnorm(p0);
    if (!IsFirstPersonCamera()) {
        zmath::vset(p2, 0.0f, 0.0f, -100.0f);
        GetRootVect(p2);
    } else {
        zmath::vset(p2, 0.0f, 0.0f, 100.0f);
        CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootVect(p2);
        p2[1] = 0.0f;
    }
    vnorm(p2);
    return RadToDeg(safe_acos(ZDot(p0, p2))) <= fAngle;
}

// 0x00317160: ZHitman3::RegisterCombineItemInstance (100 bytes)
void ZHitman3::RegisterCombineItemInstance(EHM3ItemType eType1, EHM3ItemType eType2, ZGROUP *pGroup) {
    SCombineItems CombineItems;
    CombineItems.m_eItemType1 = eType1;
    CombineItems.m_eItemType2 = eType2;
    CombineItems.m_pCombineGroup = pGroup;
    m_CombineItems.Add(SCombineItems(CombineItems));
}

// 0x003171c4: ZHitman3::CombineItems (60 bytes)
void ZHitman3::CombineItems(ZGEOM *pActionObject, ZItem *pItem1, ZItem *pItem2) {
    ZItem *pItems[2] = { pItem1, pItem2 };
    pActionObject->SendCommand(m_msgCombineItems, pItems, 0);
}

// 0x00317200: ZHitman3::GetCombineItemInHands (200 bytes)
ZItem *ZHitman3::GetCombineItemInHands(ZAction *pAction) const {
    ZGEOM *pGeom = ZGEOM::RefToPtr(pAction->GetReceiver());
    ZItemTemplate *pTemplate = 0;
    pGeom->SendCommand(m_msgGetCombineWithItemTemplate, &pTemplate, 0);
    ZItem *pItem = GetRHandItem();
    if (pItem && pItem->GetItemTemplate() == pTemplate) {
        return pItem;
    }
    pItem = GetLHandItem();
    if (pItem && pItem->GetItemTemplate() == pTemplate) {
        return pItem;
    }
    return 0;
}

// 0x003172c8: ZHitman3::CanOperateObject (5432 bytes)
bool ZHitman3::CanOperateObject(ZAction *pAction, M33 *m0, V3 *p0, bool bUseValues) {
    long dwActionType = pAction->GetType();
    ZGEOM *pObject = pAction->m_pBaseGeom;
    if ((GetHumanShieldTarget() || IsInScopeMode()) && dwActionType != AT_OPERATEDOOR && dwActionType != AT_ELEVATORBUTTON) {
        return false;
    }
    switch (dwActionType) {
    case AT_PLACEITEM:
    case AT_RETRIEVEITEM: {
        if (IsOnGuide()) {
            return false;
        }
        if (pObject && IsGeomType<ZItemContainer>(pObject)) {
            if (dwActionType == AT_PLACEITEM) {
                if (GetHM3GameData()->GetLevelControl()) {
                    bool bHandled;
                    bool bCanPlace = GetHM3GameData()->GetLevelControl()->CanHMPlaceItemToContainer(static_cast<ZItemContainer *>(pObject), bHandled);
                    if (bHandled) {
                        return bCanPlace;
                    }
                }
                if (static_cast<ZItemContainer *>(pObject)->IsContainerFull()) {
                    return false;
                }
                bool bHMHasSomeInterestingStuff = false;
                REFTAB *pInventory = GetInventory();
                if (!pInventory) {
                    return false;
                }
                RefRun RRun;
                pInventory->RunInitNxtRef(&RRun);
                for (REF rItem = pInventory->RunNxtRef(&RRun); RRun._RunPtr; rItem = pInventory->RunNxtRef(&RRun)) {
                    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
                    if (!pItem || pItem == pObject) {
                        continue;
                    }
                    if (!static_cast<ZItemContainer *>(pObject)->CanContainItem(pItem)) {
                        continue;
                    }
                    if (IsGeomType<ZItemWeapon>(pItem) && IsItemSuitcase(static_cast<ZItem *>(pObject), true)) {
                        continue;
                    }
                    bHMHasSomeInterestingStuff = true;
                    break;
                }
                if (!bHMHasSomeInterestingStuff) {
                    return false;
                }
                ZItem *pRHItem = GetRHandItem();
                ZItem *pLHItem = GetLHandItem();
                if (pObject == pRHItem || pObject == pLHItem) {
                    return true;
                }
            } else {
                if (GetHM3GameData()->GetLevelControl()) {
                    bool bHandled;
                    bool bCanRetrieve = GetHM3GameData()->GetLevelControl()->CanHMRetrieveItemFromContainer(static_cast<ZItemContainer *>(pObject), bHandled);
                    if (bHandled) {
                        return bCanRetrieve;
                    }
                }
                if (static_cast<ZItemContainer *>(pObject)->GetContainedItems()->Count() == 0) {
                    return false;
                }
                bool bFound = false;
                if (static_cast<ZItemContainer *>(pObject)->GetContainedItems()) {
                    RefRun RRun;
                    static_cast<ZItemContainer *>(pObject)->GetContainedItems()->RunInitNxtRef(&RRun);
                    for (REF rContItem = static_cast<ZItemContainer *>(pObject)->GetContainedItems()->RunNxtRef(&RRun); RRun._RunPtr; rContItem = static_cast<ZItemContainer *>(pObject)->GetContainedItems()->RunNxtRef(&RRun)) {
                        ZGEOM *pGeom = ZGEOM::RefToPtr(rContItem);
                        if (IsGeomType<ZHM3Item>(pGeom)) {
                            if (!static_cast<ZHM3Item *>(pGeom)->GetForceUnpickableByHM() && static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() != IH_NONE) {
                                bFound = true;
                                break;
                            }
                        } else if (IsGeomType<ZHM3ItemContainer>(pGeom)) {
                            if (!static_cast<ZHM3ItemContainer *>(pGeom)->GetForceUnpickableByHM() && static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() != IH_NONE) {
                                bFound = true;
                                break;
                            }
                        } else if (IsGeomType<ZItem>(pGeom)) {
                            if (static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() != IH_NONE) {
                                bFound = true;
                                break;
                            }
                        }
                    }
                }
                if (!bFound) {
                    return false;
                }
                ZItem *pRHItem = GetRHandItem();
                ZItem *pLHItem = GetLHandItem();
                if (pObject == pRHItem || pObject == pLHItem) {
                    return true;
                }
            }
            if (!IsItemActionInFront(pAction, 60.0f)) {
                return false;
            }
            if (!IsItemActionInRange(pAction, 80)) {
                return false;
            }
            return true;
        }
        break;
    }
    case AT_PICKUP: {
        if (IsOnGuide()) {
            return false;
        }
        if (pObject) {
            if (IsItemActionInsideHMSphere(pAction)) {
                return true;
            }
            if (IsGeomType<ZItemAmmo>(pObject)) {
                float fPickupRange = 60.0f;
                if (!IsItemActionInFront(pAction, fPickupRange)) {
                    fPickupRange = 45.0f;
                }
                if (!IsItemActionInRange(pAction, static_cast<int>(fPickupRange))) {
                    return false;
                }
                return true;
            }
            float fPickupRange;
            if (IsGeomType<ZHM3Actor>(pObject)) {
                fPickupRange = 140.0f;
            } else {
                fPickupRange = 80.0f;
            }
            if (!IsItemActionInFront(pAction, 120.0f)) {
                return false;
            }
            if (!IsItemActionInFront(pAction, 70.0f)) {
                fPickupRange *= 0.5f;
            }
            if (!IsItemActionInRange(pAction, static_cast<int>(fPickupRange))) {
                return false;
            }
            ZItem *pItem;
            if (IsGeomType<ZHM3Actor>(pObject) && pAction->UserData) {
                pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
            } else {
                pItem = IsGeomType<ZItem>(pObject) ? static_cast<ZItem *>(pObject) : 0;
            }
            if (pItem && IsGeomType<ZHM3ItemWeapon>(pItem) && !IsGeomType<ZHM3ItemBomb>(pItem) && !static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3WeaponTemplate()->CanHaveMagazines()) {
                if (GetItemInInventory(static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType())) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
    case AT_OPERATEDOOR: {
        bool b = IsDoorInRange(pObject, 1.0f);
        if (b) {
            m_pLastDoor = pObject;
        }
        return b;
    }
    case AT_OPENLID:
    case AT_CLOSELID:
    case AT_BODYCONTAINER: {
        bool b;
        CBodyContainer *pBodyContainer = static_cast<CBodyContainer *>(pObject->FindEvent("BodyContainer"));
        if (pBodyContainer->m_eType == BC_GARBAGETRUCK) {
            b = CanOperateLidAtPoint(pBodyContainer->m_pOperatePoint);
        } else {
            b = CanOperateLid(pObject);
        }
        if (b) {
            return true;
        }
        return false;
    }
    case AT_DIALOG: {
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        pObject->GetRootTM(m1, p1);
        GetRootTM(m0, p0);
        if (vdist(p0, p1) < 200.0f) {
            V3 vHMtoActor;
            V3 vHMDir;
            V3 d;
            vsub(vHMtoActor, p1, p0);
            vnorm(vHMtoActor);
            v3copy(vHMDir, m0);
            vnorm(vHMDir);
            vneg(vHMDir);
            if (ZDot(vHMDir, vHMtoActor) < 0.0f) {
                return false;
            }
            vneg(vHMtoActor);
            v3copy(vHMDir, m1);
            vnorm(vHMDir);
            vneg(vHMDir);
            if (ZDot(vHMDir, vHMtoActor) < 0.0f) {
                return false;
            }
            GetIKBonePos(HeadBoneIndex(), p0);
            GetRootPoint(p0);
            if (IsGeomType<ZIKLNKOBJ>(pObject)) {
                static_cast<ZIKLNKOBJ *>(pObject)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pObject)->HeadBoneIndex(), p1);
                pObject->GetRootPoint(p1);
            }
            vsub(d, p1, p0);
            COLI Coli;
            v3copy(Coli.lp, p0);
            v3copy(Coli.ln, d);
            Coli.m_bBothSides = false;
            Coli.ColiRef = 0;
            g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_NoWalk, -1, true, false);
            ZGeomBuffer::m_Instance->GeomRefToBasePtr(Coli.ColiRef);
            return Coli.ColiRef == 0 || Coli.ColiRef == pObject->GetRef();
        }
        return false;
    }
    case AT_CLOTHES:
    case AT_DRAG: {
        if (IsOnGuide()) {
            return false;
        }
        if (dwActionType == AT_CLOTHES) {
            if (!CanChangeClothes(pObject)) {
                return false;
            }
        } else {
            if (!CanDragBody(pObject)) {
                return false;
            }
        }
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        V3 v0;
        if (IsGeomType<ZActor>(pObject)) {
            static_cast<ZActor *>(pObject)->GetBoneMatPos(m1, p1, PELVIS);
            pObject->GetRootMatPos(m1, p1);
        } else {
            pObject->GetRootTM(m1, p1);
            vmmul(v0, pObject->BaseGeom()->Cen(), m1);
            vadd(p1, p1, v0);
        }
        GetRootTM(m0, p0);
        vmmul(v0, m_pBaseGeom->Cen(), m0);
        vadd(p0, p0, v0);
        vsub(v0, p1, p0);
        if (ZAbs(v0[1]) > 150.0f) {
            return false;
        }
        v0[1] = 0.0f;
        if (vlen(v0) < 50.0f) {
            return true;
        }
        if (vdist(p0, p1) < 120.0f) {
            COLI Coli;
            Coli.m_bBothSides = true;
            Coli.ColiRef = 0;
            v3copy(Coli.lp, p0);
            vsub(Coli.ln, p1, p0);
            if (!g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
                return true;
            }
            vreset(p0);
            GetRootPoint(p0);
            p0[1] += GetCenterHeight() * 2.0f - 20.0f;
            v3copy(Coli.lp, p0);
            vsub(Coli.ln, p1, p0);
            Coli.t = 1.0f;
            if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
                return false;
            }
            return true;
        }
        return false;
    }
    case AT_PEEKHOLE: {
        if (!IsCrouchingMode(true)) {
            return false;
        }
        if (IsLockpicking()) {
            return false;
        }
        if (IsFiringWeapon()) {
            return false;
        }
        SPeekKeyHoleRequest sRequest;
        sRequest.rPeeker = 0;
        pObject->SendCommand(pAction->GetMessage(), &sRequest, this);
        if (sRequest.bDeny) {
            return false;
        }
        return IsDoorInRange(pObject, 1.0f);
    }
    case AT_HIDECLOSET: {
        if (g_pSysInterface->FrameTime < m_fLastExitClosetTime + 0.5f) {
            return false;
        }
        M33 m0;
        M33 m1;
        V3 v0;
        V3 v1;
        V3 s0;
        V3 vCen;
        GetCenterMatPos(m0, v0);
        pObject->GetRootTM(m1, v1);
        pObject->GetCen(v1);
        pObject->GetRootPoint(v1);
        pObject->GetSize(s0);
        v3copy(vCen, m1);
        vneg(vCen);
        vnorm(vCen);
        vscalar(vCen, s0[2] + 40.0f);
        s0[2] = 40.0f;
        vadd(vCen, v1);
        if (vdist(v0, vCen) > 300.0f) {
            return false;
        }
        vsub(v0, v0, vCen);
        vmtmul(v0, m1);
        if (ZAbs(v0[0]) <= s0[0] && ZAbs(v0[1]) <= s0[1] && ZAbs(v0[2]) <= s0[2]) {
            return true;
        }
        return false;
    }
    case AT_PUTITEMELEVATOR: {
        bool bCan = false;
        if (GetHM3GameData()->GetLevelControl()) {
            bCan = GetHM3GameData()->GetLevelControl()->CanHMPutItemIntoElevator(pObject);
        }
        return bCan && IsDoorInRange(pObject, 1.0f);
    }
    case AT_JUMPBALCONY:
        return IsBalconyJumpable(pObject);
    case AT_PICKDOOR: {
        if (IsLockpicking()) {
            return false;
        }
        if (!IsDoorInRange(pObject, 1.0f)) {
            return false;
        }
        if (dwActionType == AT_PICKDOOR) {
            SPickLockRequest sRequest;
            sRequest.bResult = false;
            sRequest.rPicker = m_rThis;
            sRequest.bPickLock = false;
            pObject->SendCommand(m_msgPickLockReqeust, &sRequest, 0);
            if (sRequest.bResult) {
                return false;
            }
        }
        return IsItemInInventory("LockPick", true);
    }
    case AT_DROPBODY:
        if (IsDragging()) {
            return true;
        }
        return false;
    case AT_LAST: {
        if (!GetCombineItemInHands(pAction)) {
            return false;
        }
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        V3 s1;
        V3 s0 = { 90.0f, 40.0f, 90.0f };
        pObject->GetRootTM(m1, p1);
        pObject->GetCen(p0);
        pObject->GetSize(s1);
        s1[1] += 60.0f;
        vmmul(p0, m1);
        vadd(p1, p1, p0);
        GetRootCenter(m0, p0);
        if (rectBoxColi(m0, p0, s0, m1, p1, s1)) {
            return true;
        }
        return false;
    }
    case AT_GENERIC: {
        if (GetHM3GameData()->GetLevelControl()) {
            bool bHandled = false;
            bool bCanOperate = GetHM3GameData()->GetLevelControl()->CanHitmanOperateGenericAction(pAction, bHandled);
            if (bHandled) {
                return bCanOperate;
            }
        }
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        V3 s1;
        V3 s0 = { 90.0f, 40.0f, 90.0f };
        pObject->GetRootTM(m1, p1);
        pObject->GetCen(p0);
        pObject->GetSize(s1);
        s1[1] += 20.0f;
        vmmul(p0, m1);
        vadd(p1, p1, p0);
        GetRootCenter(m0, p0);
        if (rectBoxColi(m0, p0, s0, m1, p1, s1)) {
            return true;
        }
        return false;
    }
    case AT_USEKEYCARD:
        return CanOperateKeyCardReader(pObject, pAction);
    case AT_USESWITCH:
    case AT_USELIGHTSWITCH:
    case AT_USEFIREALARM:
        return CanOperateSwitch(pObject, pAction, dwActionType);
    case AT_GRAB:
        return CanHitmanGrabObject(pObject);
    case AT_RELEASE:
        return m_pGrab != 0;
    case AT_CLIMBHATCH:
        return CanHitmanClimbHatch(pObject);
    case AT_STRANGELINELEVATOR:
        return CanHitmanStrangleInElevator(pObject);
    case AT_ELEVATORBUTTON: {
        bool bHandled = false;
        if (CanHitmanOperateElevatorButton(pObject)) {
            if (GetHM3GameData()->GetLevelControl()) {
                bool bCanOperate = GetHM3GameData()->GetLevelControl()->CanHMOperateElevatorButton(pAction, bHandled);
                if (bHandled) {
                    return bCanOperate;
                }
            }
            return true;
        }
    }
    case AT_PLACEBOMB: {
        M33 m0;
        M33 m1;
        V3 p0;
        V3 p1;
        pObject->GetRootTM(m1, p1);
        GetRootCenter(m0, p0);
        float fDist = vdist(p0, p1);
        if (fDist < 135.0f) {
            bool bCan = CanPlaceBomb(pObject);
            m_pLastPlaceBombGeom = bCan ? pObject : 0;
            return bCan;
        }
        m_pLastPlaceBombGeom = 0;
        return false;
    }
    case AT_ACTIONKILL:
        return CanActionKill(pAction);
    case AT_HIDEBODYTABLE:
        return CanHideBodyOnTable(pAction);
    case AT_PLACEITEMTOPOS: {
        if (!IsItemActionInFront(pAction, 60.0f)) {
            return false;
        }
        M33 m;
        V3 p;
        pObject->GetRootTM(m, p);
        GetLocalPoint(p);
        p[1] = 0.0f;
        float d = vnorm(p);
        if (d > 100.0f) {
            return false;
        }
        if (p[2] > 0.0f) {
            return false;
        }
        return CanPlaceItemToPos(pObject);
    }
    case AT_BREAKUTILBOX:
        return CanHitmanBreakUtilBox(pAction);
    case AT_HMUSEWEAPONSTORAGE:
        return CanUseWeaponStorage(pAction);
    case AT_SURRENDWEAPON: {
        V3 v0;
        V3 v1;
        vreset(v0);
        vreset(v1);
        GetRootPoint(v0);
        pObject->GetRootPoint(v1);
        v0[1] = v1[1] = 0.0f;
        if (vdist(v0, v1) < 200.0f) {
            return true;
        }
        return false;
    }
    case AT_STEALTAPE: {
        M33 m;
        V3 p;
        pObject->GetRootTM(m, p);
        GetLocalPoint(p);
        if (ZAbs(p[1]) > 150.0f) {
            return false;
        }
        p[1] = 0.0f;
        float d = vnorm(p);
        if (d > 100.0f) {
            return false;
        }
        if (p[2] > 0.0f) {
            return false;
        }
        vreset(p);
        GetRootPoint(p);
        pObject->GetLocalPoint(p);
        if (p[2] > 0.0f) {
            return false;
        }
        return true;
    }
    }
    return true;
}

// 0x00318800: ZHitman3::CanHitmanBreakUtilBox (488 bytes)
bool ZHitman3::CanHitmanBreakUtilBox(ZAction *pAction) {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    pObject->GetRootTM(m1, p1);
    GetRootCenter(m0, p0);
    p1[1] = p0[1];
    if (vdist(p1, p0) < 110.0f) {
        V3 vNorm;
        V3 vDirToObj;
        zmath::vset(vNorm, 0.0f, 0.0f, -100.0f);
        pObject->GetRootPoint(vNorm);
        vsub(vNorm, p1, vNorm);
        vnorm(vNorm);
        vsub(vDirToObj, p1, p0);
        vnorm(vDirToObj);
        if (ZAbs(RadToDeg(safe_acos(ZDot(vNorm, vDirToObj)))) < 60.0f && IsItemActionInFront(pAction, 60.0f)) {
            return true;
        }
    }
    return false;
}

// 0x003189e8: ZHitman3::CanOperateLid (660 bytes)
bool ZHitman3::CanOperateLid(ZGEOM *pLid) const {
    V3 v0;
    V3 v1;
    V3 s0;
    V3 s1;
    V3 c0;
    M33 m0;
    M33 m1;
    V3 vDiff;
    GetRootCenter(m0, v0);
    pLid->GetRootTM(m1, v1);
    pLid->GetSize(s0);
    pLid->GetCen(c0);
    c0[1] = 0.0f;
    pLid->GetRootPoint(c0);
    vsub(vDiff, c0, v1);
    zmath::vset(v1, c0[0], c0[1], c0[2]);
    zmath::vset(v1, 0.0f, GetCenterHeight(), -s0[2]);
    pLid->GetRootPoint(v1);
    vadd(v1, vDiff);
    zmath::vset(s1, s0[0], GetCenterHeight(), 40.0f);
    vsub(c0, v0, v1);
    vmtmul(c0, m1);
    if (ZAbs(c0[0]) < s1[0] && ZAbs(c0[1]) < s1[1] && ZAbs(c0[2]) < s1[2]) {
        V3 vHMdir;
        V3 vHMtoObj;
        GetRootTM(m0, v0);
        v3copy(vHMdir, m0);
        vnorm(vHMdir);
        vneg(vHMdir);
        zmath::vset(vHMtoObj, 0.0f, 0.0f, 1.0f);
        pLid->GetRootVect(vHMtoObj);
        if (ZDot(vHMtoObj, vHMdir) > 0.5f) {
            return true;
        }
    }
    return false;
}

// 0x00318c7c: ZHitman3::CanOperateLidAtPoint (160 bytes)
bool ZHitman3::CanOperateLidAtPoint(ZGEOM *m_pPoint) {
    V3 VPoint;
    M33 MPoint;
    m_pPoint->GetRootTM(MPoint, VPoint);
    GetLocalPoint(VPoint);
    if (vlen(VPoint) < 100.0f) {
        V1 fAngle = GetAngleToGeomDir(m_pPoint->GetRef());
        if (ZAbs(fAngle) < 45.0f) {
            return true;
        }
    }
    return false;
}

// 0x00318d1c: ZHitman3::OperateObject (1160 bytes)
void ZHitman3::OperateObject(ZAction *pAction) {
    long dwActionType = pAction->GetType();
    ZGEOM *pObject = pAction->m_pBaseGeom;
    switch (dwActionType) {
    case AT_PICKUP: {
        M33 m;
        V3 v;
        if (IsGeomType<ZItem>(pObject)) {
            PickupItem(static_cast<ZItem *>(pObject));
            break;
        }
        if (IsGeomType<ZItem>(pObject->Parent())) {
            PickupItem(static_cast<ZItem *>(pObject->Parent()));
            break;
        }
        if (!ZGEOM::RefToPtr(pAction->UserData)) {
            break;
        }
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
        if (!pItem) {
            break;
        }
        if (IsGeomType<ZIKLNKOBJ>(pObject)) {
            ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pObject);
            V3 v1;
            pLnkObj->GetIKBoneMatPos(pLnkObj->PelvisBoneIndex(), m, v);
            pObject->GetRootPoint(v);
            vscalar(v1, m, 40.0f);
            vadd(v, v, v1);
        } else {
            zmath::vset(v, 0.0f, 0.0f, 0.0f);
            mreset(m);
            pObject->GetPos(v);
        }
        pItem->SetPos(v);
        mreset(m);
        pItem->SetMat(m);
        PickupItem(pItem);
        break;
    }
    case AT_HIDECLOSET:
        OnHideClosetEnter(pObject);
        break;
    case AT_OPERATEDOOR:
        ZDebugBreak();
        break;
    case AT_OPENDOOR:
    case AT_CLOSEDOOR:
    case AT_PICKDOOR:
    case AT_PEEKHOLE:
        ZDebugBreak();
        break;
    case AT_CLOTHES:
        if (IsGeomType<ZHM3Actor>(pObject)) {
            REF rBody = static_cast<ZHM3Actor *>(pObject)->GetHitmanAs();
            ActionChangeUsingBody(static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rBody)), static_cast<ZHM3Actor *>(pObject));
        } else {
            ActionChangeUsingClothbundle(static_cast<ZHM3ClothBundle *>(pObject));
        }
        break;
    case AT_DRAG:
        if (IsCrouchingMode(true)) {
            break;
        }
        {
            ZHitmanActionStartDragBody *pDragAction = static_cast<ZHitmanActionStartDragBody *>(CreateLnkAction(HITMANACTION_StartDragBody));
            pDragAction->m_pTarget = static_cast<ZHM3Actor *>(pObject);
            pDragAction->m_pAnim = m_pAnimStartDragBody;
        }
        break;
    case AT_DROPBODY:
        if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
            ControlDrop(0);
        }
        break;
    case AT_LAST: {
        ZGEOM *pReceiver = ZGEOM::RefToPtr(pAction->GetReceiver());
        ZItem *pCombineItem = GetCombineItemInHands(pAction);
        pReceiver->SendCommand(m_msgCombineItems, pCombineItem, 0);
        break;
    }
    case AT_GRAB: {
        if (m_pGrab) {
            break;
        }
        M33 m;
        V3 v1;
        GetIKBoneMatPos(m_BoneGrabIndex, m, v1);
        GetRootMatPos(m, v1);
        v3copy(m_GrabData.target, v1);
        m_GrabData.par = 0;
        pObject->SendCommand(m_msgGrab, m_GrabData.dir, 0);
        m_pGrab = m_GrabData.grabbing ? pObject : 0;
        break;
    }
    case AT_RELEASE:
        if (m_pGrab) {
            pObject->SendCommand(m_msgRelease, m_GrabData.dir, 0);
            m_pGrab = m_GrabData.grabbing ? pObject : 0;
            if (!m_pGrab) {
                m_GrabData.par = 0;
            }
        }
        break;
    case AT_JUMPBALCONY:
        StartActionBalconyJump(pObject);
        break;
    case AT_ACTIONKILL:
        StartActionKill(pAction);
        break;
    case AT_HIDEBODYTABLE:
        StartActionHideBodyOnTable(pAction);
        break;
    case AT_HMUSEWEAPONSTORAGE:
        StartActionUseWeaponStorage(pAction);
        break;
    default:
        if (dwActionType == AT_GENERIC) {
            if (!pAction->GetReceiver() || !pAction->GetMessage()) {
                ZDebugBreak();
            }
        }
        pAction->RunMultiple(m_rThis);
        break;
    }
}

// 0x003191a4: ZHitman3::UpdateActionControl (116 bytes)
void ZHitman3::UpdateActionControl() {
    if (m_ttLastUpdateActionControl >= g_pSysInterface->FrameTime) {
        return;
    }
    m_ttLastUpdateActionControl = g_pSysInterface->FrameTime;
    ZAction *pAction = GetNearestActionObject();
    ZHM3ActionControl::Update(pAction);
}

// 0x00319218: ZHitman3::ClassCommand (816 bytes)
int32 ZHitman3::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == ZLNKWHANDS::m_msgDropItem || Msg == ZLNKWHANDS::m_msgPickupItem) {
        if (m_AimTarget.IsEnabled()) {
            RemoveAimTarget(0.0f, 0);
            TIMETYPE fLastAttackTime = 0;
            m_ttLastAttackTime = fLastAttackTime;
        }
        if (Msg == ZLNKWHANDS::m_msgPickupItem) {
            CSharedCom *pCom = static_cast<CSharedCom *>(pData);
            REF rItem = CComRead(pCom, "rItem");
            ZItem *pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (pZItem && IsGeomType<ZHM3ItemAmmo>(pZItem)) {
                ZHM3ItemAmmo *pAmmo = GetInventoryAmmo(static_cast<ZItemTemplateAmmo *>(pZItem->GetItemTemplate()));
                if (pAmmo) {
                    pAmmo->AddNrProjectiles(static_cast<ZHM3ItemAmmo *>(pZItem)->GetNrProjectiles());
                } else {
                    AddItemToInventory(rItem);
                }
                GetHM3GameData()->GetOSD()->ActionPickupItem(pZItem);
                pZItem->Hide(true);
                pCom->SetVal("rItem", 0);
                return 0;
            }
        }
    }
    if (Msg == m_msgActivateObject) {
        ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(reinterpret_cast<REF>(pData)));
        if (pAction && CanOperateObject(pAction, 0, 0, false)) {
            pAction->RunMultiple(m_rThis);
        }
    } else if (Msg == m_msgDoorLocked) {
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info", "Locked"), true);
        }
    } else if (Msg == m_msgProjectileHit) {
        SHitInfo *pHitInfo = static_cast<SHitInfo *>(pData);
        if (pHitInfo->rWeapon && pHitInfo->rWeaponOwner) {
            OnProjectileHit(pHitInfo);
        } else {
            TakeDamageBase(static_cast<ZHM3Damage *>(pData)->GetBaseDamage());
        }
    } else if (Msg == m_msgBite) {
        ZHM3Damage *pDamage = static_cast<ZHM3Damage *>(pData);
        TakeDamage(pDamage->GetBaseDamage(), pDamage->GetHitLocation(), pDamage->GetHitNormal(), 0, true);
    } else if (Msg == m_msgForceDie) {
        Die(true, false);
        return 0;
    }
    ZPlayer::ClassCommand(Msg, pData);
    return 0;
}

// 0x00319548: ZHitman3::ClassFrameUpdate (2680 bytes)
void ZHitman3::ClassFrameUpdate() {
    if (m_fMapClosedTime != 0.0f) {
        if (g_pSysInterface->FrameTime > m_fMapClosedTime + 0.2f) {
            if (m_ForceFlags.m_bDragPosForced) {
                m_ForceFlags.m_bDragPosForced = false;
                vreset(m_vForceDragpos);
            }
        }
        if (g_pSysInterface->FrameTime > m_fMapClosedTime + 0.5f) {
            m_fMapClosedTime = 0.0f;
        }
    }
    UpdateDeathSequence();
    UpdateElevatorState();
    if (m_bHMIsOnTopOfElevator) {
        if (GetMovePoolWeight() != 0.0f) {
            m_fOldMovePoolWeight = GetMovePoolWeight();
        }
        SetMovePoolWeight(0.0f);
    } else {
        if (m_fOldMovePoolWeight != 0.0f) {
            SetMovePoolWeight(m_fOldMovePoolWeight);
            m_fOldMovePoolWeight = 0.0f;
        }
    }
    if (!GetHM3GameData()->GetOSD()) {
        CycleInventoryToHands();
    }
    if (m_pAttachedRHandItem) {
        if (GetHM3GameData()->GetOSD()) {
            GetHM3GameData()->GetOSD()->ActionGetItem(ZHM3ItemTool::GetHM3Type(m_pAttachedRHandItem));
        }
        m_pAttachedRHandItem = 0;
    }
    ControlActions();
    m_pTimeMultEffectControl->Update();
    if (m_bAutoAimEnabled) {
        m_pAutoAim->Update();
    }
    UpdateNearEnemiesList();
    if (!GetDialog()) {
        PullToValue(GetAnimationModel()->m_Targets[Animation::eLookAt].m_Weight, 0, g_pSysInterface->DeltaFrameTime * 5.0f);
        GetAnimationModel()->m_Banking[0] = 0.0f;
        GetAnimationModel()->m_Banking[1] = 0.0f;
    }
    ZHM3InputControl::Update();
    if (ActionToggleCamera() && m_bCameraToggleAllowed && !IsInCutsequence()) {
        if (IsFiringWeapon()) {
            if (GetRHandWeapon() && GetRHandWeapon()->GetWeaponTemplate()->CanFireProjectiles()) {
                ResetFireWeapon();
            }
        }
        bool bHasScopedWeapon = false;
        ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(GetRHandWeapon());
        if (pWeapon && pWeapon->GetHM3WeaponTemplate()->HasSniperMode()) {
            bHasScopedWeapon = true;
        }
        if (!(g_pSysInterface->m_bUseGameController && bHasScopedWeapon && GetActiveMovementType() == PLAYER_MOVEMENT_BaseMove && !CurrentLnkActionId())) {
            if (CameraControl()->GetCurrentCameraMode() == ZHM3Camera::e3rdPersonCamera && IsFirstPersonCameraAllowed()) {
                CameraControl()->SetCurrentCameraMode(ZHM3Camera::e1stPersonCamera);
            } else if (CameraControl()->GetCurrentCameraMode() == ZHM3Camera::e1stPersonCamera) {
                CameraControl()->SetCurrentCameraMode(ZHM3Camera::e3rdPersonCamera);
            }
        } else {
            ToggleSniperModeGC(pWeapon->GetHM3WeaponTemplate());
        }
    }
    m_pMovementGuideList->Update();
    UpdateAimingAtTarget();
    V3 vEnemyRange = { 30.0f, 60.0f, 80.0f };
    V3 vEnemyOffset = { 0.0f, 0.0f, 10.0f - vEnemyRange[2] };
    m_rNearestFrontEnemy = ZPlayer::GetNearestEnemy(vEnemyOffset, vEnemyRange);
    UpdateActorAimOffset();
    ZPlayer::ClassFrameUpdate();
    UpdateAimColi();
    UpdateAdrenaline();
    UpdateTargets();
    if (m_bControlUseOneAloneDisabled && m_bEnableControlUseOneAloneNextFrame) {
        m_bEnableControlUseOneAloneNextFrame = false;
        m_bControlUseOneAloneDisabled = false;
    }
    if (!(m_CurrentStatus & PLAYER_STATUS_Dead) && !IsInCutSequence() && !GetDialog()) {
        UpdateActionControl();
        if (!GetHM3GameData()->GetOSD()) {
            GetCurrentActionName();
            if (GetCurrentAction() && ActionUseAction() && ControlsEnabled()) {
                if (!ActOnCurrentAction()) {
                    ZAction *pAction = GetCurrentZAction();
                    if (pAction) {
                        ActOnAction(pAction);
                    }
                }
            }
        }
    }
    bool bOnGround = !(BaseGeom()->m_lControl & BASEGEOM_Hidden) && (BaseGeom()->m_lControl & BASEGEOM_InDrawList) != 0;
    if (m_bIsInOutsideLocation && !IsFirstPersonCamera() && bOnGround && g_pSysInterface->m_lFrameCount >= 11 && m_pBreathEmitter) {
        if (m_pBreathEmitter->GetActive()) {
            M33 mEmit;
            V3 vEmit;
            mreset(mEmit);
            vreset(vEmit);
            GetBoneMatPos(mEmit, vEmit, HM3MC_FALL);
            V3 pOffset = { 13.0f, 0.0f, 1.0f };
            M33 mRot;
            vmmul(pOffset, pOffset, mEmit);
            vadd(vEmit, vEmit, pOffset);
            BaseGeom()->GetRootMatPos(mEmit, vEmit);
            mrotaxis(90.0f, mEmit[3], mEmit[4], mEmit[5], mRot);
            mmmul(mEmit, mRot);
            m_pBreathEmitter->SetRootTM(mEmit, vEmit);
        } else {
            ZMSG msgActivate = ZHM3Actor::s_msgActivate;
            m_pBreathEmitter->SendCommand(msgActivate, 0, 0);
        }
    } else if (!m_pBreathEmitter) {
        if (GetHM3GameData()->GetLevelControl() && GetHM3GameData()->GetLevelControl()->m_rBreathEmitter) {
            m_pBreathEmitter = GetHM3GameData()->GetLevelControl()->AllocBreathEmitter(BaseGeom()->ParentGroup());
        }
    }
    UpdateHitmanSounds();
    UpdateVisionRangeMultiplier();
    UpdateObjectVisibleFlags();
    if (m_iLastObjectVisibleFlags[0] != m_iObjectVisibleFlags[0] || m_iLastObjectVisibleFlags[1] != m_iObjectVisibleFlags[1]) {
        SendObjectVisibleUpdate();
    }
    m_bLastCutsequence = IsInCutSequence();
    UpdateClearance();
    m_LastStatus = m_CurrentStatus;
    m_LastStatusExtended = m_CurrentStatusExtended;
    m_MovementLast.m_bIsInMotion = (m_CurrentStatus & PLAYER_STATUS_MASK_Moving) != 0;
    m_MovementLast.m_bIsWalking = IsWalking();
    m_MovementLast.m_bIsRunning = IsRunning();
    m_MovementLast.m_bIsCrouching = IsCrouchingMode(true);
    m_MovementLast.m_bIsSneaking = IsSneakingMode(true);
    m_MovementLast.m_bIsCrouchSneaking = IsCrouchSneakingMode(true);
    m_MovementLast.m_bIsOnLadder = IsOnLadder();
    m_MovementLast.m_bIsOnDrainPipe = IsOnDrainPipe();
    m_MovementLast.m_bIsOnGuide = IsOnGuide();
    if (m_pGrab) {
        if (m_GrabData.strained > 0.2f) {
            m_pGrab->SendCommand(m_msgRelease, m_GrabData.dir, 0);
            if (!m_GrabData.grabbing) {
                m_pGrab = 0;
                m_GrabData.par = 0;
                m_GrabData.strained = 0.0f;
            }
        } else {
            M33 m;
            V3 p;
            GetIKBoneMatPos(m_BoneGrabIndex, m, p);
            GetRootPoint(p);
            v3copy(m_GrabData.target, p);
            m_pGrab->SendCommand(m_msgGrab, m_GrabData.dir, 0);
        }
    }
    if (GetVisionID() != 0xff) {
        ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
    }
    UpdatePackUnpackSuitcase();
    UpdateHumanShield();
    UpdateDragBody();
    UpdateBloodTrails();
    if (IsFirstPersonCamera() && m_bVisibleToCameraUpdate) {
        V3 p0;
        V3 p1;
        GetIKBonePos(GetBoneNrFromId(HEAD), p0);
        GetRootPoint(p0);
        vreset(p1);
        CameraControl()->GetBaseGeom()->GetRootPoint(p1);
        if (!m_bFirstPersonModeBones) {
            m_bFirstPersonModeBones = true;
            IDraw::Instance().RemoveBaseGeom(BaseGeom(), true);
        }
    }
    HandleTieState();
    if (IsInCloset()) {
        ZGui *pGUI = GetHM3GameData()->GetGUI();
        if (!pGUI->IsMapOpen()) {
            if (pGUI->ConsumeSkipDialog()) {
                CameraControl()->PopCameraMode(ZHM3Camera::eClosetCamera);
            }
        }
    }
    if (m_ActionState.m_fInjectingTime > 0.0f) {
        m_ActionState.m_fInjectingTime -= g_pSysInterface->m_fActualTimeDelta;
    }
    if (m_bRightDualWeaponUnequipInProgress) {
        m_bRightDualWeaponUnequipInProgress = false;
    }
    if (m_bLeftDualWeaponUnequipInProgress) {
        m_bLeftDualWeaponUnequipInProgress = false;
    }
}

// 0x00319fc0: ZHitman3::UpdateActorAimOffset (148 bytes)
OBM_FN void ZHitman3::UpdateActorAimOffset() {
    V3 vRootPoint;
    vreset(vRootPoint);
    float *pAimPoint = m_ActorAimPoint;
    GetRootPoint(vRootPoint);
    vpul(pAimPoint, pAimPoint, vRootPoint, 0.2f);
    float *pAimOffset = m_ActorAimOffset;
    m_ActorAimOffset[0] = m_ActorAimPoint[0] - vRootPoint[0];
    pAimOffset[1] = pAimPoint[1] - vRootPoint[1];
    pAimOffset[2] = pAimPoint[2] - vRootPoint[2];
}

// 0x0031a054: ZHitman3::UpdateCurrentStatusBuffer (80 bytes)
void ZHitman3::UpdateCurrentStatusBuffer() {
#if defined(OPENBLOOD_TARGET_PS2)
    memcpy(m_CurrentStatusBuffer, &m_CurrentStatusBuffer[1], sizeof(m_CurrentStatusBuffer) - 1);
    memcpy(m_CurrentStatusExtendedBuffer, &m_CurrentStatusExtendedBuffer[1], sizeof(m_CurrentStatusExtendedBuffer) - 1);
#else
    memmove(m_CurrentStatusBuffer, &m_CurrentStatusBuffer[1], sizeof(m_CurrentStatusBuffer) - 1);
    memmove(m_CurrentStatusExtendedBuffer, &m_CurrentStatusExtendedBuffer[1], sizeof(m_CurrentStatusExtendedBuffer) - 1);
#endif
    m_CurrentStatusBuffer[STATUS_BUFFER_Newest] = m_CurrentStatus;
    m_CurrentStatusExtendedBuffer[STATUS_BUFFER_Newest] = m_CurrentStatusExtended;
}

// 0x0031a0a4: ZHitman3::UpdateDragBody (272 bytes)
void ZHitman3::UpdateDragBody() {
    if (!IsDraggingBody()) {
        return;
    }
    V3 p0;
    V3 p1;
    float fMaxDragBodyDistance = 500.0f;
    ZHM3Actor *pDragTarget = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rDragTarget));
    pDragTarget->GetIKBonePos(PelvisBoneIndex(), p0);
    pDragTarget->GetRootPoint(p0);
    vreset(p1);
    GetRootPoint(p1);
    if (!GetHM3GameData()->GetGUI()->IsMapOpen()) {
        fMaxDragBodyDistance = 200.0f;
    }
    if (fMaxDragBodyDistance < vdist(p0, p1)) {
        DragBody(0);
    }
}
// 0x0031a1b4: ZHitman3::UpdateHumanShield (144 bytes)
void ZHitman3::UpdateHumanShield() {
    if (GetHumanShieldTarget() && GetHumanShieldAimModeActive() && IsAiming()) {
        Animation::Header *a = GetHumanShieldTarget()->GetAnimHeaderFromVariation(GetHumanShieldTarget()->GetAnimVariationHandle("/Human_Shield/UB_Shield_Aim_Hold"));
        GetHumanShieldTarget()->SetBoneFrameBlend(a, 0.0f, 0.0f, false, 0);
    }
}

// 0x0031a244: ZHitman3::UpdatePackUnpackSuitcase (144 bytes)
void ZHitman3::UpdatePackUnpackSuitcase() {
    if (!m_bSuitcasePackUnpackActive) {
        return;
    }
    if (m_pMovementGuideToMatPos->m_bPosReached) {
        m_pMovementGuideToMatPos->m_bPosReached = false;
        m_bSuitcasePackUnpackInitialPosReached = true;
        GetHM3GameData()->GetGUI()->EnableInventory();
        EnableControls();
    }
    if (m_bSuitcasePackUnpackInitialPosReached) {
        m_bSuitcasePackUnpackActive = false;
        m_bSuitcasePackUnpackInitialPosReached = false;
        StartActionPackUnpackSuitcase(m_pSuitcasePackUnpackItemSuitcase, m_pSuitcasePackUnpackItemSniper, false);
    }
}

// 0x0031a2d4: ZHitman3::GetMotionlessToMotionStatus (148 bytes)
bool ZHitman3::GetMotionlessToMotionStatus() const {
    if (g_pSysInterface->m_bUseGameController) {
        int32 iLastMotion = 0;
        for (int32 i = STATUS_BUFFER_Newest; i > 0; i--) {
            if ((m_CurrentStatusBuffer[i] & STATUS_MASK_Motion) || (m_CurrentStatusExtendedBuffer[i] & STATUSEXT_MASK_Motion)) {
                iLastMotion = i;
            } else if (iLastMotion > 0) {
                return true;
            }
        }
        return false;
    }
    return !m_MovementLast.m_bIsInMotion && (m_CurrentStatus & PLAYER_STATUS_MASK_Moving);
}

// 0x0031a368: ZHitman3::UpdateClearance (404 bytes)
void ZHitman3::UpdateClearance() {
    static V3 vLastPosition = { 0.0f, 0.0f, 0.0f };
    V3 vPos;
    vzero(vPos);
    GetRootPoint(vPos);
    ESecurityZone oldzone = m_eCustomZone;
    if (!oldzone) {
        oldzone = m_eRoomZone;
    }
    if (vdist(vPos, vLastPosition) > 50.0f) {
        ZROOM *pRoom = 0;
        vcopy(vLastPosition, vPos);
        ZBaseGeom *pParent = m_pBaseGeom->m_pParent;
        ZBaseGeomRoomList *pRoomList = pParent->GetRoomListPtr();
        if (!pRoomList) {
            return;
        }
        for (int i = 0; i < pRoomList->m_cNrRooms; i++) {
            pRoom = pRoomList->GetRoom(i);
            if (pRoom != m_pBackdropRoom) {
                break;
            }
        }
        if (!pRoom) {
            return;
        }
        if (pRoom != m_pCurrentRoom) {
            m_pCurrentRoom = pRoom;
            OnRoomChange(pRoom);
        }
    }
    ESecurityZone zone = m_eCustomZone;
    if (!zone) {
        zone = m_eRoomZone;
    }
    if (zone != oldzone || m_bRequestZoneValidate) {
        m_bRequestZoneValidate = false;
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl && m_pCurrentSuit) {
            m_bZoneClear = m_pCurrentSuit->IsZoneAllowed(zone);
            if (m_bZoneClear) {
                m_bZoneClear = pLevelControl->IsHitmanAllowed();
            }
        }
    }
    if (!zone) {
        m_bZoneClear = true;
    }
}

// 0x0031a4fc: ZHitman3::ControlActions (1148 bytes)
void ZHitman3::ControlActions() {
    ZGui *pGUI = GetHM3GameData()->GetGUI();
    if (!pGUI) {
        return;
    }
    if (pGUI->IsDisabled()) {
        return;
    }
    bool bCanDropThrow = (!IsDoingLinkActions() && !IsFiringWeapon()) || GetActiveMovementType() == HM3MC_HUMANSHIELD;
    if (m_fMapClosedTime != 0.0f) {
        bCanDropThrow = false;
    }
    if (!bCanDropThrow) {
        return;
    }
    if (ActionDropItem()) {
        ZItem *pRItem = GetRHandItem();
        ZItem *pLItem = GetLHandItem();
        bool bCoin = false;
        if (pLItem && !pRItem) {
            bCoin = ZHM3ItemTool::GetHM3Type(pLItem) == eHM3ItemCoin;
        }
        if (pRItem && IsDropThrowItemAllowed(pRItem)) {
            ControlDrop(pRItem);
            return;
        }
        if (pLItem && IsDropThrowItemAllowed(pLItem) && !bCoin) {
            ControlDrop(pLItem);
            return;
        }
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDropBody();
            return;
        }
        if (!GetHumanShieldTarget()) {
            return;
        }
        if (GetMovementHumanShield()->IsReloadActive()) {
            return;
        }
        ZHM3Actor *pTarget = GetHumanShieldTarget();
        GetMovementHumanShield()->TerminateControl(false);
        if (m_RailInfo.pRailGeom) {
            GetMovementHumanShield()->SetTerminateResumeFromZombieState(false);
            StartActionDropDeadBody(eThrowRail, pTarget->GetRef(), 0);
            return;
        }
        StartActionPushActor(pTarget, true, 0, true);
    } else if (ActionThrowItem()) {
        if (!(m_CurrentStatus & PLAYER_STATUS_DraggingBody)) {
            if (CheckActionQueueForId(HITMANACTION_ThrowItem)) {
                return;
            }
            ZItem *pItem;
            ZItem *pLHItem;
            bool bLHItemThrown;
            if (IsDualWeaponsEquipped()) {
                if (!IsDropThrowItemAllowed(m_pDualWeaponsPickupItem)) {
                    return;
                }
                if (IsCarryingSuitcase(false)) {
                    DualWeaponsThrowCarryingSuitcase();
                    return;
                }
                ZItem *pTmp = m_pDualWeaponsPickupItem;
                DualWeaponsUnEquip(true);
                AttachRHandItem(pTmp->GetRef());
                pTmp->SetState(IS_NORMAL, 0);
                StartActionThrowItem(pTmp);
                return;
            } else {
                bLHItemThrown = false;
                pItem = GetRHandItem();
                pLHItem = GetLHandItem();
                if (pItem && pLHItem && !IsDropThrowItemAllowed(pItem) && IsDropThrowItemAllowed(pLHItem)) {
                    if (!IsItemThrowable(pLHItem)) {
                        if (!CheckActionQueueForId(9)) {
                            AddAction(9, 0);
                        }
                        return;
                    }
                    if (HideRHItemFast()) {
                        bLHItemThrown = true;
                        pItem = 0;
                    }
                }
                if (!pItem) {
                    pItem = GetLHandItem();
                    bLHItemThrown = true;
                }
                if (!pItem || !IsDropThrowItemAllowed(pItem)) {
                    return;
                }
                if (!IsItemThrowable(pItem)) {
                    if (bLHItemThrown) {
                        if (!CheckActionQueueForId(9)) {
                            AddAction(9, 0);
                        }
                    } else {
                        if (!CheckActionQueueForId(10)) {
                            AddAction(10, 0);
                        }
                    }
                    return;
                }
            }
            StartActionThrowItem(pItem);
        } else {
            ControlDrop(0);
        }
    }
}

// 0x0031a978: ZHitman3::HideRHItemFast (304 bytes)
bool ZHitman3::HideRHItemFast() {
    if (m_bRightDualWeaponUnequipInProgress) {
        return true;
    }
    ZItem *pItem = GetRHandItem();
    if (!pItem) {
        return false;
    }
    if (pItem->GetItemTemplate()->GetItemSize() != ITEMSIZE_SMALL) {
        return false;
    }
    AttachRHandItem(0);
    pItem->SetState(IS_HIDE, 0);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionPutItem(pItem);
        if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
            GetHM3GameData()->GetOSD()->ShowCrosshair(false);
        }
    }
    EHM3ItemType eType = ZHM3ItemTool::GetHM3Type(pItem);
    ZHM3InventoryMenu *pMenu = GetHM3GameData()->GetGUI()->GetInventoryMenu();
    if (eType != pMenu->GetLastItemType()) {
        pMenu->SetLastItemType(eType);
    }
    return true;
}

// 0x0031aaa8: ZHitman3::HideLHItemFast (244 bytes)
bool ZHitman3::HideLHItemFast() {
    if (m_bLeftDualWeaponUnequipInProgress) {
        return true;
    }
    ZItem *pItem = GetLHandItem();
    if (!pItem) {
        return false;
    }
    if (pItem->GetItemTemplate()->GetItemSize() != ITEMSIZE_SMALL) {
        return false;
    }
    AttachLHandItem(0);
    pItem->SetState(IS_HIDE, 0);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionPutItem(pItem);
    }
    EHM3ItemType eType = ZHM3ItemTool::GetHM3Type(pItem);
    ZHM3InventoryMenu *pMenu = GetHM3GameData()->GetGUI()->GetInventoryMenu();
    if (eType != pMenu->GetLastItemType()) {
        pMenu->SetLastItemType(eType);
    }
    return true;
}

// 0x0031ab9c: ZHitman3::SlipLeftHandItem (256 bytes)
void ZHitman3::SlipLeftHandItem(bool bSilent) {
    if (m_bLeftDualWeaponUnequipInProgress) {
        return;
    }
    ZItem *pItem = GetLHandItem();
    if (!pItem) {
        return;
    }
    AttachLHandItem(0);
    PerformDrop(pItem, true, bSilent);
    if (GetHM3GameData()->GetOSD()) {
        if (!GetRHandItem()) {
            GetHM3GameData()->GetOSD()->ActionDropItem(pItem);
        }
    }
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
}

// 0x0031ac9c: ZHitman3::SlipRightHandItem (304 bytes)
void ZHitman3::SlipRightHandItem(bool bSilent) {
    if (m_bRightDualWeaponUnequipInProgress) {
        return;
    }
    ZItem *pItem = GetRHandItem();
    if (!pItem) {
        return;
    }
    if (IsDualWeaponsEquipped()) {
        pItem = m_pDualWeaponsPickupItem;
        DualWeaponsUnEquip(true);
        AttachRHandItem(pItem->GetRef());
        pItem->SetState(IS_NORMAL, 0);
    }
    AttachRHandItem(0);
    PerformDrop(pItem, true, bSilent);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionDropItem(pItem);
    }
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
}

// 0x0031adcc: ZHitman3::IsDropThrowItemAllowed (156 bytes)
bool ZHitman3::IsDropThrowItemAllowed(ZItem *pItem) const {
    switch (GetActiveMovementType()) {
    case HM3MC_HUMANSHIELD:
    case HM3MC_CLIMBWALL:
    case HM3MC_WALLHUG:
    case HM3MC_CLIMBONTO:
    case HM3MC_PASSOBSTACLE:
    case HM3MC_CLIMBWINDOW:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
    case HM3MC_DEAD:
    case HM3MC_KILLTARGETLINEUP:
    case HM3MC_CUTSEQUENCE:
    case HM3MC_DIALOG:
    case HM3MC_JUMPBALCONY:
        return false;
    }
    if (IsInScopeMode()) {
        return false;
    }
    if (GetHumanShieldTarget()) {
        return false;
    }
    if (pItem) {
        return IsItemDropThrowable(pItem);
    }
    return true;
}

// 0x0031ae68: ZHitman3::IsItemDropThrowable (72 bytes)
bool ZHitman3::IsItemDropThrowable(ZItem *pItem) const {
    EHM3ItemType ItemType = ZHM3Inventory::GetItemType(pItem);
    if (ItemType == eHM3CC_FiberWire_01 || ItemType == eHM3Binoculars || ItemType == eHM3RemoteControl || ItemType == eHM3NoType)
        return false;
    return true;
}

// 0x0031aeb0: ZHitman3::IsItemThrowable (212 bytes)
bool ZHitman3::IsItemThrowable(ZItem *pItem) const {
    if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
        return true;
    }
    if (IsItemSuitcase(pItem, false)) {
        return true;
    }
    EHM3ItemType eType = ZHM3ItemTool::GetHM3Type(pItem);
    if (eType == eHM3ItemCoin || eType == eHM3FoodSausage || eType == eHM3Sausages
        || eType == eHM3M03ToolBoxCarpenter || eType == eHM3M07ToolboxMechanic
        || eType == eHM3CC_Syringe_Anastetic_01 || eType == eHM3CC_Syringe_HeartAttack_01
        || eType == eHM3CC_Syringe_Laxative_01 || eType == eHM3CC_Syringe_Poison_01
        || eType == eHM3CC_Syringe_Antidote_01) {
        return true;
    }
    return false;
}

// 0x0031af84: ZHitman3::CreateActionDispatcher (68 bytes)
void ZHitman3::CreateActionDispatcher() {
    m_pActionDispatcher = new ZLnkActionQueue(this);
}

// 0x0031afc8: ZHitman3::CheckActionQueueForId (40 bytes)
bool ZHitman3::CheckActionQueueForId(uint32 iID) {
    return static_cast<ZLnkActionQueue *>(m_pActionDispatcher)->CheckActionQueueForId(iID);
}

// 0x0031aff0: ZHitman3::AddAction (20 bytes)
void ZHitman3::AddAction(int32 lAction, REF rItem) {
    ZLNKWHANDS::AddAction(lAction, rItem);
}

// 0x0031b004: ZHitman3::RunLnkAction (40 bytes)
bool ZHitman3::RunLnkAction(ZLnkAction *pAction) {
    return m_pActionDispatcher->Execute(pAction);
}

// 0x0031b02c: ZHitman3::CreateLnkAction (4704 bytes)
ZLnkAction *ZHitman3::CreateLnkAction(uint32 lActionId) {
    switch (lActionId) {
    case LNKACTION_PickupItem:
        return new ZHitmanActionPickupItem(LNKACTION_PickupItem, this, GetLHand(), GetAnimHeaderFromVariation(m_pPickupItemLeft));
    case LNKACTION_PickupItemAlt:
        return new ZHitmanActionPickupItem(LNKACTION_PickupItemAlt, this, GetRHand(), GetAnimHeaderFromVariation(m_pPickupItemRight));
    case LNKACTION_GetItem:
        return new ZHitmanActionGetItem(LNKACTION_GetItem, this, GetLHand(), m_pPullItemRight, m_pPullItemRight, true);
    case LNKACTION_GetItemAlt:
        if (IsItemSuitcase(GetLHandItem(), false) || GetLHandItem() || IsDragging())
            return new ZHitmanActionGetItem(LNKACTION_GetItemAlt, this, GetRHand(), m_pAnimPullItemRightSuitcase, m_pAnimPullItemRightSuitcase, false);
        return new ZHitmanActionGetItem(LNKACTION_GetItemAlt, this, GetRHand(), m_pPullItemRight, m_pPullItemRight, true);
    case LNKACTION_DropItem:
        return new ZHitmanActionDropItem(LNKACTION_DropItem, this, GetLHand(), GetAnimHeaderFromVariation(m_pDropItemLeft));
    case LNKACTION_DropItemAlt:
        return new ZHitmanActionDropItem(LNKACTION_DropItemAlt, this, GetRHand(), GetAnimHeaderFromVariation(m_pDropItemRight));
    case LNKACTION_PutItem:
        if (GetLHandItem() && IsDualWeapon(GetLHandItem()))
            SetDontAnimateAttachers(1);
        return new ZHitmanActionPutItem(LNKACTION_PutItem, this, GetLHand(), m_pPullItemRight, m_pPullItemRight, true);
    case LNKACTION_PutItemAlt:
        if (IsItemSuitcase(GetLHandItem(), false) || GetLHandItem() || IsDragging())
            return new ZHitmanActionPutItem(LNKACTION_PutItemAlt, this, GetRHand(), m_pAnimHolsterGunSuitcase, m_pAnimHolsterGunSuitcase, true);
        return new ZHitmanActionPutItem(LNKACTION_PutItemAlt, this, GetRHand(), GetAnimHeaderFromVariation(m_pPutItemRight), GetAnimHeaderFromVariation(m_pPutGunRight), true);
    case LNKACTION_ReloadWeapon: {
        bool bMirror = false;
        if (GetLHandItem())
            bMirror = IsDualWeapon(GetLHandItem()) != false;
        return new ZHitmanActionReloadItem(LNKACTION_ReloadWeapon, this, GetLHand(), GetLHandReloadAnim(), bMirror);
    }
    case LNKACTION_ReloadItem:
        return new ZHitmanActionReloadItem(LNKACTION_ReloadItem, this, GetRHand(), GetRHandReloadAnim(), false);
    case LNKACTION_ChamberItem:
        return new ZHitmanActionChamberItem(LNKACTION_ChamberItem, this, GetRHand());
    case LNKACTION_ChamberItemAlt:
        return new ZHitmanActionChamberItem(LNKACTION_ChamberItemAlt, this, GetLHand());
    case HITMANACTION_Strangulate:
        return 0;
    case HITMANACTION_Suitcase:
        return 0;
    case HITMANACTION_Reserved0E:
        return 0;
    case LNKACTION_SwapItems: {
        Animation::Header *pAnim = 0;
        if (GetLHandItem() && !GetRHandItem())
            pAnim = GetAnimHeaderFromVariation(m_pSwapItems);
        return new ZHitmanActionSwapItems(LNKACTION_SwapItems, this, GetRHand(), GetLHand(), pAnim);
    }
    case HITMANACTION_ChangeClothesFromBundle:
        return new ZHitmanActionChangeClothesFromBundle(this);
    case HITMANACTION_ChangeClothesFromBody:
        return new ZHitmanActionChangeClothesFromBody(this);
    case HITMANACTION_PushActor:
        return new ZHitmanActionPushActor(this);
    case HITMANACTION_ThrowItem:
        return new ZHitmanActionThrowItem(this);
    case HITMANACTION_PickLock:
        return new ZHitmanActionPickLock(this);
    case HITMANACTION_DropDeadBody:
        return new ZHitmanActionDropDeadBody(this);
    case HITMANACTION_HumanShield:
        return new ZHitmanActionHumanShield(this);
    case HITMANACTION_HideWeapon:
        return new ZHitmanActionHideWeapon(this);
    case HITMANACTION_UseKeyCard:
        return new ZHitmanActionUseKeyCard(HITMANACTION_UseKeyCard, this);
    case HITMANACTION_CloseCombatKnife:
        return new ZHitmanActionChargeHitKnife(HITMANACTION_CloseCombatKnife);
    case HITMANACTION_CloseCombatHedgeCutter:
        return new ZHitmanActionChargeHitHedgeCutter(HITMANACTION_CloseCombatHedgeCutter);
    case HITMANACTION_HumanShieldRelease:
        return new ZHitmanActionHumanShieldRelease(this);
    case HITMANACTION_CloseCombatPickAxe:
        return new ZHitmanActionChargeHitPickAxe(HITMANACTION_CloseCombatPickAxe);
    case HITMANACTION_CloseCombatFireExtinguisher:
        return new ZHitmanActionChargeHitFireExtinguisher(HITMANACTION_CloseCombatFireExtinguisher);
    case HITMANACTION_CloseCombatBaseballBat:
        return new ZHitmanActionChargeHitBaseballBat(HITMANACTION_CloseCombatBaseballBat);
    case HITMANACTION_CloseCombatPitchfork:
        return new ZHitmanActionChargeHitPitchfork(HITMANACTION_CloseCombatPitchfork);
    case HITMANACTION_PackUnpackSuitcase:
        return new ZHitmanActionPackUnpackSuitcase(HITMANACTION_PackUnpackSuitcase);
    case HITMANACTION_BalconyJump:
        return new ZHitmanActionBalconyJump(HITMANACTION_BalconyJump);
    case HITMANACTION_PlaceBomb:
        return new ZHitmanActionPlaceBomb(HITMANACTION_PlaceBomb);
    case HITMANACTION_SedateCIAAgent:
        return new ZHitmanSedateCIAAgent(HITMANACTION_SedateCIAAgent);
    case HITMANACTION_PutDownSuitcase:
        return new ZHitmanPutDownSuitcase(HITMANACTION_PutDownSuitcase);
    case HITMANACTION_ReviveCIAAgent:
        return new ZHitmanReviveCIAAgent(HITMANACTION_ReviveCIAAgent);
    case HITMANACTION_UseSwitch:
        return new ZHitmanActionUseSwitch(HITMANACTION_UseSwitch, this);
    case HITMANACTION_DropWeight:
        return new ZHitmanDropWeight(HITMANACTION_DropWeight);
    case HITMANACTION_PlaceItemToPos:
        return new ZHitmanActionPlaceItemToPos(HITMANACTION_PlaceItemToPos);
    case HITMANACTION_BreakUtilBox:
        return new ZHitmanBreakUtilBox(HITMANACTION_BreakUtilBox);
    case HITMANACTION_CloseCombatHammer:
        return new ZHitmanActionChargeHitHammer(HITMANACTION_CloseCombatHammer);
    case HITMANACTION_UnlockDoor:
        return new ZHitmanUnlockDoor(HITMANACTION_UnlockDoor);
    case HITMANACTION_CloseCombatStungun:
        return new ZHitmanActionChargeHitStungun(HITMANACTION_CloseCombatStungun);
    case HITMANACTION_PourFluidOverDevice:
        return new ZHitmanActionPourFluidOverDevice(HITMANACTION_PourFluidOverDevice);
    case HITMANACTION_CloseCombatScrewdriver:
        return new ZHitmanActionChargeHitScrewdriver(HITMANACTION_CloseCombatScrewdriver);
    case HITMANACTION_CloseCombatStunTarget:
        return new ZHitmanActionCloseCombatStunTarget(this);
    case HITMANACTION_CloseCombatDisarmTarget:
        return new ZHitmanActionCloseCombatDisarmTarget(this);
    case HITMANACTION_StartStrangleInElev:
        return new ZHitmanStartStrangleInElev(HITMANACTION_StartStrangleInElev);
    case HITMANACTION_StartDragBody:
        return new ZHitmanActionStartDragBody(this);
    case HITMANACTION_UsePhone:
        return new ZHitmanUsePhone(this);
    case HITMANACTION_OpenGas:
        return new ZHitmanOpenGas(HITMANACTION_OpenGas);
    case HITMANACTION_UseComputer:
        return new ZHitmanUseComputer(HITMANACTION_UseComputer);
    case HITMANACTION_DestroyDualWeapons:
        return new ZHitmanActionDestroyDualWeapons(this);
    case HITMANACTION_PickupSuitcase:
        return new ZHitmanPickupSuitcase(HITMANACTION_PickupSuitcase);
    case HITMANACTION_Phoning:
        return new ZHitmanPhoning(HITMANACTION_Phoning);
    case HITMANACTION_PickupBox:
        return new ZHitmanPickupBox(HITMANACTION_PickupBox);
    case HITMANACTION_PutDownBox:
        return new ZHitmanPutDownBox(HITMANACTION_PutDownBox);
    case HITMANACTION_BoxFromElevator:
        return new ZHitmanBoxFromElevator(HITMANACTION_BoxFromElevator);
    case HITMANACTION_BoxToElevator:
        return new ZHitmanBoxToElevator(HITMANACTION_BoxToElevator);
    case HITMANACTION_DieIngame:
        return new ZHitmanActionDieIngame(HITMANACTION_DieIngame, this, m_pAnimDieSequence);
    case HITMANACTION_StealTape:
        return new ZHitmanActionStealTape(HITMANACTION_StealTape);
    case HITMANACTION_CloseCombatShovel:
        return new ZHitmanActionChargeHitShovel(HITMANACTION_CloseCombatShovel);
    case HITMANACTION_PickupBurgers:
        return new ZHitmanPickupBurgers(HITMANACTION_PickupBurgers);
    case HITMANACTION_PutDownBurgers:
        return new ZHitmanPutDownBurgers(HITMANACTION_PutDownBurgers);
    case HITMANACTION_KnockOnDoor:
        return new ZHitmanActionKnockOnDoor(HITMANACTION_KnockOnDoor);
    case HITMANACTION_PackUnpackRifle:
        return new ZHitmanActionPackUnpackRifle(HITMANACTION_PackUnpackRifle);
    case HITMANACTION_CloseCombatCaneSword:
        return new ZHitmanActionChargeHitCaneSword(HITMANACTION_CloseCombatCaneSword);
    case HITMANACTION_PoisonBottle:
        return new ZHitmanActionPoisonBottle(HITMANACTION_PoisonBottle);
    default:
        return ZLNKWHANDS::CreateLnkAction(lActionId);
    }
}

// 0x0031c28c: ZHitman3::EmptyRHand (492 bytes)
bool ZHitman3::EmptyRHand(bool bUseSwap) {
    if (m_bRightDualWeaponUnequipInProgress)
        return true;
    if (CheckActionQueueForId(LNKACTION_DropItemAlt))
        return false;
    if (CheckActionQueueForId(HITMANACTION_ThrowItem))
        return false;
    if (IsDualWeaponsEquipped())
        return DualWeaponsUnEquip(false);
    m_bRequestZoneValidate = true;
    ZItem *pItemRight = GetRHandItem();
    if (pItemRight) {
        if (pItemRight->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
            if (IsDragging())
                ControlDrop(0);
        }
        if (pItemRight->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
            if (!CheckActionQueueForId(LNKACTION_PutItemAlt))
                AddAction(LNKACTION_PutItemAlt, 0);
            else
                return false;
        } else if (bUseSwap && !GetLHandItem() && IsGeomType<ZItemWeapon>(pItemRight)) {
            if (!CheckActionQueueForId(LNKACTION_SwapItems))
                AddAction(LNKACTION_SwapItems, 0);
            else
                return false;
        } else {
            if (!CheckActionQueueForId(LNKACTION_DropItemAlt))
                AddAction(LNKACTION_DropItemAlt, 0);
            else
                return false;
        }
    }
    return true;
}

// 0x0031c478: ZHitman3::EmptyLHand (600 bytes)
bool ZHitman3::EmptyLHand(bool bUseSwap, bool bFastEmpty) {
    if (m_bLeftDualWeaponUnequipInProgress)
        return true;
    if (CheckActionQueueForId(LNKACTION_DropItem))
        return false;
    if (IsDualWeaponsEquipped() && IsDualWeapon(GetLHandWeapon()))
        return DualWeaponsUnEquip(false);
    m_bRequestZoneValidate = true;
    ZItem *pItemLeft = GetLHandItem();
    if (pItemLeft) {
        if (bUseSwap && !IsGeomType<ZItemWeapon>(pItemLeft)) {
            uint32 iFrameControl;
            float fDualFrameBlendPrc;
            Animation::Header *pAnimHeader[2] = { 0, 0 };
            GetItemAssignedUBAnim(pItemLeft, pAnimHeader, &iFrameControl, &fDualFrameBlendPrc);
            if (pAnimHeader[0])
                bUseSwap = false;
        }
        if (IsDraggingBody())
            ControlDrop(0);
        if (IsItemSuitcase(pItemLeft, false)) {
            if (IsItemSuitcase(pItemLeft, false) && !CheckActionQueueForId(HITMANACTION_PutDownSuitcase) && !bFastEmpty) {
                StartActionPutDownSuitcase();
            } else {
                if (!CheckActionQueueForId(LNKACTION_DropItem))
                    AddAction(LNKACTION_DropItem, 0);
                else
                    return false;
            }
        } else if (pItemLeft->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
            if (!CheckActionQueueForId(LNKACTION_PutItem))
                AddAction(LNKACTION_PutItem, 0);
            else
                return false;
        } else if (bUseSwap && !GetRHandItem()) {
            if (!CheckActionQueueForId(LNKACTION_SwapItems))
                AddAction(LNKACTION_SwapItems, 0);
            else
                return false;
        } else {
            if (!CheckActionQueueForId(LNKACTION_DropItem))
                AddAction(LNKACTION_DropItem, 0);
            else
                return false;
        }
    }
    return true;
}

// 0x0031c6d0: ZHitman3::EmptyHands (52 bytes)
void ZHitman3::EmptyHands() {
    EmptyRHand(false);
    EmptyLHand(false, false);
}

// 0x0031c704: ZHitman3::ControlPickup (4064 bytes)
HANDSPICKUP ZHitman3::ControlPickup(ZItem *pPickupItem) {
    if (IsDoingItemActions())
        return BP_NONE;
    if (CheckActionQueueForId(LNKACTION_PickupItemAlt))
        return BP_NONE;
    if (CheckActionQueueForId(LNKACTION_PickupItem))
        return BP_NONE;
    ZItemTemplate *pPickupTemplate = pPickupItem->GetItemTemplate();
    ZItem *pItemRight = GetRHandItem();
    ZItem *pItemLeft = GetLHandItem();
    ZItemTemplate *pItemTemplate = 0;
    ZItemTemplate *pItemLeftTemplate = 0;
    if (pItemRight)
        pItemTemplate = pItemRight->GetItemTemplate();
    if (pItemLeft)
        pItemLeftTemplate = pItemLeft->GetItemTemplate();
    bool bLHItemHasUBAnim = false;
    bool bPickUpItemHasUBAnim = false;
    Animation::Header *pAnimHeader[2] = { 0, 0 };
    uint32 iFrameControl = 0;
    float fDualFrameBlendPrc = 0.0f;
    if (pItemRight)
        GetItemAssignedUBAnim(pItemRight, pAnimHeader, &iFrameControl, &fDualFrameBlendPrc);
    pAnimHeader[0] = pAnimHeader[1] = 0;
    if (pItemLeft) {
        GetItemAssignedUBAnim(pItemLeft, pAnimHeader, &iFrameControl, &fDualFrameBlendPrc);
        if (pAnimHeader[0] || pAnimHeader[1])
            bLHItemHasUBAnim = true;
    }
    pAnimHeader[0] = pAnimHeader[1] = 0;
    GetItemAssignedUBAnim(pPickupItem, pAnimHeader, &iFrameControl, &fDualFrameBlendPrc);
    if (pAnimHeader[0] || pAnimHeader[1])
        bPickUpItemHasUBAnim = true;
    if (IsGeomType<ZHM3ItemTemplateAmmo>(pPickupTemplate)) {
        ZItem *pAmmoInInventory = GetItemInInventory(static_cast<ZHM3ItemTemplateAmmo *>(pPickupTemplate)->GetHM3ItemType());
        if (pAmmoInInventory) {
            static_cast<ZHM3ItemAmmo *>(pAmmoInInventory)->AddNrProjectiles(static_cast<ZHM3ItemAmmo *>(pPickupItem)->GetNrProjectiles());
            pPickupItem->MakeInactive();
            return BP_NONE;
        }
        pPickupItem->SetItemOwner(GetRef(), Parent(), true, true);
        pPickupItem->SetState(IS_HIDE, 0);
        return BP_NONE;
    }
    if (IsGeomType<ZHM3ItemTemplateWeapon>(pPickupTemplate)) {
        ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pPickupTemplate);
        if (GetHM3GameData()->GetLevelControl())
            GetHM3GameData()->GetLevelControl()->OnHitmanPickupWeapon(pPickupItem);
        if (IsDualWeaponPickup(pPickupItem))
            return DualWeaponsPickup(pPickupItem);
        if (!IsGeomType<ZHM3ItemTemplateBomb>(pPickupTemplate)) {
            ZItem *pItemInInventory = GetItemInInventory(pWeaponTemplate->GetHM3ItemType());
            if (pItemInInventory) {
                if (pWeaponTemplate->CanHaveMagazines()) {
                    TransferAmmoFromPickupableWeapon(pPickupItem, pItemInInventory);
                    ZGEOM *pItemOwner = pPickupItem->GetItemOwner();
                    if (pItemOwner) {
                        if (IsGeomType<ZActor>(pItemOwner)) {
                            ZActor::ACTORSTATE eState = static_cast<ZActor *>(pItemOwner)->GetActorState();
                            if (eState == ZActor::ACTORSTATE_DEAD || eState == ZActor::ACTORSTATE_UNCONSCIOUS || eState == ZActor::ACTORSTATE_SLEEPING)
                                pPickupItem->SetItemOwner(0, 0, true, true);
                        }
                    }
                    ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(pPickupItem);
                    pPickupItem->EnablePickup(false);
                    pPickupItem->MakeInactive();
                    pPickupItem->Hide(true);
                    return BP_NONE;
                }
                return BP_NONE;
            }
        }
        if (pPickupTemplate->GetItemHands() == IH_TWOHANDED) {
            if (IsCarryingSuitcase(false) || IsCarryingToolBox()) {
                if (!EmptyRHand(false))
                    return BP_NONE;
                return BP_RIGHT;
            }
            if (!EmptyRHand(false) || !EmptyLHand(false, false))
                return BP_NONE;
        } else {
            if (!EmptyRHand(true))
                return BP_NONE;
        }
        return BP_RIGHT;
    }
    if (IsGeomType<ZItemTemplate>(pPickupTemplate)) {
        if (GetHM3GameData()->GetLevelControl())
            GetHM3GameData()->GetLevelControl()->OnHitmanPickupItem(pPickupItem);
        if (pPickupTemplate->GetItemHands() == IH_TWOHANDED) {
            if (!EmptyRHand(false) || !EmptyLHand(false, false))
                return BP_NONE;
            if (IsGeomType<ZHM3ItemContainer>(pPickupItem)) {
                ZHM3ItemContainer *pBox = static_cast<ZHM3ItemContainer *>(pPickupItem);
                if (pBox->GetHM3ItemType() == eHM3M11KitchenCrate || pBox->GetHM3ItemType() == eHM3ContainerCrateCatering || pBox->GetHM3ItemType() == eHM3ContainerCrateBakingSoda) {
                    REF rElevator = GetHM3GameData()->IsItemInElevator(pPickupItem);
                    if (rElevator) {
                        ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rElevator));
                        if (pElevator && stristr(pElevator->Parent()->Name(), "M11_Bas_FoodElevator_101")) {
                            StartActionBoxFromElevator(pPickupItem, pElevator);
                            return BP_NONE;
                        }
                    }
                    StartActionPickUpBox(pPickupItem);
                    return BP_NONE;
                }
            }
            if ((IsGeomType<ZHM3ItemContainer>(pPickupItem) && static_cast<ZHM3ItemContainer *>(pPickupItem)->GetHM3ItemType() == eHM3ItemTrayBurger) || static_cast<ZHM3ItemContainer *>(pPickupItem)->GetHM3ItemType() == eHM3ContainerCake) {
                V3 vItem;
                V3 vHitman;
                vreset(vItem);
                vreset(vHitman);
                pPickupItem->GetRootPoint(vItem);
                GetRootPoint(vHitman);
                float dY = vItem[1] - vHitman[1];
                if (dY > 70.0f && dY < 80.0f) {
                    StartActionPickUpBurgers(pPickupItem);
                    return BP_NONE;
                }
                return BP_LEFT;
            }
            return BP_RIGHT;
        }
        if (IsItemSuitcase(pPickupItem, true) && ((pItemRight && IsGeomType<ZHM3ItemWeapon>(pItemRight)) || (pItemLeft && IsGeomType<ZHM3ItemWeapon>(pItemLeft)))) {
            ZHM3ItemContainer *pItemContainer = geom_cast<ZHM3ItemContainer>(pPickupItem);
            bool bCanPackLeftHand = false;
            bool bCanPackRightHand = false;
            if (pItemRight && IsGeomType<ZHM3ItemWeapon>(pItemRight)) {
                if (!pItemContainer->IsContainerFull())
                    bCanPackRightHand |= pItemContainer->CanContainItem(pItemRight);
            }
            if (pItemLeft && IsGeomType<ZHM3ItemWeapon>(pItemLeft)) {
                if (!pItemContainer->IsContainerFull())
                    bCanPackLeftHand |= pItemContainer->CanContainItem(pItemLeft);
            }
            if (bCanPackRightHand) {
                m_bPackSuitcase = true;
                if (CanUnpackSniper(IsGeomType<ZHM3ItemWeaponCustom>(pItemRight), false)) {
                    StartActionPackUnpackSuitcase(pItemContainer, static_cast<ZHM3ItemWeapon *>(pItemRight), true);
                    return BP_NONE;
                }
                if (GetLHandItem())
                    EmptyLHand(false, false);
                AddPlaceAction(HITMANACTION_PlaceItem, pItemRight, pItemContainer);
                AddAction(LNKACTION_PickupItem, pItemContainer->GetRef());
                return BP_NONE;
            }
            if (bCanPackLeftHand) {
                m_bPackSuitcase = true;
                if (CanUnpackSniper(IsGeomType<ZHM3ItemWeaponCustom>(pItemLeft), false)) {
                    if (pItemRight) {
                        if (pItemRight->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL)
                            HideRHItemFast();
                        else
                            SlipRHandItem();
                    }
                    AddAction(LNKACTION_SwapItems, 0);
                    StartActionPackUnpackSuitcase(pItemContainer, static_cast<ZHM3ItemWeapon *>(pItemLeft), true);
                    return BP_NONE;
                }
                AddPlaceAction(HITMANACTION_PlaceItemAlt, pItemLeft, pItemContainer);
                AddAction(LNKACTION_PickupItem, pItemContainer->GetRef());
                return BP_NONE;
            }
            if (IsDualWeaponsEquipped() && IsDualWeaponInBothHands()) {
                DualWeaponsUnEquipLeft(GetLHandWeapon(), false);
                return BP_LEFT;
            }
            return EmptyLHand(false, false) ? BP_LEFT : BP_NONE;
        }
        if (IsItemSuitcase(pPickupItem, false) || IsItemToolBox(pPickupItem)) {
            if (IsDualWeaponsEquipped() && IsDualWeaponInBothHands())
                DualWeaponsUnEquipLeft(GetLHandWeapon(), false);
            M33 m0;
            V3 v0;
            V3 forwardRightVector;
            V3 forwardLeftVector;
            V3 vSuitcase;
            V3 sPos;
            V3 vOrigo;
            GetRootTM(m0, v0);
            zmath::vset(forwardRightVector, -1.0f, 0.0f, -1.0f);
            vmmul(forwardRightVector, m0);
            zmath::vset(forwardLeftVector, 1.0f, 0.0f, -1.0f);
            vmmul(forwardLeftVector, m0);
            pPickupItem->GetPos(sPos);
            vreset(vOrigo);
            vsub(vSuitcase, v0, sPos);
            vnorm(vSuitcase);
            float fRightDot = ZDot(forwardRightVector, vSuitcase);
            float fLeftDot = ZDot(forwardLeftVector, vSuitcase);
            if ((fRightDot < 0.0f && fLeftDot > 0.0f) || (fRightDot > 0.0f && fLeftDot < 0.0f)) {
                if (pItemRight) {
                    if (pItemRight->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !IsGeomType<ZItemWeapon>(pItemRight)) {
                        if (!EmptyRHand(false))
                            return BP_NONE;
                    }
                }
                if (pItemLeft) {
                    if (!EmptyLHand(true, false))
                        return BP_NONE;
                }
                StartActionPickupSuitcase(pPickupItem);
                return BP_NONE;
            }
            if (pItemRight) {
                if (pItemRight->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !IsGeomType<ZItemWeapon>(pItemRight)) {
                    if (!EmptyRHand(false))
                        return BP_NONE;
                }
            }
            return EmptyLHand(true, false) ? BP_LEFT : BP_NONE;
        }
        if (pPickupTemplate->GetItemSize() == ITEMSIZE_SMALL && IsCarryingSuitcase(false)) {
            if (!pItemRight)
                return BP_RIGHT_HIDE;
            pPickupItem->SetItemOwner(GetRef(), Parent(), true, true);
            pPickupItem->SetState(IS_HIDE, 0);
            OnPickupItem(pPickupItem);
            return BP_NONE;
        }
        if (pPickupTemplate->GetItemSize() == ITEMSIZE_SMALL && pItemLeft && !pItemRight)
            return BP_RIGHT_HIDE;
        if (pPickupTemplate->GetItemSize() == ITEMSIZE_SMALL && pItemLeft && pItemRight) {
            if (pItemRight->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL)
                return BP_RIGHT_HIDE;
            if (pItemLeft->GetItemTemplate()->GetItemSize() != ITEMSIZE_SMALL) {
                pPickupItem->SetItemOwner(GetRef(), Parent(), true, true);
                pPickupItem->SetState(IS_HIDE, 0);
                OnPickupItem(pPickupItem);
                return BP_NONE;
            }
            AddAction(LNKACTION_PutItem, pItemLeft->GetRef());
            return BP_LEFT_HIDE;
        }
        if (pPickupTemplate->GetItemSize() == ITEMSIZE_LARGE) {
            if (pItemTemplate && pItemTemplate->GetItemHands() == IH_TWOHANDED) {
                if (!EmptyRHand(false))
                    return BP_NONE;
                if (!GetLHandItem())
                    return BP_LEFT;
                if (!EmptyLHand(false, false))
                    return BP_NONE;
            } else {
                if (IsDualWeaponsEquipped()) {
                    if (!EmptyRHand(false))
                        return BP_NONE;
                }
                if (pItemLeft && pItemLeftTemplate->GetItemSize() == ITEMSIZE_LARGE) {
                    if (bLHItemHasUBAnim && bPickUpItemHasUBAnim) {
                        if (!EmptyLHand(false, false))
                            return BP_NONE;
                    } else {
                        if (!EmptyLHand(true, false))
                            return BP_NONE;
                    }
                } else {
                    if (!EmptyLHand(true, false))
                        return BP_NONE;
                }
            }
            return BP_LEFT;
        }
        return BP_LEFT_HIDE;
    }
    if (!IsGeomType<ZItemWeapon>(pPickupItem))
        return BP_LEFT_HIDE;
    if (!EmptyRHand(true))
        return BP_NONE;
    return BP_RIGHT;
}

// 0x0031d6e4: ZHitman3::TransferAmmoFromPickupableWeapon (176 bytes)
void ZHitman3::TransferAmmoFromPickupableWeapon(ZItem *pPickupItem, ZItem *pInventoryItem) {
    ZHM3ItemAmmo *pAmmo = GetInventoryAmmoFor(static_cast<ZHM3ItemWeapon *>(pInventoryItem));
    if (!pAmmo)
        pAmmo = CreateAmmoForWeapon(static_cast<ZHM3ItemWeapon *>(pInventoryItem));
    int32 lNrProjectiles = pAmmo->GetNrProjectiles();
    lNrProjectiles += static_cast<ZItemWeapon *>(pPickupItem)->GetProjectilesInMagazine();
    pAmmo->SetNrProjectiles(lNrProjectiles);
    UpdateWeaponInfo(pInventoryItem);
}

// 0x0031d794: ZHitman3::OnPickupItem (520 bytes)
void ZHitman3::OnPickupItem(ZItem *pItem) {
    if (pItem) {
        if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
            if (static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType() == eHM3RemoteBomb) {
                ZHM3ItemBomb *pBomb = static_cast<ZHM3ItemBomb *>(pItem);
                for (ZStackArrayPlantedBombs::iterator it = m_PlantedBombs.begin(); it != m_PlantedBombs.end(); it++) {
                    if (*it == pBomb) {
                        m_PlantedBombs.erase(it);
                        break;
                    }
                }
                ZGEOM *pPlaceBombActionGeom = pBomb->GetPlaceBombActionGeom();
                if (pPlaceBombActionGeom) {
                    pPlaceBombActionGeom->SendCommand(g_pEngineData->RegisterZMsg("ShowPlaceBombAction", 0, 0, 0), 0, 0);
                    pBomb->SetPlaceBombActionGeom(0);
                }
                pBomb->SendCommand(g_pEngineData->RegisterZMsg("RemoveTriggerLine", 0, 0, 0), 0, 0);
            }
        } else if (IsItemSuitcase(pItem, false)) {
            SendObjectVisibleUpdate();
        }
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->HitmanPickupItem(pItem);
    }
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPickup();
    }
    m_bRequestZoneValidate = true;
}

// 0x0031d99c: ZHitman3::ControlDrop (788 bytes)
void ZHitman3::ControlDrop(ZItem *pUseItem) {
    if (IsDoingItemActions()) {
        return;
    }
    if (!IsDropThrowItemAllowed(pUseItem)) {
        return;
    }
    OnReleaseItemFromHands(pUseItem);
    if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        ControlDropBody();
        return;
    }
    if (!pUseItem) {
        return;
    }
    if (IsDualWeaponsEquipped()) {
        if (IsCarryingSuitcase(false)) {
            DualWeaponsDropCarryingSuitcase();
            return;
        }
        ZItem *pTmp = m_pDualWeaponsPickupItem;
        DualWeaponsUnEquip(true);
        pUseItem = pTmp;
        AttachRHandItem(pTmp->GetRef());
        pTmp->SetState(IS_NORMAL, 0);
    }
    pUseItem->GetRef();
    ZItem *pLHandItem = GetLHandItem();
    ZItem *pRHandItem = GetRHandItem();
    if (pLHandItem == pUseItem) {
        if (IsItemSuitcase(pUseItem, false) && !IsRunning() && !(m_CurrentStatusExtended & STATUSEXT_Falling)) {
            StartActionPutDownSuitcase();
            return;
        }
        if (CheckActionQueueForId(LNKACTION_DropItem) || CheckActionQueueForId(LNKACTION_PutItem)) {
            return;
        }
        AddAction(LNKACTION_DropItem, 0);
        if (m_pLastPlaceBombGeom && IsGeomType<ZHM3ItemWeapon>(pUseItem) && static_cast<ZHM3ItemWeapon *>(pUseItem)->GetHM3ItemType() == eHM3RemoteBomb) {
            static_cast<ZHM3ItemBomb *>(pUseItem)->SetPlaceBombActionGeom(m_pLastPlaceBombGeom);
        }
    } else if (pRHandItem == pUseItem) {
        if (pUseItem && IsGeomType<ZHM3ItemContainer>(pUseItem) && !(m_CurrentStatusExtended & STATUSEXT_Falling)) {
            ZHM3ItemContainer *pContainer = static_cast<ZHM3ItemContainer *>(pUseItem);
            if (pContainer->GetHM3ItemType() == eHM3M11KitchenCrate || pContainer->GetHM3ItemType() == eHM3ContainerCrateCatering || pContainer->GetHM3ItemType() == eHM3ContainerCrateBakingSoda) {
                StartActionPutDownBox();
                return;
            }
        }
        if (CheckActionQueueForId(LNKACTION_DropItemAlt) || CheckActionQueueForId(LNKACTION_PutItemAlt)) {
            return;
        }
        AddAction(LNKACTION_DropItemAlt, 0);
        if (m_pLastPlaceBombGeom && IsGeomType<ZHM3ItemWeapon>(pUseItem) && static_cast<ZHM3ItemWeapon *>(pUseItem)->GetHM3ItemType() == eHM3RemoteBomb) {
            static_cast<ZHM3ItemBomb *>(pUseItem)->SetPlaceBombActionGeom(m_pLastPlaceBombGeom);
        }
    }
}

// 0x0031dcb0: ZHitman3::ControlDropBody (36 bytes)
void ZHitman3::ControlDropBody() {
    DragBody(0);
}

// 0x0031dcd4: ZHitman3::OnReleaseItemFromHands (152 bytes)
void ZHitman3::OnReleaseItemFromHands(ZItem *pItem) {
    if (pItem) {
        if (IsGeomType<ZHM3ItemBomb>(pItem))
            ArmBomb(static_cast<ZHM3ItemBomb *>(pItem));
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl)
            pLevelControl->HitmanDropItem(pItem);
        m_bRequestZoneValidate = true;
    }
}

// 0x0031dd6c: ZHitman3::OnEnterCustomSecurityZone (32 bytes)
void ZHitman3::OnEnterCustomSecurityZone(ESecurityZone zone, ZGEOM *zone_geom) {
    if (m_eCustomZone < zone) {
        m_eCustomZone = zone;
        m_bRequestZoneValidate = true;
    }
}

// 0x0031dd8c: ZHitman3::OnLeaveCustomSecurityZone (16 bytes)
void ZHitman3::OnLeaveCustomSecurityZone(ESecurityZone zone, ZGEOM *zone_geom) {
    m_eCustomZone = eZoneUNDEFINED;
    m_bRequestZoneValidate = true;
}

// 0x0031dd9c: ZHitman3::GetClothTracker (104 bytes)
ZClothTracker *ZHitman3::GetClothTracker() {
    ZClothTracker *pCt = GetHM3GameData()->GetClothTracker();
    if (!pCt) {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            ZGEOM *pGeom = pLevelControl->m_pBaseGeom;
            if (pGeom) {
                pCt = static_cast<ZClothTracker *>(pGeom->AddEvent("ZGEOM_ClothTracker"));
                if (pCt) {
                    GetHM3GameData()->SetClothTracker(pCt);
                }
            }
        }
    }
    return pCt;
}

// 0x0031de04: ZHitman3::OnStartInspection (64 bytes)
void ZHitman3::OnStartInspection(REF rActor) {
    ZClothTracker *pClothTracker = GetClothTracker();
    if (pClothTracker) {
        pClothTracker->Start_InvestigateHitman(rActor);
    }
}

// 0x0031de44: ZHitman3::OnEndInspection (64 bytes)
void ZHitman3::OnEndInspection(REF rActor) {
    ZClothTracker *pClothTracker = GetClothTracker();
    if (pClothTracker) {
        pClothTracker->End_InvestigateHitman(rActor);
    }
}

// 0x0031de84: ZHitman3::OnActorBlowingHitmansCover (64 bytes)
void ZHitman3::OnActorBlowingHitmansCover(REF rActor) {
    ZClothTracker *pClothTracker = GetClothTracker();
    if (pClothTracker) {
        pClothTracker->ActorBlowingHitmansCover(rActor);
    }
}

// 0x0031dec4: ZHitman3::MayUseItem (40 bytes)
// The original unit called newlib strcmp. The recovered SDK headers do not
// carry a prototype for it yet, so state the original C interface here.

// Every item name except the guidance system is accepted.
bool ZHitman3::MayUseItem(const char *szName) {
    return strcmp(szName, "GuidanceSystem") != 0;
}

// 0x0031deec: ZHitman3::UseItem (60 bytes)
void ZHitman3::UseItem(ZItem *pItem) {
    ControlUseOneAlone(pItem->GetRef());
}

// 0x0031df28: ZHitman3::IsDualWeaponPickup (48 bytes)
bool ZHitman3::IsDualWeaponPickup(ZGEOM *pWeapon) {
    if (!pWeapon) {
        return false;
    }
    return GetItemType(pWeapon) == eHM3CustomHardballerPickup;
}

// 0x0031df58: ZHitman3::IsDualWeapon (36 bytes)
bool ZHitman3::IsDualWeapon(ZGEOM *pWeapon) {
    return GetItemType(pWeapon) == eHM3CustomHardballer;
}

// 0x0031df7c: ZHitman3::ControlUseOneAlone (2436 bytes)
void ZHitman3::ControlUseOneAlone(REF rUseItem) {
    if (m_bControlUseOneAloneDisabled) {
        return;
    }
    if (IsDoingItemActions()) {
        return;
    }
    ZItem *pUseItem = ref_cast<ZItem>(rUseItem);
    ZItem *pRHandItem = GetRHandItem();
    ZItem *pLHandItem = GetLHandItem();
    if (CheckActionQueueForId(HITMANACTION_ThrowItem)) {
        pRHandItem = 0;
    }
    if (pUseItem && IsGeomType<ZHM3Item>(pUseItem)) {
        ZHM3Item *pHM3UseItem = geom_cast<ZHM3Item>(pUseItem);
        ZHM3ItemTemplate *pItemTemplate = pHM3UseItem->GetHM3ItemTemplate();
        if (pItemTemplate) {
            if (pItemTemplate->GetHM3ItemType() == eHM3Binoculars) {
                if (GetActiveMovementType() != MC_BASEMOVE) {
                    return;
                }
                if (IsDragging()) {
                    DragBody(0);
                }
                CameraControl()->PushCameraMode(ZHM3Camera::eBinocularCamera);
                return;
            } else if (pItemTemplate->GetHM3ItemType() == eHM3PainKillers) {
                GiveHealth(m_fHitpointsMax * 0.5f, false);
                SendCommand(ZHM3Inventory::s_msgRemoveItemFromInventory, reinterpret_cast<void *>(pHM3UseItem->GetRef()), 0);
                return;
            } else if (pItemTemplate->GetHM3ItemType() == eHM3Adrenaline) {
                GiveHealth(m_fHitpointsMax * 0.25f, true);
                SendCommand(ZHM3Inventory::s_msgRemoveItemFromInventory, reinterpret_cast<void *>(pHM3UseItem->GetRef()), 0);
                return;
            }
        }
    }
    ZItemTemplate *pUseItemGroup = 0;
    if (pUseItem) {
        pUseItemGroup = pUseItem->GetItemTemplate();
        if (!CanPullOutFromInventory(pUseItem)) {
            return;
        }
    }
    if (m_AimTarget.IsEnabled()) {
        RemoveAimTarget(0.0f, 0);
    }
    bool bDualUnequip = DualWeaponsUnEquip(false);
    if (pUseItem) {
        if (!MayUseItem(pUseItemGroup->Name())) {
            return;
        }
    }
    if (pUseItem) {
        if (pLHandItem) {
            if (IsItemSuitcase(pLHandItem, false)) {
                if (pUseItem != pLHandItem) {
                    if (IsDualWeaponPickup(pUseItem)) {
                        DualWeaponsEquip(pUseItem->GetRef(), false, false);
                        return;
                    }
                    if (pUseItemGroup->GetItemHands() == IH_TWOHANDED) {
                        if (!EmptyLHand(false, false)) {
                            return;
                        }
                        if (CheckActionQueueForId(LNKACTION_GetItemAlt)) {
                            return;
                        }
                        if (!EmptyRHand(false)) {
                            return;
                        }
                    } else {
                        if (!EmptyRHand(false)) {
                            return;
                        }
                        if (CheckActionQueueForId(LNKACTION_GetItemAlt)) {
                            return;
                        }
                    }
                    AddAction(LNKACTION_GetItemAlt, rUseItem);
                    return;
                }
                if (!IsItemSuitcase(pLHandItem, true)) {
                    return;
                }
                const REFTAB *pContainerReftab = static_cast<ZItemContainer *>(pLHandItem)->GetContainedItems();
                ZItem *pContainedItem = static_cast<ZItem *>(ZGEOM::RefToPtr(pContainerReftab->GetRefNr(0)));
                if (!pContainedItem) {
                    return;
                }
                bool bCustom = ZHM3ItemTool::GetHM3Type(pContainedItem) == eHM3CustomSniper;
                m_bPackSuitcase = false;
                if (CanUnpackSniper(bCustom, false)) {
                    m_pSuitcasePackUnpackItemSniper = static_cast<ZHM3ItemWeapon *>(pContainedItem);
                    m_pSuitcasePackUnpackItemSuitcase = static_cast<ZHM3ItemContainer *>(pLHandItem);
                    return;
                }
                if (GetRHandItem() && !bDualUnequip) {
                    if (GetRHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                        HideRHItemFast();
                    } else {
                        SlipRightHandItem(false);
                    }
                }
                EmptyLHand(true, false);
                AddRetrieveAction(HITMANACTION_RetrieveItem, pContainedItem, static_cast<ZItemContainer *>(pLHandItem));
                return;
            }
        }
    }
    if (pUseItem) {
        if (IsDragging() && pUseItemGroup->GetItemHands() == IH_TWOHANDED) {
            ControlDrop(0);
        }
    }
    if (pUseItem) {
        if (pUseItem == pRHandItem) {
            return;
        }
        if (pUseItem == pLHandItem) {
            if (!IsGeomType<ZItemWeapon>(pLHandItem)) {
                return;
            }
        }
    }
    if (!pUseItem) {
        if (!pRHandItem && pLHandItem) {
            if (!IsItemSuitcase(pLHandItem, false)) {
                if (CheckActionQueueForId(LNKACTION_SwapItems)) {
                    return;
                }
                AddAction(LNKACTION_SwapItems, 0);
                return;
            }
        }
    }
    if (pUseItem && pUseItem == pLHandItem) {
        if (!EmptyRHand(true)) {
            return;
        }
        if (CheckActionQueueForId(LNKACTION_SwapItems)) {
            return;
        }
        AddAction(LNKACTION_SwapItems, 0);
        return;
    }
    if (pRHandItem && !bDualUnequip) {
        if (pRHandItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
            if (CheckActionQueueForId(LNKACTION_PutItemAlt)) {
                return;
            }
            AddAction(LNKACTION_PutItemAlt, 0);
        } else {
            if (pRHandItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !IsDualWeaponPickup(pUseItem)) {
                if (!pLHandItem && IsGeomType<ZItemWeapon>(pRHandItem) && (!pUseItem || pUseItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED)) {
                    if (CheckActionQueueForId(LNKACTION_SwapItems)) {
                        return;
                    }
                    if (IsDragging()) {
                        DragBody(0);
                    }
                    AddAction(LNKACTION_SwapItems, 0);
                } else {
                    if (CheckActionQueueForId(LNKACTION_DropItemAlt)) {
                        return;
                    }
                    AddAction(LNKACTION_DropItemAlt, 0);
                }
            } else {
                if (CheckActionQueueForId(LNKACTION_DropItemAlt)) {
                    return;
                }
                AddAction(LNKACTION_DropItemAlt, 0);
            }
        }
        if (pUseItem && pUseItemGroup->GetItemHands() == IH_TWOHANDED && pLHandItem) {
            if (pLHandItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                if (CheckActionQueueForId(LNKACTION_PutItem)) {
                    return;
                }
                AddAction(LNKACTION_PutItem, 0);
            } else if (pLHandItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !pRHandItem) {
                if (CheckActionQueueForId(LNKACTION_SwapItems)) {
                    return;
                }
                AddAction(LNKACTION_SwapItems, 0);
            } else {
                if (CheckActionQueueForId(LNKACTION_DropItem)) {
                    return;
                }
                AddAction(LNKACTION_DropItem, 0);
            }
        }
    }
    if (!rUseItem) {
        return;
    }
    if (IsDualWeaponPickup(pUseItem)) {
        DualWeaponsEquip(rUseItem, false, false);
        return;
    }
    if (IsGeomType<ZItemWeapon>(pUseItem) || IsRighthandItem(pUseItem)) {
        if (!CheckActionQueueForId(LNKACTION_GetItemAlt)) {
            if (pUseItemGroup->GetItemHands() == IH_TWOHANDED && pLHandItem && !CheckActionQueueForId(LNKACTION_DropItem)) {
                if (!EmptyLHand(false, false)) {
                    return;
                }
            }
            AddAction(LNKACTION_GetItemAlt, rUseItem);
            return;
        }
    }
    if (!CheckActionQueueForId(LNKACTION_GetItem)) {
        if (IsDragging()) {
            DragBody(0);
        }
        AddAction(LNKACTION_GetItem, rUseItem);
    }
}

// 0x0031e900: ZHitman3::CanPullOutFromInventory (292 bytes)
OBM_FN bool ZHitman3::CanPullOutFromInventory(ZItem *pItem) {
    switch (ZHM3Inventory::GetItemType(pItem)) {
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3Key:
    case eHM3M03KeycardLightControlRoom:
    case eHM3M03WardropeTicket:
    case eHM3M03NoteExecutioner:
    case eHM3M11KeyStorage:
    case eHM3M11KeyCardElevator:
    case eHM3M11KeyOffice:
    case eHM3ItemKeyBoat:
    case eHM3ItemKeyCard:
    case eHM3ItemKeyCard_Cabin_01:
    case eHM3ItemKeyCard_Cabin_02:
    case eHM3ItemKeyCard_Cabin_03:
    case eHM3ItemKeyCard_Cabin_Master_01:
    case eHM3ItemKeyCard_Universal:
    case eHM3ItemKeyCard_WH:
    case eHM3ItemKeyCard_WH_Senior:
    case eHM3ItemKeyClinicCells:
    case eHM3ItemKeyClinicRoom:
    case eHM3ItemKeyCrew:
    case eHM3ItemKeyHelicopter:
    case eHM3ItemKeyMansion:
    case eHM3ItemKeyPoolHouse:
    case eHM3ItemKeySedanLuxury:
    case eHM3ItemNecklace:
    case eHM3ItemParcelPictures:
    case eHM3ItemPartyInvitation:
    case eHM3ItemKeyStorage01:
    case eHM3ItemKeyCardUniversal02:
    case eHM3ItemKeyCardHitman:
    case eHM3ItemKeyCardAfrikaaner:
    case eHM3ItemKeyCard_Rehab:
    case eHM3ItemKeyCard_RatClub:
    case eHM3ItemKeyCardScientist:
    case eHM3ItemKeyCardSamantha:
    case eHM3ItemKeyCardUniversal_03:
    case eHM3ItemKeyCardUniversal_02:
    case eHM3ItemKeyCardChemist_01:
    case eHM3ItemKeyCardUniversal_04:
    case eHM3ItemPhotoBoy:
    case eHM3ItemAirgunDarts:
    case eHM3CC_Syringe_Antidote_01:
        return false;
    default:
        return true;
    }
}

// 0x0031ea24: ZHitman3::IsRighthandItem (32 bytes)
bool ZHitman3::IsRighthandItem(ZItem *pItem) {
    GetItemType(pItem);
    return true;
}

// 0x0031ea44: ZHitman3::DualWeaponsGetMasterWeaponTemplate (92 bytes)
ZHM3ItemTemplateWeapon *ZHitman3::DualWeaponsGetMasterWeaponTemplate(ZHM3ItemTemplateWeapon *pWeaponTemplate) {
    if (pWeaponTemplate->GetHM3ItemType() == eHM3CustomHardballerPickup)
        return GetWeaponTemplateInWeaponsGroup(eHM3CustomHardballer);
    return 0;
}

// 0x0031eaa0: ZHitman3::IsDualWeaponsEquipped (12 bytes)
bool ZHitman3::IsDualWeaponsEquipped() const {
    return m_pDualWeaponsPickupItem != 0;
}

// 0x0031eaac: ZHitman3::IsDualWeaponInBothHands (176 bytes)
bool ZHitman3::IsDualWeaponInBothHands() {
    if (!IsDualWeaponsEquipped()) {
        return false;
    }
    if (GetRHandWeapon() && GetLHandWeapon() && IsDualWeapon(GetRHandWeapon()) && IsDualWeapon(GetLHandWeapon())) {
        return true;
    }
    return false;
}

// 0x0031eb5c: ZHitman3::DualWeaponsEquip (700 bytes)
bool ZHitman3::DualWeaponsEquip(REF rUseItem, bool bDualUnequip, bool bFast) {
    if (!rUseItem) {
        return false;
    }
    if (!bFast) {
        if (CurrentLnkActionId() == LNKACTION_GetItemAlt || CurrentLnkActionId() == LNKACTION_GetItem) {
            return false;
        }
    }
    ZGEOM *pItem = ZGEOM::RefToPtr(rUseItem);
    if (!pItem || !IsGeomType<ZHM3ItemWeapon>(pItem)) {
        return false;
    }
    ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3WeaponTemplate();
    if (!IsDualWeaponPickup(pWeaponTemplate)) {
        return false;
    }
    if (!bFast && IsCarryingSuitcase(false)) {
        return DualWeaponsEquipCarryingSuitcase(static_cast<ZHM3ItemWeapon *>(pItem), bDualUnequip);
    }
    if (!bDualUnequip) {
        DualWeaponsFreeHands();
    }
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(pWeaponTemplate);
    if (!pMasterWeaponTemplate) {
        return false;
    }
    if (IsDragging()) {
        ControlDrop(0);
    }
    m_pDualWeaponsPickupItem = static_cast<ZHM3ItemWeapon *>(pItem);
    ZHM3ItemWeapon *pRightHand;
    ZHM3ItemWeapon *pLeftHand;
    DualWeaponsCreateWeapons(pMasterWeaponTemplate, &pRightHand, &pLeftHand);
    if (!bFast) {
        AddAction(LNKACTION_GetItemAlt, pRightHand->GetRef());
        AddAction(LNKACTION_GetItem, pLeftHand->GetRef());
    } else {
        ForceRHandItem(pRightHand, true);
        ForceLHandItem(pLeftHand, true);
        pRightHand->SetState(IS_NORMAL, 0);
        pLeftHand->SetState(IS_NORMAL, 0);
    }
    int32 nRight = 0;
    int32 nLeft = 0;
    DualWeaponsUnfillMasterUpdateAmmo(static_cast<ZHM3ItemWeapon *>(pItem), pRightHand, nRight, pLeftHand, nLeft);
    pRightHand->SetProjectilesInMagazine(nRight);
    pLeftHand->SetProjectilesInMagazine(nLeft);
    pRightHand->SetBulletInChamber(true);
    pLeftHand->SetBulletInChamber(true);
    return true;
}

// 0x0031ee18: ZHitman3::DualWeaponsEquipCarryingSuitcase (336 bytes)
bool ZHitman3::DualWeaponsEquipCarryingSuitcase(ZHM3ItemWeapon *pWeapon, bool bDualUnequip) {
    ZHM3ItemTemplateWeapon *pWeaponTemplate = pWeapon->GetHM3WeaponTemplate();
    if (!bDualUnequip && !EmptyRHand(false)) {
        return false;
    }
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(pWeaponTemplate);
    if (!pMasterWeaponTemplate) {
        return false;
    }
    if (IsDragging()) {
        ControlDrop(0);
    }
    m_pDualWeaponsPickupItem = pWeapon;
    ZHM3ItemWeapon *pRightHand;
    ZHM3ItemWeapon *pLeftHand;
    DualWeaponsCreateWeapons(pMasterWeaponTemplate, &pRightHand, &pLeftHand);
    DualWeaponsDestroyWeapons(pMasterWeaponTemplate, true);
    AddAction(LNKACTION_GetItemAlt, pRightHand->GetRef());
    int32 nRight = 0;
    int32 nLeft = 0;
    DualWeaponsUnfillMasterUpdateAmmo(pWeapon, pRightHand, nRight, 0, nLeft);
    pRightHand->SetProjectilesInMagazine(nRight);
    pRightHand->SetBulletInChamber(true);
    return true;
}

// 0x0031ef68: ZHitman3::DualWeaponsUnfillMasterUpdateAmmo (784 bytes)
int32 ZHitman3::DualWeaponsUnfillMasterUpdateAmmo(ZHM3ItemWeapon *pItemMaster, ZHM3ItemWeapon *pRight, int &nAmmoRight, ZHM3ItemWeapon *pLeft, int &nAmmLeft) {
    bool bSingle = false;
    if (!pLeft) {
        nAmmLeft = 0;
        bSingle = true;
    }
    int32 iNumProjectiles = pItemMaster->GetProjectilesInMagazine();
    int32 iDesiredAmmoInRightWeapon = DualWeaponsGetAmmoForWeapon(pRight->GetHM3WeaponTemplate(), pRight);
    int32 iDesiredAmmoInLeftWeapon = 0;
    if (pLeft) {
        iDesiredAmmoInLeftWeapon = DualWeaponsGetAmmoForWeapon(pLeft->GetHM3WeaponTemplate(), pLeft);
    }
    if (!bSingle && iDesiredAmmoInLeftWeapon != iDesiredAmmoInRightWeapon) {
        int nTmp = iDesiredAmmoInLeftWeapon + iDesiredAmmoInRightWeapon;
        if (nTmp % 2) {
            iDesiredAmmoInLeftWeapon = nTmp / 2;
            iDesiredAmmoInRightWeapon = iDesiredAmmoInLeftWeapon + 1;
        } else {
            iDesiredAmmoInLeftWeapon = nTmp / 2;
            iDesiredAmmoInRightWeapon = iDesiredAmmoInLeftWeapon;
        }
    }
    if (iNumProjectiles >= iDesiredAmmoInRightWeapon + iDesiredAmmoInLeftWeapon) {
        iNumProjectiles -= iDesiredAmmoInRightWeapon + iDesiredAmmoInLeftWeapon;
        pItemMaster->SetProjectilesInMagazine(0);
        ZItemAmmo *pAmmo = GetInventoryAmmoFor(pItemMaster);
        if (!pAmmo) {
            ZItemTemplateAmmo *pItemTemplateAmmo = pItemMaster->GetAmmoTemplate();
            if (pItemTemplateAmmo) {
                pAmmo = GetInventoryAmmo(pItemTemplateAmmo);
                if (!pAmmo) {
                    pAmmo = static_cast<ZItemAmmo *>(pItemTemplateAmmo->CreateItem(pItemMaster, ITEM_RESOURCE_ID, false, false));
                    SendCommand(g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0), reinterpret_cast<void *>(pAmmo->GetRef()), 0);
                    pAmmo->Hide(true);
                }
            }
        }
        pAmmo->SetNrProjectiles(iNumProjectiles + pAmmo->GetNrProjectiles());
        nAmmoRight = iDesiredAmmoInRightWeapon;
        nAmmLeft = iDesiredAmmoInLeftWeapon;
    } else {
        ZItemAmmo *pAmmo = GetInventoryAmmoFor(pItemMaster);
        int32 nTotalAmmo = iNumProjectiles + pAmmo->GetNrProjectiles();
        pItemMaster->SetProjectilesInMagazine(0);
        if (nTotalAmmo >= iDesiredAmmoInRightWeapon + iDesiredAmmoInLeftWeapon) {
            nTotalAmmo -= iDesiredAmmoInRightWeapon + iDesiredAmmoInLeftWeapon;
            pAmmo->SetNrProjectiles(nTotalAmmo);
            nAmmoRight = iDesiredAmmoInRightWeapon;
            nAmmLeft = iDesiredAmmoInLeftWeapon;
        } else {
            pAmmo->SetNrProjectiles(0);
            if (!bSingle) {
                if (nTotalAmmo % 2) {
                    nAmmLeft = nTotalAmmo / 2;
                    nAmmoRight = nTotalAmmo / 2 + 1;
                } else {
                    nAmmLeft = nTotalAmmo / 2;
                    nAmmoRight = nTotalAmmo / 2;
                }
            } else {
                nAmmoRight = nTotalAmmo;
            }
        }
    }
    return 0;
}

// 0x0031f278: ZHitman3::DualWeaponsUnEquip (652 bytes)
bool ZHitman3::DualWeaponsUnEquip(bool bBruteForce) {
    if (!IsDualWeaponsEquipped())
        return false;
    if (CurrentLnkActionId())
        return false;
    ZHM3ItemWeapon *pRightHand = static_cast<ZHM3ItemWeapon *>(GetRHandWeapon());
    ZHM3ItemWeapon *pLeftHand = static_cast<ZHM3ItemWeapon *>(GetLHandWeapon());
    if (IsCarryingSuitcase(false) && pRightHand && !pLeftHand)
        return DualWeaponsUnEquipRight(pRightHand, false);
    if (!pRightHand) {
        return false;
    } else {
        DualWeaponsSetAmmoForWeapon(static_cast<ZHM3ItemTemplateWeapon *>(pRightHand->GetItemTemplate()), pRightHand);
        if (pLeftHand)
            DualWeaponsSetAmmoForWeapon(static_cast<ZHM3ItemTemplateWeapon *>(pLeftHand->GetItemTemplate()), pLeftHand);
        uint32 iAmmo = pRightHand->GetProjectilesInMagazine();
        if (pLeftHand)
            iAmmo += pLeftHand->GetProjectilesInMagazine();
        m_pDualWeaponsPickupItem->SetProjectilesInMagazine(iAmmo);
        if (!bBruteForce) {
            AddAction(LNKACTION_PutItemAlt, 0);
            m_bRightDualWeaponUnequipInProgress = true;
            if (pLeftHand) {
                AddAction(LNKACTION_PutItem, 0);
                m_bLeftDualWeaponUnequipInProgress = true;
            }
        } else {
            ForceRHandItem(0, true);
            m_bRightDualWeaponUnequipInProgress = true;
            if (pLeftHand) {
                ForceLHandItem(0, true);
                m_bLeftDualWeaponUnequipInProgress = true;
            }
        }
        ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(static_cast<ZHM3ItemTemplateWeapon *>(m_pDualWeaponsPickupItem->GetItemTemplate()));
        if (!bBruteForce) {
            ZHitmanActionDestroyDualWeapons *pAction = static_cast<ZHitmanActionDestroyDualWeapons *>(CreateLnkAction(HITMANACTION_DestroyDualWeapons));
            pAction->m_pWeaponTemplate = pMasterWeaponTemplate;
            RunLnkAction(pAction);
        } else {
            DualWeaponsDestroyWeapons(pMasterWeaponTemplate, false);
            ForceRHandItem(0, true);
            m_bRightDualWeaponUnequipInProgress = true;
            if (pLeftHand) {
                ForceLHandItem(0, true);
                m_bLeftDualWeaponUnequipInProgress = true;
            }
        }
        m_pDualWeaponsPickupItem = 0;
        return true;
    }
}

// 0x0031f504: ZHitman3::DualWeaponsUnEquipRight (344 bytes)
bool ZHitman3::DualWeaponsUnEquipRight(ZItem *pRightHand, bool bFast) {
    GetLHandItem();
    ZHM3ItemWeapon *pRightWeapon = static_cast<ZHM3ItemWeapon *>(pRightHand);
    DualWeaponsSetAmmoForWeapon(pRightWeapon->GetHM3WeaponTemplate(), pRightWeapon);
    m_pDualWeaponsPickupItem->SetProjectilesInMagazine(pRightWeapon->GetProjectilesInMagazine() + m_pDualWeaponsPickupItem->GetProjectilesInMagazine());
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(m_pDualWeaponsPickupItem->GetHM3WeaponTemplate());
    if (!bFast) {
        AddAction(LNKACTION_PutItemAlt, 0);
        ZHitmanActionDestroyDualWeapons *pAction = static_cast<ZHitmanActionDestroyDualWeapons *>(CreateLnkAction(HITMANACTION_DestroyDualWeapons));
        pAction->m_pWeaponTemplate = pMasterWeaponTemplate;
        RunLnkAction(pAction);
    } else {
        ForceRHandItem(0, true);
        DualWeaponsDestroyWeapons(pMasterWeaponTemplate, false);
    }
    m_pDualWeaponsPickupItem = 0;
    m_bRightDualWeaponUnequipInProgress = true;
    return true;
}

// 0x0031f65c: ZHitman3::DualWeaponsUnEquipLeft (372 bytes)
bool ZHitman3::DualWeaponsUnEquipLeft(ZItem *pLeftHand, bool bFast) {
    GetRHandItem();
    ZHM3ItemWeapon *pLeftWeapon = static_cast<ZHM3ItemWeapon *>(pLeftHand);
    DualWeaponsSetAmmoForWeapon(pLeftWeapon->GetHM3WeaponTemplate(), pLeftWeapon);
    int32 lNrProjectiles = pLeftWeapon->GetProjectilesInMagazine();
    ZHM3ItemAmmo *pAmmo = GetInventoryAmmoFor(m_pDualWeaponsPickupItem);
    pAmmo->SetNrProjectiles(lNrProjectiles + pAmmo->GetNrProjectiles());
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(m_pDualWeaponsPickupItem->GetHM3WeaponTemplate());
    if (!bFast) {
        AddAction(LNKACTION_PutItem, 0);
        ZHitmanActionDestroyDualWeapons *pAction = static_cast<ZHitmanActionDestroyDualWeapons *>(CreateLnkAction(HITMANACTION_DestroyDualWeapons));
        pAction->m_pWeaponTemplate = pMasterWeaponTemplate;
        pAction->m_bLeftOnly = true;
        RunLnkAction(pAction);
    } else {
        ForceLHandItem(0, true);
        DualWeaponsDestroyWeapons(pMasterWeaponTemplate, true);
    }
    m_bLeftDualWeaponUnequipInProgress = true;
    return true;
}

// 0x0031f7d0: ZHitman3::DualWeaponsPickup (288 bytes)
HANDSPICKUP ZHitman3::DualWeaponsPickup(ZGEOM *pGeom) {
    if (!pGeom) {
        return BP_NONE;
    }
    if (CurrentLnkActionId()) {
        return BP_NONE;
    }
    if (!IsGeomType<ZHM3ItemWeapon>(pGeom)) {
        return BP_NONE;
    }
    ZItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemWeapon *>(pGeom)->GetWeaponTemplate();
    if (!IsDualWeaponPickup(pWeaponTemplate)) {
        return BP_NONE;
    }
    ZItem *pRHandItem = GetRHandItem();
    ZItem *pLHandItem = GetLHandItem();
    HANDSPICKUP ePickupHand;
    if (!pRHandItem) {
        return BP_RIGHT_HIDE;
    }
    if (!pLHandItem) {
        SetDontAnimateAttachers(1);
        return BP_LEFT_HIDE;
    }
    if (EmptyRHand(true)) {
        ePickupHand = BP_RIGHT_HIDE_NOUESOLD;
    } else {
        ePickupHand = EmptyLHand(false, false) ? BP_LEFT_HIDE : BP_NONE;
    }
    if (ePickupHand == BP_LEFT_HIDE) {
        SetDontAnimateAttachers(1);
    }
    return ePickupHand;
}

// 0x0031f8f0: ZHitman3::DualWeaponsFreeHands (84 bytes)
void ZHitman3::DualWeaponsFreeHands() {
    GetRHandItem();
    GetLHandItem();
    EmptyRHand(false);
    EmptyLHand(false, false);
}

// 0x0031f944: ZHitman3::DualWeaponsDropCarryingSuitcase (300 bytes)
bool ZHitman3::DualWeaponsDropCarryingSuitcase() {
    ZItem *pRightHand = GetRHandItem();
    ZItem *pDualWeaponItem = m_pDualWeaponsPickupItem;
    ZHM3ItemWeapon *pRightWeapon = static_cast<ZHM3ItemWeapon *>(pRightHand);
    DualWeaponsSetAmmoForWeapon(pRightWeapon->GetHM3WeaponTemplate(), pRightWeapon);
    m_pDualWeaponsPickupItem->SetProjectilesInMagazine(pRightWeapon->GetProjectilesInMagazine() + m_pDualWeaponsPickupItem->GetProjectilesInMagazine());
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(m_pDualWeaponsPickupItem->GetHM3WeaponTemplate());
    DualWeaponsDestroyWeapons(pMasterWeaponTemplate, false);
    ForceRHandItem(0, true);
    ForceRHandItem(pDualWeaponItem, true);
    AddAction(LNKACTION_DropItemAlt, 0);
    m_pDualWeaponsPickupItem = 0;
    m_bRightDualWeaponUnequipInProgress = true;
    return true;
}

// 0x0031fa70: ZHitman3::DualWeaponsThrowCarryingSuitcase (288 bytes)
bool ZHitman3::DualWeaponsThrowCarryingSuitcase() {
    ZItem *pRightHand = GetRHandItem();
    ZItem *pDualWeaponItem = m_pDualWeaponsPickupItem;
    ZHM3ItemWeapon *pRightWeapon = static_cast<ZHM3ItemWeapon *>(pRightHand);
    DualWeaponsSetAmmoForWeapon(pRightWeapon->GetHM3WeaponTemplate(), pRightWeapon);
    m_pDualWeaponsPickupItem->SetProjectilesInMagazine(pRightWeapon->GetProjectilesInMagazine() + m_pDualWeaponsPickupItem->GetProjectilesInMagazine());
    ZHM3ItemTemplateWeapon *pMasterWeaponTemplate = DualWeaponsGetMasterWeaponTemplate(m_pDualWeaponsPickupItem->GetHM3WeaponTemplate());
    DualWeaponsDestroyWeapons(pMasterWeaponTemplate, false);
    ForceRHandItem(0, true);
    ForceRHandItem(pDualWeaponItem, true);
    m_pDualWeaponsPickupItem = 0;
    m_bRightDualWeaponUnequipInProgress = true;
    StartActionThrowItem(pDualWeaponItem);
    return true;
}

// 0x0031fb90: ZHitman3::DualWeaponsCreateWeapons (568 bytes)
void ZHitman3::DualWeaponsCreateWeapons(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon **pRight, ZHM3ItemWeapon **pLeft) {
    ZStackArrayDualWeaponsTemplateList::iterator it;
    bool bWeaponsFoundInList = false;
    for (it = m_DualWeaponsTemplateList.begin(); it != m_DualWeaponsTemplateList.end(); it++) {
        SDualWeapons *pWeapons = it;
        if (pWeapons->m_pTemplate == pWeaponTemplate) {
            bWeaponsFoundInList = true;
            *pRight = pWeapons->m_pRight;
            *pLeft = pWeapons->m_pLeft;
            break;
        }
    }
    if (!bWeaponsFoundInList) {
        SDualWeapons Weapons;
        Weapons.m_pTemplate = pWeaponTemplate;
        Weapons.m_nLeftAmmo = 0;
        Weapons.m_nRightAmmo = 0;
        Weapons.m_pRight = static_cast<ZHM3ItemWeapon *>(pWeaponTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false));
        Weapons.m_pLeft = static_cast<ZHM3ItemWeapon *>(pWeaponTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false));
        Weapons.m_pRight->SetIsDualWeapon(true);
        Weapons.m_pLeft->SetIsDualWeapon(true);
        m_DualWeaponsTemplateList.Add(Weapons);
        *pRight = Weapons.m_pRight;
        *pLeft = Weapons.m_pLeft;
    }
    (*pRight)->SetState(IS_HIDE, 0);
    (*pRight)->SetItemOwner(GetRef(), m_pBaseGeom->ParentGroup(), false, true);
    (*pLeft)->SetState(IS_HIDE, 0);
    (*pLeft)->SetItemOwner(GetRef(), m_pBaseGeom->ParentGroup(), false, true);
}

// 0x0031fdc8: ZHitman3::DualWeaponsDestroyWeapons (248 bytes)
void ZHitman3::DualWeaponsDestroyWeapons(ZHM3ItemTemplateWeapon *pWeaponTemplate, bool bOnlyLeft) {
    ZStackArrayDualWeaponsTemplateList::iterator it;
    for (it = m_DualWeaponsTemplateList.begin(); it != m_DualWeaponsTemplateList.end(); it++) {
        if ((*it).m_pTemplate == pWeaponTemplate) {
            if (!bOnlyLeft) {
                (*it).m_pRight->SetState(IS_HIDE, 0);
                (*it).m_pRight->SetItemOwner(0, g_pEngineData->m_pRoot, true, false);
            }
            (*it).m_pLeft->SetState(IS_HIDE, 0);
            (*it).m_pLeft->SetItemOwner(0, g_pEngineData->m_pRoot, true, false);
            return;
        }
    }
}

// 0x0031fec0: ZHitman3::DualWeaponsSetAmmoForWeapon (224 bytes)
void ZHitman3::DualWeaponsSetAmmoForWeapon(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon *pWeapon) {
    ZStackArrayDualWeaponsTemplateList::iterator it;
    for (it = m_DualWeaponsTemplateList.begin();
        it != m_DualWeaponsTemplateList.end(); ++it) {
        if ((*it).m_pTemplate == pWeaponTemplate) {
            if (pWeapon == (*it).m_pRight) {
                (*it).m_nRightAmmo = pWeapon->GetProjectilesInMagazine();
            } else if (pWeapon == (*it).m_pLeft) {
                (*it).m_nLeftAmmo = pWeapon->GetProjectilesInMagazine();
            } else {
                return;
            }
        }
    }
}

// 0x0031ffa0: ZHitman3::DualWeaponsGetAmmoForWeapon (116 bytes)
int32 ZHitman3::DualWeaponsGetAmmoForWeapon(ZHM3ItemTemplateWeapon *pWeaponTemplate, ZHM3ItemWeapon *pWeapon) {
    for (ZStackArrayDualWeaponsTemplateList::iterator it = m_DualWeaponsTemplateList.begin();
        it != m_DualWeaponsTemplateList.end(); ++it) {
        if ((*it).m_pTemplate == pWeaponTemplate) {
            if (pWeapon == (*it).m_pRight) {
                return (*it).m_nRightAmmo;
            }
            if (pWeapon == (*it).m_pLeft) {
                return (*it).m_nLeftAmmo;
            }
            return 0;
        }
    }
    return 0;
}

// 0x00320014: ZHitman3::Reload (936 bytes)
void ZHitman3::Reload(ZItem *pItem) {
    if (GetHM3GameData()->GetLevelControl())
        GetHM3GameData()->GetLevelControl()->OnHitmanReloadWeapon(pItem);
    if (IsDragging())
        DragBody(0);
    if (!GetAmmoFor(static_cast<ZItemWeapon *>(pItem)))
        return;
    if (IsDualWeaponInBothHands()) {
        AddAction(LNKACTION_ReloadItem, pItem->GetRef());
        AddAction(LNKACTION_ReloadWeapon, GetLHandWeapon()->GetRef());
        m_bReloadIng = true;
        return;
    }
    if (pItem == GetRHandItem()) {
        if (GetLHandItem()) {
            if (pItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
                if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
                    SlipLeftHandItem(false);
                } else {
                    if (CheckActionQueueForId(LNKACTION_PutItem))
                        return;
                    AddAction(LNKACTION_PutItem, GetLHandItem()->GetRef());
                }
            } else if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                if (CheckActionQueueForId(LNKACTION_PutItem))
                    return;
                AddAction(LNKACTION_PutItem, GetLHandItem()->GetRef());
            } else if (!IsCarryingSuitcase(false) && !IsCarryingToolBox() && !GetLHandWeapon()) {
                if (CheckActionQueueForId(LNKACTION_DropItem))
                    return;
                AddAction(LNKACTION_DropItem, GetLHandItem()->GetRef());
            } else if (IsCarryingToolBox() || GetLHandWeapon()) {
                m_DontAnimateAttachers = true;
            }
        }
        if (CurrentLnkActionId() == LNKACTION_ReloadItem)
            return;
        if (IsInScopeMode()) {
            m_bFakeScopeMode = true;
            m_pCameraControl->SetCurrentCameraMode(ZHM3Camera::e1stPersonCamera);
            m_bCameraToggleAllowed = false;
        }
        if (IsGeomType<ZHM3ItemWeaponCustom>(pItem)) {
            static_cast<ZHM3ItemWeaponCustom *>(pItem)->m_nNumOfReloads++;
            UpdateWeaponInfo(&m_RHandWeaponInfo, static_cast<ZHM3ItemWeapon *>(pItem));
        }
        AddAction(LNKACTION_ReloadItem, pItem->GetRef());
        m_bReloadIng = true;
    } else if (pItem == GetLHandItem()) {
        if (CurrentLnkActionId() == LNKACTION_ReloadWeapon)
            return;
        AddAction(LNKACTION_ReloadWeapon, pItem->GetRef());
        m_bReloadIng = true;
    }
}

// 0x003203bc: ZHitman3::ResetAllAnimBones (20 bytes)
void ZHitman3::ResetAllAnimBones() {
    ZLNKOBJ::ResetAllAnimBones();
}

// 0x003203d0: ZHitman3::HumanShieldLockSpineToHero (36 bytes)
bool ZHitman3::HumanShieldLockSpineToHero() {
    return GetHumanShieldTarget() && GetHumanShieldAimModeActive();
}

// 0x003203f4: ZHitman3::LocalStateIK (1024 bytes)
OBM_FN void ZHitman3::LocalStateIK() {
    if (!IsFirstPersonCamera()) {
        GetAnimationModel()->m_PelvisPlacement.m_Quat[0] = -2.0f;
        GetAnimationModel()->m_PelvisPlacementWeight = 0.0f;
        return;
    }
    M33 m2;
    V3 p2;
    GetCameraOrientation(m2, p2);
    float phase = m_PelvisBobPhase;
    float amp = m_PelvisBobAmplitude;
    ZItemWeapon *pWeapon = GetRHandWeapon();
    V3 source;
    V3 dest;
    zmath::vset(dest, m_PelvisUpDown, m_PelvisFrontBack, m_PelvisLeftRight);
    __builtin_memcpy(source, dest, sizeof(dest));
    if (g_PelvisOverride || !pWeapon || CheckActionQueueForId(0xc) || CheckActionQueueForId(0xd)) {
        zmath::vset(dest, g_PelvisUpDown, g_PelvisFrontBack, g_PelvisLeftRight);
    } else {
        ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetWeaponTemplate());
        zmath::vset(dest, pWeaponTemplate->m_PelvisUpDown, pWeaponTemplate->m_PelvisFrontBack, pWeaponTemplate->m_PelvisLeftRight);
    }
    V3 dir;
    vsub(dir, dest, source);
    float maxdist = g_pSysInterface->DeltaFrameTime * 60.0f;
    float fLenSq = ZDot(dir, dir);
    if (fLenSq != 0.0f) {
        if (fLenSq <= maxdist * maxdist) {
            v3copy(source, dest);
        } else {
            vaddscalar(source, dir, maxdist / ZSqrt(fLenSq));
        }
        m_PelvisUpDown = source[0];
        m_PelvisFrontBack = source[1];
        m_PelvisLeftRight = source[2];
    }
    M33 m;
    Q4 q;
    v3copy(dir, p2);
    v3copy(&m[6], &m2[3]);
    vscalar(&m[3], &m2[6], -1.0f);
    vscalar(m, m2, 1.0f);
    mmtmul(m, GetAnimationModel()->m_Bones->_Mat);
    mattoquat(q, m);
    vsub(dir, GetAnimationModel()->m_Bones->_Pos);
    vmtmul(dir, GetAnimationModel()->m_Bones->_Mat);
    vaddscalar(dir, &m[6], m_PelvisUpDown);
    vaddscalar(dir, &m[3], m_PelvisLeftRight);
    vaddscalar(dir, m, m_PelvisFrontBack);
    vaddscalar(dir, &m[6], fast_sin(phase) * amp);
    vaddscalar(dir, &m[3], fast_sin(phase * 0.5f) * amp);
    v4copy(GetAnimationModel()->m_PelvisPlacement.m_Quat, q);
    v3copy(GetAnimationModel()->m_PelvisPlacement.m_Pos, dir);
    GetAnimationModel()->m_PelvisPlacementWeight = 1.0f;
    GetAnimationModel()->m_State->m_Floats[2] -= g_1PPelvis / GetAnimationModel()->m_ScaleInfo.m_HipScale;
    GetAnimationModel()->m_State->m_Floats[7] -= g_1PPelvis;
    GetAnimationModel()->m_State->m_Floats[12] -= g_1PPelvis;
    qmul(GetAnimationModel()->m_PelvisPlacement.m_Quat, GetAnimationModel()->m_State->m_Quats[1]);
}

// 0x003207f4: ZHitman3::UpdateNearEnemiesList (996 bytes)
void ZHitman3::UpdateNearEnemiesList() {
    m_NearEnemiesList.Clear();
    ZLIST *pTrackBoneList = ZLIST::m_TrackLinkObjectsInstance;
    if (!pTrackBoneList) {
        return;
    }
    M33 mHitman;
    V3 vHitman;
    GetRootTM(mHitman, vHitman);
    RefRun RRun;
    if (pTrackBoneList->m_pZList) {
        pTrackBoneList->m_pZList->RunInitNxtRef(&RRun);
        for (REF rRef = pTrackBoneList->m_pZList->RunNxtRef(&RRun); RRun._RunPtr; rRef = pTrackBoneList->m_pZList->RunNxtRef(&RRun)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
            if (!pGeom) {
                continue;
            }
            if (!IsGeomType<ZHM3Actor>(pGeom)) {
                continue;
            }
            if (pGeom == this || static_cast<ZHM3Actor *>(pGeom)->m_eActorSpecies != eHuman) {
                continue;
            }
            if (static_cast<ZHM3Actor *>(pGeom)->GetActorState() == ZActor::ACTORSTATE_DEAD) {
                continue;
            }
            SNearEnemy NearEnemy;
            M33 m0;
            V3 p0;
            V3 v0;
            static_cast<ZHM3Actor *>(pGeom)->GetRootTM(m0, p0);
            vsub(v0, p0, vHitman);
            vnorm(v0);
            vneg(v0);
            NearEnemy.m_pActor = static_cast<ZHM3Actor *>(pGeom);
            NearEnemy.m_fDistance = vdist(vHitman, p0);
            NearEnemy.m_fAngle = safe_acos(ZDot(mHitman, v0));
            vneg(v0);
            NearEnemy.m_bVisibleOnScreen = false;
            if (m_NearEnemiesList.Count() >= 5) {
                if (NearEnemy.m_fDistance < m_NearEnemiesList.GetSortValue(0)) {
                    m_NearEnemiesList.Remove(0);
                } else {
                    continue;
                }
            }
            m_NearEnemiesList.Add(NearEnemy, NearEnemy.m_fDistance);
        }
    }
    ZBaseGeom *BoneObjects[640];
    uint32 lNrBonesObjects = IDraw::Instance().GetVisibleBoneObjects(BoneObjects, 640);
    for (uint32 a = 0; a != lNrBonesObjects; a++) {
        ZBaseGeom *pBoneGeom = BoneObjects[a];
        if (!pBoneGeom) {
            continue;
        }
        ZGEOM *pBoneGeomObject = pBoneGeom->m_pExtraGeom;
        for (ZStackArrayNearEnemiesList::iterator it = m_NearEnemiesList.begin(); it != m_NearEnemiesList.end(); it++) {
            if (pBoneGeomObject == (*it).m_pActor) {
                (*it).m_bVisibleOnScreen = true;
                break;
            }
        }
    }
}

// 0x00320bd8: ZHitman3::ChangeMesh (32 bytes)
bool ZHitman3::ChangeMesh(ZGROUP *pNewMeshGroup) {
    m_pCurrentSuit = static_cast<ZHM3HmAs *>(pNewMeshGroup);
    return ZLNKOBJ::ChangeMesh(pNewMeshGroup);
}

// 0x00320bf8: ZHitman3::CanChangeClothes (420 bytes)
bool ZHitman3::CanChangeClothes(ZGEOM *pObject) const {
    if (!pObject) {
        return false;
    }
    V3 p;
    vzero(p);
    pObject->GetRootPoint(p);
    GetLocalPoint(p);
    if (p[1] > 200.0f) {
        return false;
    }
    if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        return false;
    }
    if (IsChangingClothes()) {
        return false;
    }
    ZHM3HmAs *pOtherHmas;
    if (IsGeomType<ZHM3Actor>(pObject)) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pObject);
        if (!pActor->IsDead() && pActor->GetActorState() != ZActor::ACTORSTATE_UNCONSCIOUS) {
            return false;
        }
        if (!pActor->flags2.bits.m_bClothActionShown) {
            return false;
        }
        pOtherHmas = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(pActor->GetHitmanAs()));
    } else {
        if (!IsGeomType<ZHM3ClothBundle>(pObject)) {
            return false;
        }
        pOtherHmas = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(static_cast<ZHM3ClothBundle *>(pObject)->m_rHitmanAs));
    }
    if (!pOtherHmas) {
        return false;
    }
    if (!IsGeomType<ZHM3HmAs>(pOtherHmas)) {
        return false;
    }
    if (pOtherHmas == m_pCurrentSuit) {
        return false;
    }
    return pOtherHmas->m_iDisguiseGroup != m_pCurrentSuit->m_iDisguiseGroup;
}

// 0x00320d9c: ZHitman3::ActionChangeUsingClothbundle (224 bytes)
OBM_FN void ZHitman3::ActionChangeUsingClothbundle(ZHM3ClothBundle *pClothbundle) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (!EmptyRHand(false)) {
        return;
    }
    if (!EmptyLHand(false, false)) {
        return;
    }
    ZHitmanActionChangeClothesFromBundle *pAction = static_cast<ZHitmanActionChangeClothesFromBundle *>(CreateLnkAction(HITMANACTION_ChangeClothesFromBundle));
    pAction->m_pAnimChangeClothes = m_pAnimChangeClothes;
    pAction->m_pClothBundle = pClothbundle;
    pAction->m_pSuitGeom = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(pClothbundle->m_rHitmanAs));
    RunLnkAction(pAction);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->DisguiseUsed(pClothbundle->m_rHitmanAs);
    }
}

// 0x00320e7c: ZHitman3::ActionChangeUsingBody (228 bytes)
OBM_FN void ZHitman3::ActionChangeUsingBody(ZHM3HmAs *pHitmanAs, ZHM3Actor *pActor) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (!EmptyRHand(false)) {
        return;
    }
    if (!EmptyLHand(false, false)) {
        return;
    }
    ZHitmanActionChangeClothesFromBody *pAction = static_cast<ZHitmanActionChangeClothesFromBody *>(CreateLnkAction(HITMANACTION_ChangeClothesFromBody));
    pAction->m_pAnimTakeSuit = m_pAnimChangeClothes;
    pAction->m_pActor = pActor;
    pAction->m_pSuitGeom = pHitmanAs;
    RunLnkAction(pAction);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->DisguiseUsed(pHitmanAs->GetRef());
    }
}

// 0x00320f60: ZHitman3::StartActionUseKeyCard (288 bytes)
void ZHitman3::StartActionUseKeyCard(ZItem *pKeyCard, ZGEOM *pKeyCardReader, bool bValid) {
    bSwapBack = false;
    if (CurrentLnkActionId()) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    bool bHadWeapon = GetRHandWeapon() != 0;
    if (GetRHandItem() != pKeyCard) {
        EmptyRHand(true);
    }
    if (bHadWeapon) {
        if (CheckActionQueueForId(0xb)) {
            bSwapBack = true;
        }
    }
    ZHitmanActionUseKeyCard *pAction = static_cast<ZHitmanActionUseKeyCard *>(CreateLnkAction(HITMANACTION_UseKeyCard));
    pAction->m_pAnimUseKeyCard = m_pAnimUseKeycard;
    pAction->m_pKeyCard = pKeyCard;
    pAction->m_pKeyCardReader = pKeyCardReader;
    pAction->m_bValid = bValid;
    RunLnkAction(pAction);
}

// 0x00321080: ZHitman3::StartActionDropDeadBody (396 bytes)
void ZHitman3::StartActionDropDeadBody(EDropBodyMode iType, REF rBody, ZGROUP *pContainer) {
    if (!rBody) {
        return;
    }
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetRHandWeapon()) {
        if (GetRHandWeapon()->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
            SlipRightHandItem(false);
        }
    } else if (GetRHandItem() && IsItemDropThrowable(GetRHandItem())) {
        SlipRightHandItem(false);
    }
    ZHitmanActionDropDeadBody *pDropAction = static_cast<ZHitmanActionDropDeadBody *>(CreateLnkAction(HITMANACTION_DropDeadBody));
    pDropAction->SetTarget(static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rBody)));
    pDropAction->SetContainer(pContainer);
    pDropAction->SetType(iType);
    switch (iType) {
    case eDisposeBodyToDumpster:
    case eDisposeBodyToCrate:
    case eThrowRail:
    case eDisposeBodyGarbageTruck:
        pDropAction->SetAnim(m_pAnimDisposeBody);
        break;
    case eThrowChute:
        pDropAction->SetAnim(m_pAnimDisposeBody1);
        break;
    case eDisposeBodyOnTable:
        pDropAction->SetAnim(m_pAnimDisposeBodyTable);
        break;
    }
    RunLnkAction(pDropAction);
}

// 0x0032120c: ZHitman3::StartActionDragBody (128 bytes)
void ZHitman3::StartActionDragBody(ZHM3Actor *pActor) {
    if (GetLHandItem()) {
        EmptyLHand(true, false);
    }
    ZHitmanActionStartDragBody *pAction = static_cast<ZHitmanActionStartDragBody *>(ZHitman3::CreateLnkAction(HITMANACTION_StartDragBody));
    pAction->m_pAnim = m_pAnimStartDragBody;
    pAction->m_pTarget = pActor;
    RunLnkAction(pAction);
}

// 0x0032128c: ZHitman3::StartActionOpenGas (164 bytes)
void ZHitman3::StartActionOpenGas(ZMSG RelayMsg, ZHM3Actor *pTarget, ZGEOM *pGasTank, REF rSnd, bool bOpening) {
    EmptyRHand(false);
    ZHitmanOpenGas *pAction = static_cast<ZHitmanOpenGas *>(ZHitman3::CreateLnkAction(HITMANACTION_OpenGas));
    pAction->SetTarget(pTarget);
    pAction->SetMsg(RelayMsg);
    pAction->SetGasTank(pGasTank);
    pAction->SetAnim(m_pOpenGasAnim);
    pAction->SetSoundObj(rSnd);
    pAction->SetOpening(bOpening);
    RunLnkAction(pAction);
}

// 0x00321330: ZHitman3::StartActionUseComputer (220 bytes)
void ZHitman3::StartActionUseComputer(ZGEOM *pComputer, bool bPlayFullAnim) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetLHandItem()) {
        if (!EmptyLHand(false, false)) {
            return;
        }
    }
    if (GetRHandItem()) {
        if (!EmptyRHand(false)) {
            return;
        }
    }
    ZHitmanUseComputer *pAction = static_cast<ZHitmanUseComputer *>(ZHitman3::CreateLnkAction(HITMANACTION_UseComputer));
    pAction->m_pComputer = pComputer;
    pAction->m_pAnim = m_pLaptopAnim;
    pAction->m_bPlayFullAnim = bPlayFullAnim;
    RunLnkAction(pAction);
}

// 0x0032140c: ZHitman3::StartActionHMPhoningToDiana (88 bytes)
void ZHitman3::StartActionHMPhoningToDiana(ZItem *pMobile) {
    ZHitmanPhoning *pAction = static_cast<ZHitmanPhoning *>(ZHitman3::CreateLnkAction(HITMANACTION_Phoning));
    pAction->m_pPhone = pMobile;
    pAction->m_pAnim = m_pHMPhoning;
    RunLnkAction(pAction);
}

// 0x00321464: ZHitman3::StartActionKill (132 bytes)
void ZHitman3::StartActionKill(ZAction *pAction) {
    ZGEOM *pCutSeq = ZGEOM::RefToPtr(pAction->GetReceiver());
    if (pCutSeq) {
        SendCommand(pCutSeq, g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0), 0);
    }
}

// 0x003214e8: ZHitman3::CanDragBody (304 bytes)
bool ZHitman3::CanDragBody(ZGEOM *pObject) const {
    if (!pObject) {
        return false;
    }
    if (!geom_cast<ZHM3Actor>(pObject)) {
        return false;
    }
    if (GetOwnerMoveSpeed() != 0.0f) {
        return false;
    }
    if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        return false;
    }
    if (IsGeomType<ZHM3Actor>(pObject)) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pObject);
        if (!pActor->IsDead() && pActor->GetActorState() != ZActor::ACTORSTATE_UNCONSCIOUS) {
            return false;
        }
        if (!pActor->flags2.bits.m_bDragActionShown) {
            return false;
        }
    }
    V3 p;
    vzero(p);
    pObject->GetRootPoint(p);
    GetLocalPoint(p);
    if (p[1] > 200.0f) {
        return false;
    }
    return true;
}

// 0x00321618: ZHitman3::DragBody (160 bytes)
void ZHitman3::DragBody(ZGEOM *pDragTarget) {
    if (!pDragTarget && m_rDragTarget) {
        OnFirstPersonModeForceThirdPersonModeLeave();
    }
    ZPlayer::DragBody(pDragTarget);
    if (pDragTarget) {
        SetupBloodTrail();
        SetMovementSpeedPrc(0.0f);
        if (GetHM3GameData()->GetLevelControl()) {
            GetHM3GameData()->GetLevelControl()->HitmanDragBody(pDragTarget);
        }
    } else {
        CleanupBloodTrail();
    }
}

// 0x003216b8: ZHitman3::GetAnimUseSyringe (48 bytes)
Animation::Header *ZHitman3::GetAnimUseSyringe(int eActorBodyPosition) const {
    if (eActorBodyPosition == ZHM3Actor::eSittingDown) {
        return m_pAnimPoisonActorChair;
    }
    if (eActorBodyPosition == ZHM3Actor::eLyingDown) {
        return m_pAnimPoisonActorBed;
    }
    ZDebugBreak();
    return 0;
}

// 0x003216e8: ZHitman3::GetAnimUseSyringe (28 bytes)
Animation::Header *ZHitman3::GetAnimUseSyringe(bool bQuick) const {
    if (bQuick) {
        return m_pAnimPoisonActorQuick;
    }
    return m_pAnimPoisonActor;
}

// 0x00321704: ZHitman3::GetAnimUseSyringeOnItem (96 bytes)
Animation::Header *ZHitman3::GetAnimUseSyringeOnItem(float fDistY) const {
    if (fDistY < 50.0f) {
        return m_pAnimPoisonItemGround;
    }
    if (fDistY < 110.0f) {
        return m_pAnimPoisonItemTable;
    }
    if (fDistY < 130.0f) {
        return m_pAnimPoisonItem100cm;
    }
    return m_pAnimPoisonItem120cm;
}

// 0x00321764: ZHitman3::GetAnimKnifeKillHeaders (676 bytes)
void ZHitman3::GetAnimKnifeKillHeaders(Animation::Header **pAnimHero, Animation::Header **pAnimTarget, ZHM3Actor *pTarget, float *fDistance, ZHM3MovementKillTargetAnimLineup::EKillType *pKillType, int *eBloodSpurtBone, int *eBloodSpurtType) {
    static int32 iCountKnifeKill;
    const char *szAnimActor = 0;
    if (pTarget && !striwcmp(pTarget->Parent()->Name(), "AssassinCostumeMale*")) {
        *pAnimHero = m_pAnimKnifeKillCostume;
        szAnimActor = "/Die/Knife_Costume";
        *pKillType = ZHM3MovementKillTargetAnimLineup::eNormal;
        *fDistance = -60.0f;
    } else if (pTarget && pTarget->IsSittingDown()) {
        *pAnimHero = m_pAnimKnifeKillSitting;
        szAnimActor = "/Die/Knife_Sit";
        *pKillType = ZHM3MovementKillTargetAnimLineup::eChair;
        *fDistance = -60.0f;
    } else if (ZHM3ItemTool::GetHM3Type(GetRHandWeapon()) == eHM3CCKnifeMeatCleaver01) {
        *eBloodSpurtBone = HEAD;
        *pAnimHero = m_pAnimHammerKill;
        szAnimActor = "/Die/Hammer_Behind";
        *eBloodSpurtType = ZHM3Actor::eKnifeImpact;
        *pKillType = ZHM3MovementKillTargetAnimLineup::eNormal;
        *fDistance = -70.0f;
    } else if (CheckGeometryOnSide(true, false) || CheckGeometryOnSide(false, false)) {
        *eBloodSpurtBone = HEAD;
        *pAnimHero = m_pAnimKnifeKill03;
        *pKillType = ZHM3MovementKillTargetAnimLineup::eNormal;
        *eBloodSpurtType = ZHM3Actor::eKnifeSlit;
        *fDistance = -60.0f;
        *pAnimTarget = pTarget->GetAnimHeaderFromHandleName("/Die/Knife_03");
        return;
    } else {
        switch (iCountKnifeKill) {
        case 0:
            *eBloodSpurtBone = HEAD;
            *pAnimHero = m_pAnimKnifeKill01;
            *eBloodSpurtType = ZHM3Actor::eKnifeSlit;
            szAnimActor = "/Die/Knife_01";
            break;
        case 1:
            *eBloodSpurtBone = SPINE;
            *pAnimHero = m_pAnimKnifeKill02;
            *eBloodSpurtType = ZHM3Actor::eKnifeImpact;
            szAnimActor = "/Die/Knife_02";
            break;
        case 2:
            *eBloodSpurtBone = HEAD;
            *pAnimHero = m_pAnimKnifeKill03;
            *eBloodSpurtType = ZHM3Actor::eKnifeSlit;
            szAnimActor = "/Die/Knife_03";
            break;
        }
        *pKillType = ZHM3MovementKillTargetAnimLineup::eNormal;
        *fDistance = -60.0f;
        iCountKnifeKill++;
        if (iCountKnifeKill >= 3)
            iCountKnifeKill = 0;
    }
    *pAnimTarget = pTarget->GetAnimHeaderFromHandleName(szAnimActor);
}

// 0x00321a08: ZHitman3::ChangeIntoNewClothes (544 bytes)
void ZHitman3::ChangeIntoNewClothes(ZHM3HmAs *pNewClothes, ZGEOM *pSourceGeom, bool bDressIsBloody, SAccessoryGeom *pAccessoryGeoms, char iNumAccessoryGeoms) {
    if (pNewClothes) {
        ZGEOM *pGround = pNewClothes->FindGeom("Ground", 0);
        for (int i = 0; i < m_iNumAccessoryGeoms; i++) {
            ZHM3AccessoryGeom *pAccessory = static_cast<ZHM3AccessoryGeom *>(ZGEOM::RefToPtr(m_aAccessoryGeoms[i].rGeom));
            ZBaseGeom *pBaseGeom = pAccessory->m_pBaseGeom;
            pAccessory->SetOnHitman(false);
            pAccessory->Hide(true);
            pBaseGeom->SetOwnerDraw(false);
            DetachBaseGeomFromBone(pBaseGeom, m_aAccessoryGeoms[i].iBoneId);
        }
        ChangeMesh(pNewClothes);
        m_iNumAccessoryGeoms = iNumAccessoryGeoms;
        if (iNumAccessoryGeoms) {
            SetAccessoryGeoms(pAccessoryGeoms);
            for (int i = 0; i < m_iNumAccessoryGeoms; i++) {
                ZHM3AccessoryGeom *pAccessory = static_cast<ZHM3AccessoryGeom *>(ZGEOM::RefToPtr(m_aAccessoryGeoms[i].rGeom));
                ZBaseGeom *pBaseGeom = pAccessory->m_pBaseGeom;
                pAccessory->SetOnHitman(true);
                pAccessory->Hide(false);
                pBaseGeom->SetOwnerDraw(true);
                AttachBaseGeomToBone(pBaseGeom, m_aAccessoryGeoms[i].iBoneId, 0, 0);
            }
        }
        SetVariantId(static_cast<ZLNKOBJ *>(pGround)->GetVariantId());
        IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, true);
        SetSoundMappingMaterial(pNewClothes->m_FootwearMaterial);
        m_bBloodyDress = bDressIsBloody;
        m_pCurrentSuit = pNewClothes;
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            pLevelControl->OnHitmanChangeClothes(pNewClothes, pSourceGeom);
        }
    }
    m_bRequestZoneValidate = true;
}

// 0x00321c28: ZHitman3::CanSyringe (428 bytes)
bool ZHitman3::CanSyringe(ZHM3Item *pItem, float &fDistY) const {
    bool bCanPoison = false;
    ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate());
    if (pTemplate->IsEdible() || pTemplate->IsDrinkable()) {
        bCanPoison = true;
    }
    ZGEOM *pItemOwner = pItem->GetItemOwner();
    if (!bCanPoison || (pItemOwner && !IsGeomType<ZHM3ItemContainer>(pItemOwner))) {
        return false;
    }
    M33 Mat;
    V3 vHitmanPos;
    V3 vObjPos;
    V3 vSize;
    V3 v0;
    GetRootTM(Mat, vHitmanPos);
    pItem->GetCen(vObjPos);
    pItem->GetRootPoint(vObjPos);
    pItem->GetSize(vSize);
    vObjPos[1] += vSize[1] * 0.5f;
    vsub(v0, vObjPos, vHitmanPos);
    if (v0[1] > -10.0f && v0[1] < 165.0f) {
        vHitmanPos[1] = 0;
        vObjPos[1] = vHitmanPos[1];
        vObjPos[0] -= vHitmanPos[0];
        vObjPos[2] -= vHitmanPos[2];
        float fDist = vlen(vObjPos);
        if (fDist <= 150.0f) {
            fDistY = v0[1];
            return true;
        }
    }
    return false;
}

// 0x00321dd4: ZHitman3::CanSyringe (596 bytes)
bool ZHitman3::CanSyringe(ZHM3Actor *pTarget, ZHM3ItemWeapon *pWeapon) const {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && !pLevelControl->CanHitmanUseSyringe(pWeapon->GetHM3ItemType())) {
        return false;
    }
    if (pTarget->GetNearDeath() || pTarget->IsDead() || pTarget->GetActorSpecies() != eHuman) {
        return false;
    }
    if (pWeapon->GetHM3ItemType() == eHM3CC_Syringe_Anastetic_01 && pTarget->IsUnconscious()) {
        return false;
    }
    if (pTarget->GetBodyPosition() == ZHM3Actor::eUnknown || pTarget->GetBodyPosition() == ZHM3Actor::eSittingDownBar) {
        return false;
    }
    const bool bTargetFacingHitman = ZAbs(pTarget->GetAngleToObject(GetRef())) < 90.0f;
    const bool bHitmanFacingTarget = ZAbs(GetAngleToObject(pTarget->GetRef())) < 90.0f;
    if ((bTargetFacingHitman || !bHitmanFacingTarget) && pTarget->GetBodyPosition() != ZHM3Actor::eLyingDown && !pTarget->IsUnconscious()) {
        return false;
    }
    if (pLevelControl && !pLevelControl->CanHMSyringeTarget(pTarget, pWeapon)) {
        return false;
    }
    if (pTarget->GetBodyPosition() == ZHM3Actor::eLyingDown) {
        M33 mHitman;
        V3 vForwardHitman;
        M33 mTarget;
        V3 vForwardTarget;
        mreset(mHitman);
        GetRootMat(mHitman);
        vcopy(vForwardHitman, mHitman);
        mreset(mTarget);
        pTarget->GetRootMat(mTarget);
        vcopy(vForwardTarget, mTarget);
        if (ZDot(vForwardHitman, vForwardTarget) < 0.0f) {
            return true;
        }
        return false;
    }
    return true;
}

// 0x00322028: ZHitman3::IsHitmanRecognizable (36 bytes)
bool ZHitman3::IsHitmanRecognizable() const {
    if (m_pCurrentSuit) {
        return m_pCurrentSuit->m_eDressQuality != eQualityPerfect;
    }
    return true;
}

// 0x0032204c: ZHitman3::SetAccessoryGeoms (44 bytes)
void ZHitman3::SetAccessoryGeoms(SAccessoryGeom *pAccessoryGeoms) {
    if (pAccessoryGeoms) {
        memcpy(m_aAccessoryGeoms, pAccessoryGeoms, sizeof(m_aAccessoryGeoms));
    }
}

// 0x00322078: ZHitman3::IsClimbingLadderWallOrWindow (92 bytes)
bool ZHitman3::IsClimbingLadderWallOrWindow() const {
    uint32 lType = GetActiveMovementType();
    return lType == HM3MC_CLIMBDRAINPIPE || lType == HM3MC_CLIMBWALL || lType == HM3MC_PULLUPONTOWALL || lType == HM3MC_WALLHUG || lType == HM3MC_CLIMBLADDER;
}

// 0x003220d4: ZHitman3::IsMovementGuideAllowed (96 bytes)
bool ZHitman3::IsMovementGuideAllowed() const {
    if (m_pHumanShieldTarget) {
        return false;
    }
    if (IsDraggingBody()) {
        return false;
    }
    if (m_pCameraControl) {
        ZHM3Camera::ECameraMode mode = m_pCameraControl->GetCurrentCameraMode();
        if (mode == ZHM3Camera::eSniperScopeCamera || mode == ZHM3Camera::eBinocularCamera) {
            return false;
        }
    }
    if (m_CurrentStatusExtended & STATUSEXT_Falling) {
        return false;
    }
    return true;
}

// 0x00322134: ZHitman3::IsOnLadder (44 bytes)
bool ZHitman3::IsOnLadder() const {
    return GetActiveMovementType() == HM3MC_CLIMBLADDER;
}

// 0x00322160: ZHitman3::IsOnDrainPipe (44 bytes)
bool ZHitman3::IsOnDrainPipe() const {
    return GetActiveMovementType() == HM3MC_CLIMBDRAINPIPE;
}

// 0x0032218c: ZHitman3::IsOnWall (44 bytes)
bool ZHitman3::IsOnWall() const {
    return GetActiveMovementType() == HM3MC_CLIMBWALL;
}

// 0x003221b8: ZHitman3::IsOnLedge (44 bytes)
bool ZHitman3::IsOnLedge() const {
    return GetActiveMovementType() == HM3MC_WALLHUG;
}

// 0x003221e4: ZHitman3::IsOnGuide (80 bytes)
bool ZHitman3::IsOnGuide() const {
    bool bOnGuide = false;
    if (IsOnLadder() || IsOnDrainPipe()) {
        bOnGuide = true;
    }
    return bOnGuide;
}

// 0x00322234: ZHitman3::IsOnMovementGuide (92 bytes)
bool ZHitman3::IsOnMovementGuide() const {
    switch (GetActiveMovement()->GetType()) {
    case HM3MC_CLIMBWALL:
    case HM3MC_WALLHUG:
    case HM3MC_CLIMBONTO:
    case HM3MC_PASSOBSTACLE:
    case HM3MC_CLIMBWINDOW:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
    case HM3MC_JUMPBALCONY:
        return true;
    default:
        return false;
    }
}

// 0x00322290: ZHitman3::IsIngameMenusAllowed (116 bytes)
bool ZHitman3::IsIngameMenusAllowed() {
    if (!IsDoingLinkActions()) {
        return true;
    }
    ZMovementBase *pActiveMovement = GetActiveMovement();
    switch (pActiveMovement->GetType()) {
    case HM3MC_CLIMBWALL:
    case HM3MC_WALLHUG:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
        return true;
    default:
        return false;
    }
}

// 0x00322304: ZHitman3::IsFiberwireTightened (52 bytes)
bool ZHitman3::IsFiberwireTightened() const {
    return CurrentLnkActionId() == HITMANACTION_Strangulate;
}

// 0x00322338: ZHitman3::IsOnStairs (20 bytes)
bool ZHitman3::IsOnStairs() const {
    return (m_CurrentStatus & PLAYER_STATUS_StairsMask) != 0;
}

// 0x0032234c: ZHitman3::IsRunning (76 bytes)
bool ZHitman3::IsRunning() const {
    if (GetMovementSpeedPrc() < 0.8f) {
        return false;
    }
    return (m_CurrentStatus & PLAYER_STATUS_MASK_RunMovement) != 0;
}

// 0x00322398: ZHitman3::IsCrouching (72 bytes)
bool ZHitman3::IsCrouching() const {
    bool bCrouching = false;
    if (IsCrouchSneakingMode(true)) {
        bCrouching = (m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion) == 0;
    }
    return bCrouching;
}

// 0x003223e0: ZHitman3::IsSneaking (72 bytes)
bool ZHitman3::IsSneaking() const {
    bool bSneaking = false;
    if (IsCrouchSneakingMode(true)) {
        bSneaking = (m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion) != 0;
    }
    return bSneaking;
}

// 0x00322428: ZHitman3::IsCrouchingMode (52 bytes)
bool ZHitman3::IsCrouchingMode(bool bIncludeForcedMode) const {
    return (m_CurrentStatusExtended & STATUSEXT_Crouching) || (bIncludeForcedMode && (m_CurrentStatusExtended & STATUSEXT_ForceCrouch));
}

// 0x0032245c: ZHitman3::IsSneakingMode (80 bytes)
bool ZHitman3::IsSneakingMode(bool bIncludeForcedMode) const {
    if (bIncludeForcedMode && (m_CurrentStatusExtended & STATUSEXT_ForceCrouch)) {
        return false;
    }
    return ((m_CurrentStatus & PLAYER_STATUS_Sneaking) != 0) || (bIncludeForcedMode && (m_CurrentStatusExtended & STATUSEXT_ForceSneak));
}

// 0x003224ac: ZHitman3::IsCrouchSneakingMode (52 bytes)
bool ZHitman3::IsCrouchSneakingMode(bool bIncludeForcedMode) const {
    return (m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) || (bIncludeForcedMode && (m_CurrentStatusExtended & (STATUSEXT_ForceCrouch | STATUSEXT_ForceSneak)));
}

// 0x003224e0: ZHitman3::CalcIsCrouchingSneakingForced (132 bytes)
void ZHitman3::CalcIsCrouchingSneakingForced() {
    ZHM3MovementPrimaryMove *pPrimaryMove = static_cast<ZHM3MovementPrimaryMove *>(GetMovement(MC_BASEMOVE));
    if (pPrimaryMove->IsForcedSphereDimension() && pPrimaryMove->GetLastValidDimensionStatus() == ZChangeDimensionHelper::eCrouch) {
        AddCurrentStatusExtended(STATUSEXT_ForceCrouch);
    }
    if (pPrimaryMove->IsForcedSphereDimension() && pPrimaryMove->GetLastValidDimensionStatus() == ZChangeDimensionHelper::eSneak) {
        AddCurrentStatusExtended(STATUSEXT_ForceSneak);
    }
}

// 0x00322564: ZHitman3::CalcIsCrouchingSneaking (288 bytes)
void ZHitman3::CalcIsCrouchingSneaking() {
    if (!(m_CurrentStatusExtended & STATUSEXT_CrouchSneaking)) {
        m_CurrentStatusExtended &= ~STATUSEXT_Crouching;
        m_CurrentStatus &= ~PLAYER_STATUS_Sneaking;
        return;
    }
    bool bCrouchSneak = false;
    if (ZGEOM::RefToPtr(m_rNearestFrontEnemy) != 0) {
        if (m_fNearestEnemyFaceHitmanAngle > 135.0f) {
            bCrouchSneak = true;
        }
    }
    if (bCrouchSneak) {
        m_CurrentStatus |= PLAYER_STATUS_Sneaking;
        return;
    }
    bool bInputSneak = false;
    if (!g_pSysInterface->m_bUseGameController) {
        if (ActionCrouchSneak()) {
            bInputSneak = (m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion) != 0;
        }
    }
    if (g_pSysInterface->m_bUseGameController || !bInputSneak) {
        if (m_fMovementSpeedPrc <= 0.8f) {
            m_CurrentStatusExtended |= STATUSEXT_Crouching;
            return;
        }
    }
    m_CurrentStatus |= PLAYER_STATUS_Sneaking;
}

// 0x00322684: ZHitman3::IsDoingLinkActions (124 bytes)
bool ZHitman3::IsDoingLinkActions() {
    switch (GetActiveMovementType()) {
    case HM3MC_CLIMBWALL:
    case HM3MC_WALLHUG:
    case HM3MC_CLIMBONTO:
    case HM3MC_PASSOBSTACLE:
    case HM3MC_CLIMBWINDOW:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
    case HM3MC_DEAD:
    case HM3MC_KILLTARGETLINEUP:
    case HM3MC_JUMPBALCONY:
        return true;
    default:
        if (m_bMountingWallFromBelow) {
            return true;
        }
        return CurrentLnkActionId() != 0;
    }
}

// 0x00322700: ZHitman3::IsRunAllowed (20 bytes)
bool ZHitman3::IsRunAllowed() {
    bool bDraggingBody = (m_CurrentStatus & PLAYER_STATUS_DraggingBody) != 0;
    return !bDraggingBody;
}

// 0x00322714: ZHitman3::IsFirstPersonCameraAllowed (144 bytes)
bool ZHitman3::IsFirstPersonCameraAllowed() const {
    if (!g_iEnableFirstPersonMode) {
        return false;
    }
    switch (CurrentLnkActionId()) {
    case HITMANACTION_ChangeClothesFromBundle:
    case HITMANACTION_ChangeClothesFromBody:
    case HITMANACTION_ThrowItem:
    case HITMANACTION_PickLock:
    case HITMANACTION_HumanShield:
    case HITMANACTION_HumanShieldRelease:
    case 0x10000013:
    case HITMANACTION_ClimbHatch:
    case HITMANACTION_PackUnpackSuitcase:
    case HITMANACTION_BalconyJump:
    case HITMANACTION_PackUnpackRifle:
        return false;
    }
    if (m_pHumanShieldTarget) {
        return false;
    }
    return IsOnMovementGuide() == false;
}

// 0x003227a4: ZHitman3::IsItemToolBox (60 bytes)
bool ZHitman3::IsItemToolBox(ZItem *pItem) {
    EHM3ItemType eItemType = GetItemType(pItem);
    return eItemType == eHM3M03ToolBoxCarpenter || eItemType == eHM3M07ToolboxMechanic;
}

// 0x003227e0: ZHitman3::IsCarryingToolBox (112 bytes)
bool ZHitman3::IsCarryingToolBox() const {
    EHM3ItemType itemType;
    if (!GetLHandItem()) {
        return false;
    }
    itemType = ZHM3ItemTool::GetHM3Type(GetLHandItem());
    if (itemType == eHM3M03ToolBoxCarpenter || itemType == eHM3M07ToolboxMechanic) {
        return true;
    }
    return false;
}

// 0x00322850: ZHitman3::IsCarryingSuitcase (96 bytes)
bool ZHitman3::IsCarryingSuitcase(bool bCheckIsSniperSuitcase) const {
    ZItem *pItem = GetLHandItem();
    if (pItem && IsItemSuitcase(pItem, bCheckIsSniperSuitcase)) {
        return true;
    }
    return false;
}

// 0x003228b0: ZHitman3::IsItemSuitcase (148 bytes)
bool ZHitman3::IsItemSuitcase(ZItem *pItem, bool bCheckIsSniperSuitcase) const {
    switch (GetItemType(pItem)) {
    case eHM3Suitcase:
    case eHM3M07SuitcaseNegotiator:
    case eHM3ContainerBriefcase:
    case eHM3ContainerBriefcaseAfrikaner:
    case eHM3ContainerBriefcaseDiamonds:
    case eHM3ContainerBriefcaseSheik:
    case eHM3EquipSuitcaseFoilPadded:
    case eHM3ContainerSuitcaseWoman:
        return !bCheckIsSniperSuitcase;
    case eHM3M11FlightcaseRifle:
    case eHM3ContainerRifle:
    case eHM3ContainerSuitcaseSniper01:
        return true;
    }
    return false;
}

// 0x00322944: ZHitman3::IsHoldingKnife (108 bytes)
bool ZHitman3::IsHoldingKnife() const {
    EHM3ItemType eType = ZHM3Inventory::GetItemType(GetRHandWeapon());
    switch (eType) {
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Butterfly_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CloseCombatKnife:
    case eHM3CCKnifeStiletto01:
    case eHM3CCKnifeMeatCleaver01:
        return true;
    default:
        return false;
    }
}

// 0x003229b0: ZHitman3::IsHoldingStunGun (92 bytes)
bool ZHitman3::IsHoldingStunGun() const {
    if (GetRHandWeapon()) {
        return ZHM3Inventory::GetItemType(GetRHandWeapon()) == eHM3CC_StunGun_01;
    }
    return false;
}

// 0x00322a0c: ZHitman3::IsWeaponInHands (96 bytes)
bool ZHitman3::IsWeaponInHands() const {
    return GetRHandWeapon() || GetLHandWeapon();
}

// 0x00322a6c: ZHitman3::IsInOutsideLocation (8 bytes)
bool ZHitman3::IsInOutsideLocation() const {
    return m_bIsInOutsideLocation;
}

// 0x00322a74: ZHitman3::IsAutoAimEnabled (40 bytes)
OBM_FN bool ZHitman3::IsAutoAimEnabled() const {
    return m_bAutoAimEnabled || g_lEnableAutoAim != 0;
}

// 0x00322a9c: ZHitman3::IsLockpickingVision (8 bytes)
bool ZHitman3::IsLockpickingVision() {
    return m_ActionState.m_bLockPicking;
}

// 0x00322aa4: ZHitman3::IsCloseCombatActive (96 bytes)
bool ZHitman3::IsCloseCombatActive() const {
    switch (CurrentLnkActionId()) {
    case HITMANACTION_CloseCombatSword:
    case HITMANACTION_CloseCombatKnife:
    case HITMANACTION_CloseCombatHedgeCutter:
    case HITMANACTION_CloseCombatPickAxe:
    case HITMANACTION_CloseCombatFireExtinguisher:
    case HITMANACTION_CloseCombatBaseballBat:
    case HITMANACTION_CloseCombatShovel:
    case HITMANACTION_CloseCombatCaneSword:
        return true;
    default:
        return false;
    }
}

// 0x00322b04: ZHitman3::IsInBinocularMode (20 bytes)
bool ZHitman3::IsInBinocularMode() const {
    return m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eBinocularCamera;
}

// 0x00322b18: ZHitman3::IsReloading (104 bytes)
bool ZHitman3::IsReloading() {
    bool bReloading = false;
    if (CurrentLnkActionId() == LNKACTION_ReloadItem || CurrentLnkActionId() == LNKACTION_ReloadWeapon) {
        bReloading = true;
    }
    return bReloading;
}

// 0x00322b80: ZHitman3::IsReloadingOnProgress (76 bytes)
bool ZHitman3::IsReloadingOnProgress() {
    bool bReloading = false;
    if (IsReloading() || m_bReloadIng) {
        bReloading = true;
    }
    return bReloading;
}

// 0x00322bcc: ZHitman3::DressPropertyIsWeaponsAllowed (444 bytes)
bool ZHitman3::DressPropertyIsWeaponsAllowed() {
    ZItemWeapon *pWeaponRHand = GetRHandWeapon();
    ZItemWeapon *pWeaponLHand = GetLHandWeapon();
    if (!pWeaponRHand) {
        if (!pWeaponLHand) {
            return true;
        }
    } else {
        if (ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3RemoteControl) {
            return true;
        }
        if (ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3CC_FiberWire_01) {
            return true;
        }
    }
    ZHM3HmAs *pSuit = GetCurrentSuit();
    if (!pSuit) {
        return false;
    }
    if (pWeaponRHand) {
        bool bRHandAllowed = false;
        if (&pSuit->m_rtWeaponsAllowed) {
            RefRun RRun;
            pSuit->GetWeaponsAllowed().RunInitNxtRef(&RRun);
            REF rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pAllowedTemplate = ZGEOM::RefToPtr(rRef);
                if (pWeaponRHand && pAllowedTemplate == pWeaponRHand->GetWeaponTemplate()) {
                    bRHandAllowed = true;
                    break;
                }
                rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun);
            }
        }
        if (!bRHandAllowed) {
            return false;
        }
    }
    if (pWeaponLHand) {
        bool bLHandAllowed = false;
        if (&pSuit->m_rtWeaponsAllowed) {
            RefRun RRun;
            pSuit->GetWeaponsAllowed().RunInitNxtRef(&RRun);
            REF rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pAllowedTemplate = ZGEOM::RefToPtr(rRef);
                if (pWeaponLHand && pAllowedTemplate == pWeaponLHand->GetWeaponTemplate()) {
                    bLHandAllowed = true;
                    break;
                }
                rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun);
            }
        }
        if (!bLHandAllowed) {
            return false;
        }
    }
    return true;
}

// 0x00322d88: ZHitman3::OnProjectileHit (668 bytes)
OBM_FN void ZHitman3::OnProjectileHit(SHitInfo *pHitInfo) {
    if (m_CurrentStatus & PLAYER_STATUS_Dead) {
        return;
    }
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(pHitInfo->rWeaponOwner);
    if (!pWeaponOwner || pWeaponOwner == this) {
        return;
    }
    if (m_ttDamageGraceTime > g_pSysInterface->FrameTime) {
        return;
    }
    float fDamage = 0.0f;
    ZHM3Damage *pDamage = reinterpret_cast<ZHM3Damage *>(pHitInfo);
    if (pDamage->GetDamageType() == EXPLOSIVE) {
        fDamage = pDamage->GetBaseDamage();
        if (fDamage < 50.0f) {
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_EXPLOSION_SMALL, 0.0f, 1.0f, false);
        } else {
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_EXPLOSION_LARGE, 0.0f, 1.0f, false);
        }
    } else {
        ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(pHitInfo->rWeapon));
        if (!pWeapon) {
            return;
        }
        ZItemTemplateWeapon *pTW = pWeapon->GetWeaponTemplate();
        if (!pTW) {
            return;
        }
        V3 p0;
        V3 p1;
        zmath::vset(p0, 0.0f, 0.0f, 0.0f);
        zmath::vset(p1, 0.0f, 0.0f, 0.0f);
        pWeaponOwner->GetRootPoint(p0);
        GetRootPoint(p1);
        float fRange = vdist(p0, p1);
        fDamage = pTW->CalcDamage(pWeapon, fRange);
        switch (pTW->GetWeaponType()) {
        case WT_PUMPGUN:
        case WT_SHOTGUN:
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_PROJECTILEHIT_LARGE, 0.0f, 1.0f, false);
            break;
        default:
            SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_PROJECTILEHIT_SMALL, 0.0f, 1.0f, false);
            break;
        }
    }
    sSuitcaseItem suitcaseItem;
    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3ItemVestKevlar, suitcaseItem)) {
        static const float fNormalVest = 0.85f;
        static const float fFlakVest = 0.65f;
        if (m_pCurrentSuit != m_pHMAsHM) {
            if (suitcaseItem.lUpgradeMask & (1 << IU_FLEXIBLE_FLAK_VEST)) {
                fDamage *= fFlakVest;
            }
        } else if (suitcaseItem.lUpgradeMask & ((1 << IU_FLAK_VEST) | (1 << IU_FLEXIBLE_FLAK_VEST))) {
            fDamage *= fFlakVest;
        } else {
            fDamage *= fNormalVest;
        }
    }
    TakeDamage(fDamage, pHitInfo->pColi->cp, pHitInfo->pColi->ln, 0, false);
}

// 0x00323024: ZHitman3::GiveHealth (252 bytes)
void ZHitman3::GiveHealth(float fAmount, bool bAdrenaline) {
    if (fAmount <= 0.0f)
        return;
    if (m_bDeathSequenceActive)
        AbortDeathSequence();
    fAmount = ZMIN(fAmount, m_fHitpointsMax - m_fHitpoints);
    if (fAmount <= 0.0f)
        return;
    m_fHitpoints += fAmount;
    if (bAdrenaline) {
        m_fAdrenalineHitpoints += fAmount;
        m_fAdrenalineTimer = 120.0f;
    }
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->SetHitpoints(static_cast<int32>((m_fHitpoints * 100.0f) / m_fHitpointsMax));
}

// 0x00323120: ZHitman3::UpdateAdrenaline (196 bytes)
void ZHitman3::UpdateAdrenaline() {
    if (m_fAdrenalineHitpoints <= 0.0f) {
        return;
    }
    if (m_fHitpoints <= 1.0f) {
        m_fAdrenalineHitpoints = 0.0f;
        m_fAdrenalineTimer = 0.0f;
        return;
    }
    V1 fDeltaTime = g_pSysInterface->m_fActualTimeDelta;
    if (m_fAdrenalineTimer > 0.0f) {
        m_fAdrenalineTimer -= fDeltaTime;
        return;
    }
    m_fAdrenalineHitpoints -= fDeltaTime;
    m_fHitpoints -= fDeltaTime;
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->SetHitpoints(static_cast<int32>((m_fHitpoints * 100.0f) / m_fHitpointsMax));
    }
}

// 0x003231e4: ZHitman3::OnZHM3Damage (44 bytes)
OBM_FN void ZHitman3::OnZHM3Damage(ZHM3Damage *pDamage) {
    TakeDamage(pDamage->m_fBaseDamage, pDamage->GetHitLocation(), pDamage->GetHitNormal(), 0, false);
}

// 0x00323210: ZHitman3::TakeDamage (480 bytes)
void ZHitman3::TakeDamage(float fDamage, float *vHitLocation, float *vHitNormal, uint32 iForcedBodypart, bool bPunch) {
    if (GetHM3GameData()->GetGUI()->IsMapOpen()) {
        GetHM3GameData()->GetOSD()->ShowMap(false);
    }
    if (m_ActionState.m_bSneaking) {
        m_ActionState.m_bSneaking = false;
        m_CurrentStatus &= ~PLAYER_STATUS_Sneaking;
    }
    if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        DragBody(0);
    }
    SIKBoneCollision col;
    if (!iForcedBodypart) {
        col = GetBoneCollision(vHitLocation, vHitNormal);
    } else {
        col.cBodyPart = iForcedBodypart;
        col.bFront = true;
    }
    if (bPunch) {
        SetHitAnimHandle(GetAnimHandleFromCollision(&col, false, 2));
        SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)->StartHaptic(HE_CLOSECOMBATHIT, 0.0f, 1.0f, false);
    } else {
        SetHitAnimHandle(GetAnimHandleFromCollision(&col, false, 0));
    }
    if (!m_bAllowHeadShotsAgainstHitman && (col.cBodyPart == HITBODYPART_Head || col.cBodyPart == HITBODYPART_Face)) {
        col.cBodyPart = HITBODYPART_Torso1;
    }
    TakeDamageBase(fDamage * GetDamageMultForBone(col.cBodyPart));
}

// 0x003233f0: ZHitman3::TakeDamageBase (536 bytes)
OBM_FN void ZHitman3::TakeDamageBase(float fDamage) {
    if (m_bDeathSequenceActive) {
        return;
    }
    if (!GodMode()) {
        m_fHitpoints -= fDamage;
    }
    int32 iCurrentLevel = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum();
    if (!iCurrentLevel && m_fHitpoints < 2.0f) {
        GetHM3GameData()->GetLevelControl()->HitmanNearDeath();
    }
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetHitpoints(static_cast<int32>(m_fHitpoints * 100.0f / m_fHitpointsMax));
    }
    if (m_fHitpoints < 0.0f && GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetHitpoints(0);
    }
    if (!m_bDeathSequenceActive && m_fHitpoints <= 0.0f) {
        if (m_CurrentStatusExtended & STATUSEXT_InCloset) {
            m_pCameraControl->PopCameraMode(ZHM3Camera::eClosetCamera);
        }
        if (iCurrentLevel && (m_CurrentStatusExtended & STATUSEXT_Falling)) {
            Die(true, false);
        } else {
            ActivateDeathSequence();
        }
        return;
    }
    PlayHitmanSound(0);
    if (m_HitAnimHandle.IsValid() && g_pSysInterface->FrameTime - m_ttLastHitAnimTime > 0.5f) {
        m_ttLastHitAnimTime = g_pSysInterface->FrameTime;
        Animation::Header *pAnimHeader = GetAnimHeaderFromVariation(m_HitAnimHandle);
        if (pAnimHeader && IsCurrentLnkActionTerminated()) {
            ActivateAnim(pAnimHeader, ANIMCON_StopMatching);
        }
    }
}

// 0x00323608: ZHitman3::GetAnimHandleFromCollision (284 bytes)
ZAnimVariationHandle &ZHitman3::GetAnimHandleFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int32 iWeaponType) {
    if (IsCrouching() && (pCol->cBodyPart == HITBODYPART_LeftLeg || pCol->cBodyPart == HITBODYPART_RightLeg)) {
        return HitAnimHandle_TorsoFront;
    }
    switch (pCol->cBodyPart) {
    case HITBODYPART_LeftShoulder:
        if (pCol->bFront) {
            return HitAnimHandle_LeftShoulderFront;
        }
        return HitAnimHandle_LeftShoulderBack;
    case HITBODYPART_Torso0:
    case HITBODYPART_Torso1:
        if (pCol->bFront) {
            return HitAnimHandle_TorsoFront;
        }
        return HitAnimHandle_TorsoBack;
    default:
        return HitAnimHandle_TorsoBack;
    case HITBODYPART_Head:
        if (pCol->bFront) {
            return HitAnimHandle_HeadFront;
        }
        return HitAnimHandle_TorsoBack;
    case HITBODYPART_LeftLeg:
        if (pCol->bFront) {
            return HitAnimHandle_LeftLegFront;
        }
        return HitAnimHandle_LeftLegBack;
    case HITBODYPART_RightShoulder:
        if (pCol->bFront) {
            return HitAnimHandle_RightShoulderFront;
        }
        return HitAnimHandle_RightShoulderBack;
    case HITBODYPART_RightLeg:
        if (pCol->bFront) {
            return HitAnimHandle_RightLegFront;
        }
        return HitAnimHandle_RightLegBack;
    }
}

// 0x00323724: ZHitman3::UpdateHitmanSounds (256 bytes)
void ZHitman3::UpdateHitmanSounds() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    if (m_fBreathTime == 0.0f) {
        return;
    }
    if (m_ttStartBreathTime == 0) {
        m_ttStartBreathTime = g_pSysInterface->FrameTime;
        return;
    }
    if (m_ttStartBreathTime + m_fBreathTime < g_pSysInterface->FrameTime) {
        if (m_bBreathIn) {
            g_pEngineData->m_pRoot->AddSound2d(0);
            m_bBreathIn = false;
        } else {
            g_pEngineData->m_pRoot->AddSound2d(0);
            m_bBreathIn = true;
        }
        m_ttStartBreathTime = 0;
    }
}

// 0x00323824: ZHitman3::IsValidEnemy (104 bytes)
bool ZHitman3::IsValidEnemy(ZGEOM *pEnemy) {
    if (pEnemy && IsGeomType<ZHM3Actor>(pEnemy) && static_cast<ZHM3Actor *>(pEnemy)->m_eActorSpecies == eHuman) {
        return true;
    }
    return false;
}

// 0x0032388c: ZHitman3::PickLockInitialize (252 bytes)
void ZHitman3::PickLockInitialize(ZGEOM *pObject) {
    bSwapBack = false;
    if (GetLHandItem() && !GetLHandWeapon() && !IsCarryingSuitcase(false) && !IsCarryingToolBox()) {
        if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
            SlipLeftHandItem(false);
        }
    }
    EmptyRHand(true);
    if (CheckActionQueueForId(0xb)) {
        bSwapBack = true;
    }
    StartActionPickLock(pObject);
}

// 0x00323988: ZHitman3::PickLockEnd (116 bytes)
void ZHitman3::PickLockEnd() {
    ZItemWeapon *pWeapon = GetLHandWeapon();
    if (pWeapon && bSwapBack) {
        if (!CheckActionQueueForId(LNKACTION_SwapItems)) {
            AddAction(LNKACTION_SwapItems, 0);
        }
    }
    bSwapBack = false;
    SetPickLockDoor(0);
    SetIsLockpicking(false);
}

// 0x003239fc: ZHitman3::LinkActionEnd (132 bytes)
void ZHitman3::LinkActionEnd() {
    ZItemWeapon *pWeapon = GetLHandWeapon();
    if (pWeapon && !GetRHandItem() && bSwapBack) {
        if (!CheckActionQueueForId(LNKACTION_SwapItems)) {
            AddAction(LNKACTION_SwapItems, 0);
        }
    }
    bSwapBack = false;
}

// 0x00323a80: ZHitman3::StartActionPickLock (200 bytes)
void ZHitman3::StartActionPickLock(ZGEOM *pDoor) {
    if (!CheckActionQueueForId(HITMANACTION_PickLock)) {
        DragBody(0);
        ZHitmanActionPickLock *pAction = static_cast<ZHitmanActionPickLock *>(CreateLnkAction(HITMANACTION_PickLock));
        pAction->m_pAnimPickLock = m_pAnimPickLockLoop;
        pAction->m_pAnimPickLockEnd = IsCarryingSuitcase(false) || IsCarryingToolBox() ? m_pAnimPickLockEndSuitcase : m_pAnimPickLockEnd;
        pAction->m_pDoor = pDoor;
        m_pPickLockDoor = pDoor;
        RunLnkAction(pAction);
    }
}

// 0x00323b48: ZHitman3::StartActionPushActor (1128 bytes)
void ZHitman3::StartActionPushActor(ZHM3Actor *pActor, bool bMayFall, int32 iDirection, bool bHumanShieldTarget) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (!CheckCloseCombatPossible(pActor, true)) {
        return;
    }
    if (!pActor->IsInInterruptableState()) {
        return;
    }
    if (IsDragging()) {
        ControlDrop(0);
    }
    if (IsCarryingSuitcase(false)) {
        SlipLeftHandItem(false);
    } else {
        ZItem *pLHItem = GetLHandItem();
        if (pLHItem && !IsDualWeapon(pLHItem)) {
            if (pLHItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
                SlipLeftHandItem(false);
            } else {
                HideLHItemFast();
            }
        }
    }
    bool bFiberWireInRightHand = false;
    bool bLargeItemInRightHand = false;
    if (GetRHandItem()) {
        bFiberWireInRightHand = ZHM3ItemTool::GetHM3Type(GetRHandItem()) == eHM3CC_FiberWire_01 || ZHM3ItemTool::GetHM3Type(GetRHandItem()) == eHM3RemoteBomb || ZHM3ItemTool::GetHM3Type(GetRHandItem()) == eHM3RemoteControl;
        bLargeItemInRightHand = GetRHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE;
    }
    switch (iDirection) {
    case 2: {
        bool bDisarmAllowed = true;
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            bDisarmAllowed = pLevelControl->OnHitmanMayDisarmTarget(pActor) != 0;
        }
        if (pActor->GetRHandWeapon() && bDisarmAllowed) {
            ZHitmanActionCloseCombatDisarmTarget *pAction = static_cast<ZHitmanActionCloseCombatDisarmTarget *>(CreateLnkAction(HITMANACTION_CloseCombatDisarmTarget));
            Header *pAnimNormal = m_pAnimDisarmTakeGun;
            Header *pAnimFast = m_pAnimDisarmTakeGunFast;
            pAction->m_pAnimHitman = pAnimNormal;
            pAction->m_pAnimFastHitman = pAnimFast;
            pAction->m_pTarget = pActor;
            pAction->m_pAnimTarget = pActor->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimDisarmTakeGun);
            pAction->m_szAnimPostStun = "/CloseCombat/Pacify_Ambient_01";
            RunLnkAction(pAction);
            m_pLastCloseCombatStunTarget = pActor;
            if (bFiberWireInRightHand) {
                HideRHItemFast();
            } else {
                SlipRightHandItem(false);
            }
            return;
        }
        if (!IsFirstPersonCamera() && !IsInElevator() && m_pLastCloseCombatStunTarget != pActor) {
            m_pLastCloseCombatStunTarget = pActor;
            ZHitmanActionCloseCombatStunTarget *pAction = static_cast<ZHitmanActionCloseCombatStunTarget *>(CreateLnkAction(HITMANACTION_CloseCombatStunTarget));
            pAction->m_pTarget = pActor;
            pAction->m_pAnimHitman = m_pAnimStunFront;
            pAction->m_pAnimTarget = pActor->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimStunFront);
            pAction->m_szAnimPostStun = "/CloseCombat/Pacify_Ambient_01";
            RunLnkAction(pAction);
            break;
        }
    }
    default: {
        ZHitmanActionPushActor *pAction = static_cast<ZHitmanActionPushActor *>(CreateLnkAction(HITMANACTION_PushActor));
        if (!bMayFall && iDirection >= 2 && iDirection == 2) {
            if (IsFirstPersonCamera()) {
                pAction->m_pAnimPushActor = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Front_Hit_Combo");
                pAction->m_fBlend = 2.0f;
            } else {
                pAction->m_pAnimPushActor = GetAnimHeaderFromHandleName("/CloseCombat/Front_Hit_Combo");
            }
            pActor->m_pSpecialPushAnim = pActor->GetAnimHeaderFromHandleName("/Push/Trip_Front");
        } else {
            pAction->m_pAnimPushActor = m_pAnimPush;
        }
        pAction->m_pActor = pActor;
        pAction->m_bPushHumanShieldTarget = bHumanShieldTarget;
        RunLnkAction(pAction);
        break;
    }
    }
    if (bLargeItemInRightHand) {
        SlipRightHandItem(false);
    }
}
// 0x00323fb0: ZHitman3::StartActionPlaceBomb (428 bytes)
void ZHitman3::StartActionPlaceBomb(ZGEOM *pAnimDestGeom, ZGEOM *pRigGeom, ZItem *pItem, Animation::Header *pAnim, int iCallBackFrame, bool bPickupable, bool bMirror) {
    bSwapBack = false;
    bool bHasWeapInRhand = false;
    ZItem *pLHItem = GetLHandItem();
    ZItem *pRHItem = GetRHandItem();
    if (GetRHandWeapon()) {
        bHasWeapInRhand = GetRHandWeapon() != pItem;
    }
    if (pLHItem == pItem) {
        AddAction(LNKACTION_SwapItems, 0);
    } else if (pRHItem != pItem) {
        if (pRHItem) {
            if (!EmptyRHand(true)) {
                return;
            }
            if (bHasWeapInRhand && CheckActionQueueForId(LNKACTION_SwapItems)) {
                bSwapBack = true;
            }
        }
        AddAction(LNKACTION_GetItemAlt, pItem->GetRef());
    }
    ZHitmanActionPlaceBomb *pAction = static_cast<ZHitmanActionPlaceBomb *>(CreateLnkAction(HITMANACTION_PlaceBomb));
    pAction->SetItem(pItem);
    pAction->SetAnim(pAnim);
    pAction->SetAnimDestGeom(pAnimDestGeom);
    pAction->SetRigGeom(pRigGeom);
    pAction->SetCallBackFrame(iCallBackFrame);
    pAction->SetPickupable(bPickupable);
    pAction->SetMirror(bMirror);
    RunLnkAction(pAction);
}

// 0x0032415c: ZHitman3::StartActionThrowItem (820 bytes)
void ZHitman3::StartActionThrowItem(ZItem *pItem) {
    if (!pItem || CurrentLnkActionId())
        return;
    if (IsItemActionQueued(this))
        return;
    ZHitmanActionThrowItem *pAction = static_cast<ZHitmanActionThrowItem *>(CreateLnkAction(HITMANACTION_ThrowItem));
    Header *pAnimThrow;
    Header *pAnimThrowDown;
    Header *pAnimThrowTighten;
    bool bLeftHandItem = GetLHandItem() == pItem;
    bool bItemLarge = pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE;
    if (IsItemSuitcase(pItem, false)) {
        pAnimThrow = pAnimThrowDown = m_pAnimThrowSuitcase;
        pAction->SetLeftHandThrow(true);
        pAnimThrowTighten = m_pAnimThrowSuitcaseTighten;
    } else if (bLeftHandItem) {
        pAnimThrow = bItemLarge ? m_pAnimThrowSuitcase : m_pAnimThrow;
        pAnimThrowDown = bItemLarge ? m_pAnimThrowSuitcase : m_pAnimThrowLow;
        pAction->SetLeftHandThrow(true);
        pAnimThrowTighten = m_pAnimThrowSuitcaseTighten;
    } else {
        if (GetLHandItem() && GetLHandItem() != pItem) {
            pAnimThrow = m_pAnimThrow;
            pAnimThrowDown = m_pAnimThrowLow;
        } else {
            pAnimThrow = bItemLarge ? m_pAnimThrowSuitcase : m_pAnimThrow;
            pAnimThrowDown = bItemLarge ? m_pAnimThrowSuitcase : m_pAnimThrowLow;
        }
        if (IsHoldingKnife())
            pAnimThrowTighten = m_pAnimKnifeThrowTighten;
        else if (!bItemLarge)
            pAnimThrowTighten = m_pAnimThrowTighten;
        else if (!GetLHandItem() || GetLHandItem() == pItem)
            pAnimThrowTighten = bLeftHandItem ? m_pAnimThrowSuitcaseTighten : m_pAnimThrowTightenBigRightHand;
        else
            pAnimThrowTighten = m_pAnimThrowTighten;
    }
    pAction->SetThrowAnims(pAnimThrow, pAnimThrowDown, pAnimThrowTighten);
    RunLnkAction(pAction);
}

// 0x00324490: ZHitman3::IsThrowingStuff (52 bytes)
bool ZHitman3::IsThrowingStuff() const {
    return CurrentLnkActionId() == HITMANACTION_ThrowItem;
}

// 0x003244c4: ZHitman3::StartActionCloseCombatSword (112 bytes)
void ZHitman3::StartActionCloseCombatSword() {
    if (!CurrentLnkActionId()) {
        EmptyLHand(false, false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
    }
}

// 0x00324534: ZHitman3::StartActionCloseCombatKnife (284 bytes)
void ZHitman3::StartActionCloseCombatKnife() {
    Animation::Header **pAnimHit = m_pAnimKnifeHit01;
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        m_iKnifeCount++;
        if (m_iKnifeCount == 1) {
            pAnimHit = m_pAnimKnifeHit02;
        }
        if (m_iKnifeCount >= 2) {
            m_iKnifeCount = 0;
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatKnife));
        pAction->SetTightenAnim(m_pAnimKnifeTighten[0], m_pAnimKnifeTighten[1]);
        pAction->SetHitAnim(pAnimHit[0], pAnimHit[1]);
        pAction->SetMissAnim(pAnimHit[0], pAnimHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324650: ZHitman3::StartActionCloseCombatHedgeCutter (232 bytes)
void ZHitman3::StartActionCloseCombatHedgeCutter() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatHedgeCutter));
        pAction->SetTightenAnim(m_pAnimHedgeCutterTighten[0], m_pAnimHedgeCutterTighten[1]);
        pAction->SetHitAnim(m_pAnimHedgeCutterHit[0], m_pAnimHedgeCutterHit[1]);
        pAction->SetMissAnim(m_pAnimHedgeCutterMiss);
        RunLnkAction(pAction);
    }
}

// 0x00324738: ZHitman3::StartActionCloseCombatPickAxe (236 bytes)
void ZHitman3::StartActionCloseCombatPickAxe() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatPickAxe));
        pAction->SetTightenAnim(m_pAnimPickAxeTighten[0], m_pAnimPickAxeTighten[1]);
        pAction->SetHitAnim(m_pAnimPickAxeHit[0], m_pAnimPickAxeHit[1]);
        pAction->SetMissAnim(m_pAnimPickAxeHit[0], m_pAnimPickAxeHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324824: ZHitman3::StartActionCloseCombatFireExtinguisher (236 bytes)
void ZHitman3::StartActionCloseCombatFireExtinguisher() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatFireExtinguisher));
        pAction->SetTightenAnim(m_pAnimFireExtinguisherTighten[0], m_pAnimFireExtinguisherTighten[1]);
        pAction->SetHitAnim(m_pAnimFireExtinguisherHit[0], m_pAnimFireExtinguisherHit[1]);
        pAction->SetMissAnim(m_pAnimFireExtinguisherHit[0], m_pAnimFireExtinguisherHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324910: ZHitman3::StartActionCloseCombatBaseballBat (236 bytes)
void ZHitman3::StartActionCloseCombatBaseballBat() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatBaseballBat));
        pAction->SetTightenAnim(m_pAnimBaseballBatTighten[0], m_pAnimBaseballBatTighten[1]);
        pAction->SetHitAnim(m_pAnimBaseballBatHit[0], m_pAnimBaseballBatHit[1]);
        pAction->SetMissAnim(m_pAnimBaseballBatHit[0], m_pAnimBaseballBatHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x003249fc: ZHitman3::StartActionCloseCombatPitchfork (236 bytes)
void ZHitman3::StartActionCloseCombatPitchfork() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatPitchfork));
        pAction->SetTightenAnim(m_pAnimPitchforkTighten[0], m_pAnimPitchforkTighten[1]);
        pAction->SetHitAnim(m_pAnimPitchforkHit[0], m_pAnimPitchforkHit[1]);
        pAction->SetMissAnim(m_pAnimPitchforkHit[0], m_pAnimPitchforkHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324ae8: ZHitman3::StartActionCloseCombatShovel (236 bytes)
void ZHitman3::StartActionCloseCombatShovel() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatShovel));
        pAction->SetTightenAnim(m_pAnimShovelTighten[0], m_pAnimShovelTighten[1]);
        pAction->SetHitAnim(m_pAnimShovelHit[0], m_pAnimShovelHit[1]);
        pAction->SetMissAnim(m_pAnimShovelHit[0], m_pAnimShovelHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324bd4: ZHitman3::StartActionCloseCombatCaneSword (224 bytes)
void ZHitman3::StartActionCloseCombatCaneSword() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatCaneSword));
        pAction->SetTightenAnim(m_pAnimCaneSwordTighten);
        pAction->SetHitAnim(m_pAnimCaneSwordHit);
        pAction->SetMissAnim(m_pAnimCaneSwordHit);
        RunLnkAction(pAction);
    }
}

// 0x00324cb4: ZHitman3::StartActionCloseCombatStungun (236 bytes)
void ZHitman3::StartActionCloseCombatStungun() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatStungun));
        pAction->SetTightenAnim(m_pAnimStungunTighten[0], m_pAnimStungunTighten[1]);
        pAction->SetHitAnim(m_pAnimStungunHit[0], m_pAnimStungunHit[1]);
        pAction->SetMissAnim(m_pAnimStungunHit[0], m_pAnimStungunHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324da0: ZHitman3::StartActionCloseCombatHammer (236 bytes)
void ZHitman3::StartActionCloseCombatHammer() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatHammer));
        pAction->SetTightenAnim(m_pAnimHammerTighten[0], m_pAnimHammerTighten[1]);
        pAction->SetHitAnim(m_pAnimHammerHit[0], m_pAnimHammerHit[1]);
        pAction->SetMissAnim(m_pAnimHammerHit[0], m_pAnimHammerHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324e8c: ZHitman3::StartActionCloseCombatScrewdriver (236 bytes)
void ZHitman3::StartActionCloseCombatScrewdriver() {
    if (!CurrentLnkActionId()) {
        SlipLeftHandItem(false);
        if (IsDraggingBody()) {
            ControlDrop(0);
        }
        ZHitmanActionCloseCombatHit *pAction = static_cast<ZHitmanActionCloseCombatHit *>(CreateLnkAction(HITMANACTION_CloseCombatScrewdriver));
        pAction->SetTightenAnim(m_pAnimScrewdriverTighten[0], m_pAnimScrewdriverTighten[1]);
        pAction->SetHitAnim(m_pAnimScrewdriverHit[0], m_pAnimScrewdriverHit[1]);
        pAction->SetMissAnim(m_pAnimScrewdriverHit[0], m_pAnimScrewdriverHit[1]);
        RunLnkAction(pAction);
    }
}

// 0x00324f78: ZHitman3::StartActionFiberwireSyringe (508 bytes)
void ZHitman3::StartActionFiberwireSyringe(ZHM3ItemWeapon *pWeapon, ZHM3Actor *pTarget) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetActiveMovementType() == HM3MC_KILLTARGETLINEUP) {
        return;
    }
    if (GetLHandItem()) {
        if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) {
            SlipLeftHandItem(true);
        } else {
            EmptyLHand(false, true);
        }
    }
    if (IsDragging()) {
        ControlDrop(0);
    }
    EHM3ItemType eWeaponType = pWeapon->GetHM3ItemType();
    if (eWeaponType == eHM3CC_FiberWire_01) {
        ZHitmanActionStrangulate *pAction = new ZHitmanActionStrangulate(this, pWeapon->GetItemTemplate());
        pAction->SetAnimStrangulate(m_pAnimGarrot_01);
        pAction->SetAnimTighten(m_pAnimUpperBodyTightenGarrot01);
        pAction->SetAnimTightenCrouch(m_pAnimUpperBodyTightenGarrotCrouch);
        pAction->SetAnimMiss(m_pAnimUpperBodyMissGarrot);
        RunLnkAction(pAction);
    } else if (eWeaponType == eHM3CC_Syringe_Anastetic_01 || eWeaponType == eHM3CC_Syringe_Laxative_01 || eWeaponType == eHM3CC_Syringe_Poison_01 || eWeaponType == eHM3CC_Syringe_HeartAttack_01 || eWeaponType == eHM3FoodAphrodiciac) {
        RunLnkAction(new ZHitmanActionSyringe(this, pWeapon, pTarget));
    }
}

// 0x00325174: ZHitman3::GetAnimStrangle (320 bytes)
Animation::Header *ZHitman3::GetAnimStrangle(const char **szAnimVictim, ZHM3Actor *pTarget) {
    Animation::Header *pAnimGarrot;
    if (pTarget && !striwcmp(pTarget->Parent()->Name(), "assassincostumemale*")) {
        *szAnimVictim = "/Die/Knife_Costume";
        return m_pAnimGarrot_Costume;
    }
    if (CheckGeometryInFront(false)) {
        *szAnimVictim = "/Die/Garotte_02";
        return m_pAnimGarrot_02;
    }
    if (CheckGeometryInFront(true)) {
        *szAnimVictim = "/Die/Garotte_01";
        return m_pAnimGarrot_01;
    }
    switch (m_iStrangleCount) {
    case 0:
        pAnimGarrot = m_pAnimGarrot_01;
        *szAnimVictim = "/Die/Garotte_01";
        break;
    case 1:
        pAnimGarrot = m_pAnimGarrot_02;
        *szAnimVictim = "/Die/Garotte_02";
        break;
    case 2:
        if (!CheckGeometryOnSide(true, false)) {
            pAnimGarrot = m_pAnimGarrot_03;
            *szAnimVictim = "/Die/Garotte_03";
        } else {
            pAnimGarrot = m_pAnimGarrot_01;
            *szAnimVictim = "/Die/Garotte_01";
        }
        break;
    }
    if (++m_iStrangleCount >= 3) {
        m_iStrangleCount = 0;
    }
    return pAnimGarrot;
}

// 0x003252b4: ZHitman3::CheckGeometryInFront (480 bytes)
bool ZHitman3::CheckGeometryInFront(bool bBehind) {
    float fCheckLength = 100.0f;
    float fStartPosZLength = 25.0f;
    if (bBehind) {
        fCheckLength = -100.0f;
        fStartPosZLength = -25.0f;
    }
    COLI coli;
    zmath::vset(coli.lp, 0.0f, 20.0f, -fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, 0.0f, 0.0f, -fCheckLength);
    GetRootVect(coli.ln);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    if (bColi) {
        return true;
    }
    zmath::vset(coli.lp, 0.0f, 50.0f, -fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, 0.0f, 0.0f, -fCheckLength);
    GetRootVect(coli.ln);
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    if (bColi) {
        return true;
    }
    zmath::vset(coli.lp, 0.0f, 80.0f, -fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, 0.0f, 0.0f, -fCheckLength);
    GetRootVect(coli.ln);
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    return bColi != false;
}

// 0x00325494: ZHitman3::CheckGeometryOnSide (568 bytes)
bool ZHitman3::CheckGeometryOnSide(bool bRight, bool bDiagonal) {
    float fCheckLength = 100.0f;
    if (bDiagonal) {
        fCheckLength = 141.0f;
    }
    float fCheckZLength = 0.0f;
    float fStartPosZLength = fCheckZLength;
    float fStartPosXLength = 25.0f;
    if (bDiagonal) {
        fStartPosZLength = 17.675f;
        fStartPosXLength = fStartPosZLength;
        float fCos45 = 0.707f;
        fCheckLength *= fCos45;
        fCheckZLength = fCheckLength;
    }
    if (bRight) {
        fCheckLength = -fCheckLength;
        fStartPosXLength = -fStartPosXLength;
        fStartPosZLength = -fStartPosZLength;
        fCheckZLength = -fCheckZLength;
    } else if (bDiagonal) {
        fStartPosZLength = -fStartPosZLength;
        fCheckZLength = -fCheckZLength;
    }
    COLI coli;
    zmath::vset(coli.lp, fStartPosXLength, 20.0f, fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, fCheckLength, 0.0f, fCheckZLength);
    GetRootVect(coli.ln);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    if (bColi) {
        return true;
    }
    zmath::vset(coli.lp, fStartPosXLength, 50.0f, fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, fCheckLength, 0.0f, fCheckZLength);
    GetRootVect(coli.ln);
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    if (bColi) {
        return true;
    }
    zmath::vset(coli.lp, fStartPosXLength, 80.0f, fStartPosZLength);
    GetRootPoint(coli.lp);
    zmath::vset(coli.ln, fCheckLength, 0.0f, fCheckZLength);
    GetRootVect(coli.ln);
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    return bColi != false;
}

// 0x003256cc: ZHitman3::CheckCloseCombatPossible (456 bytes)
bool ZHitman3::CheckCloseCombatPossible(ZHM3Actor *pActor, bool bUseChkLineColiCheck) {
    if (pActor->GetNearDeath()) {
        return false;
    }
    V3 vHitman;
    V3 vTarget;
    vzero(vHitman);
    GetRootPoint(vHitman);
    vzero(vTarget);
    pActor->GetRootPoint(vTarget);
    PF4::ZLocation vPF4Hitman;
    if (m_pkBoid->m_pMetaNode->GetLocation().Inside()) {
        V2 v2Target;
        v2Target[0] = vTarget[0];
        v2Target[1] = vTarget[2];
        float fMaxDist = vdist(vHitman, vTarget) * 2.0f;
        V3 vHitline[2];
        V3 vDummy;
        bool bHitWall;
        PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
        pf->FindWallIntersection(m_pkBoid->m_pMetaNode->GetLocation(), v2Target, fMaxDist, vHitline, vDummy, bHitWall, 0, false, false);
        if (!bHitWall) {
            return true;
        }
    }
    if (bUseChkLineColiCheck) {
        COLI coli;
        v3copy(coli.lp, vHitman);
        vsub(coli.ln, vTarget, vHitman);
        coli.lp[1] += 50.0f;
        return !g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
    }
    return false;
}

// 0x00325894: ZHitman3::StartActionPlayAnim (124 bytes)
void ZHitman3::StartActionPlayAnim(Animation::Header *pAnim, int32 nAnimFlags) {
    ZHitmanActionPlayAnim *pAction = new ZHitmanActionPlayAnim(this);
    pAction->m_pAnim = pAnim;
    pAction->m_nAnimFlags = nAnimFlags;
    RunLnkAction(pAction);
}

// 0x00325910: ZHitman3::StartActionSyringeOnItem (192 bytes)
void ZHitman3::StartActionSyringeOnItem(ZHM3ItemWeapon *pWeapon, ZHM3Item *pItem, float fDistY) {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && !pLevelControl->CanHMSyringeItem(pItem, pWeapon)) {
        return;
    }
    ZHitmanActionSyringe *pAction = new ZHitmanActionSyringe(this, pWeapon, pItem, fDistY);
    RunLnkAction(pAction);
}

// 0x003259d0: ZHitman3::StartActionActivateRemoteBomb (772 bytes)
void ZHitman3::StartActionActivateRemoteBomb() {
    if (CurrentLnkActionId()) {
        return;
    }
    if (m_pTriggerBombAnim) {
        UpdateLastAttackTime();
        ActivateAnim(m_pTriggerBombAnim, ANIMCON_StopMatching);
    }
    float fTriggerBombDistance = 2500.0f;
    sSuitcaseItem suitcaseItem;
    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3RemoteControl, suitcaseItem) && (suitcaseItem.lUpgradeMask & (1 << IU_ENHANCED_BOMB_REMOTE))) {
        fTriggerBombDistance = 5000.0f;
    }
    if (!m_PlantedBombs.Count()) {
        return;
    }
    ZStackArrayPlantedBombs::iterator it;
    for (it = m_PlantedBombs.begin(); it != m_PlantedBombs.end(); it++) {
        ZHM3ItemBomb *pBomb = *it;
        M33 m0;
        V3 v0;
        V3 p0;
        v3copy(p0, pBomb->m_pBaseGeom->m_vCen);
        if (pBomb->GetItemOwner() && IsGeomType<ZHM3Actor>(pBomb->GetItemOwner())) {
            ZHM3Actor *pOwner = static_cast<ZHM3Actor *>(pBomb->GetItemOwner());
            if (pOwner->GetLHandItem() != pBomb && pOwner->GetRHandItem() != pBomb) {
                pOwner->GetRootTM(m0, v0);
            } else {
                pBomb->GetMainItemRootTM(m0, v0);
            }
        } else {
            pBomb->GetMainItemRootTM(m0, v0);
        }
        vmmul(p0, m0);
        vadd(p0, v0);
        GetLocalPoint(p0);
        if (vlen(p0) <= fTriggerBombDistance) {
            SendCommandRecursive((*it)->GetRef(), g_pEngineData->RegisterZMsg("HM3ExplodeBomb", 0, 0, 0), 0);
            m_PlantedBombs.RemoveAt(m_PlantedBombs.GetIndex(it));
            return;
        }
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->AddInfo("AllLevels/Info/BombDistance", true);
        }
    }
}

// 0x00325cd4: ZHitman3::RemoveBombFromArmedArray (152 bytes)
void ZHitman3::RemoveBombFromArmedArray(ZHM3ItemBomb *pBomb) {
    if (m_PlantedBombs.Count()) {
        for (ZStackArrayPlantedBombs::iterator it = m_PlantedBombs.begin(); it != m_PlantedBombs.end(); it++) {
            ZHM3ItemBomb *pCurBomb = *it;
            if (pCurBomb == pBomb) {
                m_PlantedBombs.erase(it);
                return;
            }
        }
    }
}

// 0x00325d6c: ZHitman3::IsThereAnyPlantedBomb (12 bytes)
bool ZHitman3::IsThereAnyPlantedBomb() {
    return m_PlantedBombs.m_lNrEntries != 0;
}

// 0x00325d78: ZHitman3::StartActionHumanShield (372 bytes)
void ZHitman3::StartActionHumanShield(ZHM3Actor *pTarget) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetLHandWeapon() && IsDualWeapon(GetLHandWeapon())) {
        DualWeaponsUnEquipLeft(GetLHandWeapon(), true);
    } else if (IsDragging()) {
        ControlDrop(0);
    } else if (GetLHandItem()) {
        if (!GetLHandItem()->GetItemTemplate()->GetItemSize()) {
            HideLHItemFast();
        } else {
            SlipLeftHandItem(false);
        }
    }
    ZHitmanActionHumanShield *pAction = static_cast<ZHitmanActionHumanShield *>(CreateLnkAction(HITMANACTION_HumanShield));
    pAction->SetAnim(m_pAnimHumanShieldGrab);
    pAction->SetTarget(pTarget);
    RunLnkAction(pAction);
}

// 0x00325eec: ZHitman3::StartActionHumanShieldRelease (128 bytes)
void ZHitman3::StartActionHumanShieldRelease() {
    if (CurrentLnkActionId() != 0) {
        return;
    }
    SetHumanShieldAimModeActive(false);
    ZHitmanActionHumanShieldRelease *pAction = static_cast<ZHitmanActionHumanShieldRelease *>(CreateLnkAction(HITMANACTION_HumanShieldRelease));
    pAction->SetAnim(m_pAnimHumanShieldRelease);
    RunLnkAction(pAction);
}

// 0x00325f6c: ZHitman3::StartActionSuitcase (168 bytes)
void ZHitman3::StartActionSuitcase(ZItem *pItem) {
    if (!CurrentLnkActionId()) {
        AddAction(4, pItem->GetRef());
        RunLnkAction(new ZHitmanActionSuitcase(this, pItem, m_pAnimSuitcaseRetrieve, true));
    }
}

// 0x00326014: ZHitman3::StartActionHideWeapon (172 bytes)
void ZHitman3::StartActionHideWeapon(ZItemWeapon *pWeapon) {
    if (CurrentLnkActionId() != 0) {
        return;
    }
    ZItem *pItem = GetRHandItem();
    ZHitmanActionHideWeapon *pAction = static_cast<ZHitmanActionHideWeapon *>(CreateLnkAction(HITMANACTION_HideWeapon));
    pAction->SetItemContainer(static_cast<ZItemContainer *>(pItem));
    pAction->SetItem(pWeapon);
    pAction->SetAnim(GetAnimHeaderFromVariation(m_pPickupItemRight));
    RunLnkAction(pAction);
}

// 0x003260c0: ZHitman3::StartActionPackUnpackSuitcase (628 bytes)
void ZHitman3::StartActionPackUnpackSuitcase(ZHM3ItemContainer *pItemContainer, ZHM3ItemWeapon *pWeapon, bool bPack) {
    if (!bPack) {
        if (GetRHandItem()) {
            if (GetRHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                if (!CheckActionQueueForId(LNKACTION_PutItemAlt))
                    EmptyRHand(false);
            } else {
                SlipRightHandItem(false);
            }
        }
    } else if (GetLHandItem() && GetLHandItem() != pWeapon) {
        if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
            if (!CheckActionQueueForId(LNKACTION_PutItem))
                EmptyLHand(false, false);
        } else {
            SlipLeftHandItem(false);
        }
    }
    if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CustomSniper) {
        ZHitmanActionPackUnpackSuitcase *pAction = static_cast<ZHitmanActionPackUnpackSuitcase *>(CreateLnkAction(HITMANACTION_PackUnpackSuitcase));
        pAction->m_pAnim = bPack ? m_pAnimSuitcasePack : m_pAnimSuitcaseRetrieve;
        pAction->m_bPackSuitcase = bPack;
        pAction->m_pWeapon = pWeapon;
        pAction->m_pSuitcase = pItemContainer;
        pAction->SetInitialCrouching(ActionCrouchSneak());
        pAction->m_pCutsequence = bPack ? m_pSuitcasePackSniper : m_pSuitcaseUnpackSniper;
        RunLnkAction(pAction);
    } else {
        ZHitmanActionPackUnpackRifle *pAction = static_cast<ZHitmanActionPackUnpackRifle *>(CreateLnkAction(HITMANACTION_PackUnpackRifle));
        pAction->m_pAnim = bPack ? m_pPackRifle : m_pUnPackRifle;
        pAction->m_bPackSuitcase = bPack;
        pAction->m_pWeapon = pWeapon;
        pAction->m_pSuitcase = pItemContainer;
        pAction->SetInitialCrouching(ActionCrouchSneak());
        pAction->m_pCutsequence = bPack ? m_pPackFlightCase : m_pUnPackFlightCase;
        RunLnkAction(pAction);
    }
}

// 0x00326334: ZHitman3::DetachItemFromRightHand (80 bytes)
bool ZHitman3::DetachItemFromRightHand(ZItem *pItem) {
    AttachRHandItem(0);
    return DetachItemFromHitman(pItem);
}

// 0x00326384: ZHitman3::DetachItemFromLeftHand (80 bytes)
bool ZHitman3::DetachItemFromLeftHand(ZItem *pItem) {
    AttachLHandItem(0);
    return DetachItemFromHitman(pItem);
}

// 0x003263d4: ZHitman3::DetachItemFromHitman (152 bytes)
bool ZHitman3::DetachItemFromHitman(ZItem *pItem) {
    OnReleaseItemFromHands(pItem);
    pItem->SetItemOwner(0, GetOwner(false), true, true);
    pItem->SetState(IS_NORMAL, 0);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->ActionDropItem(pItem);
    return true;
}

// 0x0032646c: ZHitman3::AttachItemToRightHand (120 bytes)
bool ZHitman3::AttachItemToRightHand(ZItem *pItem) {
    AttachItemToHand(GetRHand(), pItem->GetRef());
    return AttachItemToHitman(pItem);
}

// 0x003264e4: ZHitman3::AttachItemToLeftHand (120 bytes)
bool ZHitman3::AttachItemToLeftHand(ZItem *pItem) {
    AttachItemToHand(GetLHand(), pItem->GetRef());
    return AttachItemToHitman(pItem);
}

// 0x0032655c: ZHitman3::AttachItemToHitman (84 bytes)
bool ZHitman3::AttachItemToHitman(ZItem *pItem) {
    pItem->SetState(IS_SHOW, 0);
    pItem->SetState(IS_NORMAL, 0);
    return true;
}

// 0x003265b0: ZHitman3::ControlHands (284 bytes)
void ZHitman3::ControlHands() {
    if (IsInCutsequence()) {
        return;
    }
    if (m_CurrentStatusExtended & STATUSEXT_Falling) {
        return;
    }
    GetRHandItem();
    GetLHandItem();
    ControlWeaponUse();
    ControlWeapon();
    ControlRecoil();
    if (m_bFireLock && !m_bFireWeapon) {
        if (!GetRHandItem() || (GetRHandItem() && CurrentLnkActionId() && !m_AimTarget.IsEnabled())) {
            m_bFireLock = false;
        }
    }
}

// 0x003266cc: ZHitman3::GetAttachedGeomMatPos (148 bytes)
bool ZHitman3::GetAttachedGeomMatPos(const ZBaseGeom *pBaseGeom, float *m0, float *p0) const {
    if (CameraControl()->GetCurrentCameraMode() != ZHM3Camera::eSniperScopeCamera && CameraControl()->GetCurrentCameraMode() != ZHM3Camera::eBinocularCamera) {
        if (!ZLNKOBJ::GetAttachedGeomMatPos(pBaseGeom, m0, p0)) {
            return false;
        }
    } else {
        CameraControl()->m_pBaseGeom->GetRootTM(m0, p0);
        GetLocalMatPos(m0, p0);
    }
    return true;
}

// 0x00326760: ZHitman3::OnlyVerticalAim (8 bytes)
bool ZHitman3::OnlyVerticalAim() const {
    return false;
}

// 0x00326768: ZHitman3::GetFirstPersonAimAnim (168 bytes)
Animation::Header *ZHitman3::GetFirstPersonAimAnim() const {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        return 0;
    }
    switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER:
        if (GetLHandWeapon()) {
            return m_pAnimFirstPersonAim2Guns;
        }
        return m_pAnimFirstPersonAimGun;
    case WT_SUBMACHINEGUN:
        return m_pAnimFirstPersonAimRifle;
    case WT_MACHINEGUN:
        return m_pAnimFirstPersonAimRifle;
    case WT_RIFLE:
        return m_pAnimFirstPersonAimRifle;
    case WT_PUMPGUN:
        return m_pAnimFirstPersonAimRifle;
    case WT_SHOTGUN:
        return m_pAnimFirstPersonAimRifle;
    case WT_ROCKETLAUNCHER:
        return m_pAnimFirstPersonAimRifle;
    default:
        return m_pAnimFirstPersonAimRifle;
    }
}

// 0x00326810: ZHitman3::GetAimAnim (428 bytes)
Animation::Header *ZHitman3::GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags) {
    *pRecoil = 0;
    extraFlags = 0;
    if (GetHumanShieldTarget()) {
        extraFlags = Animation::eAimNoLeftArmCor;
        *pRecoil = m_pAnimAimAnimHumanShieldRecoil;
        return m_pAnimAimAnimHumanShield;
    }
    if (IsDualWeaponInBothHands()) {
        if (static_cast<ZHM3ItemWeaponCustom *>(GetRHandWeapon())->IsUpgradeInList(UT_FullAuto)) {
            *pRecoil = m_pAnim1StCHBDualRecoilAuto;
        } else {
            *pRecoil = m_pDualWeaponRecoilAnim;
        }
        return m_pDualWeaponAimAnim;
    }
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        return 0;
    }
    if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CustomSMG && !static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->IsUpgradeInList(UT_ShortBarrel)) {
        *pRecoil = m_pAnim1StRecoilCustomSMGNoUpgrade;
        return m_pAnim1StHoldCustomSMGNoUpgrade;
    }
    if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CustomMG && static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->IsUpgradeInList(UT_PistolGrip)) {
        *pRecoil = m_pAnim1StRecoilCustomAssaultUpgrade;
        return m_pAnim1StHoldCustomAssaultUpgrade;
    }
    ZHM3ItemTemplateWeapon *wt = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetWeaponTemplate());
    ZAnimVariationHandle ah = wt->Get1stPersonRecoilId();
    if (ah.IsValid()) {
        *pRecoil = GetAnimHeaderFromVariation(ah);
    }
    ah = wt->Get1stPersonAimId();
    if (ah.IsValid()) {
        return GetAnimHeaderFromVariation(ah);
    }
    return ZLNKWHANDS::GetAimAnim(pRecoil, extraFlags);
}

// 0x003269bc: ZHitman3::GetCameraOrientation (140 bytes)
void ZHitman3::GetCameraOrientation(float *m, float *p) {
    ZHM3CameraBase *pCamera = CameraControl()->GetCurrentCamera();
    mcpy(m, pCamera->CameraGeom()->m_pBaseGeom->m_mMat);
    V3 cameraPosition;
    vzero(cameraPosition);
    pCamera->GetCameraPos(cameraPosition);
    vcopy(p, cameraPosition);
}

// 0x0046276c: ZHitman3::IsLockpicking (32 bytes)
#if defined(OPENBLOOD_TARGET_PS2)
inline
#endif
    bool ZHitman3::IsLockpicking() {
    return CheckActionQueueForId(HITMANACTION_PickLock);
}

// 0x00326a48: ZHitman3::GetCurrentUBAnim (4420 bytes)
void ZHitman3::GetCurrentUBAnim(Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc) {
    Animation::Header *pMovementSpecificUBAnim;
    ZItem *pRHandItem;
    ZItem *pLHandItem;
    EHM3ItemType eRHandType;
    EHM3ItemType eLHandType;
    bool bHideAnimAdded;
    ZItemWeapon *pWeapon;
    Animation::Header *pLevelSpecificUBAnim;

    pAnimHeader[1] = 0;
    if (GetLHandItem() && ZHM3ItemTool::GetHM3Type(GetLHandItem()) == eHM3Binoculars) {
        *pAnimHeader = m_pHoldBinoculars;
        return;
    }
    if (GetActiveMovement() && (pMovementSpecificUBAnim = GetActiveMovement()->GetCurrentUBAnim(pFrameControl)) != 0) {
        *pAnimHeader = pMovementSpecificUBAnim;
        return;
    }
    if (GetActiveMovement()) {
        switch (GetActiveMovementType()) {
        case HM3MC_FALL: {
            ZMovementBase *pMovement = GetActiveMovement();
            if (pMovement && g_pSysInterface->FrameTime > static_cast<float>(static_cast<ZHM3MovementFall *>(pMovement)->m_fFallingTime) + 0.1f) {
                *pAnimHeader = 0;
                return;
            }
            break;
        }
        case HM3MC_HUMANSHIELD:
            *pAnimHeader = 0;
            return;
        }
    }
    if (GetHM3GameData()->GetLevelControl() && (pLevelSpecificUBAnim = GetHM3GameData()->GetLevelControl()->HitmanGetCurrentUBAnim(pFrameControl)) != 0) {
        *pAnimHeader = pLevelSpecificUBAnim;
        return;
    }
    pRHandItem = GetRHandItem();
    pLHandItem = GetLHandItem();
    eRHandType = ZHM3Inventory::GetItemType(pRHandItem);
    eLHandType = ZHM3Inventory::GetItemType(pLHandItem);
    if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        if (!pRHandItem)
            return;
        if (!IsGeomType<ZItemWeapon>(pRHandItem))
            return;
        *pAnimHeader = m_pAnimDragBodyLeftHand;
        *pFrameControl = ANIMCON_Priority2;
        return;
    }
    if (IsFirstPersonCamera() && pLHandItem && !IsCarryingSuitcase(false) && GetRHandWeapon() && GetRHandWeapon()->GetWeaponTemplate()->GetItemHands() == IH_TWOHANDED) {
        *pAnimHeader = m_pAnimHoldSuitcase;
        *pFrameControl = ANIMCON_Priority2;
        return;
    }
    if (IsAiming() && !IsFirstPersonCamera() && GetRHandWeapon() && GetRHandWeapon()->GetItemTemplate()->GetItemHands() == IH_ONEHANDED && !GetLHandItem()) {
        *pFrameControl = ANIMCON_Priority2;
        if (IsCrouchSneakingMode(true)) {
            SetBoneFrameBlend(m_pAnimUBStrechArmWhileAiming, 0.5f, 0.12f, false, ANIMCON_CustomBlend | ANIMCON_Priority2);
            *pAnimHeader = 0;
            return;
        }
        *pAnimHeader = m_pAnimUBStrechArmWhileAiming;
        return;
    }
    bHideAnimAdded = false;
    if (pRHandItem && IsGeomType<ZItemWeapon>(pRHandItem) && !IsDualWeaponInBothHands() && !IsOnGuide() && !IsDoingLinkActions() && !IsAiming() && !IsFirstPersonCamera() && static_cast<ZItemWeapon *>(pRHandItem)->GetWeaponTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
        if (GetUBAnimHideWeaponFromActors(static_cast<ZItemWeapon *>(pRHandItem), pAnimHeader, pFrameControl, fDualFrameBlendPrc)) {
            pAnimHeader[1] = *pAnimHeader;
            bHideAnimAdded = true;
        } else {
            pAnimHeader[1] = 0;
        }
        *pAnimHeader = 0;
    }
    if (pLHandItem) {
        if (IsGeomType<ZHM3ItemContainer>(pLHandItem) && IsCarryingSuitcase(false)) {
            if (IsReloading()) {
                *pAnimHeader = 0;
                return;
            }
            if (IsFirstPersonCamera() && GetRHandWeapon()) {
                *pFrameControl = ANIMCON_Priority2;
                *pAnimHeader = m_pAnimHoldSuitcase;
                if (pRHandItem) {
                    if (eRHandType >= eHM3CC_Syringe_Anastetic_01 && eRHandType <= eHM3CC_Syringe_Poison_01 && !CurrentLnkActionId() && !IsOnMovementGuide())
                        pAnimHeader[1] = m_pAnimSyringeHold[IsFirstPersonCamera() != 0];
                }
                return;
            }
            if (IsAiming() && !IsFirstPersonCamera() && GetRHandWeapon() && GetRHandWeapon()->GetItemTemplate()->GetItemHands() == IH_ONEHANDED) {
                *pFrameControl = ANIMCON_Priority2;
                if (IsCrouchSneakingMode(true)) {
                    SetBoneFrameBlend(m_pAnimHoldSuitcase, 0.5f, 0.12f, false, ANIMCON_CustomBlend | ANIMCON_Priority2);
                    *pAnimHeader = 0;
                    return;
                }
                *pAnimHeader = m_pAnimHoldSuitcase;
                return;
            }
            switch (GetActiveMovementType()) {
            case HM3MC_CLIMBWALL:
            case HM3MC_WALLHUG:
            case HM3MC_CLIMBLADDER:
            case HM3MC_CLIMBDRAINPIPE:
            case HM3MC_JUMPBALCONY:
                return;
            default:
                if (CurrentLnkActionId() == HITMANACTION_ThrowItem)
                    return;
                if (!IsLockpicking() && !IsCrouchSneakingMode(true)) {
                    *pFrameControl = ANIMCON_Priority2;
                    if (IsOnDrainPipe())
                        *pAnimHeader = m_pAnimHoldSuitcaseDrainPipe;
                    else
                        *pAnimHeader = IsRunning() ? m_pAnimHoldSuitcaseRun : m_pAnimHoldSuitcase;
                }
                if (IsCrouchingMode(true)) {
                    *pAnimHeader = m_pAnimHoldSuitcaseCrouch;
                    *pFrameControl = ANIMCON_Priority2;
                    return;
                }
                if (IsSneakingMode(true)) {
                    *pAnimHeader = m_pAnimHoldSuitcaseSneak;
                    *pFrameControl = ANIMCON_Priority2;
                    return;
                }
                return;
            }
        } else if (IsGeomType<ZItemWeapon>(pLHandItem) && static_cast<ZItemWeapon *>(pLHandItem)->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
            if (IsCrouchSneakingMode(true)) {
                *pAnimHeader = 0;
                return;
            }
            if (!CheckActionQueueForId(LNKACTION_SwapItems) && !CheckActionQueueForId(HITMANACTION_ThrowItem)) {
                if (IsOnMovementGuide())
                    return;
                *pAnimHeader = m_pAnimUpperBodyHoldRifleLefthand;
                *pFrameControl = ANIMCON_Priority2;
                return;
            }
        }
        if (IsGeomType<ZItemWeapon>(pLHandItem) && CheckActionQueueForId(HITMANACTION_PickLock)) {
            *pAnimHeader = m_pAnimUpperBodyHoldRifleLefthand;
            *pFrameControl = ANIMCON_Priority2;
            return;
        }
    }
    if (pRHandItem) {
        if (IsGeomType<ZItemWeapon>(pRHandItem) && static_cast<ZItemWeapon *>(pRHandItem)->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
            if (IsCrouchSneakingMode(true)) {
                *pAnimHeader = 0;
                return;
            }
        }
        if (eRHandType == eHM3CCScrewdriver01 || eRHandType == eHM3CC_Screwdriver_Used_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimScrewdriverHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType == eHM3CC_PitchFork_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimPitchforkHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType == eHM3CC_HedgeCutter_01 || eRHandType == eHM3CC_HedgeCutter_Used_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimHedgeCutterHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType == eHM3CCHammer || eRHandType == eHM3CC_Hammer_Used_01 || eRHandType == eHM3RemoteControl) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimHammerHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType >= eHM3CC_Syringe_Anastetic_01 && eRHandType <= eHM3CC_Syringe_Poison_01 && !CurrentLnkActionId() && !IsOnMovementGuide() && !bHideAnimAdded) {
            *pAnimHeader = m_pAnimSyringeHold[IsFirstPersonCamera() != 0];
            return;
        }
        if (eRHandType == eHM3CC_BaseballBat_01 || eRHandType == eHM3CC_BaseballBat_Used_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimUBBaseballBatHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType == eHM3CC_PickAxe_01 || eRHandType == eHM3CC_PickAxe_Used_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimPickAxeHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
        if (eRHandType == eHM3CCShovel || eRHandType == eHM3CC_Shovel_Used_01) {
            if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
                *pAnimHeader = m_pAnimShovelHold[IsFirstPersonCamera() != 0];
                return;
            }
        }
    }
    if ((pRHandItem && eRHandType == eHM3CCSwordCane02) || eRHandType == eHM3CC_Sword_Cane_01 || eRHandType == eHM3CC_Sword_Cane_03) {
        if (!CurrentLnkActionId() && !IsOnMovementGuide()) {
            *pAnimHeader = m_pAnimCaneSwordHold;
            return;
        }
    }
    if (CurrentLnkActionId() == LNKACTION_ReloadWeapon || CurrentLnkActionId() == LNKACTION_ReloadItem) {
        if (static_cast<ZActionReloadItem *>(m_pActionDispatcher->m_pCurrentAction)->GetStartTime() <= g_pSysInterface->FrameTime)
            return;
    }
    pWeapon = GetRHandWeapon();
    if (pWeapon && !IsOnGuide() && !IsDoingLinkActions() && !IsAiming() && !GetLHandItem()) {
        if (IsHoldingKnife() && !bHideAnimAdded && CurrentLnkActionId() != HITMANACTION_CloseCombatKnife && GetActiveMovementType() != HM3MC_KILLTARGETLINEUP && !IsOnMovementGuide()) {
            *pAnimHeader = m_pAnimKnifeHold[IsFirstPersonCamera() != 0];
            return;
        }
        if (IsHoldingStunGun() && !CurrentLnkActionId() && !IsOnMovementGuide() && !bHideAnimAdded) {
            *pAnimHeader = m_pAnimHoldStunGun[IsFirstPersonCamera() != 0];
            return;
        }
        if (IsGeomType<ZHM3ItemWeaponCustom>(pWeapon)) {
            EHM3ItemType iType = ZHM3ItemTool::GetHM3Type(pWeapon);
            if (iType == eHM3CustomSMG && static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->IsUpgradeInList(UT_ShortBarrel)) {
                *pAnimHeader = m_pAnimUpperBodyHoldSMGHorizontalHandle;
                return;
            }
            if (iType == eHM3CustomMG && static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->IsUpgradeInList(UT_PistolGrip)) {
                *pAnimHeader = m_pAnimUpperBodyHoldSMGHorizontalHandle;
                return;
            }
        }
        if (IsFirstPersonCamera()) {
            *pAnimHeader = 0;
            return;
        }
        switch (static_cast<ZItemWeapon *>(pWeapon)->GetWeaponTemplate()->GetWeaponType()) {
        case WT_PISTOL:
        case WT_REVOLVER:
            if (GetLHandWeapon()) {
                *pAnimHeader = m_pAnimUpperBodyHold2Guns;
                return;
            }
            if (bHideAnimAdded)
                return;
            *pAnimHeader = m_pAnimUpperBodyHoldGun;
            return;
        case WT_SUBMACHINEGUN:
            *pAnimHeader = m_pAnimUpperBodyHoldMP5;
            return;
        case WT_MACHINEGUN:
        case WT_RIFLE:
        case WT_PUMPGUN:
        case WT_SHOTGUN:
            if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3Rifle_FN2000_01)
                *pAnimHeader = m_pAnimUpperBodyHoldFN2000;
            else
                *pAnimHeader = m_pAnimUpperBodyHoldRifle;
            return;
        }
    }
    if (!CurrentLnkActionId() && GetActiveMovementType() != HM3MC_KILLTARGETLINEUP && !IsOnMovementGuide()) {
        if (pRHandItem && (eRHandType == eHM3CC_FireExtinguisher_01 || eRHandType == eHM3CC_FireExtinguisher_Used_01)) {
            *pAnimHeader = m_pAnimFireExtinguisherHold[IsFirstPersonCamera() != 0];
            return;
        }
        if (pLHandItem) {
            switch (eLHandType) {
            case eHM3FoodBottleBaklava:
            case eHM3FoodBottleChampagne:
            case eHM3FoodBottleCleanser:
            case eHM3FoodBottleLiqour:
            case eHM3FoodBottleMartini:
            case eHM3FoodBottlePort:
            case eHM3FoodBottleVodka:
            case eHM3FoodBottleWhiskey:
            case eHM3WineGlass:
            case eHM3M11FoodGlassdrink:
            case eHM3FoodGlassWhisky:
            case eHM3FoodGlassLiquor:
            case eHM3FoodGlassMartini:
            case eHM3FoodGlassWine:
            case eHM3FoodGlassEmpty:
                if (IsCrouching())
                    return;
                break;
            }
        }
    }
    if (!m_bUseItemUBAnim)
        return;
    if (!CurrentLnkActionId() && GetActiveMovementType() != HM3MC_KILLTARGETLINEUP && !IsOnMovementGuide()) {
        if (pLHandItem) {
            GetItemAssignedUBAnim(pLHandItem, pAnimHeader, pFrameControl, fDualFrameBlendPrc);
            if (*pAnimHeader)
                return;
            if (pAnimHeader[1])
                return;
        }
        if (pRHandItem) {
            GetItemAssignedUBAnim(pRHandItem, pAnimHeader, pFrameControl, fDualFrameBlendPrc);
            if (*pAnimHeader)
                return;
            if (pAnimHeader[1])
                return;
        }
    }
    if (CurrentLnkActionId() == HITMANACTION_UseKeyCard || CurrentLnkActionId() == LNKACTION_PutItemAlt || CurrentLnkActionId() == LNKACTION_GetItemAlt) {
        if (!pLHandItem)
            return;
        GetItemAssignedUBAnim(pLHandItem, pAnimHeader, pFrameControl, fDualFrameBlendPrc);
    }
}

// 0x00327b8c: ZHitman3::GetUBAnim (40 bytes)
void ZHitman3::GetUBAnim(Animation::Header **pAnimHeader) {
    uint32 lFrameControl = 0;
    float fDualFrameBlendPrc = 0;
    ZHitman3::GetCurrentUBAnim(pAnimHeader, &lFrameControl, &fDualFrameBlendPrc);
}

// 0x00327bb4: ZHitman3::IsTransTimePassed (76 bytes)
bool ZHitman3::IsTransTimePassed() {
    return fLastTransTime + 0.35f < g_pSysInterface->FrameTime;
}

// 0x00327c00: ZHitman3::GetUBAnimHideWeaponFromActors (872 bytes)
bool ZHitman3::GetUBAnimHideWeaponFromActors(ZItemWeapon *pWeapon, Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc) {
    if (GetActiveMovementType() == HM3MC_M13TABLE) {
        m_eHideState = eHideNone;
        m_eHideAnimState = eHideNone;
        return false;
    }
    if (CurrentLnkActionId() || GetHumanShieldTarget()) {
        m_eHideState = eHideNone;
        m_eHideAnimState = eHideNone;
        return false;
    }
    if (g_pSysInterface->FrameTime < TIMETYPE(m_ttLastAttackTime) + 20.0f && TIMETYPE(m_ttLastAttackTime) != 0) {
        m_eHideState = eHideNone;
        m_eHideAnimState = eHideNone;
        return false;
    }
    if (GetHM3GameData()->GetTension() >= 90.0f) {
        m_eHideState = eHideNone;
        m_eHideAnimState = eHideNone;
        return false;
    }
    float fDistanceToNearestActor = 1e38f;
    float fAngleToNearestActor = 0.0f;
    if (m_NearEnemiesList.Count()) {
        SNearEnemy NearEnemy = m_NearEnemiesList[m_NearEnemiesList.Count() - 1];
        fDistanceToNearestActor = NearEnemy.m_fDistance;
        fAngleToNearestActor = NearEnemy.m_fAngle;
    }
    if (IsHideableWeapon(pWeapon) && GetHM3GameData()->GetLevelControl()) {
        if (fDistanceToNearestActor < 600.0f && GetHM3GameData()->GetLevelControl()->HitmanHideWeapon()) {
            if (IsTransTimePassed()) {
                if (fAngleToNearestActor < 0.7853982f) {
                    if (m_eHideState == eHideNone || m_eHideState == eHideSide) {
                        m_eHideState = eHideBehind;
                        m_eHideAnimState = eHideBehind;
                        fLastTransTime = g_pSysInterface->FrameTime;
                    } else if (m_eHideState == eHideFront) {
                        if (m_eHideAnimState == eHideFront) {
                            m_eHideAnimState = eHideSide;
                        } else if (m_eHideAnimState == eHideSide) {
                            m_eHideAnimState = eHideBehind;
                            m_eHideState = eHideBehind;
                        }
                        fLastTransTime = g_pSysInterface->FrameTime;
                    }
                } else if (fAngleToNearestActor < 2.3561945f) {
                    if (m_eHideState == eHideNone || m_eHideState == eHideFront) {
                        m_eHideState = eHideSide;
                        m_eHideAnimState = eHideSide;
                        fLastTransTime = g_pSysInterface->FrameTime;
                    }
                } else {
                    if (m_eHideState == eHideNone || m_eHideState == eHideSide) {
                        m_eHideState = eHideFront;
                        m_eHideAnimState = eHideFront;
                        fLastTransTime = g_pSysInterface->FrameTime;
                    } else if (m_eHideState == eHideBehind) {
                        if (m_eHideAnimState == eHideBehind) {
                            m_eHideAnimState = eHideSide;
                        } else if (m_eHideAnimState == eHideSide) {
                            m_eHideAnimState = eHideFront;
                            m_eHideState = eHideFront;
                        }
                        fLastTransTime = g_pSysInterface->FrameTime;
                    }
                }
            }
            switch (m_eHideAnimState) {
            case eHideBehind:
                *pAnimHeader = IsHoldingKnife() ? m_pAnimHoldKnifeBehind : m_pAnimHoldGunBehind;
                break;
            case eHideFront:
                if (IsCrouchSneakingMode(true)) {
                    *pAnimHeader = IsHoldingKnife() ? m_pAnimHoldKnifeSide : m_pAnimHoldGunSide;
                } else {
                    *pAnimHeader = IsHoldingKnife() ? m_pAnimHoldKnifeFront : m_pAnimHoldGunFront;
                }
                break;
            case eHideSide:
                *pAnimHeader = IsHoldingKnife() ? m_pAnimHoldKnifeSide : m_pAnimHoldGunSide;
                break;
            }
            return true;
        }
    }
    m_eHideState = eHideNone;
    m_eHideAnimState = eHideNone;
    return false;
}

// 0x00327f68: ZHitman3::ChangeCurrentWeaponToBloody (396 bytes)
void ZHitman3::ChangeCurrentWeaponToBloody() {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        return;
    }
    ZHM3ItemWeapon *pChangeToWeapon = static_cast<ZHM3ItemWeapon *>(pWeapon)->GetBloodyVersionOfWeapon();
    if (!pChangeToWeapon) {
        return;
    }
    AttachItemToHand(GetRHand(), 0);
    pWeapon->SetState(IS_HIDE, 0);
    SendCommand(g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0), reinterpret_cast<void *>(pWeapon->GetRef()), 0);
    pChangeToWeapon->SetItemOwner(GetRef(), Parent(), true, true);
    AttachItemToHand(GetRHand(), pChangeToWeapon->GetRef());
    pChangeToWeapon->SetState(IS_SHOW, 0);
    pChangeToWeapon->SetState(IS_NORMAL, 0);
}

// 0x003280f4: ZHitman3::IsHideableWeapon (184 bytes)
bool ZHitman3::IsHideableWeapon(ZItemWeapon *pWeapon) {
    WEAPONTYPE eType = pWeapon->GetWeaponTemplate()->GetWeaponType();
    if (eType == WT_PISTOL || eType == WT_REVOLVER) {
        return true;
    }
    switch (ZHM3ItemTool::GetHM3Type(pWeapon)) {
    case eHM3RemoteBomb:
    case eHM3CC_FiberWire_01:
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Butterfly_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CC_Knife_Throwing_01:
    case eHM3CC_NailFile_01:
    case eHM3CC_Pens_01:
    case eHM3CC_StunGun_01:
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3CC_Syringe_Laxative_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3CCKnifeStiletto01:
    case eHM3CCSyringeHeartAttack:
    case eHM3CCKnifeMeatCleaver01:
    case eHM3CC_Syringe_Antidote_01:
        return true;
    }
    return false;
}

// 0x003281ac: ZHitman3::GetItemAssignedUBAnim (476 bytes)
void ZHitman3::GetItemAssignedUBAnim(ZItem *pItem, Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc) {
    if (IsGeomType<ZHM3Item>(pItem)) {
        ZHM3ItemTemplate *pTmp = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate());
        if (pTmp->GetHM3NormalHoldAnimIdx() >= 0) {
            pAnimHeader[0] = m_UBAnimArray.Get(pTmp->GetHM3NormalHoldAnimIdx());
        }
        if (pTmp->GetHM3RunHoldAnimIdx() >= 0) {
            pAnimHeader[1] = m_UBAnimArray.Get(pTmp->GetHM3RunHoldAnimIdx());
        }
    } else if (IsGeomType<ZHM3ItemContainer>(pItem)) {
        ZHM3ItemTemplateContainer *pTmp = static_cast<ZHM3ItemTemplateContainer *>(pItem->GetItemTemplate());
        if (pTmp->GetHM3NormalHoldAnimIdx() >= 0) {
            pAnimHeader[0] = m_UBAnimArray.Get(pTmp->GetHM3NormalHoldAnimIdx());
        }
        if (pTmp->GetHM3RunHoldAnimIdx() >= 0) {
            pAnimHeader[1] = m_UBAnimArray.Get(pTmp->GetHM3RunHoldAnimIdx());
        }
    }
}

// 0x00328388: ZHitman3::Die (1268 bytes)
bool ZHitman3::Die(bool bStartDeathSequence, bool bForceRagdoll) {
    GetHM3GameData()->GetEventCamera()->HideEventCamera();
    StopAllAnims(false);
    if (!GodMode()) {
        ZHM3Actor *pHumanShieldTarget = GetHumanShieldTarget();
        if (pHumanShieldTarget) {
            V3 v0;
            vreset(v0);
            GetRootPoint(v0);
            GetMovementHumanShield()->TerminateControl(false);
            pHumanShieldTarget->OnPushed(v0, true, true);
        }
        g_pSysInterface->Set_TimeMultiplier(m_fDeathSequenceTimeMultiplier);
        if (GetHM3GameData()->GetGUI()->IsMapOpen()) {
            GetHM3GameData()->GetOSD()->ShowMap(false);
        }
        GetHM3GameData()->GetGUI()->Disable(0);
        StopSpeech(false);
        PlayHitmanSound(1);
        SysInput::instance->m_bAllowRumble = false;
        m_CurrentStatus |= PLAYER_STATUS_Dead;
        PreDie();
        REF rIngameMenu = CComRead(g_pEngineData->GetSceneCom(), "rINGAMEMENU");
        SendCommand(rIngameMenu, g_pEngineData->RegisterZMsg("MSG_ENABLECONTINUE", 0, 0, 0), 0);
        if (bStartDeathSequence) {
            StopAllAnims(false);
            RemoveAllActions();
            ActivateDeathSequencePostFilter();
            bool bLanding = true;
            if (m_CurrentStatusExtended & STATUSEXT_Falling) {
                bLanding = static_cast<ZHM3MovementFall *>(GetMovement(HM3MC_FALL))->m_bLanding;
            }
            if (bForceRagdoll || IsOnLadder() || IsOnDrainPipe() || IsOnWall() || IsOnLedge() || !bLanding) {
                ActivateRagdoll(true, false, false);
                if (m_CurrentStatusExtended & STATUSEXT_Falling) {
                    float fForce = 2.0f;
                    if (!static_cast<ZHM3MovementFall *>(GetMovement(HM3MC_FALL))->m_bLanding) {
                        fForce = 5.0f;
                    }
                    V3 v;
                    V3 y;
                    M33 m;
                    GetBoneMatPos(m, v, PELVIS);
                    GetRootPoint(v);
                    zmath::vset(y, 0.0f, -1.0f, 0.0f);
                    HitRagdoll(v, y, fForce);
                }
                SetDeathSequencePostFilterMultiplier(2.0f);
                if (GetHM3GameData()->GetLevelControl()) {
                    GetHM3GameData()->GetLevelControl()->m_fHitmanDiedAt = g_pSysInterface->FrameTime;
                }
            } else if (IsDeathSequenceAreaGroundLevelPlane()) {
                StartActionDieSequenceIngame(false);
            } else {
                StartActionDieSequenceIngame(true);
            }
        }
        DisableControls(0);
        ZGEOM *pTrackLinkObjects = g_pEngineData->m_pRoot->FindGeom("TrackLinkObjects", 0);
        if (pTrackLinkObjects) {
            pTrackLinkObjects->SendCommandRecursive(g_pEngineData->RegisterZMsg("HITMAN_DEAD", 0, 0, 0), 0, 0);
        }
        ZItem *pItem = GetRHandItem();
        if (pItem) {
            pItem->SetState(IS_NORMAL, 0);
        }
        pItem = GetLHandItem();
        if (pItem) {
            SlipLHandItem();
            LetItemFall(pItem);
        }
        pItem = GetRHandItem();
        if (pItem) {
            SlipRHandItem();
            LetItemFall(pItem);
        }
        if (GetHM3GameData()->GetLevelControl()) {
            GetHM3GameData()->GetLevelControl()->HitmanDied();
        }
        return true;
    }
    return false;
}

// 0x0032887c: ZHitman3::GetSpeedModifier (28 bytes)
void ZHitman3::GetSpeedModifier(float *v0) {
    zmath::vset(v0, 1.0f, 1.0f, 1.0f);
}

// 0x00328898: ZHitman3::UpdateAllDisplay (20 bytes)
void ZHitman3::UpdateAllDisplay() {
    ZPlayer::UpdateAllDisplay();
}

// 0x003288ac: ZHitman3::ForceLHandItem (24 bytes)
void ZHitman3::ForceLHandItem(ZItem *pItem, bool bBruteForce) {
    ZPlayer::ForceLHandItem(pItem, bBruteForce);
}

// 0x003288c4: ZHitman3::ForceRHandItem (24 bytes)
void ZHitman3::ForceRHandItem(ZItem *pItem, bool bBruteForce) {
    ZPlayer::ForceRHandItem(pItem, bBruteForce);
}

// 0x003288dc: ZHitman3::AttachRHandItem (192 bytes)
REF ZHitman3::AttachRHandItem(REF rItem) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
    if (pGeom && IsGeomType<ZHM3ItemWeapon>(pGeom)) {
        UpdateWeaponInfo(&m_RHandWeaponInfo, static_cast<ZHM3ItemWeapon *>(pGeom));
    }
    REF rAttachedItem = ZLNKWHANDS::AttachRHandItem(rItem);
    if (IsFirstPersonCamera() && rItem) {
        InvalidateAttachedItems();
    }
    return rAttachedItem;
}

// 0x0032899c: ZHitman3::AttachLHandItem (184 bytes)
REF ZHitman3::AttachLHandItem(REF rItem) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
    if (pGeom && IsGeomType<ZHM3ItemWeapon>(pGeom)) {
        UpdateWeaponInfo(&m_LHandWeaponInfo, static_cast<ZHM3ItemWeapon *>(pGeom));
    }
    REF rAttachedItem = ZLNKWHANDS::AttachLHandItem(rItem);
    if (IsFirstPersonCamera()) {
        InvalidateAttachedItems();
    }
    return rAttachedItem;
}

// 0x00328a54: ZHitman3::CallBackAimInPosition (488 bytes)
void ZHitman3::CallBackAimInPosition() {
    m_bFireTargetCallBackWait = false;
    UpdateLastAttackTime();
    if (!IsAimPossible()) {
        return;
    }
    if (GetHumanShieldTarget() && !GetHumanShieldAimModeActive()) {
        return;
    }
    ZHM3ItemWeapon *pWeaponRight = static_cast<ZHM3ItemWeapon *>(GetRHandWeapon());
    ZHM3ItemWeapon *pWeaponLeft = static_cast<ZHM3ItemWeapon *>(GetLHandWeapon());
    if (!pWeaponRight) {
        return;
    }
    pWeaponRight->SetState(IS_ACTIVATE, 0);
    pWeaponRight->ClassFrameUpdate();
    if (pWeaponLeft && pWeaponLeft->IsDualWeapon()) {
        V3 p0;
        if (pWeaponLeft->GetHM3WeaponTemplate()->GetLaserIndicator() && !IsInScopeMode() && IsAimInPosition()) {
            REF rLaserAim = CComRead(g_pEngineData->GetSceneCom(), "rLaserAim");
            if (rLaserAim && !static_cast<ZLaserAim *>(ZGEOM::RefToPtr(rLaserAim))->GetAimPos(p0, 1)) {
                pWeaponRight->GetTarget(p0);
            }
        } else {
            pWeaponRight->GetTarget(p0);
        }
        pWeaponLeft->SetTarget(p0);
        pWeaponLeft->SetState(IS_ACTIVATE, 0);
        pWeaponLeft->ClassFrameUpdate();
    }
}

// 0x00328c3c: ZHitman3::RemoveAimTarget (64 bytes)
void ZHitman3::RemoveAimTarget(V1 fTime, ZIKCALLBACK CallBack) {
    m_bFireTargetCallBackWait = false;
    TIMETYPE fLastAttackTime = 0;
    m_ttLastAttackTime = fLastAttackTime;
    ZLNKWHANDS::RemoveAimTarget(fTime, CallBack);
}

// 0x00328c7c: ZHitman3::IKCallBackToId (64 bytes)
int ZHitman3::IKCallBackToId(ZIKCALLBACK cb) {
    if (cb == static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition)) {
        return 2;
    }
    return ZLNKWHANDS::IKCallBackToId(cb);
}

// 0x00328cbc: ZHitman3::IKCallBackFromId (84 bytes)
ZIKCALLBACK ZHitman3::IKCallBackFromId(int id) {
    if (id == 2) {
        return static_cast<ZIKCALLBACK>(&ZHitman3::CallBackAimInPosition);
    }
    return ZLNKWHANDS::IKCallBackFromId(id);
}

// 0x00328d10: ZHitman3::SetHumanShieldTarget (60 bytes)
void ZHitman3::SetHumanShieldTarget(ZHM3Actor *pTarget) {
    if (!pTarget && m_pHumanShieldTarget) {
        m_pHumanShieldTarget->hitmanTrackingFlags.bits.m_IsHumanShield = false;
    }
    m_pHumanShieldTarget = pTarget;
    if (pTarget) {
        pTarget->hitmanTrackingFlags.bits.m_IsHumanShield = true;
    }
}

// 0x00328d4c: ZHitman3::GetInventoryAmmoFor (152 bytes)
ZHM3ItemAmmo *ZHitman3::GetInventoryAmmoFor(ZHM3ItemWeapon *pWeapon) {
    if (GetInventoryEvent()) {
        ZHM3ItemTemplateWeapon *pTemplate = pWeapon->GetHM3WeaponTemplate();
        if (pTemplate->CanHaveMagazines()) {
            return GetInventoryAmmo(pTemplate->GetAmmoTemplate(0));
        }
    }
    return 0;
}

// 0x00328de4: ZHitman3::GetInventoryAmmo (148 bytes)
ZHM3ItemAmmo *ZHitman3::GetInventoryAmmo(ZItemTemplateAmmo *pAmmoTemplate) {
    REF rAmmo;
    ZHM3ItemAmmo *pAmmo;
    if (!GetInventoryEvent()) {
        return 0;
    }
    rAmmo = GetInventoryEvent()->GetItemFromItemTemplate(pAmmoTemplate, false);
    if (!rAmmo) {
        return 0;
    }
    pAmmo = static_cast<ZHM3ItemAmmo *>(ZGEOM::RefToPtr(rAmmo));
    if (!pAmmo) {
        return 0;
    }
    if (!IsGeomType<ZHM3ItemAmmo>(pAmmo)) {
        return 0;
    }
    return pAmmo;
}

// 0x00328e78: ZHitman3::GetAmmoFor (252 bytes)
int32 ZHitman3::GetAmmoFor(ZItemWeapon *pWeapon) {
    int32 lAmmo = 999;
    if (g_pEngineData->m_bInfAmmo) {
        return lAmmo;
    }
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate());
    if (!pTemplate || pTemplate->CanHaveMagazines() || pTemplate->CanFireProjectiles()) {
        ZHM3ItemAmmo *pAmmo = GetInventoryAmmoFor(static_cast<ZHM3ItemWeapon *>(pWeapon));
        lAmmo = 0;
        if (!pAmmo) {
            return lAmmo;
        }
        if (!IsGeomType<ZHM3ItemAmmo>(pAmmo)) {
            return lAmmo;
        }
        return pAmmo->GetNrProjectiles();
    }
    return lAmmo;
}

// 0x00328f74: ZHitman3::SetAmmoFor (72 bytes)
void ZHitman3::SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo) {
    char szDebugText[128];
    if (lNrAmmo < 0)
        lNrAmmo = 0;
    ZHM3ItemAmmo *pAmmo = GetInventoryAmmoFor(static_cast<ZHM3ItemWeapon *>(pWeapon));
    if (pAmmo)
        pAmmo->SetNrProjectiles(lNrAmmo);
}

// 0x00328fbc: ZHitman3::ArmBomb (144 bytes)
void ZHitman3::ArmBomb(ZHM3ItemBomb *pBomb) {
    if (pBomb && IsGeomType<ZHM3ItemBomb>(pBomb)) {
        if (m_PlantedBombs.TotalNrEntries() < 3) {
            m_PlantedBombs.Add(pBomb);
        }
    }
}

// 0x0032904c: ZHitman3::CanUnpackSniper (2548 bytes)
OBM_FN bool ZHitman3::CanUnpackSniper(bool bCustom, bool bAxisAlligned) {
    M33 m0;
    M33 mHitman;
    V3 p0;
    V3 vHitman;
    V3 s0;
    bool bCanUnpackSniper;
    uint32 iCount;
    if (IsInCutsequence() || IsInElevator()) {
        return false;
    }
    if (m_bHMIsOnTopOfElevator || IsOnStairs()) {
        return false;
    }
    bCanUnpackSniper = false;
    iCount = 0;
    zmath::vset(s0, 40.0f, 50.0f, bCustom ? 55.0f : 60.0f);
    mreset(mHitman);
    GetRootMat(mHitman);
    vreset(vHitman);
    GetRootPoint(vHitman);
    int32 iControl = m_pBaseGeom->m_lControl & (COLIMASK_All | COLIMASK_Sight);
    m_pBaseGeom->SetControl(0, iControl);
    {
        COLI coli;
        v3copy(coli.lp, vHitman);
        coli.lp[1] = vHitman[1] + 10.0f;
        zmath::vset(coli.ln, 0.0f, -20.0f, 0.0f);
        bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Sight, -1, true, false);
        m_pBaseGeom->SetControl(iControl, 0);
        if (!bColi) {
            return false;
        }
    }
    while (!bCanUnpackSniper && iCount < 8) {
        V3 vDir;
        char Data[102400];
        ZCollisionBox *pCollisionBox;
        V3 p1;
        V3 p2;
        V3 p3;
        V3 p4;
        V3 p5;
        V3 p6;
        V3 p7;
        V3 v1;
        V3 v2;
        V3 v3;
        V3 v4;
        SExtendedImpactInfo Impact;
        switch (iCount) {
        case 0:
            zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
            break;
        case 1:
            zmath::vset(vDir, 1.0f, 0.0f, -1.0f);
            break;
        case 2:
            zmath::vset(vDir, 1.0f, 0.0f, 0.0f);
            break;
        case 3:
            zmath::vset(vDir, 1.0f, 0.0f, 1.0f);
            break;
        case 4:
            zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
            break;
        case 5:
            zmath::vset(vDir, -1.0f, 0.0f, 1.0f);
            break;
        case 6:
            zmath::vset(vDir, -1.0f, 0.0f, 0.0f);
            break;
        case 7:
            zmath::vset(vDir, -1.0f, 0.0f, -1.0f);
            break;
        }
        if (!bAxisAlligned) {
            GetRootVect(vDir);
            vnorm(vDir);
            vneg(vDir);
        } else {
            vnorm(vDir);
        }
        createmat(m0, vDir, 0);
        p0[1] = p0[0] = 0.0f;
        p0[2] = -s0[2];
        vmmul(p0, m0);
        vadd(p0, vHitman);
        pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
        pCollisionBox->SetBox(m0, p0, s0);
        pCollisionBox->GetStrips(COLIMASK_Sight | COLIMASK_Hero);
        zmath::vset(p1, 0.0f, 7.0f, 0.0f);
        zmath::vset(p2, 0.0f, 7.0f, -s0[2] * 2.0f);
        zmath::vset(p3, s0[0], 7.0f, 0.0f);
        zmath::vset(p4, s0[0], 7.0f, -s0[2] * 2.0f);
        zmath::vset(p5, -s0[0], 7.0f, 0.0f);
        zmath::vset(p6, -s0[0], 7.0f, -s0[2] * 2.0f);
        zmath::vset(p7, 0.0f, 32.0f, -s0[2] * 2.0f);
        vmmul(p1, m0);
        vmmul(p2, m0);
        vmmul(p3, m0);
        vmmul(p4, m0);
        vmmul(p5, m0);
        vmmul(p6, m0);
        vmmul(p7, m0);
        vadd(p1, vHitman);
        vadd(p2, vHitman);
        vadd(p3, vHitman);
        vadd(p4, vHitman);
        vadd(p5, vHitman);
        vadd(p6, vHitman);
        vadd(p7, vHitman);
        vsub(v1, p2, p1);
        vsub(v2, p4, p3);
        vsub(v3, p6, p5);
        zmath::vset(v4, 0.0f, -50.0f, 0.0f);
        Impact.Reset();
        bool bColi1 = pCollisionBox->CalcLineCollision(&Impact, p1, v1, true);
        Impact.Reset();
        bool bColi2 = pCollisionBox->CalcLineCollision(&Impact, p3, v2, true);
        Impact.Reset();
        bool bColi3 = pCollisionBox->CalcLineCollision(&Impact, p5, v3, true);
        Impact.Reset();
        bool bColi4 = pCollisionBox->CalcLineCollision(&Impact, p7, v4, true);
        if (!bColi1 && !bColi2 && !bColi3 && bColi4) {
            bCanUnpackSniper = true;
        }
        iCount++;
        ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    }
    if (bCanUnpackSniper) {
        if (iCount >= 2 || bAxisAlligned) {
            if (!m_bPackSuitcase) {
                Animation::Header *pAnim = iCount < 5 ? m_pAnimTurnLeft : m_pAnimTurnRight;
                if (!m_pMovementGuideToMatPos->GuideToMatPos(m0, vHitman, pAnim, 0.0f)) {
                    return false;
                }
                m_pMovementGuideToMatPos->UseColi(true);
                GetHM3GameData()->GetGUI()->DisableInventory();
                DisableControls(0);
                SetInputActive(true);
                m_bSuitcasePackUnpackActive = true;
                m_bSuitcasePackUnpackInitialPosReached = false;
            } else {
                SetRootTMParent(m0, vHitman);
            }
        } else {
            if (!m_bPackSuitcase) {
                m_pMovementGuideToMatPos->m_bPosReached = false;
                m_bSuitcasePackUnpackActive = true;
                m_bSuitcasePackUnpackInitialPosReached = true;
            }
        }
    } else if (!bAxisAlligned) {
        return CanUnpackSniper(bCustom, true);
    }
    return bCanUnpackSniper;
}

// 0x00329a40: ZHitman3::UpdateVisionRangeMultiplier (360 bytes)
void ZHitman3::UpdateVisionRangeMultiplier() {
    float fNewVisionRangeMultiplier = 1.0f;
    float fLightDiff = LightReceived() - m_fLightMultiplier;
    m_fLightMultiplier += fLightDiff * 0.1f;
    if (m_fLightMultiplier < 0.4f) {
        fNewVisionRangeMultiplier = m_fLightMultiplier * 2.4999998f;
        if (IsCrouching()) {
            fNewVisionRangeMultiplier *= 0.25f;
        } else if (IsSneaking()) {
            fNewVisionRangeMultiplier *= 0.5f;
        } else if (IsWalking()) {
            fNewVisionRangeMultiplier *= 0.75f;
        } else if (IsRunning()) {
            fNewVisionRangeMultiplier = 1.0f;
        }
        fNewVisionRangeMultiplier = ZMIN(fNewVisionRangeMultiplier, 1.0f);
    }
    float fRangeDiff = fNewVisionRangeMultiplier - m_fVisionRangeMultiplier;
    m_fVisionRangeMultiplier += fRangeDiff * 0.1f;
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetVisibilityValue(m_fVisionRangeMultiplier * 100.0f);
    }
}

float g_wfInterval1 = 0.2f;
float g_wfInterval2 = 0.8f;
float g_wfLastFrameTime = -1.0f;

// 0x00329ba8: ZHitman3::UpdateObjectVisibleFlags (1116 bytes)
void ZHitman3::UpdateObjectVisibleFlags() {
    m_iObjectVisibleFlags[1] = 0;
    m_iObjectVisibleFlags[0] = VISIBLE_Hitman;
    if (IsSneaking())
        m_iObjectVisibleFlags[0] |= VISIBLE_Sneaking;
    if (IsCrouching())
        m_iObjectVisibleFlags[0] |= VISIBLE_Crouching;
    if (IsChangingClothes() && !m_ActionState.m_bChangingClothesAllowed)
        m_iObjectVisibleFlags[0] |= VISIBLE_ChangingClothes;
    if (IsDragging())
        m_iObjectVisibleFlags[0] |= VISIBLE_DraggingBody;
    if (IsLockpickingVision())
        m_iObjectVisibleFlags[0] |= VISIBLE_Lockpicking;
    if (!DressPropertyIsWeaponsAllowed())
        m_iObjectVisibleFlags[0] |= VISIBLE_WeaponsNotAllowed;
    if (IsRunning())
        m_iObjectVisibleFlags[0] |= VISIBLE_Running;
    if (IsInUnallowedZone())
        m_iObjectVisibleFlags[0] |= VISIBLE_InUnallowedZone;
    if (IsClimbingLadderWallOrWindow() || m_ActionState.m_bClimbingHatch)
        m_iObjectVisibleFlags[0] |= VISIBLE_Climbing;
    if (m_pHumanShieldTarget)
        m_iObjectVisibleFlags[0] |= VISIBLE_HumanShield;
    if (IsInCloset())
        m_iObjectVisibleFlags[0] |= VISIBLE_InCloset;
    if (IsKeyholeCamera())
        m_iObjectVisibleFlags[0] |= VISIBLE_KeyholeCamera;
    bool bIsHoldingIgnoredWeapon = false;
    bool bIgnoredByLevelControl = false;
    ZItemWeapon *pWeaponRHand = GetRHandWeapon();
    if (pWeaponRHand) {
        if (GetHM3GameData()->GetLevelControl())
            bIgnoredByLevelControl = GetHM3GameData()->GetLevelControl()->IsIgnoredWeapon(pWeaponRHand);
        if (ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3RemoteControl || ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3CC_FiberWire_01 || bIgnoredByLevelControl)
            bIsHoldingIgnoredWeapon = true;
    }
    if (IsFiringWeapon() && !bIsHoldingIgnoredWeapon)
        m_iObjectVisibleFlags[1] |= ATTACK_Firing;
    if (IsInjecting())
        m_iObjectVisibleFlags[1] |= ATTACK_Injecting;
    if (IsStrangulating())
        m_iObjectVisibleFlags[1] |= ATTACK_Strangulating;
    if (m_ActionState.m_bPunching)
        m_iObjectVisibleFlags[1] |= ATTACK_Punching;
    if (m_ActionState.m_bPushing)
        m_iObjectVisibleFlags[1] |= ATTACK_Pushing;
    if (IsThrowingStuff())
        m_iObjectVisibleFlags[1] |= ATTACK_Throwing;
    uint32 attackMask = ATTACK_Firing | ATTACK_Strangulating | ATTACK_Punching | ATTACK_Pushing | ATTACK_Injecting;
    if (m_iObjectVisibleFlags[1] & attackMask)
        m_iObjectVisibleFlags[0] |= VISIBLE_Attacking;
    if (g_pWaterManager) {
        if (m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
            bool bSlomo = IsRunning();
            float fInterval = bSlomo ? g_wfInterval1 : g_wfInterval2;
            float fTime = g_pSysInterface->FrameTime;
            if (fInterval < fTime - g_wfLastFrameTime) {
                g_wfLastFrameTime = fTime;
                V3 p0;
                vreset(p0);
                GetIKBonePos(LToeBoneIndex(), p0);
                GetRootPoint(p0);
                SWaterPatchInst *p = g_pWaterManager->CheckInside(p0[0], p0[2]);
                if (p && p0[1] < p->fYPos) {
                    g_pWaterManager->AddDefaultRipple(p0[0], p0[1], p0[2], p->lGroupID, bSlomo);
                    m_bIsInWater = true;
                } else {
                    m_bIsInWater = false;
                }
            }
        } else {
            g_wfLastFrameTime = -1.0f;
        }
    }
}

// 0x0032a004: ZHitman3::IsInUnallowedZone (72 bytes)
bool ZHitman3::IsInUnallowedZone() const {
    if (!m_bZoneClear) {
        return true;
    }
    if (m_pRequiredHeadwear && m_pRequiredHeadwear != m_pHeadWear) {
        return true;
    }
    if (m_pRequiredAttachedItem && m_pRequiredAttachedItem != m_pAttachedItem) {
        return true;
    }
    return false;
}

// 0x0032a04c: ZHitman3::SetupBloodTrail (200 bytes)
void ZHitman3::SetupBloodTrail() {
    ZHM3Actor *bleeding_guy = ref_cast<ZHM3Actor>(m_rDragTarget);
    if (bleeding_guy->GetLeaveBloodTrail()) {
        GetHM3GameData()->GetTrailControl()->NextTrail();
        m_LastUpdateBloodTrails = g_pSysInterface->FrameTime;
        m_NextWaitTimeBloodTrails = g_pSysInterface->FRand(0, 0) * 3.0f + 2.0f;
        m_iNumTrailsInCurrentTrail = 5;
        m_fCurrentTrailSize = 45.0f;
        m_BloodTrailStartFlag = true;
    }
}

// 0x0032a114: ZHitman3::CleanupBloodTrail (8 bytes)
void ZHitman3::CleanupBloodTrail() {
    m_iNumTrailsInCurrentTrail = 0;
}

// 0x0032a11c: ZHitman3::UpdateBloodTrails (604 bytes)
OBM_FN void ZHitman3::UpdateBloodTrails() {
    if (!m_iNumTrailsInCurrentTrail) {
        return;
    }
    if (!IsDragging()) {
        return;
    }
    ZHM3Actor *bleeding_guy = ref_cast<ZHM3Actor>(m_rDragTarget);
    if (!bleeding_guy) {
        return;
    }
    if (!bleeding_guy->ShouldActorBleed()) {
        return;
    }
    if (!bleeding_guy->GetLeaveBloodTrail()) {
        return;
    }
    const float time_passed = static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_LastUpdateBloodTrails);
    if (m_NextWaitTimeBloodTrails < time_passed) {
        if (m_BloodTrailStartFlag) {
            m_BloodTrailStartFlag = false;
            m_NextWaitTimeBloodTrails = time_passed + 1.0f;
            bleeding_guy->GetWorldPosition(m_BloodTrailStartPos);
            return;
        }
        V3 bleeding_guy_pos;
        V3 bleeding_guy_direction;
        bleeding_guy->GetWorldPosition(bleeding_guy_pos);
        vsub(bleeding_guy_direction, bleeding_guy_pos, m_BloodTrailStartPos);
        bleeding_guy_direction[1] = 0.0f;
        const float bleeding_guy_distance = vlen(bleeding_guy_direction);
        if (40.0f < bleeding_guy_distance) {
            vscalar(bleeding_guy_direction, 1.0f / bleeding_guy_distance);
            float bleeding_guy_direction_in_deg = RadToDeg(fast_acos(bleeding_guy_direction[0]));
            if (0.0f < bleeding_guy_direction[2]) {
                bleeding_guy_direction_in_deg = -bleeding_guy_direction_in_deg;
            }
            bleeding_guy_pos[1] += 100.0f;
            COLI Coli;
            if (!m_pBloodTrails->MakeBloodTrailColiCheck(bleeding_guy_pos, Coli)) {
                return;
            }
            const uint32 index = m_pBloodTrails->CreateBloodTrail(&Coli, m_fCurrentTrailSize, bleeding_guy_direction_in_deg);
            GetHM3GameData()->GetTrailControl()->SetCurrentElementDecalIndex(index);
            GetHM3GameData()->GetTrailControl()->SetCurrentElementPos(Coli.cp);
            GetHM3GameData()->GetTrailControl()->NextElement();
            m_BloodTrailStartFlag = true;
            m_LastUpdateBloodTrails = g_pSysInterface->FrameTime;
            m_iNumTrailsInCurrentTrail--;
            m_fCurrentTrailSize -= 4.0f;
        }
    }
}

// 0x0032a378: ZHitman3::SetGroupPos (640 bytes)
void ZHitman3::SetGroupPos(const float *Mat, const float *Pos) {
    {
        M33 mMat;
        mcpy(mMat, Mat);
        mMat[3] = 0.0f;
        mMat[5] = 0.0f;
        mMat[4] = 1.0f;
        ZPlayer::SetGroupPos(mMat, Pos);
        if (g_pEngineData->m_pEntityTracker) {
            static bool bInsidePathfinderInfo = true;
            V3 p1;
            V3 p2;
            v3copy(p1, Pos);
            p1[1] = 0.0f;
            v3copy(p2, m_Entity.GetPosition());
            p2[1] = 0.0f;
            float fdist = vdist(p1, p2);
            if ((fdist > 0.0001f && bInsidePathfinderInfo) || (fdist < 0.0001f && !bInsidePathfinderInfo)) {
                int componenList[4];
                m_bIsInValidComponent = g_pEngineData->m_pPathfinder4Data->FindComponents(m_Entity.GetLocation(), componenList, 4, 5000.0f) >= 4 || IsInElevator();
                bInsidePathfinderInfo = fdist < 0.0001f;
            }
            if (m_bIsInValidComponent)
                v3copy(m_vLastValidPFPos, m_Entity.GetPosition());
        }
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0));
    if (IsGeomType<ZHM3CameraClass>(pGeom)) {
        M33 m0;
        M33 m1;
        V3 p0;
        mcpy(m1, Mat);
        ZHM3Camera *pCamera = static_cast<ZHM3CameraClass *>(pGeom)->GetCamera();
        if (pCamera && pCamera->m_bActive) {
            mreset(m0);
            vreset(p0);
            pCamera->UpdateCameraPosition(m0, p0);
            pCamera->GetCameraGeom()->SetRootTM(m0, p0);
        }
    }
    if (m_bPostInit) {
        UpdateAimColi();
        ControlHands();
    }
}

// 0x0032a5f8: ZHitman3::DisableControls (72 bytes)
void ZHitman3::DisableControls(char iExcept) {
    ZPlayer::DisableControls();
    SetInputActive(false);
    GetHM3GameData()->GetGUI()->Disable(iExcept);
}

// 0x0032a640: ZHitman3::EnableControls (84 bytes)
void ZHitman3::EnableControls() {
    ZPlayer::EnableControls();
    if (m_lControlsLockCount == 0) {
        SetInputActive(true);
        GetHM3GameData()->GetGUI()->Enable();
    }
}

// 0x0032a694: ZHitman3::TurnTowardsPosition (180 bytes)
void ZHitman3::TurnTowardsPosition(const V3 &p0) {
    M33 rootMatrix;
    V3 direction;
    V3 rootPosition;
    GetRootTM(rootMatrix, rootPosition);
    direction[0] = p0[0] - rootPosition[0];
    direction[1] = 0.0f;
    direction[2] = p0[2] - rootPosition[2];
    vneg(direction);
    vnorm(direction);
    createmat(rootMatrix, direction, 0);
    NormalizeMat(rootMatrix);
    SetRootTMParent(rootMatrix, rootPosition);
}

// 0x0032a748: ZHitman3::MovementControl (300 bytes)
void ZHitman3::MovementControl(float *mFrom, float *vFrom, float *mTo, float *vTo) {
    ZHM3MovementPrimaryMove *pMove = static_cast<ZHM3MovementPrimaryMove *>(GetMovement(MC_BASEMOVE));
    float f = pMove->GetBanking();
    PullToValue(f, 0, g_pSysInterface->DeltaFrameTime * 0.5f);
    pMove->SetBanking(f);
    ZPlayer::MovementControl(mFrom, vFrom, mTo, vTo);
    if (m_bMatPosForced) {
        mcpy(mFrom, m_mForceMat);
        v3copy(vFrom, m_vForcePos);
        mcpy(mTo, m_mForceMat);
        v3copy(vTo, m_vForcePos);
        m_bMatPosForced = false;
    }
}

// 0x0032a874: ZHitman3::ReadTurnInput (24 bytes)
void ZHitman3::ReadTurnInput(V3 vInput) {
    vInput[0] = m_vTurn[0];
    vInput[1] = m_vTurn[1];
    vInput[2] = 0;
}

// 0x0032a88c: ZHitman3::GetTurnSpeed (16 bytes)
float ZHitman3::GetTurnSpeed() {
    return m_fTurnSpeed * m_vTurnMultiplier[0];
}

// 0x0032a89c: ZHitman3::CalcBonesFromMotion (1260 bytes)
void ZHitman3::CalcBonesFromMotion(const float *mFrom, const float *vFrom, const float *mTo, const float *vTo) {
    float fAnimPrc1;
    if (!UseMovementAnimation()) {
        Animation::Header *pUseAnims[2] = { 0, 0 };
        int32 iControl = 0;
        ZMovementBase *pActiveMovement = GetActiveMovement();
        if (m_CurrentStatus & PLAYER_STATUS_Dead) {
            fAnimPrc1 = pActiveMovement->GetActiveAnim(pUseAnims, mFrom, vFrom, mTo, vTo, iControl);
        } else {
            fAnimPrc1 = pActiveMovement->GetActiveAnim(pUseAnims, mFrom, vFrom, mTo, vTo, iControl);
        }
        bool bPlayedReverse = false;
        bool bMoving = false;
        bool bLoop = false;
        if (pUseAnims[0] == m_pLastUseAnims[0] && pUseAnims[1] == m_pLastUseAnims[1]) {
            if (ZAbs(fAnimPrc1 - GetLastAnimPrc()) > 0.5f) {
                bLoop = true;
                bPlayedReverse = m_bPlayedReverse;
                m_bAnimSoundStartet = false;
            } else if (fAnimPrc1 < GetLastAnimPrc()) {
                bPlayedReverse = true;
                bMoving = true;
            } else if (GetLastAnimPrc() < fAnimPrc1) {
                bPlayedReverse = false;
                bMoving = true;
            } else if (fAnimPrc1 == GetLastAnimPrc()) {
                if (m_bAnimSoundStartet) {
                    StopAnimSound(pUseAnims[0]->IsFullBody(), 0, false);
                    m_bAnimSoundStartet = false;
                }
            }
        } else {
            m_bAnimSoundStartet = false;
        }
        if (m_bPlayedReverse != bPlayedReverse || (bMoving && !m_bAnimSoundStartet)) {
            if (pUseAnims[0]) {
                StartAnimSound(pUseAnims[0]->GetSoundIndex(), pUseAnims[0]->IsFullBody(), 0,
                    pUseAnims[0]->Length() * fAnimPrc1, bPlayedReverse, 0);
                m_bAnimSoundStartet = true;
            }
        }
        m_bPlayedReverse = bPlayedReverse;
        if (!m_bAnimSoundStartet) {
            if ((pUseAnims[0] != m_pLastUseAnims[0] || pUseAnims[1] != m_pLastUseAnims[1]) && pUseAnims[0]) {
                StartAnimSound(pUseAnims[0]->GetSoundIndex(), pUseAnims[0]->IsFullBody(), 0,
                    pUseAnims[0]->Length() * fAnimPrc1, bPlayedReverse, 0);
                m_bAnimSoundStartet = true;
            }
        }
        m_pLastUseAnims[0] = pUseAnims[0];
        m_pLastUseAnims[1] = pUseAnims[1];
        if (!m_bAnimSoundStartet && bLoop && pUseAnims[0]) {
            StartAnimSound(pUseAnims[0]->GetSoundIndex(), pUseAnims[0]->IsFullBody(), 0,
                pUseAnims[0]->Length() * fAnimPrc1, m_bPlayedReverse, 0);
        }
        SetLastAnimPrc(fAnimPrc1);
        if (!pUseAnims[0]) {
            pUseAnims[0] = m_pRemLastAnim;
        }
        if (pUseAnims[0] && !(m_CurrentStatus & PLAYER_STATUS_Dead)) {
            if (m_pRemLastAnim != pUseAnims[0]) {
                if (m_pRemLastAnim) {
                    m_fRemLastAnimStartTime = float(g_pSysInterface->FrameTime);
                } else {
                    m_fRemLastAnimStartTime = -1000.0f;
                }
                m_pRemLastAnim = pUseAnims[0];
            }
            if (!pUseAnims[1]) {
                float fBlendInSpeed;
                if (IsFirstPersonCamera()) {
                    fBlendInSpeed = GetActiveMovement()->BlendInSpeed(pUseAnims[0]) * 1.5f;
                } else {
                    fBlendInSpeed = GetActiveMovement()->BlendInSpeed(pUseAnims[0]);
                }
                SetBoneFrameBlend(pUseAnims[0], fAnimPrc1, fBlendInSpeed, false, iControl);
            } else {
                float fBlend = pUseAnims[0]->m_BlendFrames / 25.0f;
                SetDualFrame(pUseAnims[0], fAnimPrc1, pUseAnims[1], fAnimPrc1, GetMovementSpeedPrc(), fBlend);
            }
            if (!GetActiveMovement()->DisableUpperBody()) {
                SetActiveUpperBody(fAnimPrc1);
            }
        }
    }
    bool bControlsEnabled = ControlsEnabled();
    UpdateCurrentLnkAction();
    if (bControlsEnabled && !ControlsEnabled()) {
        m_bControlGotDisabled = true;
    } else {
        m_bControlGotDisabled = false;
    }
}

// 0x0032ad88: ZHitman3::ControlBody (1196 bytes)
void ZHitman3::ControlBody() {
    bool bInCutsequence = IsInCutsequence();
    if (!bInCutsequence) {
        m_CurrentStatus &= ~(PLAYER_STATUS_MASK_Moving | PLAYER_STATUS_TurnAround | PLAYER_STATUS_Turning | PLAYER_STATUS_Sneaking);
        m_CurrentStatusExtended &= ~(STATUSEXT_MASK_CrouchSneak | STATUSEXT_CrouchSneaking | STATUSEXT_ForceCrouch | STATUSEXT_ForceSneak);
        ZHM3MovementControl::Update();
        if (ControlsEnabled() && !(m_CurrentStatus & PLAYER_STATUS_ControlsLocked)) {
            UpdateMovementStatus();
            bool bCrouchSneak = false;
            if (ActionCrouchSneak()) {
                if (!GetHumanShieldTarget()) {
                    bCrouchSneak = !IsDragging();
                }
            } else if (m_bTighteningFiberWire && m_bAutoCrouchWhenTighteningFiberWire && !GetHumanShieldTarget()) {
                bCrouchSneak = !IsDragging();
            }
            bool bCrouchModeBehindTarget = false;
            if (m_bTighteningFiberWire && m_bAutoCrouchWhenTighteningFiberWire) {
                bCrouchModeBehindTarget = GetNearestFrontEnemy() && GetNearestEnemyFaceHitmanAngle() > 135.0f;
            }
            g_pGameData->GetStats().GetIntensity();
            if (bCrouchSneak) {
                if (m_bTighteningFiberWire && m_bAutoCrouchWhenTighteningFiberWire && !g_pSysInterface->m_bUseGameController && (m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion)) {
                    if (GetMovementSpeedPrc() > 1.0f) {
                        SetMovementSpeedPrc(1.0f);
                    } else if (GetMovementSpeedPrc() < 0.8f) {
                        SetMovementSpeedPrc(0.8f);
                    } else {
                        float fDiff = 1.0f - GetMovementSpeedPrc();
                        if (fDiff > 0.0001220703125f) {
                            fDiff *= g_pSysInterface->DeltaFrameTime;
                        }
                        SetMovementSpeedPrc(GetMovementSpeedPrc() + fDiff);
                    }
                }
                if (!(m_LastStatusExtended & STATUSEXT_CrouchSneaking)) {
                    m_ttCrouchSneakStartTime = g_pSysInterface->FrameTime;
                }
                m_CurrentStatusExtended |= STATUSEXT_CrouchSneaking;
                if (bCrouchModeBehindTarget) {
                    AddCurrentStatus(PLAYER_STATUS_Sneaking);
                }
            }
            if (!(m_CurrentStatus & PLAYER_STATUS_MASK_Moving)) {
                m_CurrentStatus |= PLAYER_STATUS_Turning;
            }
            if (!(m_CurrentStatus & PLAYER_STATUS_MASK_Moving) && m_MovementLast.m_bIsInMotion) {
                m_CurrentStatus |= PLAYER_STATUS_TurnAround;
            }
            if (IsInBinocularMode() || (IsInScopeMode() && !m_bFakeScopeMode)) {
                float fSpeed = g_pSysInterface->DeltaFrameTime * 0.3f;
                if (fSpeed < GetMovementSpeedPrc()) {
                    SetMovementSpeedPrc(fSpeed);
                }
            }
        } else if (m_ForceFlags.m_bForceCrouch) {
            m_CurrentStatusExtended |= STATUSEXT_CrouchSneaking;
        }
    } else {
        m_CurrentStatus &= ~(PLAYER_STATUS_MASK_Moving | PLAYER_STATUS_TurnAround | PLAYER_STATUS_Turning | PLAYER_STATUS_Sneaking);
        m_CurrentStatusExtended &= ~STATUSEXT_MASK_CrouchSneak;
        if (m_AimTarget.IsEnabled()) {
            RemoveAimTarget(0.0f, 0);
        }
        ResetFireWeapon();
    }
    if (bInCutsequence || (m_CurrentStatus & PLAYER_STATUS_Running) || (m_CurrentStatusExtended & STATUSEXT_Bit4)) {
        if (m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
            DragBody(0);
        }
    }
    if (m_ActionState.m_bSneaking) {
        if (m_CurrentStatus & PLAYER_STATUS_Running) {
            m_ActionState.m_bSneaking = false;
        } else if (m_CurrentStatusExtended & STATUSEXT_Crouching) {
            m_ActionState.m_bSneaking = false;
        } else {
            m_CurrentStatus |= PLAYER_STATUS_Sneaking;
        }
    }
    UpdateCurrentStatusBuffer();
    CalcIsCrouchingSneakingForced();
    UpdateMovementSpeedMult();
    CalcIsCrouchingSneaking();
}

// 0x0032b234: ZHitman3::ActivateAnimSegmentWithCameraBone (108 bytes)
Animation::ActiveAnimation *ZHitman3::ActivateAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed) {
    Animation::ActiveAnimation *pBoneAnim = ZLNKOBJ::ActivateAnimSegment(pAnimHeader, AnimCon, fStartFrame, fEndFrame, fAnimSpeed);
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    if (pAnimHeader->HasBone(manager, Animation::eCamera)) {
        CameraControl()->SetAndActivatePositionalCameraFollowCameraBone(this, pBoneAnim);
    }
    return pBoneAnim;
}

// 0x0032b2a0: ZHitman3::CalcAnimRemapNames (52 bytes)
void ZHitman3::CalcAnimRemapNames() {
    ZPlayer::CalcAnimRemapNames();
    GetAnims();
}

// 0x0032b2d4: ZHitman3::GetAnims (5412 bytes)
void ZHitman3::GetAnims() {
    m_pAnimKnifeMiss = GetAnimHeaderFromHandleName("/CloseCombat/Stab_01");
    m_pAnimKnifeKill01 = GetAnimHeaderFromHandleName("/Die/Knife_01");
    m_pAnimKnifeKill02 = GetAnimHeaderFromHandleName("/Die/Knife_02");
    m_pAnimKnifeKill03 = GetAnimHeaderFromHandleName("/Die/Knife_03");
    m_pAnimKnifeKillCostume = GetAnimHeaderFromHandleName("/Die/Knife_Costume");
    m_pAnimKnifeKillSitting = GetAnimHeaderFromHandleName("/Die/Knife_Sit");
    m_pAnimKnifeThrowTighten = GetAnimHeaderFromHandleName("/Weapon/UB_Throw_Knife_Tighten");
    m_pAnimKnifeHit01[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_01");
    m_pAnimKnifeHit02[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_02");
    m_pAnimKnifeHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Knife");
    m_pAnimKnifeTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_TightenKnife");
    m_pAnimKnifeHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Knife");
    m_pAnimKnifeTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_Knife");
    m_pAnimKnifeHit01[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Slash_Knife_01");
    m_pAnimKnifeHit02[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Slash_Knife_02");
    if (!m_pAnimKnifeHold[1]) {
        m_pAnimKnifeHold[1] = m_pAnimKnifeHold[0];
    }
    if (!m_pAnimKnifeTighten[1]) {
        m_pAnimKnifeTighten[1] = m_pAnimKnifeTighten[0];
    }
    if (!m_pAnimKnifeHit01[1]) {
        m_pAnimKnifeHit01[1] = m_pAnimKnifeHit01[0];
    }
    if (!m_pAnimKnifeHit02[1]) {
        m_pAnimKnifeHit02[1] = m_pAnimKnifeHit02[0];
    }
    m_pAnimHedgeCutterTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_HedgeCutter");
    m_pAnimHedgeCutterHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_HedgeCutter");
    m_pAnimHedgeCutterHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_HoldHedgeCutter");
    m_pAnimHedgeCutterMiss = GetAnimHeaderFromHandleName("/CloseCombat/UB_Miss_HedgeCutter");
    m_pAnimHedgeCutterTightenBehind = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_HedgeCutter_Behind");
    m_pAnimHedgeCutterKill = GetAnimHeaderFromHandleName("/CloseCombat/Stab_HedgeCutter_Behind");
    m_pAnimHedgeCutterTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_Hedge");
    m_pAnimHedgeCutterHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Stab_Hedge");
    m_pAnimHedgeCutterHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Hedge");
    if (!m_pAnimHedgeCutterTighten[1]) {
        m_pAnimHedgeCutterTighten[1] = m_pAnimHedgeCutterTighten[0];
    }
    if (!m_pAnimHedgeCutterHit[1]) {
        m_pAnimHedgeCutterHit[1] = m_pAnimHedgeCutterHit[0];
    }
    if (!m_pAnimHedgeCutterHold[1]) {
        m_pAnimHedgeCutterHold[1] = m_pAnimHedgeCutterHold[0];
    }
    m_pAnimPickAxeHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Pickaxe");
    m_pAnimPickAxeTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_baseballbat");
    m_pAnimPickAxeHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Baseballbat");
    m_pAnimPickAxeKill = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Pickaxe_Behind");
    m_pAnimPickAxeTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_BBat");
    m_pAnimPickAxeHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Swing_Pickaxe");
    m_pAnimPickAxeHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_BBat");
    if (!m_pAnimPickAxeHold[1]) {
        m_pAnimPickAxeHold[1] = m_pAnimPickAxeHold[0];
    }
    if (!m_pAnimPickAxeTighten[1]) {
        m_pAnimPickAxeTighten[1] = m_pAnimPickAxeTighten[0];
    }
    if (!m_pAnimPickAxeHit[1]) {
        m_pAnimPickAxeHit[1] = m_pAnimPickAxeHit[0];
    }
    m_pAnimFireExtinguisherTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_FireExtinguisher");
    m_pAnimFireExtinguisherHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Swing_FireExtinguisher");
    m_pAnimFireExtinguisherHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Fireextinguisher");
    m_pAnimFireExtinguisherKill = GetAnimHeaderFromHandleName("/CloseCombat/Swing_FireExtinguisher_Behind");
    m_pAnimFireExtinguisherTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_FireExtinguisher");
    m_pAnimFireExtinguisherHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Swing_FireExtinguisher");
    m_pAnimFireExtinguisherHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_FireExtinguisher");
    if (!m_pAnimFireExtinguisherTighten[1]) {
        m_pAnimFireExtinguisherTighten[1] = m_pAnimFireExtinguisherTighten[0];
    }
    if (!m_pAnimFireExtinguisherHit[1]) {
        m_pAnimFireExtinguisherHit[1] = m_pAnimFireExtinguisherHit[0];
    }
    if (!m_pAnimFireExtinguisherHold[1]) {
        m_pAnimFireExtinguisherHold[1] = m_pAnimFireExtinguisherHold[0];
    }
    m_pAnimBaseballBatTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_baseballbat");
    m_pAnimBaseballBatHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Swing_baseballbat");
    m_pAnimUBBaseballBatHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Baseballbat");
    m_pAnimBaseballBatKill = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Bat_Behind");
    m_pAnimBaseballBatTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_BBat");
    m_pAnimBaseballBatHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Swing_BBat");
    m_pAnimUBBaseballBatHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_BBat");
    if (!m_pAnimBaseballBatTighten[1]) {
        m_pAnimBaseballBatTighten[1] = m_pAnimBaseballBatTighten[0];
    }
    if (!m_pAnimBaseballBatHit[1]) {
        m_pAnimBaseballBatHit[1] = m_pAnimBaseballBatHit[0];
    }
    if (!m_pAnimUBBaseballBatHold[1]) {
        m_pAnimUBBaseballBatHold[1] = m_pAnimUBBaseballBatHold[0];
    }
    m_pAnimPitchforkKill = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Pitchfork_Behind");
    m_pAnimPitchforkTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Pitchfork");
    m_pAnimPitchforkHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Pitchfork");
    m_pAnimPitchforkHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Pitchfork");
    m_pAnimPitchforkTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_PitchF");
    m_pAnimPitchforkHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Stab_PitchF");
    m_pAnimPitchforkHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_PitchF");
    if (!m_pAnimPitchforkTighten[1]) {
        m_pAnimPitchforkTighten[1] = m_pAnimPitchforkTighten[0];
    }
    if (!m_pAnimPitchforkHit[1]) {
        m_pAnimPitchforkHit[1] = m_pAnimPitchforkHit[0];
    }
    if (!m_pAnimPitchforkHold[1]) {
        m_pAnimPitchforkHold[1] = m_pAnimPitchforkHold[0];
    }
    m_pAnimStunGunTightenBehind = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Stungun_Behind");
    m_pAnimStungunKill = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Stungun_Behind");
    m_pAnimStungunTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Stungun");
    m_pAnimStungunHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Stungun");
    m_pAnimHoldStunGun[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Stungun");
    m_pAnimStungunTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_Stun");
    m_pAnimStungunHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Stab_Stun");
    m_pAnimHoldStunGun[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Stun");
    if (!m_pAnimStungunTighten[1]) {
        m_pAnimStungunTighten[1] = m_pAnimStungunTighten[0];
    }
    if (!m_pAnimStungunHit[1]) {
        m_pAnimStungunHit[1] = m_pAnimStungunHit[0];
    }
    if (!m_pAnimHoldStunGun[1]) {
        m_pAnimHoldStunGun[1] = m_pAnimHoldStunGun[0];
    }
    m_pAnimHammerTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Hammer");
    m_pAnimHammerHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Hammer");
    m_pAnimHammerHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Hammer");
    m_pAnimHammerKill = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Hammer_Behind");
    m_pAnimHammerTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_Hammer");
    m_pAnimHammerHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Swing_Hammer");
    m_pAnimHammerHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Hammer");
    if (!m_pAnimHammerTighten[1]) {
        m_pAnimHammerTighten[1] = m_pAnimHammerTighten[0];
    }
    if (!m_pAnimHammerHit[1]) {
        m_pAnimHammerHit[1] = m_pAnimHammerHit[0];
    }
    if (!m_pAnimHammerHold[1]) {
        m_pAnimHammerHold[1] = m_pAnimHammerHold[0];
    }
    m_pAnimSyringeHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_HoldSyringe");
    m_pAnimSyringeHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Syringe");
    if (!m_pAnimSyringeHold[1]) {
        m_pAnimSyringeHold[1] = m_pAnimSyringeHold[0];
    }
    m_pAnimScrewdriverTightenBehind = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Screwdriver_Behind");
    m_pAnimScrewdriverKill = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Screwdriver_Behind");
    m_pAnimScrewdriverTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Scredriver");
    m_pAnimScrewdriverHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Screwdriver");
    m_pAnimScrewdriverHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Screwdriver");
    m_pAnimScrewdriverTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_ScrewDriver");
    m_pAnimScrewdriverHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Stab_ScrewDriver");
    m_pAnimScrewdriverHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_ScrewDriver");
    if (!m_pAnimScrewdriverHold[1]) {
        m_pAnimScrewdriverHold[1] = m_pAnimScrewdriverHold[0];
    }
    if (!m_pAnimScrewdriverHit[1]) {
        m_pAnimScrewdriverHit[1] = m_pAnimScrewdriverHit[0];
    }
    if (!m_pAnimScrewdriverTighten[1]) {
        m_pAnimScrewdriverTighten[1] = m_pAnimScrewdriverTighten[0];
    }
    m_pAnimShovelKill = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Shovel_behind");
    m_pAnimShovelTighten[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Thighten_Shovel");
    m_pAnimShovelHit[0] = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Shovel");
    m_pAnimShovelHold[0] = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Shovel");
    m_pAnimShovelTighten[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Tighten_Shovel");
    m_pAnimShovelHit[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Swing_Shovel");
    m_pAnimShovelHold[1] = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Shovel");
    if (!m_pAnimShovelTighten[1]) {
        m_pAnimShovelTighten[1] = m_pAnimShovelTighten[0];
    }
    if (!m_pAnimShovelHit[1]) {
        m_pAnimShovelHit[1] = m_pAnimShovelHit[0];
    }
    if (!m_pAnimShovelHold[1]) {
        m_pAnimShovelHold[1] = m_pAnimShovelHold[0];
    }
    m_pAnimCaneSwordTighten = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Sword");
    m_pAnimCaneSwordHit = GetAnimHeaderFromHandleName("/CloseCombat/Swing_Sword");
    m_pAnimCaneSwordHold = GetAnimHeaderFromHandleName("/CloseCombat/UB_Hold_Sword");
    m_pAnimCaneSwordKill = GetAnimHeaderFromHandleName("/CloseCombat/Stab_Sword_Behind");
    m_pAnimStunFront = GetAnimHeaderFromHandleName("/CloseCombat/Pacify_Front_01");
    m_pAnimDisarmTakeGun = GetAnimHeaderFromHandleName("/CloseCombat/Pacify_Front_Take_Gun01");
    m_pAnimDisarmTakeGunFast = GetAnimHeaderFromHandleName("/CloseCombat/UB_Pacify_Front_Take_Gun");
    m_pAnimStabAxe = GetAnim("Stab_Axe");
    m_pAnimUpperBodyMissAxe = GetAnim("UB_Miss_Axe");
    m_pAnimUpperBodyUseClub = GetAnim("Ub_Tighten_Club");
    m_pAnimUpperBodyHitClub = GetAnim("Ub_Swing_Club");
    m_pAnimDieSequence = GetAnimHeaderFromHandleName("/Die/Die");
    m_pAnimGarrot_01 = GetAnimHeaderFromHandleName("/Die/Garotte_01");
    m_pAnimGarrot_02 = GetAnimHeaderFromHandleName("/Die/Garotte_02");
    m_pAnimGarrot_03 = GetAnimHeaderFromHandleName("/Die/Garotte_03");
    m_pAnimGarrot_Costume = GetAnimHeaderFromHandleName("/Die/Garotte_Costume");
    m_pAnimGarrot_Chair = GetAnimHeaderFromHandleName("/Die/Garotte_Sit");
    m_pAnimUpperBodyUseGarrot = GetAnimHeaderFromHandleName("/CloseCombat/UB_TightenGarrot");
    m_pAnimStrangleQuick = GetAnimHeaderFromHandleName("/Die/Garotte_Quick");
    m_pAnimStrangleQuickHigh = GetAnimHeaderFromHandleName("/Die/Garotte_Quick_High");
    m_pAnimUpperBodyMissGarrot = m_pAnimUpperBodyUseGarrot;
    m_pAnimUpperBodyTightenGarrot01 = m_pAnimUpperBodyUseGarrot;
    m_pAnimUpperBodyTightenGarrotCrouch = GetAnimHeaderFromHandleName("/CloseCombat/UB_Tighten_Garrot_Crouch");
    m_pAnimPoisonActor = GetAnimHeaderFromHandleName("/Die/Syringe");
    m_pAnimPoisonActorCostume = GetAnimHeaderFromHandleName("/Die/Syringe_Costume");
    m_pAnimPoisonActorQuick = GetAnimHeaderFromHandleName("/Die/Syringe_Quick");
    m_pAnimPoisonActorChair = GetAnimHeaderFromHandleName("/Die/Syringe_Sit");
    m_pAnimPoisonActorBed = GetAnimHeaderFromHandleName("/Hero_Generic/Poison_Bed");
    m_pAnimPoisonItemGround = GetAnimHeaderFromHandleName("/Hero_Generic/Poison_Ground");
    m_pAnimPoisonItemTable = GetAnimHeaderFromHandleName("/Hero_Generic/Poison");
    m_pAnimPoisonItem100cm = GetAnimHeaderFromHandleName("/Hero_Generic/Poison_100");
    m_pAnimPoisonItem120cm = GetAnimHeaderFromHandleName("/Hero_Generic/Poison_120");
    m_pAnimDisarm_Gun = GetAnimHeaderFromHandleName("/_Special/Disarm_Hm_2Gun");
    m_pAnimDisarm_DualGun = GetAnimHeaderFromHandleName("/_Special/Disarm_Hm_2Gun");
    m_pAnimDisarm_Riffle = GetAnimHeaderFromHandleName("/_Special/Disarm_Hm_2Gun");
    m_pAnimFirstPersonAimRifle = GetAnim("UB_Aim_Rifle_1P");
    m_pAnimFirstPersonAimGun = GetAnim("UB_Aim_Gun_1P");
    m_pAnimFirstPersonAim2Guns = GetAnim("UB_Aim*Guns_1P");
    m_pAnimHoldSuitcase = GetAnimHeaderFromHandleName("/UB/UB_Hold_Suitcase");
    m_pAnimHoldSuitcaseReload = GetAnimHeaderFromHandleName("/UB/UB_Hold_Suitcase");
    m_pAnimHoldSuitcaseRun = GetAnimHeaderFromHandleName("/UB/UB_Hold_Suitcase");
    m_pAnimHoldSuitcaseDrainPipe = GetAnimHeaderFromHandleName("/Climb/Pipe_Up_UB_Suitcase");
    m_pAnimSuitcaseRetrieve = GetAnimHeaderFromHandleName("/Weapon/Retrieve_SniperRifle");
    m_pAnimSuitcasePack = GetAnimHeaderFromHandleName("/Weapon/Pack_Sniper");
    m_pAnimHoldSuitcaseCrouch = GetAnimHeaderFromHandleName("/Crouch/UB_Crouch_HoldSuitcase");
    m_pAnimHoldSuitcaseSneak = GetAnimHeaderFromHandleName("/Sneak/UB_Sneak_Forward_Suitcase");
    m_pAnimDragBodyLeftHand = GetAnim("UB_drag_body_left_hand");
    m_pAnimStartDragBody = GetAnimHeaderFromHandleName("/Drag/PickUpBody");
    m_pAnimPush = GetAnimHeaderFromHandleName("/CloseCombat/Push");
    m_pAnimHumanShieldGrab = GetAnimHeaderFromHandleName("/Human_Shield/Grab");
    m_pAnimHumanShieldRelease = GetAnimHeaderFromHandleName("/Human_Shield/KnockOut");
    m_pAnimHumanShieldLeftArmPose = GetAnim("UB_Human_Shield");
    m_pAnimAimAnimHumanShield = GetAnimHeaderFromHandleName("/Human_Shield/UB_Shield_Aim_Hold");
    m_pAnimAimAnimHumanShieldRecoil = GetAnimHeaderFromVariation(GetAnimVariationHandle("/Human_Shield/UB_Shield_Recoil"));
    m_pAnimThrow = GetAnimHeaderFromHandleName("/Weapon/UB_Throw_Item_Release_Straight");
    m_pAnimThrowLow = GetAnimHeaderFromHandleName("/Weapon/UB_Throw_Item_Release_Down");
    m_pAnimThrowTighten = GetAnimHeaderFromHandleName("/Weapon/UB_Throw_Item_Tighten");
    m_pAnimThrowTightenBigRightHand = GetAnimHeaderFromHandleName("/Weapon/UB_Tighten_R_Hand");
    m_pAnimThrowSuitcaseTighten = GetAnimHeaderFromHandleName("/Weapon/UB_Tighten_Suitcase");
    m_pAnimThrowSuitcase = GetAnimHeaderFromHandleName("/Weapon/Throw_Suitcase_Straight");
    m_pAnimTurnRight = GetAnimHeaderFromHandleName("/Turn/Right_90");
    m_pAnimTurnLeft = GetAnimHeaderFromHandleName("/Turn/Left_90");
    m_pAnimHoldGunBehind = GetAnimHeaderFromHandleName("/UB/UB_Hold_Gun_Behind");
    m_pAnimHoldGunFront = GetAnimHeaderFromHandleName("/UB/UB_Hold_Gun_Front");
    m_pAnimHoldGunSide = GetAnimHeaderFromHandleName("/UB/UB_Hold_Gun_Side");
    m_pAnimHoldKnifeBehind = GetAnimHeaderFromHandleName("/UB/UB_Hide_Knife_Behind");
    m_pAnimHoldKnifeFront = GetAnimHeaderFromHandleName("/UB/UB_Hide_Knife_Front");
    m_pAnimHoldKnifeSide = GetAnimHeaderFromHandleName("/UB/UB_Hide_Knife_Side");
    m_pAnimTransKnifeBehindToSide = GetAnimHeaderFromHandleName("/UB/UB_Hide_Side_Behind");
    m_pAnimTransKnifeFrontToSide = GetAnimHeaderFromHandleName("/UB/UB_Hide_Front_Side");
    m_pAnimHolsterGunSuitcase = GetAnimHeaderFromHandleName("/Weapon/PutGun_Right_Suitcase");
    m_pAnimPullItemRightSuitcase = GetAnimHeaderFromHandleName("/Weapon/PullGun_Right_Suitcase");
    m_pPullItemRight = GetAnimHeaderFromVariation(GetAnimVariationHandle("/Weapon/PullGun_Right"));
    m_pReloadPumpgun = ZAnimVariationHandle();
    m_pAnimChangeClothes = GetAnimHeaderFromHandleName("/Movement/Ambient/ChangeClothes");
    m_pAnimPickLockStart = GetAnimHeaderFromHandleName("/Hero_Generic/PickLockStart");
    m_pAnimPickLockStartSuitcase = GetAnimHeaderFromHandleName("/Hero_Generic/PickLockStart_Suitcase");
    m_pAnimPickLockLoop = GetAnimHeaderFromHandleName("/Hero_Generic/PickLockLoop");
    m_pAnimPickLockEnd = GetAnimHeaderFromHandleName("/Hero_Generic/PickLockStop");
    m_pAnimPickLockEndSuitcase = GetAnimHeaderFromHandleName("/Hero_Generic/PickLockStop_Suitcase");
    m_pAnimUseKeycard = GetAnimHeaderFromHandleName("/Hero_Generic/Swipe_KeyCard");
    m_pAnimClimbHatch = GetAnimHeaderFromHandleName("/Climb/Wall230_Up");
    m_pAnimStartStrangleInElev = GetAnimHeaderFromHandleName("/Die/Die_Elevator");
    m_pAnimUseSwitch = GetAnimHeaderFromHandleName("/Hero_Generic/PushButtonLeft");
    m_pAnimUseFirealarm = GetAnimHeaderFromHandleName("/Hero_Generic/Pull_Lever");
    m_pAnimJumpBalcony = GetAnimHeaderFromHandleName("/Hero_Generic/JumpBalcony");
    m_pSedateCIAAgent = GetAnimHeaderFromHandleName("/_Special/HmKillAgent");
    m_pPutDownSuitcase = GetAnimHeaderFromHandleName("/Hero_Generic/PutDown_Suitcase");
    m_pPickupSuitcaseLeft = GetAnimHeaderFromHandleName("/PickPut/PickUp_Suitcase_Ground");
    m_pPickupSuitcaseRight = GetAnimHeaderFromHandleName("/PickPut/PickUp_Suitcase_From_Right");
    m_pReviveCIAAgent = GetAnimHeaderFromHandleName("/_Special/CIA_WakeUp");
    m_pDropWeigth = GetAnimHeaderFromHandleName("/_Special/Drop_Weight");
    m_pBreakUtilBox = GetAnimHeaderFromHandleName("/Hero_Generic/BreakSatBox");
    m_pAnimHMUnlockDoor = GetAnimHeaderFromHandleName("/Hero_Generic/Unlock_Door");
    m_pPickUpBox = GetAnimHeaderFromHandleName("/PickPut/PickUp_Box");
    m_pPickUpBox75 = GetAnimHeaderFromHandleName("/PickPut/PickUp_Box_75");
    m_pPutDownBox = GetAnimHeaderFromHandleName("/PickPut/PutDown_Box");
    m_pPickUpBurgers = GetAnimHeaderFromHandleName("/_Special/Burger_Plate_Up");
    m_pPutDownBurgers = GetAnimHeaderFromHandleName("/_Special/Burger_Plade_Down");
    m_pBoxFromElevator = GetAnimHeaderFromHandleName("/_Special/Crate_From_Elevator");
    m_pBoxToElevator = GetAnimHeaderFromHandleName("/_Special/Crate_To_Elevator");
    m_pReloadRevolverRight = GetAnimVariationHandle("/Reload/Hardballer");
    m_pReloadPistolRight = GetAnimVariationHandle("/Reload/Hardballer");
    m_pReloadSubMachineGunRight = GetAnimVariationHandle("/Reload/Mp5");
    m_pAnimUpperBodyHoldRifle = GetAnimHeaderFromHandleName("/Weapon/UB_HoldRifle");
    m_pAnimUpperBodyHoldGun = GetAnimHeaderFromHandleName("/Weapon/UB_HoldGun");
    m_pAnimUpperBodyHold2Guns = 0;
    m_pAnimUpperBodyHoldRifleLefthand = GetAnimHeaderFromHandleName("/Weapon/UB_Hold_Rifle_Left");
    m_pAnimUpperBodyHoldMP5 = GetAnimHeaderFromHandleName("/Weapon/UB_HoldSMG");
    m_pAnimUpperBodyHoldSMGHorizontalHandle = GetAnimHeaderFromHandleName("/Weapon/UB_Hold_SMG_HorizontalHandle");
    m_pAnimUpperBodyHoldCase = GetAnim("UB_Hold_Case");
    m_pAnimUpperBodyHoldFN2000 = GetAnimHeaderFromHandleName("/Weapon/UB_Hold_FN2000");
    m_pAnim1StHoldCustomSMGNoUpgrade = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_MP5");
    m_pAnim1StRecoilCustomSMGNoUpgrade = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Recoil_Mp5");
    m_pAnim1StHoldCustomAssaultUpgrade = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Custom_SMg");
    m_pAnim1StRecoilCustomAssaultUpgrade = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Recoil_CusSMG");
    m_pHoldCrate = GetAnimHeaderFromHandleName("/UB/UB_Hold_Crate");
    m_pHoldCake = GetAnimHeaderFromHandleName("/UB/UB_Hold_Tray");
    m_pHoldToolBox = GetAnimHeaderFromHandleName("/UB/UB_Hold_Toolbox");
    m_pHoldTray = GetAnimHeaderFromHandleName("/UB/UB_Hold_Tray");
    m_pHoldBottle = GetAnimHeaderFromHandleName("/UB/UB_Hold_Glass");
    m_pHoldGlass = GetAnimHeaderFromHandleName("/UB/UB_Hold_Bottle");
    m_pHoldBible = GetAnimHeaderFromHandleName("/_Special/UB_Carry_Bible");
    m_pHoldMobile = GetAnimHeaderFromHandleName("/UB/UB_Hold_Mobile");
    m_pHoldBinoculars = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Binoculars");
    m_pHoldSausage = GetAnimHeaderFromHandleName("/UB/UB_Hold_Sausage");
    m_pAnimUpperBodyCarryBody = GetAnim("UB_Hold_Pizza");
    m_pAnimDisposeBody1 = GetAnimHeaderFromHandleName("/Carry/Dispose");
    m_pAnimDisposeBody2 = GetAnimHeaderFromHandleName("/Carry/Dispose_02");
    m_pAnimHideBodyInBed = 0;
    if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M13 || !GetHM3GameData()->GetLevelLinking()->IsGameInProgress()) {
        m_pAnimDisposeBodyTable = GetAnimHeaderFromHandleName("/Throw_Body/Throw_75cm");
    }
    m_pAnimPickupDeadBody = GetAnimHeaderFromHandleName("/Carry/Lift");
    m_pAnimDisposeBody = GetAnimHeaderFromHandleName("/Throw_Body/Throw_Dumpster");
    m_pStandDoNothing = GetAnimHeaderFromHandleName("/Movement/Ambient/Do_Nothing");
    m_pTriggerBombAnim = GetAnimHeaderFromHandleName("/Weapon/UB_Trigger_Bomb");
    m_pDualWeaponAimAnim = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Hold_Dual_HardB");
    m_pDualWeaponRecoilAnim = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Recoil_Dual_HardB");
    m_pPackRifle = GetAnimHeaderFromHandleName("/Weapon/Pack_Flightcase");
    m_pUnPackRifle = GetAnimHeaderFromHandleName("/Weapon/Unpack_Flightcase");
    m_pPickupItemLeft = GetAnimVariationHandle("/PickPut/Left");
    m_pPickupItemRight = GetAnimVariationHandle("/PickPut/Right");
    m_pOpenGasAnim = GetAnimHeaderFromHandleName("/_Special/Open_Gas");
    m_pLaptopAnim = GetAnimHeaderFromHandleName("/_Special/Use_Laptop");
    m_pHMPhoning = GetAnimHeaderFromHandleName("/_Special/Hitman_Phone_Diana");
    m_pPourFluidOnDevice = GetAnimHeaderFromHandleName("/_Special/Barbecue");
    m_pPoisonBottle = GetAnimHeaderFromHandleName("/_Special/Poison_Martini");
    m_pSwapItems = GetAnimVariationHandle("/Transitions/UB_Shift_L_to_R_Hand");
    m_pAnimUBStrechArmWhileAiming = GetAnimHeaderFromHandleName("/UB/UB_ShootPose_LeftArm");
    m_pAnim1StCHBSingleRecoilAuto = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Recoil_CusHardB_Auto");
    m_pAnim1StCHBDualRecoilAuto = GetAnimHeaderFromHandleName("/FirstPerson/UB_1P_Recoil_DualHardB_Auto");
    StoreUBHoldAnims();
}

// 0x0032c7f8: ZHitman3::StoreUBHoldAnims (1308 bytes)
void ZHitman3::StoreUBHoldAnims() {
    m_UBAnimArray.Add(m_pAnimUpperBodyHoldRifle);
    m_UBAnimArray.Add(m_pAnimHoldSuitcase);
    m_UBAnimArray.Add(m_pAnimHoldSuitcaseRun);
    m_UBAnimArray.Add(m_pAnimUpperBodyHoldRifleLefthand);
    m_UBAnimArray.Add(m_pAnimUpperBodyHoldRifle);
    m_UBAnimArray.Add(m_pAnimUpperBodyHoldGun);
    m_UBAnimArray.Add(m_pAnimUpperBodyHold2Guns);
    m_UBAnimArray.Add(m_pAnimUpperBodyHoldCase);
    m_UBAnimArray.Add(m_pHoldToolBox);
    m_UBAnimArray.Add(m_pHoldCrate);
    m_UBAnimArray.Add(m_pHoldCake);
    m_UBAnimArray.Add(m_pHoldTray);
    m_UBAnimArray.Add(m_pHoldBottle);
    m_UBAnimArray.Add(m_pHoldGlass);
    m_UBAnimArray.Add(m_pHoldBible);
    m_UBAnimArray.Add(m_pHoldMobile);
    m_UBAnimArray.Add(m_pHoldBinoculars);
    m_UBAnimArray.Add(m_pHoldSausage);
    MapUBHoldAnimsToIdx();
}

// 0x0032cd14: ZHitman3::MapUBHoldAnimsToIdx (844 bytes)
void ZHitman3::MapUBHoldAnimsToIdx() {
    for (int32 i = 0; i < GetHM3GameData()->GetNumItemTemplates(); i++) {
        ZGEOM *pGeom = GetHM3GameData()->GetItemTemplate(i);
        if (pGeom == 0) {
            continue;
        }
        if (IsGeomType<ZHM3ItemTemplate>(pGeom)) {
            ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(pGeom);
            const char *pszNormalAnim = pTemplate->GetHM3NormalHoldAnim();
            const char *pszRunAnim = pTemplate->GetHM3RunHoldAnim();
            if (!pszNormalAnim && !pszRunAnim) {
                continue;
            }
            if (pszNormalAnim && !pszNormalAnim[0]) {
                continue;
            }
            if (pszRunAnim && !pszRunAnim[0]) {
                continue;
            }
            Animation::Header *pNormalAnim = GetAnimHeaderFromHandleName(pszNormalAnim);
            Animation::Header *pRunAnim = GetAnimHeaderFromHandleName(pszRunAnim);
            for (uint32 i = 0; i < m_UBAnimArray.Count(); i++) {
                Animation::Header *pHeader = m_UBAnimArray.Get(i);
                if (pHeader == 0) {
                    continue;
                }
                if (pNormalAnim != 0 && !strcasecmp(pHeader->m_Name, pNormalAnim->m_Name)) {
                    pTemplate->SetHM3NormalHoldAnimIdx(i);
                }
                if (pRunAnim != 0 && !strcasecmp(pHeader->m_Name, pRunAnim->m_Name)) {
                    pTemplate->SetHM3RunHoldAnimIdx(i);
                }
            }
        } else if (IsGeomType<ZHM3ItemTemplateContainer>(pGeom)) {
            ZHM3ItemTemplateContainer *pTemplate = static_cast<ZHM3ItemTemplateContainer *>(pGeom);
            const char *pszNormalAnim = pTemplate->GetHM3NormalHoldAnim();
            const char *pszRunAnim = pTemplate->GetHM3RunHoldAnim();
            if (!pszNormalAnim && !pszRunAnim) {
                continue;
            }
            if (pszNormalAnim && !pszNormalAnim[0]) {
                continue;
            }
            if (pszRunAnim && !pszRunAnim[0]) {
                continue;
            }
            Animation::Header *pNormalAnim = GetAnimHeaderFromHandleName(pszNormalAnim);
            Animation::Header *pRunAnim = GetAnimHeaderFromHandleName(pszRunAnim);
            for (uint32 i = 0; i < m_UBAnimArray.Count(); i++) {
                Animation::Header *pHeader = m_UBAnimArray.Get(i);
                if (pHeader == 0) {
                    continue;
                }
                if (pNormalAnim != 0 && !strcasecmp(pHeader->m_Name, pNormalAnim->m_Name)) {
                    pTemplate->SetHM3NormalHoldAnimIdx(i);
                }
                if (pRunAnim != 0 && !strcasecmp(pHeader->m_Name, pRunAnim->m_Name)) {
                    pTemplate->SetHM3RunHoldAnimIdx(i);
                }
            }
        }
    }
}

// 0x0032d060: ZHitman3::AnimEnd (144 bytes)
void ZHitman3::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {
    if (m_CurrentStatus & PLAYER_STATUS_Dead) {
        return;
    }
    if (CameraControl()->GetCameraBoneActiveId() && CameraControl()->GetCameraBoneActiveId() == pBoneAnim->sequenceId) {
        CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    }
    ZPlayer::AnimEnd(pBoneAnim, lControl);
}

// 0x0032d0f0: ZHitman3::OnKeyholeEnter (280 bytes)
void ZHitman3::OnKeyholeEnter(ZGEOM *pDoor) {
    SPeekKeyHoleRequest sRequest;
    sRequest.rPeeker = m_rThis;
    sRequest.rDoor = pDoor->GetRef();
    SendCommand(pDoor, g_pEngineData->RegisterZMsg("MSG_PEEKHOLEREQUEST", 0, 0, 0), &sRequest);
    V3 rot = { 0.0f, 3.1415927f, 0.0f };
    mrot(sRequest.mCamMat, rot);
    CameraControl()->SetObservationMatPos(sRequest.mCamMat, sRequest.vCamPos);
    CameraControl()->PushCameraMode(ZHM3Camera::eKeyholeCamera);
    DisableControls(1);
    SetInputActive(true);
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    if (m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) {
        m_ForceFlags.m_bForceCrouch = true;
    }
}

// 0x0032d208: ZHitman3::OnKeyholeLeave (64 bytes)
void ZHitman3::OnKeyholeLeave() {
    EnableControls();
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    m_ForceFlags.m_bForceCrouch = false;
}

// 0x0032d248: ZHitman3::OnHideClosetEnter (552 bytes)
void ZHitman3::OnHideClosetEnter(ZGEOM *pDoor) {
    m_fLastEnterClosetTime = g_pSysInterface->FrameTime;
    DragBody(0);
    M33 m;
    V3 p;
    mreset(m);
    pDoor->GetCen(p);
    pDoor->GetRootMatPos(m, p);
    CameraControl()->SetObservationMatPos(m, p);
    CameraControl()->PushCameraMode(ZHM3Camera::eClosetCamera);
    DisableControls(1);
    SetInputActive(true);
    m_pCloset = pDoor;
    SetVisibleToCameraUpdate(false);
    pDoor->Hide(true);
    m_CurrentStatusExtended |= STATUSEXT_InCloset;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    m_pCloset->SendCommand(g_pEngineData->RegisterZMsg("actionhide", 0, 0, 0), 0, 0);
    if (GetRHandItem()) {
        GetRHandItem()->Hide(true);
    }
    if (GetLHandItem()) {
        GetLHandItem()->Hide(true);
    }
    m_iObjectVisibleFlags[0] |= VISIBLE_InCloset;
    SendObjectVisibleUpdate();
    ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(this);
    if (GetHM3GameData()->GetLevelControl()) {
        GetHM3GameData()->GetLevelControl()->OnHitmanHideInCloset(pDoor);
    }
    PlayFootStep(ZLNKWHANDS::CENTER);
}

// 0x0032d470: ZHitman3::OnHideClosetLeave (824 bytes)
void ZHitman3::OnHideClosetLeave() {
    V3 s0;
    V3 c0;
    M33 m0;
    V3 v0;
    V3 v1;
    float fMin;
    V3 vDir;
    m_pCloset->GetSize(s0);
    m_pCloset->GetCen(c0);
    m_pCloset->GetRootPoint(c0);
    m_pCloset->GetRootTM(m0, v0);
    v3copy(v0, m0);
    vnorm(v0);
    vneg(v0);
    GetRootTM(m0, v1);
    c0[1] = v1[1];
    fMin = s0[0];
    if (s0[1] < fMin) {
        fMin = s0[1];
    }
    if (s0[2] < fMin) {
        fMin = s0[2];
    }
    fMin *= 1.5f;
    fMin += m_vCenterSize[2];
    vscalar(v0, fMin);
    vadd(v0, c0);
    v0[1] += GetCenterHeight();
    m_pCloset->GetRootTM(m0, vDir);
    v3copy(vDir, m0);
    vnorm(vDir);
    createmat(m0, vDir, 0);
    m_bMatPosForced = true;
    mcpy(m_mForceMat, m0);
    v3copy(m_vForcePos, v0);
    v0[1] -= GetCenterHeight();
    SetRootTMParent(m0, v0);
    m_pCloset->SendCommand(g_pEngineData->RegisterZMsg("actionshow", 0, 0, 0), 0, 0);
    if (GetRHandItem()) {
        GetRHandItem()->Hide(false);
    }
    if (GetLHandItem()) {
        GetLHandItem()->Hide(false);
    }
    EnableControls();
    m_pCloset->Hide(false);
    m_CurrentStatusExtended &= ~STATUSEXT_InCloset;
    SetVisibleToCameraUpdate(true);
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    ZCheckVisible::Instance().AddSeeablePlayer(this);
    m_fLastExitClosetTime = g_pSysInterface->FrameTime;
    PlayFootStep(ZLNKWHANDS::CENTER);
}

// 0x0032d7a8: ZHitman3::OnMapEnter (192 bytes)
void ZHitman3::OnMapEnter() {
    GetHM3GameData()->GetEventCamera()->HideEventCamera();
    if (m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) {
        m_ForceFlags.m_bForceCrouch = true;
    }
    if (IsDraggingBody()) {
        m_ForceFlags.m_bDragPosForced = true;
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rDragTarget));
        GetIKBonePos(static_cast<uint8>(pActor->m_iDragBone), m_vForceDragpos);
        GetRootPoint(m_vForceDragpos);
        pActor->SetForceOnScreen(true);
    }
}

// 0x0032d868: ZHitman3::OnMapLeave (136 bytes)
void ZHitman3::OnMapLeave() {
    GetHM3GameData()->GetEventCamera()->ShowEventCamera();
    m_ForceFlags.m_bForceCrouch = false;
    m_fMapClosedTime = g_pSysInterface->FrameTime;
    if (IsDragging()) {
        static_cast<ZActor *>(ZGEOM::RefToPtr(m_rDragTarget))->SetForceOnScreen(false);
    }
}

// 0x0032d8f0: ZHitman3::OnGenericGuideEnter (48 bytes)
void ZHitman3::OnGenericGuideEnter() {
    if (IsDualWeaponInBothHands()) {
        m_DontAnimateAttachers = 1;
    }
}

// 0x0032d920: ZHitman3::OnGenericGuideLeave (44 bytes)
void ZHitman3::OnGenericGuideLeave() {
    if (IsDualWeaponInBothHands()) {
        m_DontAnimateAttachers = 0;
    }
}

// 0x0032d94c: ZHitman3::OnClimbGuideLeave (44 bytes)
void ZHitman3::OnClimbGuideLeave() {
    if (IsDualWeaponInBothHands()) {
        m_DontAnimateAttachers = 0;
    }
}

// 0x0032d978: ZHitman3::OnClimbGuideEnter (1500 bytes)
void ZHitman3::OnClimbGuideEnter() {
    if (IsDualWeaponInBothHands()) {
        m_DontAnimateAttachers = 1;
        return;
    }
    if (GetLHandWeapon() && !IsDualWeapon(GetLHandWeapon()) && !GetRHandItem() && !IsDualWeaponsEquipped() && !IsItemActionQueued(this)) {
        ZItem *pItem = GetLHandItem();
        DetachItemFromLeftHand(pItem);
        AttachItemToRightHand(pItem);
        ZItemTemplate *pTemplate = pItem->GetItemTemplate();
        if (pTemplate) {
            GetHM3GameData()->GetOSD()->ActionGetItem(
                ZHM3ItemTool::GetHM3Type(pTemplate->Name()));
        }
        return;
    }
    if (GetLHandItem() && !GetLHandWeapon() && GetLHandItem()->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !IsItemActionQueued(this)) {
        SlipLeftHandItem(false);
    }
    if (GetRHandItem() && !GetRHandWeapon() && GetRHandItem()->GetItemTemplate()->GetItemHands() == IH_TWOHANDED && !IsItemActionQueued(this)) {
        SlipRightHandItem(false);
    }
}

// 0x0032df54: ZHitman3::KillHitmanInCloset (36 bytes)
void ZHitman3::KillHitmanInCloset() {
    TakeDamageBase(20.0f);
    return;
}

// 0x0032df78: ZHitman3::OnRoomChange (576 bytes)
void ZHitman3::OnRoomChange(ZROOM *pRoom) {
    ZSecurityZone *pSecurityZone = static_cast<ZSecurityZone *>(pRoom->FindEvent("SecurityZone"));
    if (pSecurityZone) {
        m_eRoomZone = pSecurityZone->GetZone();
    } else if (m_pZoneControl) {
        if (&m_pZoneControl->pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            m_pZoneControl->pExData->_Events.InitValueRun(RRun);
            REF r = m_pZoneControl->pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(r);
                if (pEvent && !strcasecmp(pEvent->EventName(), "ZoneControl")) {
                    ZZoneControl *pZoneControl = static_cast<ZZoneControl *>(pEvent);
                    if (pZoneControl->IsRoomInList(pRoom)) {
                        m_eRoomZone = pZoneControl->GetZone();
                        break;
                    }
                }
                m_pZoneControl->pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                r = m_pZoneControl->pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    } else {
        m_eRoomZone = eZoneNone;
    }
    m_bIsInOutsideLocation = m_pBaseGeom->GetOwnerRoom()->IsOutside();
}

// 0x0032e1b8: ZHitman3::IsFirstPersonCamera (56 bytes)
bool ZHitman3::IsFirstPersonCamera() const {
    if (!m_pCameraControl) {
        return false;
    }
    switch (m_pCameraControl->GetCurrentCameraMode()) {
    case ZHM3Camera::e1stPersonCamera:
    case ZHM3Camera::eSniperScopeCamera:
    case ZHM3Camera::eBinocularCamera:
        return true;
    default:
        return false;
    }
}

// 0x0032e1f0: ZHitman3::IsKeyholeCamera (32 bytes)
bool ZHitman3::IsKeyholeCamera() const {
    return m_pCameraControl && m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eKeyholeCamera;
}

// 0x0032e210: ZHitman3::IsInScopeMode (60 bytes)
bool ZHitman3::IsInScopeMode() const {
    bool bInScopeMode = false;
    if (m_pCameraControl) {
        if (m_bFakeScopeMode || m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera || m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eBinocularCamera) {
            bInScopeMode = true;
        }
    }
    return bInScopeMode;
}

// 0x0032e24c: ZHitman3::OnFirstPersonModeEnter (120 bytes)
void ZHitman3::OnFirstPersonModeEnter() {
    SetMovementControlType(eHM3FirstPerson);
    IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, false);
    InvalidateAttachedItems();
    m_bFirstPersonModeBones = true;
    if (CameraControl()) {
        ZCAMERA *pCamera = static_cast<ZCAMERA *>(CameraControl()->m_pBaseGeom);
        pCamera->CameraCon |= CAMERA_FIRST_PERSON;
    }
}

// 0x0032e2c4: ZHitman3::OnFirstPersonModeLeave (152 bytes)
void ZHitman3::OnFirstPersonModeLeave() {
    SetMovementControlType(eHM3ThirPerson);
    IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, false);
    InvalidateAttachedItems();
    m_bFirstPersonModeBones = false;
    RemoveAimTarget(0.0f, 0);
    if (CameraControl()) {
        ZCAMERA *pCamera = static_cast<ZCAMERA *>(CameraControl()->m_pBaseGeom);
        pCamera->CameraCon &= ~CAMERA_FIRST_PERSON;
    }
}

// 0x0032e35c: ZHitman3::InvalidateAttachedItems (420 bytes)
void ZHitman3::InvalidateAttachedItems() {
    for (ZStackArray<12, ZBoneModifyBase::ZAttachGeom>::iterator it = m_pBoneModify->m_AttachedGeoms.begin(); it != m_pBoneModify->m_AttachedGeoms.end(); it++) {
        ZGEOM *pItem = ZGEOM::RefToPtr((*it).m_rBaseGeom);
        if (IsGeomType<ZItem>(pItem)) {
            const ZBaseGeom *pBaseGeom;
            for (pBaseGeom = pItem->m_pBaseGeom; pBaseGeom; pItem->RecurGetNext(&pBaseGeom)) {
                if (pBaseGeom && IsGeomType<ZSTDOBJ>(pBaseGeom)) {
                    IDraw::Instance().RemoveBaseGeom(const_cast<ZBaseGeom *>(pBaseGeom), true);
                }
            }
        }
    }
    for (int i = 0; i < m_iNumAccessoryGeoms; i++) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_aAccessoryGeoms[i].rGeom);
        IDraw::Instance().RemoveBaseGeom(pGeom->m_pBaseGeom, true);
    }
}

// 0x0032e500: ZHitman3::OnFirstPersonModeForceThirdPersonModeEnter (88 bytes)
bool ZHitman3::OnFirstPersonModeForceThirdPersonModeEnter() {
    SetIsCameraToggleAllowed(false);
    if (!IsFirstPersonCamera()) {
        return false;
    }
    m_iOnFirstPersonModeForceThirdPersonModeCount++;
    CameraControl()->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
    return true;
}

// 0x0032e558: ZHitman3::OnFirstPersonModeForceThirdPersonModeLeave (76 bytes)
void ZHitman3::OnFirstPersonModeForceThirdPersonModeLeave() {
    SetIsCameraToggleAllowed(true);
    if (m_iOnFirstPersonModeForceThirdPersonModeCount != 0) {
        m_iOnFirstPersonModeForceThirdPersonModeCount--;
        CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    }
}

// 0x0032e5a4: ZHitman3::ActivateTimeMultEffect (24 bytes)
void ZHitman3::ActivateTimeMultEffect(float fValue, float fTimeEaseIn, float fTimeEaseOut) {
    m_pTimeMultEffectControl->Activate(fValue, fTimeEaseIn, fTimeEaseOut);
}

// 0x0032e5bc: ZHitman3::ActivateTimeMultEffectWithTimeCheck (24 bytes)
void ZHitman3::ActivateTimeMultEffectWithTimeCheck(float fValue, float fTimeEaseIn, float fTimeEaseOut, float fMinDeltaTime) {
    m_pTimeMultEffectControl->ActivateWithTimeCheck(fValue, fTimeEaseIn, fTimeEaseOut, fMinDeltaTime);
}

// 0x0032e5d4: ZHitman3::StopTimeMultEffect (24 bytes)
void ZHitman3::StopTimeMultEffect() {
    m_pTimeMultEffectControl->Stop();
}

// 0x0032e5ec: ZHitman3::StopAudioEffects (24 bytes)
void ZHitman3::StopAudioEffects() {
    Audio::DeleteSound(m_AudioEffect_Dying);
}

// 0x0032e604: ZHitman3::CreateMovements (864 bytes)
void ZHitman3::CreateMovements() {
    ZPlayer::CreateMovements();
    RegisterMovement(new ZHM3MovementFall(this, HM3MC_FALL));
    m_pMovementGuideToMatPos = new ZHM3MovementGuideToMatPos(this, HM3MC_GUIDEMATPOS);
    RegisterMovement(m_pMovementGuideToMatPos);
    RegisterMovement(new ZHM3MovementHumanShield(this, HM3MC_HUMANSHIELD));
    RegisterMovement(new ZHM3MovementClimbWall(this, HM3MC_CLIMBWALL));
    RegisterMovement(new ZHM3MovementHugWall(this, HM3MC_WALLHUG));
    RegisterMovement(new ZHM3MovementClimbBox(this, HM3MC_CLIMBONTO));
    RegisterMovement(new ZHM3MovementPassObstacle(this, HM3MC_PASSOBSTACLE));
    RegisterMovement(new ZHM3MovementClimbThroughWindow(this, HM3MC_CLIMBWINDOW));
    RegisterMovement(new ZHM3MovementScaleWall(this, HM3MC_PULLUPONTOWALL));
    RegisterMovement(new ZHM3MovementClimbLadder(this, HM3MC_CLIMBLADDER));
    RegisterMovement(new ZHM3MovementClimbDrainPipe(this, HM3MC_CLIMBDRAINPIPE));
    RegisterMovement(new ZHM3MovementJumpBalcony(this, HM3MC_JUMPBALCONY));
    RegisterMovement(new ZHM3MovementDead(this, HM3MC_DEAD));
    RegisterMovement(new ZHM3MovementKillTargetAnimLineup(this, HM3MC_KILLTARGETLINEUP));
    RegisterMovement(new ZHM3MovementCutsequence(this, HM3MC_CUTSEQUENCE));
    RegisterMovement(new ZHM3MovementDialog(this, HM3MC_DIALOG));
    RegisterMovement(new ZHM3MovementOnTable(this, HM3MC_M13TABLE));
}

// 0x0032e964: ZHitman3::CreateMovementBaseMove (72 bytes)
ZMovementBase *ZHitman3::CreateMovementBaseMove() {
    return new ZHM3MovementPrimaryMove(this, MC_BASEMOVE);
}

// 0x0032e9ac: ZHitman3::CreateMovementGuide (72 bytes)
ZMovementBase *ZHitman3::CreateMovementGuide() {
    return new ZHM3MovementGuide(this, MC_GUIDE);
}

// 0x0032e9f4: ZHitman3::GetMovementKillTargetLineup (36 bytes)
ZHM3MovementKillTargetAnimLineup *ZHitman3::GetMovementKillTargetLineup() const {
    return static_cast<ZHM3MovementKillTargetAnimLineup *>(GetMovement(HM3MC_KILLTARGETLINEUP));
}

// 0x0032ea18: ZHitman3::GetMovementHumanShield (36 bytes)
ZHM3MovementHumanShield *ZHitman3::GetMovementHumanShield() const {
    return static_cast<ZHM3MovementHumanShield *>(GetMovement(HM3MC_HUMANSHIELD));
}

// 0x0032ea3c: ZHitman3::GetMovementHugWall (36 bytes)
ZHM3MovementHugWall *ZHitman3::GetMovementHugWall() const {
    return static_cast<ZHM3MovementHugWall *>(GetMovement(HM3MC_WALLHUG));
}

// 0x0032ea60: ZHitman3::GetMovementOnTable (36 bytes)
ZHM3MovementOnTable *ZHitman3::GetMovementOnTable() const {
    return static_cast<ZHM3MovementOnTable *>(GetMovement(HM3MC_M13TABLE));
}

// 0x0032ea84: ZHitman3::GetMovementClimbWall (36 bytes)
ZHM3MovementClimbWall *ZHitman3::GetMovementClimbWall() const {
    return static_cast<ZHM3MovementClimbWall *>(GetMovement(HM3MC_CLIMBWALL));
}

// 0x0032eaa8: ZHitman3::GetCombatStrength (172 bytes)
float ZHitman3::GetCombatStrength() {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (pWeapon && IsGeomType<ZHM3ItemWeapon>(pWeapon)) {
        ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetWeaponTemplate());
        return (pTemplate->GetWeaponStrength() * m_fHitpoints) / m_fHitpointsMax;
    }
    return 0.0f;
}

// 0x0032eb54: ZHitman3::PlayHitmanSound (224 bytes)
SREF ZHitman3::PlayHitmanSound(int32 lDefIndex) {
    if (IsSpeechPlaying()) {
        return 0;
    }
    m_lCurrentDefIndex = lDefIndex;
    SREF rSource = PlaySpeech(lDefIndex, eAudioEvent_NONE, true);
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
    if (pSource != 0) {
        if (pSource->m_iVolume == 0) {
            pSource->m_fMinDist = 1.0f;
            pSource->m_fMaxDist = 2.0f;
        } else {
            pSource->m_fMinDist = 100.0f;
            pSource->m_fMaxDist = pSource->m_iVolume * 5.1200652f;
            pSource->m_fMaxDist *= 100.0f;
        }
        pSource->m_iVolume = 30;
    }
    return rSource;
}

// 0x0032ec34: ZHitman3::CanOperateKeyCardReader (480 bytes)
bool ZHitman3::CanOperateKeyCardReader(ZGEOM *pKeyCardReader, ZAction *pAction) const {
    V3 v0;
    V3 v1;
    M33 m0;
    vzero(v1);
    pKeyCardReader->GetRootPoint(v1);
    if (!IsFirstPersonCamera()) {
        GetIKBoneMatPos(PelvisBoneIndex(), m0, v0);
        GetRootMatPos(m0, v0);
    } else {
        GetRootCenter(m0, v0);
    }
    if (vdist(v0, v1) < 80.0f && IsItemActionInFront(pAction, 60.0f)) {
        V3 vKCNorm;
        V3 vCen;
        V3 vKCToHm;
        zmath::vset(vKCNorm, 0.0f, 0.0f, -1.0f);
        pKeyCardReader->GetRootVect(vKCNorm);
        pKeyCardReader->GetCen(vCen);
        pKeyCardReader->GetRootPoint(vCen);
        vsub(vKCToHm, v0, vCen);
        vnorm(vKCNorm);
        vnorm(vKCToHm);
        if (ZDot(vKCNorm, vKCToHm) < 0.0f)
            return false;
        return true;
    }
    return false;
}

// 0x0032ee14: ZHitman3::CanOperateSwitch (560 bytes)
bool ZHitman3::CanOperateSwitch(ZGEOM *pSwitch, ZAction *pAction, long iActionType) const {
    V3 vHitman;
    V3 vSwitch;
    M33 mHitman;
    vzero(vHitman);
    vzero(vSwitch);
    if (iActionType == AT_USELIGHTSWITCH || iActionType == AT_USEFIREALARM) {
        pSwitch->GetCen(vSwitch);
    }
    pSwitch->GetRootPoint(vSwitch);
    GetIKBoneMatPos(PelvisBoneIndex(), mHitman, vHitman);
    GetRootMatPos(mHitman, vHitman);
    if (iActionType == AT_USEFIREALARM) {
        vHitman[1] += 55.0f;
    }
    if (vdist(vHitman, vSwitch) < 80.0f && IsItemActionInFront(pAction, 60.0f)) {
        V3 vDir;
        V3 p2;
        vsub(vDir, vHitman, vSwitch);
        vDir[1] = 0.0f;
        vnorm(vDir);
        zmath::vset(p2, 0.0f, 0.0f, -100.0f);
        pSwitch->GetRootVect(p2);
        vnorm(p2);
        float fAngle = RadToDeg(safe_acos(ZDot(vDir, p2)));
        if (fAngle <= 30.0f) {
            return true;
        }
    }
    return false;
}

// 0x0032f044: ZHitman3::CanPlaceBomb (68 bytes)
bool ZHitman3::CanPlaceBomb(ZGEOM *pObject) const {
    ZPlaceBomb *pPlaceBomb = static_cast<ZPlaceBomb *>(pObject->FindEvent("PlaceBomb"));
    if (pPlaceBomb) {
        return pPlaceBomb->CanPlace();
    }
    return false;
}

// 0x0032f088: ZHitman3::CanActionKill (220 bytes)
bool ZHitman3::CanActionKill(ZAction *pAction) {
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum();
    ZGEOM *pGeom = pAction->m_pBaseGeom;
    pGeom->GetRootTM(m1, p1);
    GetRootCenter(m0, p0);
    float fActionDist = vdist(p0, p1);
    if (fActionDist < 200.0f) {
        float fActionAngle = ZAbs(GetAngleToGeomDir(pGeom->GetRef()));
        if (fActionAngle < 30.0f) {
            return true;
        }
    }
    return false;
}

// 0x0032f164: ZHitman3::CheckDisposeGeoms (592 bytes)
void ZHitman3::CheckDisposeGeoms() {
    m_pChuteColiGeom = 0;
    m_pBedGeom = 0;
    m_RailInfo.pRailGeom = 0;
    V3 v0;
    V3 zdir;
    M33 m0;
    GetRootTM(m0, v0);
    vcopy(zdir, m0);
    vnorm(zdir);
    vscalar(zdir, -100.0f);
    v0[1] += 25.0f;
    COLI coli;
    vcopy(coli.lp, v0);
    vcopy(coli.ln, zdir);
    coli.m_bBothSides = true;
    if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
        return;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
    if (!striwcmp(pGeom->Name(), "*Rail*")) {
        m_RailInfo.pRailGeom = pGeom;
        vcopy(m_RailInfo.vColiPt, coli.cp);
        vcopy(m_RailInfo.vP1, coli.vP1);
        vcopy(m_RailInfo.vP2, coli.vP2);
        vcopy(m_RailInfo.vP3, coli.vP3);
        pGeom->GetRootPoint(m_RailInfo.vP1);
        pGeom->GetRootPoint(m_RailInfo.vP2);
        pGeom->GetRootPoint(m_RailInfo.vP3);
    } else if (!striwcmp(pGeom->Name(), "*chutecontrol*")) {
        m_pChuteColiGeom = pGeom;
    } else if (!striwcmp(pGeom->Name(), "*Bed*")) {
        m_pBedGeom = pGeom;
    }
}

// 0x0032f3b4: ZHitman3::CanHitmanGrabObject (684 bytes)
bool ZHitman3::CanHitmanGrabObject(const ZGEOM *pObject) const {
    if (m_pGrab) {
        return false;
    }
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 v0;
    if (IsGeomType<ZLNKOBJ>(pObject)) {
        const ZLNKOBJ *link = geom_cast<ZLNKOBJ>(pObject);
        GetIKBoneMatPos(m_BoneGrabIndex, m0, p0);
        GetRootMatPos(m0, p0);
        v3copy(p1, p0);
        link->GetLocalPoint(p1);
        const uint32 nr = link->GetBoneFromPoint(p1);
        if (!nr) {
            return false;
        }
        const ZBone *pBone = &link->m_pBoneModify->GetBones(link)[nr];
        mcpy(m0, pBone->_Mat);
        v3copy(p1, pBone->_Pos);
        link->GetRootMatPos(m0, p1);
        vsub(v0, p1, p0);
    } else {
        pObject->GetRootTM(m1, p1);
        vmmul(v0, pObject->m_pBaseGeom->m_vCen, m1);
        vadd(p1, v0);
        GetRootTM(m0, p0);
        vmmul(v0, m_pBaseGeom->m_vCen, m0);
        vadd(p0, v0);
        v0[0] = p1[0] - p0[0];
        v0[1] = 0.0f;
        v0[2] = p1[2] - p0[2];
    }
    if (vlen2(v0) < 2500.0f) {
        const V1 fAngle = GetAngleToObject(pObject->GetRef());
        if (ZAbs(fAngle) < 100.0f) {
            return true;
        }
    }
    return false;
}

// 0x0032f660: ZHitman3::CanHitmanClimbHatch (288 bytes)
bool ZHitman3::CanHitmanClimbHatch(ZGEOM *pHatch) {
    M33 m0;
    M33 m1;
    V3 v0;
    V3 v1;
    V3 s0;
    V3 v2;
    if (!IsInElevator()) {
        return false;
    }
    GetRootCenter(m0, v0);
    pHatch->GetRootTM(m1, v1);
    pHatch->GetSize(s0);
    s0[0] += 30.0f;
    s0[2] += 30.0f;
    if (v0[1] > v1[1]) {
        return false;
    }
    vsub(v2, v0, v1);
    vmtmul(v2, v2, m1);
    if (ZAbs(v2[0]) < s0[0] && ZAbs(v2[2]) < s0[2]) {
        return true;
    }
    return false;
}

// 0x0032f780: ZHitman3::StartActionClimbHatch (708 bytes)
void ZHitman3::StartActionClimbHatch(ZGEOM *pHatch) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (m_CurrentStatus &= PLAYER_STATUS_DraggingBody) {
        ControlDrop(0);
    }
    ZItem *pPostItem = 0;
    if (!IsDualWeaponsEquipped()) {
        if (GetRHandItem() && !IsGeomType<ZItemWeapon>(GetRHandItem()) && GetRHandItem()->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
            SlipRightHandItem(false);
        }
        if (GetLHandItem()) {
            if (!IsGeomType<ZItemWeapon>(GetLHandItem()) && GetLHandItem()->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
                SlipLeftHandItem(false);
            } else if (GetLHandItem()->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                pPostItem = GetLHandItem();
                AddAction(LNKACTION_PutItem, 0);
            }
        }
    } else if (IsDualWeaponInBothHands()) {
        SetDontAnimateAttachers(1);
    }
    ZHitmanActionClimbHatch *pAction = new ZHitmanActionClimbHatch(HITMANACTION_ClimbHatch, this, pHatch);
    pAction->SetAnim(m_pAnimClimbHatch);
    RunLnkAction(pAction);
    if (pPostItem) {
        AddAction(LNKACTION_GetItem, pPostItem->GetRef());
    }
}

// 0x0032fa44: ZHitman3::StartActionUseSwitch (364 bytes)
void ZHitman3::StartActionUseSwitch(ZGEOM *pSwitch, EHM3Action iAction, bool bSendCommandToSwitch) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (m_CurrentStatus &= PLAYER_STATUS_DraggingBody) {
        ControlDrop(0);
    }
    ZHitmanActionUseSwitch *pAction = static_cast<ZHitmanActionUseSwitch *>(CreateLnkAction(HITMANACTION_UseSwitch));
    if (GetRHandItem()) {
        EmptyLHand(false, false);
    } else {
        EmptyLHand(true, false);
    }
    switch (iAction) {
    case eUseSwitch:
        pAction->SetAnim(m_pAnimUseSwitch);
        pAction->SetDist(45.0f);
        break;
    case eUseLightSwitch:
        pAction->SetAnim(m_pAnimUseSwitch);
        pAction->SetDist(55.0f);
        pAction->SetOffsetX(13.0f);
        break;
    case eUseFireAlarm:
        pAction->SetAnim(m_pAnimUseFirealarm);
        pAction->SetDist(75.0f);
        break;
    default:
        ZDebugBreak();
        break;
    }
    pAction->SetSwitch(pSwitch);
    pAction->SetSendCommandToSwitch(bSendCommandToSwitch);
    RunLnkAction(pAction);
}

// 0x0032fbb0: ZHitman3::CanHitmanStrangleInElevator (1132 bytes)
bool ZHitman3::CanHitmanStrangleInElevator(ZGEOM *pHatch) {
    m_pElevatorStrangleTarget = 0;
    if (!IsInElevator()) {
        return false;
    }
    ZItem *pItem = GetRHandItem();
    if (!pItem || !IsGeomType<ZHM3ItemWeapon>(pItem)) {
        return false;
    }
    if (static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType() != eHM3CC_FiberWire_01) {
        return false;
    }
    M33 m0;
    M33 m1;
    V3 v0;
    V3 v1;
    V3 s0;
    V3 vDir;
    ZBaseGeom *pBaseGeoms[32];
    V3 sE;
    int iNumGeoms;
    GetRootCenter(m0, v0);
    pHatch->GetRootTM(m1, v1);
    pHatch->GetSize(s0);
    s0[0] += 30.0f;
    s0[2] += 30.0f;
    if (v0[1] < v1[1]) {
        return false;
    }
    mreset(m0);
    vreset(v0);
    GetRootTM(m0, v0);
    v1[1] = v0[1];
    vsub(vDir, v1, v0);
    if (vlen(vDir) > 150.0f) {
        return false;
    }
    v3copy(v0, m0);
    vneg(v0);
    vnorm(v0);
    vnorm(vDir);
    if (ZDot(vDir, v0) < 0.5f) {
        return false;
    }
    ZGEOM::RefToPtr(m_rContainingElevator)->GetSize(sE);
    s0[1] = sE[1] * 2.0f;
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pBaseGeoms, &pBaseGeoms[32], GT_Groups, m1, v1, s0, COLIMASK_Background | COLIMASK_NoWalk, false, true, true);
    if (iNumGeoms == 0) {
        return false;
    }
    for (int i = 0; i < iNumGeoms; i++) {
        if (!IsGeomType<ZGROUP>(pBaseGeoms[i])) {
            continue;
        }
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(pBaseGeoms[i]->m_pExtraGeom)->m_pGroupFirst; pBaseGeom != 0; pBaseGeom = pBaseGeom->Next()) {
            if (!IsGeomType<ZHM3Actor>(pBaseGeom)) {
                continue;
            }
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pBaseGeom->m_pExtraGeom);
            if (pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
                continue;
            }
            if (!pActor->IsInElevator()) {
                continue;
            }
            M33 m0;
            V3 v0;
            V3 v1;
            vreset(v1);
            pActor->GetRootPoint(v1);
            pActor->GetBoneMatPos(m0, v0, HEAD);
            pActor->GetRootMatPos(m0, v0);
            if (ZAbs(ZAbs(v0[1]) - ZAbs(v1[1])) < 120.0f) {
                continue;
            }
            m_pElevatorStrangleTarget = pActor;
        }
    }
    return m_pElevatorStrangleTarget != 0;
}

// 0x0033001c: ZHitman3::StartActionStrangleInElevator (172 bytes)
void ZHitman3::StartActionStrangleInElevator(ZGEOM *pHatch, ZHM3Actor *pTarget) {
    if (CurrentLnkActionId() != 0) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    ZHitmanStartStrangleInElev *pAction = static_cast<ZHitmanStartStrangleInElev *>(CreateLnkAction(HITMANACTION_StartStrangleInElev));
    pAction->SetAnim(m_pAnimStartStrangleInElev);
    pAction->SetTarget(pTarget);
    pAction->SetHatch(pHatch);
    RunLnkAction(pAction);
}

// 0x003300c8: ZHitman3::CanHitmanOperateElevatorButton (340 bytes)
bool ZHitman3::CanHitmanOperateElevatorButton(ZGEOM *pObject) {
    V3 v0;
    V3 v1;
    M33 m0;
    pObject->GetWorldPosition(v1);
    GetIKBoneMatPos(PelvisBoneIndex(), m0, v0);
    GetRootMatPos(m0, v0);
    if (vdist(v0, v1) < 100.0f) {
        COLI coli;
        vcopy(coli.lp, v0);
        vsub(coli.ln, v1, v0);
        coli.m_bBothSides = true;
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false) && coli.ColiRef != pObject->GetRef()) {
            return false;
        }
        return true;
    }
    return false;
}

// 0x0033021c: ZHitman3::CanHideBodyOnTable (292 bytes)
bool ZHitman3::CanHideBodyOnTable(ZAction *pAction) const {
    if (!IsDragging()) {
        return false;
    }
    ZHM3Actor *pBody = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rDragTarget));
    if (!pBody || pBody->IsWearingClothes()) {
        return false;
    }
    M33 m;
    V3 p;
    pAction->m_pBaseGeom->GetRootTM(m, p);
    GetLocalPoint(p);
    p[1] = 0.0f;
    float d = vnorm(p);
    if (d > 100.0f) {
        return false;
    }
    if (p[2] > 0.0f) {
        return false;
    }
    vzero(p);
    GetRootPoint(p);
    pAction->m_pBaseGeom->GetLocalPoint(p);
    if (p[0] > 30.0f || p[0] < -30.0f) {
        return false;
    }
    return true;
}

// 0x00330340: ZHitman3::CanUseWeaponStorage (336 bytes)
bool ZHitman3::CanUseWeaponStorage(ZAction *pAction) const {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        return false;
    }
    if (IsDualWeaponsEquipped()) {
        return false;
    }
    if (!pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
        return false;
    }
    M33 m;
    V3 p;
    pAction->m_pBaseGeom->GetRootTM(m, p);
    GetLocalPoint(p);
    if (ZAbs(p[1]) > 150.0f) {
        return false;
    }
    p[1] = 0.0f;
    float d = vnorm(p);
    if (d > 200.0f) {
        return false;
    }
    if (p[2] > 0.0f) {
        return false;
    }
    ZHitmanWeaponStorage *pStorage = static_cast<ZHitmanWeaponStorage *>(pAction->m_pBaseGeom->FindEvent("ZHitmanWeaponStorage"));
    if (pStorage) {
        return pStorage->CanAddWeaponToStorage(static_cast<ZHM3ItemWeapon *>(pWeapon));
    }
    return false;
}

// 0x00330490: ZHitman3::UpdateElevatorState (704 bytes)
void ZHitman3::UpdateElevatorState() {
    m_bHMIsOnTopOfElevator = false;
    REF rClosestElev = GetHM3GameData()->FindClosestElevator(GetRef(), 1000.0f);
    if (rClosestElev) {
        ZGROUP *pElevGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rClosestElev));
        ZELEVATORBOUND *pBound = 0;
        V3 s0;
        V3 v0;
        V3 v1;
        V3 v2;
        M33 m0;
        M33 m1;
        REF rHatch;
        SendCommand(pElevGroup, g_pEngineData->RegisterZMsg("GETELEVBOUND", 0, 0, 0), &pBound);
        if (pBound) {
            pBound->GetSize(s0);
            pBound->GetRootTM(m0, v0);
            pBound->GetCen(v0);
            pBound->GetRootPoint(v0);
            s0[1] += 50.0f;
        } else {
            pElevGroup->GetSize(s0);
            pElevGroup->GetRootTM(m0, v0);
            v0[1] += s0[1];
        }
        rHatch = 0;
        pElevGroup->SendCommand(g_pEngineData->RegisterZMsg("GetHatchGeom", 0, 0, 0), &rHatch, 0);
        if (rHatch && !pBound) {
            s0[1] += 100.0f;
        }
        GetRootTM(m1, v1);
        vsub(v2, v1, v0);
        vmtmul(v2, v2, m0);
        if (ZAbs(v2[0]) <= s0[0] && ZAbs(v2[1]) <= s0[1] && ZAbs(v2[2]) <= s0[2]) {
            m_rContainingElevator = rClosestElev;
        } else {
            m_rContainingElevator = 0;
        }
    } else {
        m_rContainingElevator = 0;
    }
    if (m_rContainingElevator) {
        V3 v0;
        V3 v1;
        vzero(v0);
        vzero(v1);
        ZGEOM::RefToPtr(m_rContainingElevator)->GetRootPoint(v0);
        GetRootPoint(v1);
        if (ZAbs(v1[1] - v0[1]) > 150.0f) {
            m_bHMIsOnTopOfElevator = true;
        } else {
            m_bHMIsOnTopOfElevator = false;
        }
    }
}

// 0x00330750: ZHitman3::GetElevatorDeltaY (92 bytes)
float ZHitman3::GetElevatorDeltaY() const {
    float fDeltaY = 0.0f;
    if (m_rContainingElevator) {
        ZGEOM *pElevator = ZGEOM::RefToPtr(m_rContainingElevator);
        if (pElevator) {
            pElevator->SendCommand(m_msgRequestDeltaY, &fDeltaY, 0);
        }
    }
    return fDeltaY;
}

// 0x003307ac: ZHitman3::PlayFootStep (884 bytes)
SREF ZHitman3::PlayFootStep(EFootSide eSide) {
    if (IsSneakingMode(true) || IsCrouchingMode(true) || IsCrouchSneakingMode(true))
        return 0;
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    M33 m0;
    V3 p0;
    switch (eSide) {
    case LEFT:
        GetIKBoneMatPos(LToeBoneIndex(), m0, p0);
        break;
    case RIGHT:
        GetIKBoneMatPos(RToeBoneIndex(), m0, p0);
        break;
    case CENTER:
    default:
        mcpy(m0, m_pBaseGeom->Mat());
        v3copy(p0, m_pBaseGeom->Pos());
        break;
    }
    vaddscalar(p0, m0, 10.0f);
    int32 lResourceIdx = 0;
    int32 lObjectMaterial = GetSoundMappingMaterial();
    COLI coli;
    v3copy(coli.lp, p0);
    GetRootPoint(coli.lp);
    coli.lp[1] += 20.0f;
    zmath::vset(coli.ln, 0.0f, -50.0f, 0.0f);
    coli.m_bBothSides = false;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background | COLIMASK_Shot, -1, true, false)) {
        if (lObjectMaterial && m_MaterialProperty_SoundMaterial.Value() > 0) {
            lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lObjectMaterial,
                BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(coli.m_iColiMaterialDescId, m_MaterialProperty_SoundMaterial));
        }
    } else {
        lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lObjectMaterial,
            BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(m_ContactMaterialDescID, m_MaterialProperty_SoundMaterial));
    }
    if (lResourceIdx) {
        if (!FootStepSoundsEnabled())
            lResourceIdx = 0;
        int32 lEvent = m_lFootStepEvent;
        if (!FootStepEventsEnabled() || IsSneakingMode(true))
            lEvent = 0;
        SREF rSource = m_pBaseGeom->ParentGroup()->AddSound3d(m0, p0, lResourceIdx, lEvent, GetRef(), 0);
        if (IsSneakingMode(true)) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSource);
            if (pSound)
                pSound->SetVolumeAttenuation(pSound->m_fVolumeAttenuation[0] * 0.125f, 0);
        }
        return rSource;
    }
    return 0;
}

// 0x00330b20: ZHitman3::PlaceItemToContainer (756 bytes)
void ZHitman3::PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (CurrentLnkActionId()) {
        return;
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && pLevelControl->PlaceItemToContainer(pItemContainer, pItem)) {
        GetHM3GameData()->GetLevelControl()->OnHitmanPlaceItemToContainer(pItemContainer, pItem);
        return;
    }
    ZItem *pLHItem = GetLHandItem();
    ZItem *pRHItem = GetRHandItem();
    if (pLHItem && pLHItem == pItemContainer) {
        if (!pRHItem) {
            AddAction(LNKACTION_GetItemAlt, pItem->GetRef());
            AddPlaceAction(HITMANACTION_PlaceItem, pItem, pItemContainer);
        } else {
            if (pRHItem != pItem) {
                if (IsDualWeaponsEquipped() && IsDualWeaponPickup(pItem)) {
                    DualWeaponsUnEquipRight(pRHItem, true);
                    AttachRHandItem(pItem->GetRef());
                    pItem->SetState(IS_NORMAL, 0);
                } else {
                    EmptyRHand(false);
                    AddAction(LNKACTION_GetItemAlt, pItem->GetRef());
                }
            }
            AddPlaceAction(HITMANACTION_PlaceItem, pItem, pItemContainer);
        }
    } else if (pRHItem && pRHItem == pItemContainer) {
        if (pLHItem) {
            if (pLHItem == pItem) {
                AddPlaceAction(HITMANACTION_PlaceItemAlt, pItem, pItemContainer);
            } else {
                EmptyLHand(false, false);
                AddAction(LNKACTION_GetItem, pItem->GetRef());
                AddPlaceAction(HITMANACTION_PlaceItemAlt, pItem, pItemContainer);
            }
        } else {
            AddAction(LNKACTION_GetItem, pItem->GetRef());
            AddPlaceAction(HITMANACTION_PlaceItemAlt, pItem, pItemContainer);
        }
    } else if (pRHItem && pRHItem == pItem) {
        AddPlaceAction(HITMANACTION_PlaceItem, pItem, pItemContainer);
    } else if (pLHItem && pLHItem == pItem) {
        AddPlaceAction(HITMANACTION_PlaceItemAlt, pItem, pItemContainer);
    } else {
        if (IsDualWeaponsEquipped() && IsDualWeaponPickup(pItem)) {
            DualWeaponsUnEquip(true);
            AttachRHandItem(pItem->GetRef());
            pItem->SetState(IS_NORMAL, 0);
        } else {
            if (pRHItem) {
                EmptyRHand(false);
            }
            AddAction(LNKACTION_GetItemAlt, pItem->GetRef());
        }
        AddPlaceAction(HITMANACTION_PlaceItem, pItem, pItemContainer);
    }
    if (pItem && IsGeomType<ZHM3ItemBomb>(pItem)) {
        ArmBomb(static_cast<ZHM3ItemBomb *>(pItem));
    }
}

// 0x00330e14: ZHitman3::AddPlaceAction (176 bytes)
void ZHitman3::AddPlaceAction(int32 lAction, ZItem *pItem, ZItemContainer *pContainer) {
    ZHM3PlaceAction *pAction = new ZHM3PlaceAction(lAction);
    pAction->SetItem(pItem);
    pAction->SetItemContainer(pContainer);
    if (lAction == HITMANACTION_PlaceItem) {
        pAction->SetSwapAnim(0);
        pAction->SetPickupAnim(GetAnimHeaderFromVariation(m_pPickupItemRight));
    } else {
        pAction->SetSwapAnim(0);
        pAction->SetPickupAnim(GetAnimHeaderFromVariation(m_pPickupItemLeft));
    }
    RunLnkAction(pAction);
}

// 0x00330ec4: ZHitman3::RetrieveItemFromContainer (872 bytes)
void ZHitman3::RetrieveItemFromContainer(ZHM3ItemContainer *pItemContainer, ZItem *pItem) {
    if (CurrentLnkActionId()) {
        return;
    }
    pItem->GetItemTemplate();
    if (static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType() == eHM3RemoteBomb) {
        for (ZStackArrayPlantedBombs::iterator it = m_PlantedBombs.begin(); it != m_PlantedBombs.end(); it++) {
            if (*it == pItem) {
                m_PlantedBombs.erase(it);
                break;
            }
        }
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && pLevelControl->RetrieveItemFromContainer(pItemContainer, pItem)) {
        GetHM3GameData()->GetLevelControl()->OnHitmanRetrieveItemFromContainer(pItemContainer, pItem);
        return;
    }
    ZItem *pLHItem = GetLHandItem();
    ZItem *pRHItem = GetRHandItem();
    if (pLHItem && pLHItem == pItemContainer) {
        if (pRHItem) {
            EmptyRHand(false);
        }
        AddRetrieveAction(HITMANACTION_RetrieveItem, pItem, pItemContainer);
        if (!IsGeomType<ZHM3ItemWeapon>(pItem) || IsDualWeaponPickup(pItem)) {
            AddAction(LNKACTION_PutItemAlt, pItem->GetRef());
        } else {
            GetHM3GameData()->GetOSD()->ActionPickupItem(pItem);
        }
    } else if (pRHItem && pRHItem == pItemContainer) {
        if (pLHItem) {
            EmptyLHand(false, false);
        }
        AddRetrieveAction(HITMANACTION_RetrieveItemAlt, pItem, pItemContainer);
        if (!IsGeomType<ZHM3ItemWeapon>(pItem) || IsDualWeaponPickup(pItem)) {
            AddAction(LNKACTION_PutItem, pItem->GetRef());
        } else {
            GetHM3GameData()->GetOSD()->ActionPickupItem(pItem);
        }
    } else if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
        EmptyRHand(false);
        AddRetrieveAction(HITMANACTION_RetrieveItem, pItem, pItemContainer);
        GetHM3GameData()->GetOSD()->ActionPickupItem(pItem);
        if (IsDualWeaponPickup(pItem)) {
            AddAction(LNKACTION_PutItemAlt, pItem->GetRef());
        }
    } else {
        if (pLHItem) {
            EmptyLHand(false, false);
        }
        AddRetrieveAction(HITMANACTION_RetrieveItemAlt, pItem, pItemContainer);
        AddAction(LNKACTION_PutItem, pItem->GetRef());
    }
}

// 0x0033122c: ZHitman3::AddRetrieveAction (176 bytes)
void ZHitman3::AddRetrieveAction(int32 lAction, ZItem *pItem, ZItemContainer *pContainer) {
    ZHM3RetrieveAction *pAction = new ZHM3RetrieveAction(lAction);
    pAction->SetItem(pItem);
    pAction->SetItemContainer(pContainer);
    if (lAction == HITMANACTION_RetrieveItem) {
        pAction->SetSwapAnim(0);
        pAction->SetPickupAnim(GetAnimHeaderFromVariation(m_pPickupItemRight));
    } else {
        pAction->SetSwapAnim(0);
        pAction->SetPickupAnim(GetAnimHeaderFromVariation(m_pPickupItemLeft));
    }
    RunLnkAction(pAction);
}

// 0x003312dc: ZHitman3::GetCurrentZone (28 bytes)
ESecurityZone ZHitman3::GetCurrentZone() {
    ESecurityZone zone = m_eCustomZone ? m_eCustomZone : m_eRoomZone;
    if (zone == eZoneUNDEFINED) {
        zone = eZone1;
    }
    return zone;
}

// 0x003312f8: ZHitman3::StartActionBalconyJump (156 bytes)
void ZHitman3::StartActionBalconyJump(ZGEOM *pStartPoint) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanActionBalconyJump *pAction = static_cast<ZHitmanActionBalconyJump *>(CreateLnkAction(HITMANACTION_BalconyJump));
        pAction->m_pAnim = m_pAnimJumpBalcony;
        pAction->m_pStartPos = pStartPoint;
        RunLnkAction(pAction);
    }
}

// 0x00331394: ZHitman3::IsCurrentLnkActionTerminated (248 bytes)
bool ZHitman3::IsCurrentLnkActionTerminated() {
    uint32 lnkActionId = CurrentLnkActionId();
    if (!lnkActionId) {
        if (IsOnMovementGuide()) {
            ZMovementBase *pActiveMovement = GetActiveMovement();
            switch (pActiveMovement->GetType()) {
            case HM3MC_CLIMBWALL:
            case HM3MC_CLIMBONTO:
            case HM3MC_PASSOBSTACLE:
            case HM3MC_CLIMBWINDOW:
            case HM3MC_PULLUPONTOWALL:
            case HM3MC_CLIMBLADDER:
            case HM3MC_CLIMBDRAINPIPE:
                return false;
            case HM3MC_WALLHUG:
            case HM3MC_CARRYBODY:
            case HM3MC_DEAD:
            case HM3MC_KILLTARGETLINEUP:
            case HM3MC_CUTSEQUENCE:
            case HM3MC_DIALOG:
            case HM3MC_JUMPBALCONY:
                return true;
            }
        }
        return true;
    }
    if (lnkActionId == HITMANACTION_ClimbHatch || lnkActionId == HITMANACTION_DropDeadBody || lnkActionId == HITMANACTION_BalconyJump || lnkActionId == HITMANACTION_PutDownSuitcase || lnkActionId == HITMANACTION_PackUnpackSuitcase || lnkActionId == HITMANACTION_PackUnpackRifle) {
        return false;
    }
    if (lnkActionId == HITMANACTION_PickLock) {
        RemoveCurrentLnkAction();
    }
    return true;
}
// 0x0033148c: ZHitman3::StartActionSedateCIAAgent (172 bytes)
void ZHitman3::StartActionSedateCIAAgent(ZHM3Actor *pAgent, ZItem *pSyringe) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanSedateCIAAgent *pAction = static_cast<ZHitmanSedateCIAAgent *>(CreateLnkAction(HITMANACTION_SedateCIAAgent));
        pAction->m_pAnim = m_pSedateCIAAgent;
        pAction->m_pActor = pAgent;
        pAction->m_pSyringe = pSyringe;
        RunLnkAction(pAction);
    }
}

// 0x00331538: ZHitman3::StartActionPickupSuitcase (184 bytes)
void ZHitman3::StartActionPickupSuitcase(ZItem *pSuitcase) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanPickupSuitcase *pAction = static_cast<ZHitmanPickupSuitcase *>(CreateLnkAction(HITMANACTION_PickupSuitcase));
        pAction->m_pAnimLeft = m_pPickupSuitcaseLeft;
        pAction->m_pAnimRight = m_pPickupSuitcaseRight;
        pAction->SetSuitcase(pSuitcase);
        RunLnkAction(pAction);
    }
}

// 0x003315f0: ZHitman3::StartActionPutDownSuitcase (140 bytes)
void ZHitman3::StartActionPutDownSuitcase() {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanPutDownSuitcase *pAction = static_cast<ZHitmanPutDownSuitcase *>(CreateLnkAction(HITMANACTION_PutDownSuitcase));
        pAction->m_pAnim = m_pPutDownSuitcase;
        RunLnkAction(pAction);
    }
}

// 0x0033167c: ZHitman3::StartActionReviveCIAAgent (172 bytes)
void ZHitman3::StartActionReviveCIAAgent(ZHM3Actor *pAgent, ZItem *pSyringe) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanReviveCIAAgent *pAction = static_cast<ZHitmanReviveCIAAgent *>(CreateLnkAction(HITMANACTION_ReviveCIAAgent));
        pAction->m_pAnim = m_pReviveCIAAgent;
        pAction->m_pActor = pAgent;
        pAction->m_pSyringe = pSyringe;
        RunLnkAction(pAction);
    }
}

// 0x00331728: ZHitman3::StartActionHideBodyOnTable (124 bytes)
void ZHitman3::StartActionHideBodyOnTable(ZAction *pAction) {
    if (CurrentLnkActionId() != 0) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        StartActionDropDeadBody(eDisposeBodyOnTable, m_rDragTarget, static_cast<ZGROUP *>(pAction->m_pBaseGeom));
        pAction->Hide();
    }
}

// 0x003317a4: ZHitman3::StartActionDropWeigth (152 bytes)
void ZHitman3::StartActionDropWeigth(ZHM3Actor *pTarget, ZItem *pWeight) {
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    ZHitmanDropWeight *pAction = static_cast<ZHitmanDropWeight *>(CreateLnkAction(HITMANACTION_DropWeight));
    pAction->m_pAnim = m_pDropWeigth;
    pAction->m_pActor = pTarget;
    pAction->m_pWeight = pWeight;
    RunLnkAction(pAction);
}

// 0x0033183c: ZHitman3::CanPlaceItemToPos (68 bytes)
bool ZHitman3::CanPlaceItemToPos(ZGEOM *pObject) const {
    ZPlaceItemToPos *pPlaceItemToPos = static_cast<ZPlaceItemToPos *>(pObject->FindEvent("PlaceItemToPos"));
    if (pPlaceItemToPos) {
        return pPlaceItemToPos->CanPlace();
    }
    return false;
}

// 0x00331880: ZHitman3::StartActionPlaceItemToPos (244 bytes)
bool ZHitman3::StartActionPlaceItemToPos(ZGEOM *pDestGeom, ZItem *pItem, bool bPickupable) {
    ZItem *pLHandItem = GetLHandItem();
    ZItem *pRHandItem = GetRHandItem();
    if (pLHandItem != pItem && pRHandItem != pItem) {
        if (pRHandItem) {
            if (!EmptyRHand(false)) {
                return false;
            }
        }
        AddAction(8, pItem->GetRef());
    }
    ZHitmanActionPlaceItemToPos *pAction = static_cast<ZHitmanActionPlaceItemToPos *>(CreateLnkAction(HITMANACTION_PlaceItemToPos));
    pAction->m_pItem = pItem;
    pAction->m_pDestinationGeom = pDestGeom;
    pAction->m_bPickupable = bPickupable;
    RunLnkAction(pAction);
    return true;
}

// 0x00331974: ZHitman3::StartActionBreakUtilBox (196 bytes)
void ZHitman3::StartActionBreakUtilBox(ZGEOM *pUtilBox) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        if (EmptyRHand(false) && EmptyLHand(false, false)) {
            ZHitmanBreakUtilBox *pAction = static_cast<ZHitmanBreakUtilBox *>(CreateLnkAction(HITMANACTION_BreakUtilBox));
            pAction->m_pAnim = m_pBreakUtilBox;
            pAction->m_pUtilBox = pUtilBox;
            RunLnkAction(pAction);
        }
    }
}

// 0x00331a38: ZHitman3::StartActionUnlockDoor (276 bytes)
void ZHitman3::StartActionUnlockDoor(ZGEOM *pDoor) {
    if (CurrentLnkActionId()) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    bool bHadWeapon = false;
    if (GetRHandItem()) {
        bHadWeapon = GetRHandWeapon() != 0;
        EmptyRHand(true);
    }
    ZHitmanUnlockDoor *pAction = static_cast<ZHitmanUnlockDoor *>(CreateLnkAction(HITMANACTION_UnlockDoor));
    pAction->m_pDoor = pDoor;
    pAction->m_pAnim = m_pAnimHMUnlockDoor;
    RunLnkAction(pAction);
    if (bHadWeapon) {
        if (CheckActionQueueForId(0xb)) {
            AddAction(0xb, 0);
        }
    }
}

// 0x00331b4c: ZHitman3::StartActionPlacePlate (148 bytes)
void ZHitman3::StartActionPlacePlate(ZGEOM *pGeom) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanPutDownBurgers *pAction = static_cast<ZHitmanPutDownBurgers *>(ZHitman3::CreateLnkAction(HITMANACTION_PutDownBurgers));
        pAction->m_pAnim = m_pPutDownBurgers;
        pAction->m_pBuffet = pGeom;
        RunLnkAction(pAction);
    }
}

// 0x00331be0: ZHitman3::StartActionUseWeaponStorage (248 bytes)
void ZHitman3::StartActionUseWeaponStorage(ZAction *pAction) {
    if (CurrentLnkActionId()) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    ZHitmanWeaponStorage *pStorage = static_cast<ZHitmanWeaponStorage *>(pAction->m_pBaseGeom->FindEvent("ZHitmanWeaponStorage"));
    if (pStorage) {
        pStorage->UpdateStorage();
    }
    ZHitmanActionPlaceItemToPos *pLnkAction = static_cast<ZHitmanActionPlaceItemToPos *>(CreateLnkAction(HITMANACTION_PlaceItemToPos));
    pLnkAction->m_pItem = GetRHandWeapon();
    pLnkAction->m_pDestinationGeom = pAction->m_pBaseGeom;
    pLnkAction->m_bPickupable = true;
    pLnkAction->m_pCallbackGeom = pAction->m_pBaseGeom;
    pLnkAction->m_eCallbackType = AT_HMUSEWEAPONSTORAGE;
    RunLnkAction(pLnkAction);
}

// 0x00331cd8: ZHitman3::PlaceItemToPosCallback (104 bytes)
void ZHitman3::PlaceItemToPosCallback(EActionType etype, ZGEOM *pGeom, ZItem *pItem) {
    if (etype == AT_HMUSEWEAPONSTORAGE) {
        ZHitmanWeaponStorage *pWeaponStorage = static_cast<ZHitmanWeaponStorage *>(pGeom->FindEvent("ZHitmanWeaponStorage"));
        if (pWeaponStorage && pItem) {
            pWeaponStorage->PlaceWeaponInStorage(static_cast<ZHM3ItemWeapon *>(pItem));
        }
    }
}

// 0x00331d40: ZHitman3::StartActionPourFluidOverDevice (236 bytes)
void ZHitman3::StartActionPourFluidOverDevice(ZItem *pUseItem, ZGEOM *pObject) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetRHandItem() != pUseItem) {
        if (!EmptyRHand(false)) {
            return;
        }
        AddAction(8, pUseItem->GetRef());
    }
    ZHitmanActionPourFluidOverDevice *pAction = static_cast<ZHitmanActionPourFluidOverDevice *>(CreateLnkAction(HITMANACTION_PourFluidOverDevice));
    pAction->m_pAnim = m_pPourFluidOnDevice;
    pAction->m_pItem = pUseItem;
    pAction->m_pObject = pObject;
    RunLnkAction(pAction);
    AddAction(6, 0);
}

// 0x00331e2c: ZHitman3::StartActionKnockOnDoor (104 bytes)
void ZHitman3::StartActionKnockOnDoor(Animation::Header *pAnim, ZGEOM *pDoor) {
    ZHitmanActionKnockOnDoor *pAction = static_cast<ZHitmanActionKnockOnDoor *>(CreateLnkAction(HITMANACTION_KnockOnDoor));
    pAction->m_pAnim = pAnim;
    pAction->m_pDoor = pDoor;
    RunLnkAction(pAction);
}

// 0x00331e94: ZHitman3::StartActionPickUpBox (264 bytes)
void ZHitman3::StartActionPickUpBox(ZItem *pBox) {
    if (CurrentLnkActionId()) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    ZHitmanPickupBox *pAction = static_cast<ZHitmanPickupBox *>(CreateLnkAction(HITMANACTION_PickupBox));
    V3 vHitmanPos;
    V3 vBoxPos;
    float fZero = 0.0f;
    vHitmanPos[2] = fZero;
    vHitmanPos[1] = fZero;
    vHitmanPos[0] = fZero;
    vBoxPos[2] = fZero;
    vBoxPos[1] = fZero;
    vBoxPos[0] = fZero;
    GetRootPoint(vHitmanPos);
    pBox->GetRootPoint(vBoxPos);
    if (vHitmanPos[1] - vBoxPos[1] < -50.0f) {
        pAction->m_pAnim = m_pPickUpBox75;
    } else {
        pAction->m_pAnim = m_pPickUpBox;
    }
    pAction->SetBox(pBox);
    RunLnkAction(pAction);
}
// 0x00331f9c: ZHitman3::StartActionPutDownBox (140 bytes)
void ZHitman3::StartActionPutDownBox() {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanPutDownBox *pAction = static_cast<ZHitmanPutDownBox *>(CreateLnkAction(HITMANACTION_PutDownBox));
        pAction->m_pAnim = m_pPutDownBox;
        RunLnkAction(pAction);
    }
}

// 0x00332028: ZHitman3::StartActionPickUpBurgers (176 bytes)
void ZHitman3::StartActionPickUpBurgers(ZItem *pBurgers) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanPickupBurgers *pAction = static_cast<ZHitmanPickupBurgers *>(CreateLnkAction(HITMANACTION_PickupBurgers));
        pAction->m_pAnim = m_pPickUpBurgers;
        pAction->SetBurgers(pBurgers);
        RunLnkAction(pAction);
    }
}

// 0x003320d8: ZHitman3::StartActionBoxFromElevator (192 bytes)
void ZHitman3::StartActionBoxFromElevator(ZItem *pBox, ZGROUP *pElevator) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanBoxFromElevator *pAction = static_cast<ZHitmanBoxFromElevator *>(CreateLnkAction(HITMANACTION_BoxFromElevator));
        pAction->m_pAnim = m_pBoxFromElevator;
        pAction->SetBox(pBox);
        pAction->m_pElevator = pElevator;
        RunLnkAction(pAction);
    }
}

// 0x00332198: ZHitman3::StartActionBoxToElevator (156 bytes)
void ZHitman3::StartActionBoxToElevator(ZGROUP *pElevator) {
    if (!CurrentLnkActionId()) {
        m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
        if (m_CurrentStatus) {
            ControlDrop(0);
        }
        ZHitmanBoxToElevator *pAction = static_cast<ZHitmanBoxToElevator *>(CreateLnkAction(HITMANACTION_BoxToElevator));
        pAction->m_pAnim = m_pBoxToElevator;
        pAction->m_pElevator = pElevator;
        RunLnkAction(pAction);
    }
}

// 0x00332234: ZHitman3::StartActionStealTape (236 bytes)
void ZHitman3::StartActionStealTape(ZGEOM *pVCR) {
    if (CurrentLnkActionId()) {
        return;
    }
    m_CurrentStatus &= PLAYER_STATUS_DraggingBody;
    if (m_CurrentStatus) {
        ControlDrop(0);
    }
    ZItem *pLHItem = GetLHandItem();
    Header *pAnim = GetAnimHeaderFromVariation(m_pPickupItemLeft);
    if (pLHItem) {
        if (!EmptyLHand(false, false)) {
            return;
        }
    }
    ZHitmanActionStealTape *pAction = static_cast<ZHitmanActionStealTape *>(CreateLnkAction(HITMANACTION_StealTape));
    pAction->m_pAnim = pAnim;
    pAction->m_pVCR = pVCR;
    RunLnkAction(pAction);
}

// 0x00332320: ZHitman3::StartActionPlaceTripwireBomb (636 bytes)
void ZHitman3::StartActionPlaceTripwireBomb(ZItemWeapon *pBomb) {
    if (CurrentLnkActionId()) {
        return;
    }
    V3 aimPos;
    V3 s = { 5.0f, 5.0f, 5.0f };
    M33 mat;
    v3copy(aimPos, GetAimPosition());
    mreset(mat);
    v3copy(mat, GetAimNormal());
    vnorm(mat);
    createmat(mat, mat, 0);
    if (g_iEnableTripWireBomb && ZAbs(mat[1]) < 0.1f) {
        COLI coli;
        vaddscalar(coli.lp, aimPos, mat, 5.0f);
        vscalar(coli.ln, mat, 500.0f);
        g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, GEOMCLASS_StdObj, true, false);
        ZTriggerLine *pTriggerLine = static_cast<ZTriggerLine *>(pBomb->AddEvent("ZGEOM_TriggerLine"));
        vscalar(coli.ln, coli.t);
        pTriggerLine->SetPosAndDir(aimPos, coli.ln);
        pTriggerLine->SetReceiver(pBomb->GetRef());
        pTriggerLine->SetTriggerMsg(g_pEngineData->RegisterZMsg("HM3ExplodeBombNoDelay", 0, 0, 0));
    }
    ZHitmanActionPlaceItemToPos *pAction = static_cast<ZHitmanActionPlaceItemToPos *>(CreateLnkAction(HITMANACTION_PlaceItemToPos));
    if (pAction) {
        static_cast<ZHM3ItemBomb *>(pBomb)->SetPlaceBombActionGeom(m_pLastPlaceBombGeom);
        pAction->SetItem(GetRHandWeapon());
        pAction->SetDestinationMatPos(mat, aimPos);
        pAction->SetPickupable(true);
        RunLnkAction(pAction);
    }
}

// 0x0033259c: ZHitman3::StartActionPoisonBottle (232 bytes)
void ZHitman3::StartActionPoisonBottle(ZItem *pUseItem, ZGEOM *pObject) {
    if (CurrentLnkActionId()) {
        return;
    }
    if (GetRHandItem() != pUseItem) {
        if (!EmptyRHand(false)) {
            return;
        }
        AddAction(8, pUseItem->GetRef());
    }
    ZHitmanActionPoisonBottle *pAction = static_cast<ZHitmanActionPoisonBottle *>(CreateLnkAction(HITMANACTION_PoisonBottle));
    pAction->m_pAnim = m_pPoisonBottle;
    pAction->m_pObject = pObject;
    RunLnkAction(pAction);
    AddAction(6, 0);
}

// 0x00332684: ZHitman3::ClearKillFlags (24 bytes)
void ZHitman3::ClearKillFlags() {
    m_ActionState.m_bStrangulating = false;
    m_ActionState.m_bInjecting = false;
    m_ActionState.m_bPunching = false;
    m_ActionState.m_bPushing = false;
    m_pCurrentVictim = 0;
}

// 0x0033269c: ZHitman3::PlayTransferWeaponAnim (296 bytes)
void ZHitman3::PlayTransferWeaponAnim() {
    if (CurrentLnkActionId()) {
        return;
    }
    ZItem *pLHItem = GetLHandItem();
    ZItem *pRHItem = GetRHandItem();
    ZItem *pTwoHandedItem = 0;
    if (pLHItem && pLHItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
        pTwoHandedItem = pLHItem;
    } else if (pRHItem && pRHItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
        pTwoHandedItem = pRHItem;
    }
    if (pTwoHandedItem) {
        return;
    }
    if (!pLHItem && pRHItem) {
        ActivateAnim(m_pPullItemRight, ANIMCON_StopMatching | ANIMCON_Mirror);
    } else {
        ActivateAnim(m_pPullItemRight, ANIMCON_StopMatching);
    }
}

// 0x003327c4: ZTimeMultEffectControl::ZTimeMultEffectControl (136 bytes)
ZTimeMultEffectControl::ZTimeMultEffectControl()
    : m_ttEaseInStartTime(0), m_ttEaseInEndTime(0), m_ttEaseOutEndTime(0) {
    m_fCurrentTimeMult = 1.0f;
    m_bActive = false;
    m_ttEaseInStartTime = g_pSysInterface->m_fRealTime;
    m_ttEaseInEndTime = g_pSysInterface->m_fRealTime;
    m_ttEaseOutEndTime = g_pSysInterface->m_fRealTime;
}

// 0x0033284c: ZTimeMultEffectControl::ActivateWithTimeCheck (100 bytes)
void ZTimeMultEffectControl::ActivateWithTimeCheck(float fStartValue, float fEaseInTime, float fEaseOutTime, float fMinDeltaTime) {
    if (g_iEnableTimeEffects) {
        if (!(g_pSysInterface->m_fRealTime - m_ttEaseOutEndTime < fMinDeltaTime)) {
            Activate(fStartValue, fEaseInTime, fEaseOutTime);
        }
    }
}

// 0x003328b0: ZTimeMultEffectControl::Activate (264 bytes)
void ZTimeMultEffectControl::Activate(float fValue, float fEaseInTime, float fEaseOutTime) {
    if (!g_iEnableTimeEffects) {
        return;
    }
    m_fOriginalTimeMult = g_pSysInterface->Get_TimeMultiplier();
    m_fCurrentTimeMult = g_pSysInterface->Get_TimeMultiplier();
    m_fWantedTimeMult = fValue;
    m_ttEaseInStartTime = g_pSysInterface->m_fRealTime;
    m_ttEaseInEndTime = m_ttEaseInStartTime + fEaseInTime;
    m_ttEaseOutEndTime = m_ttEaseInEndTime + fEaseOutTime;
    m_bActive = true;
}
// 0x003329b8: ZTimeMultEffectControl::Stop (40 bytes)
void ZTimeMultEffectControl::Stop() {
    m_bActive = false;
    g_pSysInterface->Set_TimeMultiplier(m_fOriginalTimeMult);
}

// 0x003329e0: ZTimeMultEffectControl::Update (356 bytes)
void ZTimeMultEffectControl::Update() {
    if (!m_bActive) {
        return;
    }
    if (m_ttEaseInEndTime >= g_pSysInterface->m_fRealTime) {
        float fTimePrc = static_cast<float>(m_ttEaseInEndTime - g_pSysInterface->m_fRealTime) / static_cast<float>(m_ttEaseInEndTime - m_ttEaseInStartTime);
        m_fCurrentTimeMult = m_fOriginalTimeMult - (m_fOriginalTimeMult - m_fWantedTimeMult) * (1.0f - fTimePrc);
    } else {
        float fTimePrc = static_cast<float>(m_ttEaseOutEndTime - g_pSysInterface->m_fRealTime) / static_cast<float>(m_ttEaseOutEndTime - m_ttEaseInEndTime);
        m_fCurrentTimeMult = m_fWantedTimeMult + (m_fOriginalTimeMult - m_fWantedTimeMult) * (1.0f - fTimePrc);
    }
    g_pSysInterface->Set_TimeMultiplier(m_fCurrentTimeMult);
    if (g_pSysInterface->m_fRealTime >= m_ttEaseOutEndTime) {
        Stop();
    }
}

// 0x00332b44: ZHitman3::ActivateDeathSequence (420 bytes)
void ZHitman3::ActivateDeathSequence() {
    if (CurrentLnkActionId() == HITMANACTION_Phoning) {
        StopAllAnims(false);
    }
    if (m_iDeathSequenceNrKills > 0) {
        Die(true, false);
        if (m_pPostFilterAnimDeathSequence) {
            m_pPostFilterAnimDeathSequence->Seek(0.0f);
        }
        SetDeathSequencePostFilterMultiplier(1.5f);
        return;
    }
    GetHM3GameData()->GetEventCamera()->HideEventCamera();
    m_bDeathSequenceActive = true;
    m_fHitpoints = 0.0f;
    m_ttDeathSequenceStartTime = g_pSysInterface->FrameTime;
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->SetHitpoints(0);
    }
    GetHM3GameData()->GetGUI()->Disable(0);
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (pWeapon) {
        pWeapon->SetUseBulletsFromMagazine(false);
    }
    pWeapon = GetLHandWeapon();
    if (pWeapon) {
        pWeapon->SetUseBulletsFromMagazine(false);
    }
    g_pSysInterface->Set_TimeMultiplier(m_fDeathSequenceTimeMultiplier);
    g_pSysInterface->Lock_TimeMultiplier();
    m_AudioEffect_Dying = g_pEngineData->SPtrToRef(g_pGameData->GetSoundDefEffects()->PlaySound(ZGameData::eDying));
}

// 0x00332ce8: ZHitman3::DeactivateDeathSequencePostFilter (56 bytes)
void ZHitman3::DeactivateDeathSequencePostFilter() {
    if (m_pPostFilterAnimDeathSequence) {
        m_pPostFilterAnimDeathSequence->StopPostFilterAnim();
        m_bDiePostfilterEnabled = false;
    }
}

// 0x00332d20: ZHitman3::ActivateDeathSequencePostFilter (244 bytes)
void ZHitman3::ActivateDeathSequencePostFilter() {
    if (m_bDiePostfilterEnabled) {
        return;
    }
    ZPostFilter *pPostFilter = 0;
    ZOldViewBase *pView = static_cast<ZOldViewBase *>(IDraw::Instance().FindView(0));
    if (pView && pView->GetDefaultCamera()) {
        pPostFilter = pView->FindPostFilterForCamera(pView->GetDefaultCamera()->m_pBaseGeom);
    }
    if (pPostFilter) {
        pPostFilter->m_bFirstPersonOnlyInBuffer1 = true;
        IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, false);
    }
    if (m_pPostFilterAnimDeathSequence) {
        m_pPostFilterAnimDeathSequence->Command(g_msgHitmanAboutToDie, 0);
    }
    m_bDiePostfilterEnabled = true;
}

// 0x00332e14: ZHitman3::SetDeathSequencePostFilterMultiplier (56 bytes)
void ZHitman3::SetDeathSequencePostFilterMultiplier(float fMultiplier) {
    if (m_pPostFilterAnimDeathSequence) {
        m_pPostFilterAnimDeathSequence->SetFramesPerSecond(m_pPostFilterAnimDeathSequence->m_fFPS * fMultiplier);
    }
}

// 0x00332e4c: ZHitman3::DeathSequenceActorHeadShot (32 bytes)
void ZHitman3::DeathSequenceActorHeadShot() {
    if (m_bDeathSequenceActive) {
        m_iDeathSequenceNrKills++;
    }
}

// 0x00332e6c: ZHitman3::AbortDeathSequence (440 bytes)
void ZHitman3::AbortDeathSequence() {
    if (!m_bDeathSequenceActive) {
        return;
    }
    ZPostFilter *pPostFilter = 0;
    ZOldViewBase *pView = static_cast<ZOldViewBase *>(IDraw::Instance().FindView(0));
    if (pView && pView->GetDefaultCamera()) {
        pPostFilter = pView->FindPostFilterForCamera(pView->GetDefaultCamera()->m_pBaseGeom);
    }
    if (pPostFilter) {
        pPostFilter->m_bFirstPersonOnlyInBuffer1 = false;
        IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, true);
    }
    m_bDeathSequenceActive = false;
    g_pSysInterface->Unlock_TimeMultiplier();
    g_pSysInterface->Set_TimeMultiplier(1.0f);
    m_fHitpoints = 1.0f;
    m_ttDamageGraceTime = g_pSysInterface->FrameTime + 2.0f;
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (pWeapon) {
        pWeapon->SetUseBulletsFromMagazine(true);
    }
    pWeapon = GetLHandWeapon();
    if (pWeapon) {
        pWeapon->SetUseBulletsFromMagazine(true);
    }
    if (m_pPostFilterAnimDeathSequence) {
        m_pPostFilterAnimDeathSequence->StopPostFilterAnim();
    }
    m_bDiePostfilterEnabled = false;
    Audio::StopSound(m_AudioEffect_Dying);
    GetHM3GameData()->GetEventCamera()->ShowEventCamera();
    GetHM3GameData()->GetGUI()->Enable();
}

// 0x00333024: ZHitman3::UpdateDeathSequence (340 bytes)
OBM_FN void ZHitman3::UpdateDeathSequence() {
    if (!m_bDeathSequenceActive) {
        return;
    }
    if (m_fDeathSequenceNrKillsAbortSequence <= m_iDeathSequenceNrKills) {
        AbortDeathSequence();
        return;
    }
    if (!(m_CurrentStatus & PLAYER_STATUS_Dead)) {
        g_pSysInterface->FrameTime - m_ttDeathSequenceStartTime;
        float fDieTime = m_ttDeathSequenceStartTime + m_fDeathSequenceTimeToDie;
        float fPostFilterTime = m_ttDeathSequenceStartTime + 0.5f;
        if (fPostFilterTime < g_pSysInterface->FrameTime && !m_bDiePostfilterEnabled) {
            ActivateDeathSequencePostFilter();
        }
        if (fDieTime < g_pSysInterface->FrameTime) {
            Die(true, false);
        }
    } else {
        m_bDeathSequenceActive = false;
    }
}

// 0x00333178: ZHitman3::StartActionDieSequenceIngame (92 bytes)
void ZHitman3::StartActionDieSequenceIngame(bool bUseRagdoll) {
    ZHitmanActionDieIngame *pAction = static_cast<ZHitmanActionDieIngame *>(CreateLnkAction(HITMANACTION_DieIngame));
    pAction->SetUseRagdoll(bUseRagdoll);
    RunLnkAction(pAction);
}

// 0x003331d4: ZHitman3::PreDie (104 bytes)
void ZHitman3::PreDie() {
    if (m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::e1stPersonCamera && m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::e3rdPersonCamera) {
        m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    }
    if (m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::e1stPersonCamera) {
        m_pCameraControl->SetCurrentCameraMode(ZHM3Camera::e3rdPersonCamera);
    }
}

// 0x0033323c: ZHitman3::IsDeathSequenceAreaGroundLevelPlane (1204 bytes)
bool ZHitman3::IsDeathSequenceAreaGroundLevelPlane() {
    V3 p0;
    V3 p1;
    V3 p2;
    V3 p3;
    V3 p4;
    float f0[5];
    float fWidth = 60.0f;
    float fHeight = 50.0f;
    float fMaxHeight = 10.0f;
    bool bColi;
    int32 i;

    vreset(p0);
    GetRootPoint(p0);
    float fHitmanHeight = p0[1];

    zmath::vset(p0, fWidth, fHeight, 0.0f);
    zmath::vset(p1, 30.0f, fHeight, -140.0f);
    zmath::vset(p2, -30.0f, fHeight, -140.0f);
    zmath::vset(p3, -fWidth, fHeight, 0.0f);
    zmath::vset(p4, 0.0f, fHeight, -70.0f);

    GetRootPoint(p0);
    GetRootPoint(p1);
    GetRootPoint(p2);
    GetRootPoint(p3);
    GetRootPoint(p4);

    {
        COLI coli;
        zmath::vset(coli.ln, 0.0f, -75.0f, 0.0f);
        v3copy(coli.lp, p0);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (!bColi) {
            return false;
        }
        f0[0] = coli.cp[1];
    }
    {
        COLI coli;
        zmath::vset(coli.ln, 0.0f, -75.0f, 0.0f);
        v3copy(coli.lp, p1);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (!bColi) {
            return false;
        }
        f0[1] = coli.cp[1];
    }
    {
        COLI coli;
        zmath::vset(coli.ln, 0.0f, -75.0f, 0.0f);
        v3copy(coli.lp, p2);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (!bColi) {
            return false;
        }
        f0[2] = coli.cp[1];
    }
    {
        COLI coli;
        zmath::vset(coli.ln, 0.0f, -75.0f, 0.0f);
        v3copy(coli.lp, p3);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (!bColi) {
            return false;
        }
        f0[3] = coli.cp[1];
    }
    {
        COLI coli;
        zmath::vset(coli.ln, 0.0f, -75.0f, 0.0f);
        v3copy(coli.lp, p4);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (!bColi) {
            return false;
        }
        f0[4] = coli.cp[1];
    }
    {
        COLI coli;
        vsub(coli.ln, p2, p0);
        v3copy(coli.lp, p0);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (bColi) {
            return false;
        }
    }
    {
        COLI coli;
        vsub(coli.ln, p3, p1);
        v3copy(coli.lp, p1);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
        if (bColi) {
            return false;
        }
    }
    for (i = 0; i < 5; i++) {
        if (ZAbs(fHitmanHeight - f0[i]) > fMaxHeight) {
            return false;
        }
    }
    return true;
}

// 0x003336f0: ZHitman3::RemoveAllActions (44 bytes)
void ZHitman3::RemoveAllActions() {
    if (m_pActionDispatcher) {
        static_cast<ZLnkActionQueue *>(m_pActionDispatcher)->RemoveAllActions();
    }
}

// 0x0033371c: ZHitman3::GetVisionPos (192 bytes)
void ZHitman3::GetVisionPos(float *vPos) const {
    if (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) {
        ZCTRLIKLNKOBJ::GetVisionPos(vPos);
        return;
    }
    vreset(vPos);
    GetRootPoint(vPos);
    if (IsCrouchingMode(true)) {
        vPos[1] += 100.0f;
    } else if (IsSneakingMode(true)) {
        vPos[1] += 130.0f;
    } else {
        vPos[1] += 160.0f;
    }
}

// 0x003337dc: ZHitman3::HandleTieState (192 bytes)
void ZHitman3::HandleTieState() {
    if (!m_pTie) {
        return;
    }
    if (IsFirstPersonCamera() || IsInCloset() || m_pCurrentSuit != m_pHMAsHM) {
        m_pTie->HideTie(true);
    } else {
        m_pTie->HideTie(false);
    }
    if (m_pCurrentSuit != m_pHMAsHM || IsInCloset()) {
        m_pTie->HideTieInMirror(true);
    } else {
        m_pTie->HideTieInMirror(false);
    }
}

// 0x0033389c: __static_initialization_and_destruction_0 (836 bytes)

// 0x00333be0: global constructors keyed to ZHitman3::m_Id (28 bytes)

// 0x00333bfc: global destructors keyed to ZHitman3::m_Id (28 bytes)

// 0x0046255c: non-virtual thunk to ZHitman3::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x00462574: non-virtual thunk to ZHitman3::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x0046258c: non-virtual thunk to ZHitman3::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x004625a4: non-virtual thunk to ZHitman3::LoadObject(IInputSerializerStream&) (24 bytes)

// 0x004625bc: non-virtual thunk to ZHitman3::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x004625d4: non-virtual thunk to ZHitman3::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x004625ec: non-virtual thunk to ZHitman3::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x00462604: non-virtual thunk to ZHitman3::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x0046261c: ZHitman3::IsDoingItemActions (336 bytes)
bool ZHitman3::IsDoingItemActions() {
    bool bDoingItemAction;
    if (CheckActionQueueForId(LNKACTION_PickupItem) || CheckActionQueueForId(LNKACTION_PickupItemAlt) || CheckActionQueueForId(LNKACTION_PutItem) || CheckActionQueueForId(LNKACTION_PutItemAlt) || CheckActionQueueForId(LNKACTION_GetItem) || CheckActionQueueForId(LNKACTION_GetItemAlt) || CheckActionQueueForId(LNKACTION_DropItem) || CheckActionQueueForId(LNKACTION_DropItemAlt) || CheckActionQueueForId(LNKACTION_SwapItems) || CheckActionQueueForId(HITMANACTION_PlaceItem) || CheckActionQueueForId(HITMANACTION_PlaceItemAlt) || CheckActionQueueForId(HITMANACTION_RetrieveItem) || CheckActionQueueForId(HITMANACTION_RetrieveItemAlt) || CheckActionQueueForId(HITMANACTION_UseKeyCard)) {
        bDoingItemAction = true;
    } else {
        bDoingItemAction = false;
    }
    return bDoingItemAction;
}

// 0x0046278c: geom_cast<ZLNKOBJ> (88 bytes)
template <class T>
const T *geom_cast(const ZGEOM *pObj) {
    if (pObj && (pObj->GetObjectId() & T::m_Mask) == T::m_Id) {
        return static_cast<const T *>(pObj);
    }
    return 0;
}

template const ZLNKOBJ *geom_cast<ZLNKOBJ>(const ZGEOM *);

// 0x00462858: ZHitman3::GetProperties (12 bytes)
const ZPropertyInfo &ZHitman3::GetProperties() const {
    return Info;
}

// 0x00462864: ZHitman3::DontAnimateAttachers (8 bytes)
int ZHitman3::DontAnimateAttachers() {
    return m_DontAnimateAttachers;
}

// 0x0046286c: ZHitman3::GetObjectId (12 bytes)
TypeID ZHitman3::GetObjectId() const {
    return m_Id;
}

// 0x00462878: ZHitman3::GetObjectIdAndMask (28 bytes)
void ZHitman3::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00462894: ZHitman3::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHitman3::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004628a0: ZHitman3::WantViewPrimHideUnhideRequest (8 bytes)
bool ZHitman3::WantViewPrimHideUnhideRequest() const {
    return true;
}

// 0x004628a8: ZHitman3::GetLODMaskOverride (8 bytes)
uint8 ZHitman3::GetLODMaskOverride() const {
    return 255;
}

// 0x004628b0: ZHitman3::IsWalking (76 bytes)
bool ZHitman3::IsWalking() const {
    if (0.8f < GetMovementSpeedPrc()) {
        return false;
    }
    return (m_CurrentStatus & PLAYER_STATUS_MASK_RunMovement) != 0;
}

// 0x004628fc: ZHitman3::Use2Skeletons (8 bytes)
bool ZHitman3::Use2Skeletons() { return true; }

// 0x00462904: ZHitman3::WantBloodOnHit (44 bytes)
bool ZHitman3::WantBloodOnHit() const {
    return !IsFirstPersonCamera();
}

// 0x00462930: ZHitman3::IsInElevator (8 bytes)
REF ZHitman3::IsInElevator() const {
    return m_rContainingElevator;
}

// 0x00462938: ZTimeMultEffectControl::~ZTimeMultEffectControl (32 bytes)
ZTimeMultEffectControl::~ZTimeMultEffectControl() {}

// 0x00462968: ZTimeMultEffectControl::GetProperties (12 bytes)
const ZPropertyInfo &ZTimeMultEffectControl::GetProperties() const {
    return Info;
}

// 0x00462974: ZTimeMultEffectControl::LoadObject (20 bytes)
void ZTimeMultEffectControl::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x00462988: ZTimeMultEffectControl::SaveObject (20 bytes)
void ZTimeMultEffectControl::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

// 0x00462a10: ZGeomValidator<ZHitman3>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHitman3>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00462a4c: ZFactoryProducer<ZHitman3>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHitman3>::Create(ZGEOMCLASSINFO &);

// 0x00462a94: znew_placement<ZHitman3, char const*, ZBaseGeom*> (48 bytes)
template ZHitman3 *znew_placement<ZHitman3, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZBlockArrayBase2<Animation::Header *>::~ZBlockArrayBase2();
template void ZBlockArrayBase2<Animation::Header *>::Construct(void *) const;
template void ZBlockArrayBase2<Animation::Header *>::Destruct(void *) const;
template void ZBlockArrayBase2<Animation::Header *>::Copy(void *, const void *) const;
