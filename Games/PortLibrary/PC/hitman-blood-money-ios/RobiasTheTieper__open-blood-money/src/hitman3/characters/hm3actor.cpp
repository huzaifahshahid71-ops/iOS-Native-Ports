#include "engine/geomsextend/zlnkwhandsactions.h"
#include "openblood/replaceable.h"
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

static const ZMSG MSG_EnterStrangleState = 0x933;
static const ZMSG MSG_DragInterrupted = 0x855;
static const ZMSG MSG_DragStretched = 0x856;

int ZHM3Actor::m_MoodBlinkid = Animation::ePoseIdNA;
float ZHM3Actor::m_sfLastPush = 0.0f;
bool ZHM3Actor::m_bIsLoadingSavegame = false;
float ZHM3Actor::m_TimeOfLastAnyActorSpeech = 0.0f;
bool ZHM3Actor::bInitializedStaticAnimsZHM3Actor = false;

int ZHM3Actor::m_MoodSadId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodTerrorId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodRageId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodSmileCId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodSmile0Id = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodHappyId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodYuckId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodAngryId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodMouthOpenId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodSneerId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodJawOpenId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodLookUpId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodWideId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodSurpriseId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodYellId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodFrownId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodWobbleId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodCryCId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodCry0Id = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodPain0Id = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodPainCId = Animation::ePoseIdNA;
int ZHM3Actor::m_MoodMouthPullDownId = Animation::ePoseIdNA;
ZAnimVariationHandle ZHM3Actor::m_AnimHandles[ZHM3Actor::eAnimHandles];
ZAnimVariationHandle ZHM3Actor::m_pPunchLeft;
ZAnimVariationHandle ZHM3Actor::m_pPunchGun;
ZAnimVariationHandle ZHM3Actor::m_pPunchRifle1;
ZAnimVariationHandle ZHM3Actor::m_pPunchRifle2;
ZAnimVariationHandle ZHM3Actor::m_pDieForward;
ZAnimVariationHandle ZHM3Actor::m_pDieBackward;
ZAnimVariationHandle ZHM3Actor::m_pDieStrangle;
ZAnimVariationHandle ZHM3Actor::m_pDieSyringe;
ZAnimVariationHandle ZHM3Actor::m_pDieSyringeCostume;
ZAnimVariationHandle ZHM3Actor::m_pDieSyringeSittingDown;
ZAnimVariationHandle ZHM3Actor::m_pAnimDieStrangleChair;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldGrab;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldAmbient;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldWalkForward;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldWalkBackward;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldWalkRight;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldWalkLeft;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldTurnLeft;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldTurnRight;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldAim;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldAimWalk;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldAimEnter;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldAimExit;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldKnockout;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldReloadDown;
ZAnimVariationHandle ZHM3Actor::m_pAnimHumanShieldReloadUp;
ZAnimVariationHandle ZHM3Actor::m_pAnimHedgeCutterKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimBaseballBatKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimFireExtinguisherKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimHammerKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimPickAxeKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimPitchforkKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimShovelKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimCaneSwordKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimStungunKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimScrewdriverKill;
ZAnimVariationHandle ZHM3Actor::m_pAnimStunFront;
ZAnimVariationHandle ZHM3Actor::m_pAnimDisarmTakeGun;
ZAnimVariationHandle ZHM3Actor::m_pDieOnSpot;
ZAnimVariationHandle ZHM3Actor::m_pStunGunAttack;
ZAnimVariationHandle ZHM3Actor::m_pBeingDisposed;
ZAnimVariationHandle ZHM3Actor::m_pBeingDisposedToTruck;
ZAnimVariationHandle ZHM3Actor::m_pLieDownFromLeft;
TypeID ZHM3Actor::m_Id = 0;
TypeID ZHM3Actor::m_Mask = 0;
ZFactoryProducer<ZHM3Actor> ZHM3Actor_Producer(0x2003e9,
    ZGEOMCLASSINFO("ZHM3Actor", sizeof(ZHM3Actor), 0, 0x2003e9, 0, "ZActor",
        ZGeomValidator<ZHM3Actor>::SetTypeIDAndMask, &ZHM3Actor::m_Id, &ZHM3Actor::m_Mask));
ZGEOMCLASSINFO &ZHM3Actor::m_OldClassInfo = ZHM3Actor_Producer.m_Data;
ZMessageResolver ZHM3Actor::m_msgChangeSuit("MSG_CHANGECLOTHES");
ZMessageResolver ZHM3Actor::m_msgChangeNude("MSG_ChangeNude");
ZMessageResolver ZHM3Actor::m_msgChangeNormalCloth("MSG_ChangeNormalCloth");
ZMessageResolver ZHM3Actor::m_msgProjectileHit("ProjectileHit");
ZMessageResolver ZHM3Actor::m_msgDragStart("MSG_DRAGSTART");
ZMessageResolver ZHM3Actor::m_msgDragEnd("MSG_DRAGEND");
ZMessageResolver ZHM3Actor::m_msgChangeMesh("MSG_ChangeMesh");
ZMessageResolver ZHM3Actor::m_msgHitObject("HitObject");
ZMessageResolver ZHM3Actor::m_msgActorDamage("ActorDamage");
ZMessageResolver ZHM3Actor::m_msgInfectedAnastetic("ActorInfectedAnastetic");
ZMessageResolver ZHM3Actor::m_msgActorDie("ActorDead");
ZMessageResolver ZHM3Actor::m_msgAddItemToInventory("MSG_ADDITEMTOINVENTORY");
ZMessageResolver ZHM3Actor::m_msgRequestDeltaY("RequestDeltaY");
ZMessageResolver ZHM3Actor::s_msgActivate("Activate");
ZMessageResolver ZHM3Actor::s_msgDeactivate("Deactivate");
ZMessageResolver ZHM3Actor::s_msgRegisterNearbyUser("RegisterNearbyUser");
ZMessageResolver ZHM3Actor::s_msgUnregisterNearbyUser("UnregisterNearbyUser");
ZMessageResolver ZHM3Actor::s_msgGetHatchGeom("GetHatchGeom");
ZMessageResolver ZHM3Actor::s_msgGetPivotDelta("GETPIVOTDELTA");
ZMessageResolver ZHM3Actor::m_msgWaterBoxEnter("WaterBoxEnter");
ZMessageResolver ZHM3Actor::m_msgWaterBoxLeave("WaterBoxLeave");
TScenePropertyID ZHM3Actor::m_MaterialProperty_BloodStain(0);

float g_HumanShieldPL = 0.8f;

template <> ZAllocMany *geom_cast<ZAllocMany>(ZGEOM *pObj);
template <> ZParticleEmitter *geom_cast<ZParticleEmitter>(ZGEOM *pObj);
template <> ZGROUP *geom_cast<ZGROUP>(ZGEOM *pObj);

REF AddCUIAction(ZGEOM *pGeom, const char *szActionName, const char *szOptionName, int32 eActionType, ZMSG msgMessage, REF rReceiver, int32 lPriority, int32 lRange);

static const V3 s_avShieldSpineOffset = { 0.0f, -30.0f, 0.0f };

static inline void SwapMatrixRows(float *pMatrix, float *pVector) {
    v3copy(pVector, &pMatrix[3]);
    v3copy(&pMatrix[3], &pMatrix[0]);
    v3copy(&pMatrix[0], pVector);
}

struct ZHM3HitEvent {
    float fHitPos[3];
    float fHitDir[3];
    int iDamage;
    REF rOwner;
    const char *szAnimName;
    int iBoneNum;
    int iDamageType;
    int iBigForce;
    REF rWeapon;
};

typedef char check_zhm3hitevent_size[(sizeof(void *) != 4 || (sizeof(ZHM3HitEvent) == 0x34)) ? 1 : -1];

enum SITDIRECTION {
    SITDIRECTION_FRONT = 0,
    SITDIRECTION_LEFT = 1,
    SITDIRECTION_RIGHT = 2,
    SITDIRECTION_UNKNOWN = 3
};

// 0x0036aa54: sUseElevatorInfo::LoadSave (216 bytes)
void sUseElevatorInfo::LoadSave(ISerializerStream &stream) {
    stream.Exchange("rFrom", rFrom);
    stream.Exchange("rTo", rTo);
    stream.Exchange("rElevator", rElevator);
    char state = static_cast<char>(eAEState);
    stream.Exchange("eAEState", state);
    eAEState = static_cast<eActorElevatorState>(state);
    stream.Exchange("vLinkEndPos", vLinkEndPos);
    tEndPosReqTime.LoadSave(stream);
    stream.Exchange("nCellIdx", nCellIdx);
    stream.Exchange("bMoving", bMoving);
}

// 0x0036ab2c: ZDecaying::LoadSave (124 bytes)
void ZDecaying::LoadSave(ISerializerStream &stream) {
    stream.Exchange("value", value);
    stream.Exchange("m_fTime", m_fTime);
    stream.Exchange("m_fMax", m_fMax);
    stream.Exchange("m_fMin", m_fMin);
}

// 0x0036aba8: ZHM3Actor::StaticReset (12 bytes)
void ZHM3Actor::StaticReset() {
    bInitializedStaticAnimsZHM3Actor = false;
}

// 0x0036abb4: ZHM3Actor::PostLoad (116 bytes)
bool ZHM3Actor::PostLoad(ISerializerStream &stream) {
    ZLNKOBJ::PostLoad(stream);
    ZGEOM::RefToPtr(m_rHitmanAs);
    m_bIsLoadingSavegame = stream.IsSavedGame();
    if (m_bIsLoadingSavegame)
        LoadSave(stream);
    return true;
}

// 0x0036ac28: ZHM3Actor::PostSave (68 bytes)
void ZHM3Actor::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame)
        LoadSave(stream);
}

// 0x0036ac6c: ZHM3Actor::LoadSave (492 bytes)
void ZHM3Actor::LoadSave(ISerializerStream &stream) {
    char cCharacterType = m_eCharacterType;
    stream.Exchange("m_eCharacterType", cCharacterType);
    m_eCharacterType = static_cast<eCharacterType>(cCharacterType);
    m_PushAnnoyance.LoadSave(stream);
    stream.Exchange("LoadSaveMask", hitmanTrackingFlags.loadSaveMask);
    char cBodyPosition = m_eBodyPosition;
    stream.Exchange("m_eBodyPosition", cBodyPosition);
    m_eBodyPosition = static_cast<EActorBodyPosition>(cBodyPosition);
    char cSittingDetails = m_eSittingDetails;
    stream.Exchange("m_eSittingDetails", cSittingDetails);
    m_eSittingDetails = static_cast<ESittingDetails>(cSittingDetails);
    stream.Exchange("MFlagsLoadSaveMask", flags.loadSaveMask);
    char cActorSpecies = m_eActorSpecies;
    stream.Exchange("m_eActorSpecies", cActorSpecies);
    m_eActorSpecies = static_cast<EActorSpecies>(cActorSpecies);
    for (int i = 0; i < m_iMaxBody; i++) {
        m_BodyArray[i].LoadSave(stream);
    }
    char cLastPushedLevel = m_eLastPushedLevel;
    stream.Exchange("m_eLastPushedLevel", cLastPushedLevel);
    m_eLastPushedLevel = static_cast<eInterestlevel>(cLastPushedLevel);
    m_sActorElevatorInfo.LoadSave(stream);
    stream.Exchange("loadSaveMask2", flags2.loadSaveMask2);
    stream.Exchange("m_CurrentDoorGeom", m_UseDoorInfo.m_CurrentDoorGeom);
    stream.Exchange("m_LastDoorPing", m_UseDoorInfo.m_LastDoorPing);
    stream.Exchange("m_LastDirectPathQuery", m_UseDoorInfo.m_LastDirectPathQuery);
    stream.Exchange("m_HasPausedSecs", m_UseDoorInfo.m_HasPausedSecs);
    stream.Exchange("m_DoorNormal", m_UseDoorInfo.m_DoorNormal);
    stream.Exchange("m_LoadSaveMask", m_UseDoorInfo.m_LoadSaveMask);
}

// 0x0036ae58: ZHM3Actor::ZHM3Actor (160 bytes)
ZHM3Actor::ZHM3Actor(const char *Name, ZBaseGeom *pBaseGeom) : ZActor(Name, pBaseGeom), m_tBeganSeeingHitman(0), m_tBeganSeeingHitmanRunning(0), m_tFriskBoxIntrusionStartTime(0), m_tBeganSeeingHitmanStealthy(0) {
    m_pPutBodyOnTable.iIndex = -1;
    Initialize(Name, pBaseGeom);
    m_pMouthEmitters = 0;
}

// 0x0036aef8: ZHM3Actor::Initialize (1152 bytes)
void ZHM3Actor::Initialize(const char *Name, ZBaseGeom *pBaseGeom) {
    hitmanTrackingFlags.bits.m_IsHumanShield = false;
    m_HumanShieldWeight = 0.0f;
    hitmanTrackingFlags.bits.m_bBulletWentThroughMe = false;
    m_BlinkCycle = 1.0f;
    m_Mood = 0;
    m_MoodScale = 0.0f;
    m_eLastPushedLevel = eInterestlevel_Neutral;
    m_iDragParticle = 0;
    m_pDragPerson = 0;
    ResetHitmanTracking();
    m_eBodyPosition = eNormal;
    flags.bits.m_bBloodStainDropped = false;
    flags.bits.m_bLockUbAnim = true;
    flags.bits.m_bScriptUbAnimActive = false;
    m_fBaseForce = 1.0f;
    flags.bits.m_bBodyReported = false;
    flags.bits.m_bUnconscious = false;
    flags.bits.m_bIsAutoaimTarget = true;
    flags.bits.m_bMayDisable = true;
    flags.bits.m_bWeaponCreated = false;
    flags.bits.m_iRagdollAtNextFrame = 0;
    flags.bits.m_bUseUBRagdoll = false;
    flags.bits.m_bUseRigidBodyOnPush = false;
    flags2.bits.m_bRigidBodyInUse = false;
    m_rDragTarget = 0;
    m_bUBHoldAnimsEnabled = true;
    flags.bits.m_bNearDeath = false;
    flags.bits.m_bIsBodyBag = false;
    flags.bits.m_bMayBeBodyBagged = true;
    flags.bits.m_bIgnoreHelpRequest = false;
    flags.bits.m_bHitmanVisible = false;
    flags.bits.m_bIgnoreDisguise = true;
    flags.bits.m_bIsInInterruptableState = true;
    flags.bits.m_bLeaveBloodTrail = true;
    flags.bits.m_bIsBeingKilled = false;
    flags.bits.m_bCanOpenDoors = true;
    flags.bits.m_bLastDamageWeaponOwnerIsHitman = true;
    m_iMaxBody = 0;
    m_iStoreBody = 0;
    m_TimeOfLastAnyActorSpeech = -999.0f;
    m_pDeathAnim = 0;
    m_pScriptUbAnim = 0;
    m_pSpecialPushAnim = 0;
    m_eActorSpecies = eHuman;
    m_fTension = 0.0f;
    m_fHunger = g_pSysInterface->FRand(0, 0) * 100.0f;
    m_fThirst = g_pSysInterface->FRand(0, 0) * 100.0f;
    m_fToilet = g_pSysInterface->FRand(0, 0) * 100.0f;
    m_fInterest = g_pSysInterface->FRand(0, 0) * 100.0f;
    m_sActorElevatorInfo.eAEState = AE_NONE;
    m_sActorElevatorInfo.rElevator = 0;
    m_sActorElevatorInfo.rFrom = 0;
    m_sActorElevatorInfo.rTo = 0;
    vreset(m_sActorElevatorInfo.vLinkEndPos);
    m_sActorElevatorInfo.tEndPosReqTime = 0;
    m_sActorElevatorInfo.nCellIdx = -1;
    m_rContainingElevator = 0;
    m_rOldParent = 0;
    m_pCurrentRoom = 0;
    m_bOnScreenLastFrame = true;
    m_fLeaveScreenTime = 0.0f;
    m_pBreathEmitter = 0;
    m_pMouthEmitters = 0;
    m_bIsInOutsideLocation = false;
    m_bIsInWater = false;
    flags2.bits.m_bDieWithoutRagdollOrAnim = false;
    flags2.bits.m_bIsHoldingShootableItemL = false;
    flags2.bits.m_bIsHoldingShootableItemR = false;
    flags2.bits.m_bWantBloodOnHit = true;
    m_iNumVariants = 0;
    hitmanTrackingFlags.bits.m_bHitmanIntrudedFriskBox = false;
    EnableFootStepSounds(true);
    m_tFriskBoxIntrusionStartTime = 0;
    m_pLastDamageFromWeapon = 0;
    m_UseDoorInfo.m_CurrentDoorGeom = 0;
    m_UseDoorInfo.m_LastDoorPing = 0;
    m_UseDoorInfo.m_LastDirectPathQuery = 0;
    m_UseDoorInfo.m_HasPausedSecs = 0.0f;
    vreset(m_UseDoorInfo.m_DoorNormal);
    m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = false;
    m_UseDoorInfo.bits.m_bDoorIsDouble = false;
    m_UseDoorInfo.bits.m_bMovingThroughDoor = false;
    m_UseDoorInfo.bits.m_iIsDoorOpen = 2;
    m_fTimeSinceLastOneliner = -999.0f;
    flags2.bits.m_bDieWithoutRagdollOneshot = false;
    flags2.bits.m_bForceDisableDragAction = false;
    flags2.bits.m_bUpdateElevatorState = true;
    flags2.bits.m_iTimeToNextElevatorUpdate = g_pSysInterface->FRand(0, 0) * 256.0f;
    flags2.bits.m_bDoNotAddActorToVisionSystem = false;
    flags2.bits.m_bDoNotMoveHipOutOfGeometry = false;
    flags2.bits.m_bDisableRagdollForShots = false;
    m_bHidePrimFromCamera = false;
    if (m_MaterialProperty_BloodStain.Value() == 0) {
        m_MaterialProperty_BloodStain = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("BloodStain");
    }
    flags.bits.m_bAttachToElevator = false;
    flags.bits.m_bDetachFromElevator = false;
    m_pSuspectedSuit = 0;
    m_iScriptPriorityUpdate = g_pSysInterface->FRand(0, 0) * 255.0f;
    vreset(m_vLastHitPos);
    vreset(m_vLastHitDir);
    m_fLastHitForce = 1.0f;
    m_bBlinkingDisabled = false;
}

// 0x0036b378: ZHM3Actor::~ZHM3Actor (44 bytes)
ZHM3Actor::~ZHM3Actor() {
    bInitializedStaticAnimsZHM3Actor = false;
}

// 0x0036b3a4: ZHM3Actor::~ZHM3Actor (60 bytes)

// 0x0036b3e0: ZHM3Actor::GetOverrideHitpoints (20 bytes)
void ZHM3Actor::GetOverrideHitpoints(uint32 &hp) {
    hp = static_cast<int32>(m_fHitpoints);
}

// 0x0036b3f4: ZHM3Actor::SetOverrideHitpoints (80 bytes)
void ZHM3Actor::SetOverrideHitpoints(const uint32 &hp) {
    InitializeHitpoints(hp);
}

// 0x0036b444: ZHM3Actor::ClassInit (148 bytes)
void ZHM3Actor::ClassInit() {
    m_pBaseGeom->ParentGroup()->MakeDynamic(true);
    ZActor::ClassInit();
    flags.bits.m_bWearingClothes = true;
    flags.bits.m_bTakeClothesActionActive = false;
    flags.bits.m_bDrageActionActive = false;
    m_pCurrentRoom = m_pBaseGeom->GetOwnerRoom();
    OnRoomChange(m_pCurrentRoom);
    m_iNumVariants = g_pRenderDll->m_pPrimControl->GetNumVariants(m_pBaseGeom->GetPrimHandle());
}

// 0x0036b4d8: ZHM3Actor::ClassInit2 (52 bytes)
void ZHM3Actor::ClassInit2() {
    ZActor::ClassInit2();
    StoreUBHoldAnims();
}

// 0x0036b50c: ZHM3Actor::PostClassInit (80 bytes)
void ZHM3Actor::PostClassInit() {
    ZLNKOBJ::PostClassInit();
    if (!m_bIsLoadingSavegame) {
        ZCheckVisible::m_pCheckVisible->AddSeer(this, 0xffff);
    }
}

// 0x0036b55c: ZHM3Actor::ClassFrameUpdate (2288 bytes)
OBM_FN void ZHM3Actor::ClassFrameUpdate() {
    if (!(m_pBaseGeom->Control() & BASEGEOM_InDrawList)) {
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
        m_fTension *= 0.9998f;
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
        if (flags2.bits.m_iLookAtTime != 0
            && g_pSysInterface->FrameTime - m_tBeganSeeingHitman > static_cast<float>(flags2.bits.m_iLookAtTime)) {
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
    if (m_tFriskBoxIntrusionStartTime > 0.0f
        && g_pSysInterface->FrameTime
            > m_tFriskBoxIntrusionStartTime
                + GetHM3GameData()->GetDifficultySettings().ffriskintrusiondecaytime) {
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
        if (GetHM3GameData()->GetLevelControl()
            && GetHM3GameData()->GetLevelControl()->GetBreathEmitter()) {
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

// 0x0036be4c: ZHM3Actor::ShouldActorBleed (224 bytes)
bool ZHM3Actor::ShouldActorBleed() {
    if (GetActorState() != ACTORSTATE_DEAD)
        return false;
    if (m_pLastDamageFromWeapon && IsGeomType<ZHM3ItemWeapon>(m_pLastDamageFromWeapon)) {
        EHM3ItemType weaponType = m_pLastDamageFromWeapon->GetHM3ItemType();
        switch (weaponType) {
        case eHM3Rifle_Airrifle_Tranquilizer_01:
        case eHM3CC_FiberWire_01:
        case eHM3CC_StunGun_01:
        case eHM3CC_Syringe_HeartAttack_01:
        case eHM3CC_Syringe_Poison_01:
        case eHM3CCSyringeHeartAttack:
        case eHM3CC_Syringe_Antidote_01:
            flags.bits.m_bLeaveBloodTrail = false;
            return false;
        default:
            return true;
        }
    }
    return false;
}

// 0x0036bf2c: ZHM3Actor::CreateBloodPoolAndCheckRetry (456 bytes)
bool ZHM3Actor::CreateBloodPoolAndCheckRetry() {
    if (m_MaterialProperty_BloodStain.Value() == -1)
        return false;
    if (m_pBoneModify->IsRagdollActive())
        return true;
    ZBloodStains *bloodstain = static_cast<ZBloodStains *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rBloodStains")));
    if (!bloodstain)
        return false;
    V3 coliCheckPos;
    vset(coliCheckPos, 0.0f, 0.0f, 0.0f);
    GetRootPoint(coliCheckPos);
    coliCheckPos[1] += 100.0f;
    COLI Coli;
    if (!bloodstain->MakeBloodStainColiCheck(coliCheckPos, Coli))
        return false;
    const BS_Runtime::ZMaterialDescriptionDB &db = BS_Runtime::ZMaterialDescriptionDB::Instance();
    TMaterialDescID MaterialDescID(Coli.m_iColiMaterialDescId ? Coli.m_iColiMaterialDescId : 1);
    int32 iProperty = m_MaterialProperty_BloodStain.Value();
    REF rGeom = MaterialDescID.Value() ? db.GetProperty<int32>(BS_Runtime::PT_ResID_Scene, MaterialDescID.Value(), iProperty) : 0;
    if (!rGeom)
        return false;
    bloodstain->CreateBloodStain(&Coli, g_pEngineData->GeomRefToPtr(rGeom)->m_pBaseGeom->GetPrimHandle(), 80.0f, false);
    return false;
}

// 0x0036c0f4: ZHM3Actor::SetNeed (96 bytes)
void ZHM3Actor::SetNeed(eNeed need, float val) {
    switch (need) {
    case eNeed_FOOD:
        m_fHunger = val;
        break;
    case eNeed_DRINK:
        m_fThirst = val;
        break;
    case eNeed_TOILET:
        m_fToilet = val;
        break;
    case eNeed_INTEREST:
        m_fInterest = val;
        break;
    }
}

// 0x0036c154: ZHM3Actor::GetNeed (88 bytes)
float ZHM3Actor::GetNeed(eNeed need) {
    switch (need) {
    case eNeed_FOOD:
        return m_fHunger;
    case eNeed_DRINK:
        return m_fThirst;
    case eNeed_TOILET:
        return m_fToilet;
    case eNeed_INTEREST:
        return m_fInterest;
    }
    return 0.0f;
}

// 0x0036c1ac: ZHM3Actor::GetMaxNeed (100 bytes)
eNeed ZHM3Actor::GetMaxNeed(float min) {
    eNeed need = eNeed_FOOD;
    float highest = m_fHunger;
    if (highest < m_fThirst) {
        highest = m_fThirst;
        need = eNeed_DRINK;
    }
    if (highest < m_fToilet) {
        highest = m_fToilet;
        need = eNeed_TOILET;
    }
    if (highest < m_fInterest) {
        highest = m_fInterest;
        need = eNeed_INTEREST;
    }
    if (highest < min) {
        return eNeed_NONE;
    }
    return need;
}

// 0x0036c210: ZHM3Actor::SetNeedTime (184 bytes)
void ZHM3Actor::SetNeedTime(eNeed need, float t) {
    switch (need) {
    case eNeed_FOOD:
        m_fHungerTime = 100.0f / t;
        break;
    case eNeed_DRINK:
        m_fThirstTime = 100.0f / t;
        break;
    case eNeed_TOILET:
        m_fToiletTime = 100.0f / t;
        break;
    case eNeed_INTEREST:
        m_fInterestTime = 100.0f / t;
        break;
    }
}

// 0x0036c2c8: ZHM3Actor::UpdateNeeds (156 bytes)
void ZHM3Actor::UpdateNeeds() {
    float frameTime = g_pSysInterface->DeltaFrameTime;
    if (m_fHunger < 100.0f) {
        m_fHunger += frameTime * m_fHungerTime;
    }
    if (m_fThirst < 100.0f) {
        m_fThirst += frameTime * m_fThirstTime;
    }
    if (m_fToilet < 100.0f) {
        m_fToilet += frameTime * m_fToiletTime;
    }
    if (m_fInterest < 100.0f) {
        m_fInterest += frameTime * m_fInterestTime;
    }
}

// 0x0036c364: ZHM3Actor::ForceObjectVisibleUpdate (56 bytes)
void ZHM3Actor::ForceObjectVisibleUpdate(uint32 rObj, uint32 iFlags, uint32 iExtraFlags) {
    uint32 aMessageData[3] = { rObj, iFlags, iExtraFlags };
    SendCommand(ZMSG_ObjectVisibleUpdate, aMessageData, 0);
}

// 0x0036c39c: ZHM3Actor::CheckHitmanVicinity (124 bytes)
void ZHM3Actor::CheckHitmanVicinity(float fDist) {
    bool bChange;
    if (fDist > 300.0f) {
        bChange = !hitmanTrackingFlags.bits.m_bHitmanIsNear == false;
        hitmanTrackingFlags.bits.m_bHitmanIsNear = false;
    } else {
        bChange = !hitmanTrackingFlags.bits.m_bHitmanIsNear;
        hitmanTrackingFlags.bits.m_bHitmanIsNear = true;
    }
    if (bChange)
        ForceObjectVisibleUpdate(GetHM3GameData()->m_rHitman, 0, 0);
}

// 0x0036c418: ZHM3Actor::CheckRunningHitman (168 bytes)
void ZHM3Actor::CheckRunningHitman(float fDist) {
    TIMETYPE tLimit;
    TIMETYPE tElapsed = g_pSysInterface->FrameTime - m_tBeganSeeingHitmanRunning;
    if (fDist > 300.0f) {
        tLimit = 6.0f;
    } else {
        tLimit = 1.5f;
    }
    if (tLimit < tElapsed) {
        hitmanTrackingFlags.bits.m_bHitmanRunningTooLong = true;
        REF rHitman = GetHM3GameData()->m_rHitman;
        ForceObjectVisibleUpdate(rHitman, 0, 0);
    }
}

// 0x0036c4c0: ZHM3Actor::CheckStealthyHitman (168 bytes)
void ZHM3Actor::CheckStealthyHitman(float fDist) {
    TIMETYPE tLimit;
    TIMETYPE tElapsed = g_pSysInterface->FrameTime - m_tBeganSeeingHitmanStealthy;
    if (fDist > 300.0f) {
        tLimit = 3.0f;
    } else {
        tLimit = 3.0f;
    }
    if (tLimit < tElapsed) {
        hitmanTrackingFlags.bits.m_bHitmanStealthyTooLong = true;
        REF rHitman = GetHM3GameData()->m_rHitman;
        ForceObjectVisibleUpdate(rHitman, 0, 0);
    }
}

// 0x0036c568: ZHM3Actor::CheckArmedHitman (704 bytes)
void ZHM3Actor::CheckArmedHitman(float fDist) {
    ZItemWeapon *pWeaponRHand = GetHM3GameData()->GetHitman()->GetRHandWeapon();
    ZItemWeapon *pWeaponLHand = GetHM3GameData()->GetHitman()->GetLHandWeapon();
    if (!pWeaponRHand && !pWeaponLHand)
        return;
    float fSMALLWEAPON_VISRANGE = 500.0f;
    if (m_eCharacterType == eCharacterType_OptionalTarget || m_eCharacterType == eCharacterType_Enemy || m_eCharacterType == eCharacterType_Target || m_eCharacterType == eCharacterType_Policeman)
        fSMALLWEAPON_VISRANGE *= GetHM3GameData()->GetDifficultySettings().fsmallweaponvisiblemultipliergrd;
    else
        fSMALLWEAPON_VISRANGE *= GetHM3GameData()->GetDifficultySettings().fsmallweaponvisiblemultiplierciv;
    if (pWeaponRHand) {
        if (ZHM3ItemTool::GetHM3Type(pWeaponRHand) == eHM3CC_FiberWire_01 && !GetHM3GameData()->GetHitman()->IsFiberwireTightened())
            return;
        if (GetHM3GameData()->GetHitman()->IsHideableWeapon(pWeaponRHand))
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < (fSMALLWEAPON_VISRANGE < 500.0f ? fSMALLWEAPON_VISRANGE : 500.0f);
        else if (pWeaponRHand->GetWeaponTemplate()->GetItemHands() == IH_ONEHANDED)
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < fSMALLWEAPON_VISRANGE;
        else
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < 3000.0f;
        if (hitmanTrackingFlags.bits.m_bHitManVisiblyArmed) {
            ForceObjectVisibleUpdate(GetHM3GameData()->GetHitmanRef(), 0, 0);
            return;
        }
    }
    if (pWeaponLHand) {
        if (ZHM3ItemTool::GetHM3Type(pWeaponLHand) == eHM3CC_FiberWire_01 && !GetHM3GameData()->GetHitman()->IsFiberwireTightened())
            return;
        if (GetHM3GameData()->GetHitman()->IsHideableWeapon(pWeaponLHand))
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < 500.0f;
        else if (pWeaponLHand->GetWeaponTemplate()->GetItemHands() == IH_ONEHANDED)
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < fSMALLWEAPON_VISRANGE;
        else
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = fDist < 3000.0f;
        if (hitmanTrackingFlags.bits.m_bHitManVisiblyArmed)
            ForceObjectVisibleUpdate(GetHM3GameData()->GetHitmanRef(), 0, 0);
    }
}

// 0x0036c828: ZHM3Actor::CheckLockpickingHitman (136 bytes)
void ZHM3Actor::CheckLockpickingHitman(float fDist) {
    float fRange;
    if (m_eCharacterType == eCharacterType_OptionalTarget || m_eCharacterType == eCharacterType_Enemy || m_eCharacterType == eCharacterType_Target || m_eCharacterType == eCharacterType_Policeman)
        fRange = 3000.0f;
    else
        fRange = 800.0f;
    if (fDist < fRange) {
        hitmanTrackingFlags.bits.m_bHitmanVisiblyLockpicking = true;
        REF rHitman = GetHM3GameData()->m_rHitman;
        ForceObjectVisibleUpdate(rHitman, 0, 0);
    }
}

// 0x0036c8b0: ZHM3Actor::OnBoidPushed (12 bytes)
void ZHM3Actor::OnBoidPushed(ZLNKWHANDS *pOther) {
    char szDebugText[0x60];
}

// 0x0036c8bc: ZHM3Actor::UpdateDragCarry (780 bytes)
void ZHM3Actor::UpdateDragCarry() {
    V3 p0;
    if (!m_pDragPerson)
        return;
    if (m_iDragBone >= 0) {
        m_pDragPerson->GetIKBonePos(m_iDragBone, p0);
    } else {
        vreset(p0);
    }
    m_pDragPerson->GetRootPoint(p0);
    bool bDrag = m_pDragPerson == GetHM3GameData()->GetHitman();
    if (ActivateRagdoll(true, true, bDrag)) {
        if (m_pDragPerson == GetHM3GameData()->GetHitman()) {
            int ixs[4] = { 0xa, 0xb, 0xe, 0xf };
            if (m_iDragParticle == 0) {
                int ixMin = 0;
                float fMin = 1000000.0f;
                for (int i = 0; i < 4; i++) {
                    int ix = ixs[i];
                    V3 vPos;
                    if (!m_pBoneModify->GetParticlePos(vPos, ix))
                        continue;
                    float fDist = vdist(vPos, p0);
                    if (fDist < fMin) {
                        fMin = fDist;
                        ixMin = ix;
                    }
                }
                m_iDragParticle = ixMin;
            }
            V3 v;
            vreset(v);
            GetRootPoint(v);
            GetBoid()->TeleportPositionBoidOnly(ZVector3f(v[0], v[1], v[2]));
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            V3 vForcePos;
            v3copy(vForcePos, pHitman->m_vForceDragpos);
            if (pHitman->m_ForceFlags.m_bDragPosForced)
                v3copy(p0, vForcePos);
        } else {
            m_iDragParticle = 1;
        }
    } else {
        if (bDrag) {
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            if (pHitman && m_pDragPerson == pHitman)
                static_cast<ZHitman3 *>(m_pDragPerson)->DragBody(0);
        }
        return;
    }
    if (m_iDragParticle == 0 || !m_pBoneModify->FixParticle(m_iDragParticle, p0)) {
        if (m_pDragPerson)
            ScriptSendCommand(m_pDragPerson, MSG_DragInterrupted, 0);
        EndDrag();
        if (m_pDragPerson == GetHM3GameData()->GetHitman())
            static_cast<ZHitman3 *>(m_pDragPerson)->DragBody(0);
    }
    V3 pos;
    m_pBoneModify->GetParticlePos(pos, m_iDragParticle);
    if (m_pDragPerson && m_pDragPerson != GetHM3GameData()->GetHitman() && vdist(p0, pos) > 30.0f)
        ScriptSendCommand(m_pDragPerson, MSG_DragStretched, 0);
}

// 0x0036cbc8: ZHM3Actor::UpdateCollisionSoundAndEffects (1168 bytes)
void ZHM3Actor::UpdateCollisionSoundAndEffects() {
    const SRagdollCollisionInfo *pColiInfo = m_pBoneModify->GetCollisionInfo();
    if (!pColiInfo)
        return;
    bool bSetDefaultValues = m_pDragPerson && m_pDragPerson != GetHM3GameData()->GetHitman();
    if (g_pSysInterface->m_pSoundDll) {
        if (pColiInfo->bCollision) {
            int32 lContactMaterial = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(m_ContactMaterialDescID, m_MaterialProperty_SoundMaterial);
            for (int i = 0; i < 6; i++) {
                const SPartColi &part = pColiInfo->sPartColi[i];
                if (!part.bImpact)
                    continue;
                if (vlen2(part.vel) > 1.0f) {
                    M33 m0;
                    V3 p0;
                    mcpy(m0, Mat());
                    vreset(p0);
                    int32 lObjectMaterial = GetMaterialDef().GetSoundFromEnumIndex(i + ZLNKWHANDS::eBody);
                    int32 lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lObjectMaterial, lContactMaterial);
                    SREF rSound = Parent()->AddSound3d(m0, p0, lResourceIdx, 0, 0, 0);
                    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSound);
                    if (!pSource)
                        continue;
                    float fSpeed = vlen(part.vel);
                    fSpeed *= 0.25f;
                    float fVol = fSpeed < 1.0f ? fSpeed : 1.0f;
                    pSource->SetVolumeAttenuation(fVol, 0);
                    if (bSetDefaultValues || flags.bits.m_bIsBodyBag)
                        pSource->SetDistanceFromVolume(0.5f);
                }
            }
        }
    }
    if (pColiInfo->bInWater && pColiInfo->bWaterImpact) {
        if (!(m_pBaseGeom->Control() & BASEGEOM_Hidden) && (m_pBaseGeom->Control() & BASEGEOM_InDrawList)
            && g_pSysInterface->m_lFrameCount > 10) {
            REF rParticleSystem = GetHM3GameData()->GetLevelControl()->GetWaterSplashParticlesystem();
            if (rParticleSystem) {
                ZGEOM *m_pSplashEmitter = ZGEOM::RefToPtr(rParticleSystem);
                if (m_pSplashEmitter) {
                    M33 mEmit;
                    V3 vEmit;
                    V3 speed;
                    mreset(mEmit);
                    vreset(vEmit);
                    m_pBoneModify->GetParticleVel(speed, 5);
                    float fallspeed = speed[1];
                    if (fallspeed == 0.0f || fallspeed < -8.0f) {
                        m_pBaseGeom->GetRootMatPos(mEmit, vEmit);
                        m_pSplashEmitter->SetRootTM(mEmit, vEmit);
                        SendCommandRecursive(rParticleSystem, s_msgActivate, 0);
                    }
                }
            }
        }
        if (g_pSysInterface->m_pSoundDll) {
            TMaterialDescID lWaterId = BS_Runtime::ZMaterialDescriptionDB::Instance().GetMaterialDescriptionId("Water");
            int32 lWaterMaterial = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(lWaterId, m_MaterialProperty_SoundMaterial);
            int32 lObjectMaterial = GetMaterialDef().GetSoundFromEnumIndex(ZLNKWHANDS::eBody);
            V3 p0;
            vreset(p0);
            int32 lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lObjectMaterial, lWaterMaterial);
            ZBaseGeom *pBaseGeom = m_pBaseGeom;
            SREF rSound = pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, p0, lResourceIdx, 0, 0, 0);
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSound);
            if (!pSource)
                return;
            V3 vSpeed;
            m_pBoneModify->GetParticleVel(vSpeed, 5);
            float fVol = ZAbs(vSpeed[1]);
            fVol = fVol < 1.0f ? fVol : 1.0f;
            pSource->SetVolumeAttenuation(fVol, 0);
        }
    }
}

// 0x0036d058: ZHM3Actor::VerifyPlayerVisible (272 bytes)
bool ZHM3Actor::VerifyPlayerVisible() {
    if (flags.bits.m_bHitmanVisible || m_fTension > 30.0f)
        return true;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->GetObjectVisibleFlags() & (VISIBLE_DraggingBody | VISIBLE_Attacking | VISIBLE_HumanShield | VISIBLE_Running))
        return true;
    V3 vHitmanPos;
    float fDist;
    float fVisibility;
    fVisibility = pHitman->GetVisionRangeMultiplier();
    vset(vHitmanPos, 0.0f, 0.0f, 0.0f);
    pHitman->GetRootPoint(vHitmanPos);
    GetLocalPoint(vHitmanPos);
    fDist = vlen(vHitmanPos);
    fVisibility = m_fRelaxedVisionRange * fVisibility / ZMAX(fDist, 1.0f);
    if (fVisibility < 1.0f) {
        GetHM3GameData()->GetOSD()->SetVisibilityValue(fVisibility * 100.0f);
        return false;
    }
    return true;
}

// 0x0036d168: ZHM3Actor::OnObjectVisible (1252 bytes)
void ZHM3Actor::OnObjectVisible(ZMSG Msg, void *pData) {
    if (!IsSeeing())
        return;
    uint32 *aMessageData = static_cast<uint32 *>(pData);
    uint32 &iExtraFlags = aMessageData[2];
    uint32 &iFlags = aMessageData[1];
    ZGEOM *pGeom = ZGEOM::RefToPtr(aMessageData[0]);
    if (!pGeom)
        return;
    if (IsGeomType<ZHitman3>(pGeom)) {
        flags.bits.m_bHitmanVisible = true;
        GetHM3GameData()->GetOSD()->SetVisibilityValue(100.0f);
        if (!flags.bits.m_bIgnoreDisguise && Msg == ZMSG_ObjectVisible)
            GetHM3GameData()->GetHitman()->OnStartInspection(GetRef());
        if ((m_eCharacterType == eCharacterType_OptionalTarget || m_eCharacterType == eCharacterType_Enemy
                || m_eCharacterType == eCharacterType_Target || m_eCharacterType == eCharacterType_Policeman)
            && GetHM3GameData()->GetLevelControl())
            ZHM3LevelControl::m_stats.bGhostFailed = 1;
        ZHitman3 *pHitman = static_cast<ZHitman3 *>(pGeom);
        iFlags = pHitman->m_iObjectVisibleFlags[0];
        iExtraFlags = pHitman->m_iObjectVisibleFlags[1];
        m_tBeganSeeingHitman = g_pSysInterface->FrameTime;
        if (iFlags & VISIBLE_Running) {
            if (m_tBeganSeeingHitmanRunning == TIMETYPE(0))
                m_tBeganSeeingHitmanRunning = g_pSysInterface->FrameTime;
        }
        if (!(iFlags & VISIBLE_Running)) {
            hitmanTrackingFlags.bits.m_bHitmanRunningTooLong = false;
            m_tBeganSeeingHitmanRunning = 0;
        }
        if (hitmanTrackingFlags.bits.m_bHitmanRunningTooLong)
            iFlags |= VISIBLE_RunningTooLong;
        if (iFlags & VISIBLE_Lockpicking) {
            hitmanTrackingFlags.bits.m_bCheckLockpickingHitman = true;
        } else {
            hitmanTrackingFlags.bits.m_bHitmanVisiblyLockpicking = false;
            hitmanTrackingFlags.bits.m_bCheckLockpickingHitman = false;
        }
        if (hitmanTrackingFlags.bits.m_bHitmanVisiblyLockpicking) {
            iFlags |= VISIBLE_VisiblyLockpicking;
            hitmanTrackingFlags.bits.m_bCheckLockpickingHitman = false;
        }
        if (iFlags & VISIBLE_WeaponsNotAllowed) {
            hitmanTrackingFlags.bits.m_bCheckIfHitmanIsArmed = true;
        } else {
            hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = false;
            hitmanTrackingFlags.bits.m_bCheckIfHitmanIsArmed = false;
        }
        if (hitmanTrackingFlags.bits.m_bHitManVisiblyArmed) {
            iFlags |= VISIBLE_VisiblyArmed;
            hitmanTrackingFlags.bits.m_bCheckIfHitmanIsArmed = false;
        }
        if (iFlags & VISIBLE_Sneaking) {
            if (m_tBeganSeeingHitmanStealthy == TIMETYPE(0))
                m_tBeganSeeingHitmanStealthy = g_pSysInterface->FrameTime;
        }
        if (!(iFlags & (VISIBLE_Sneaking | VISIBLE_Crouching))) {
            m_tBeganSeeingHitmanStealthy = 0;
            hitmanTrackingFlags.bits.m_bHitmanStealthyTooLong = false;
        }
        if (hitmanTrackingFlags.bits.m_bHitmanStealthyTooLong)
            iFlags |= VISIBLE_StealthyTooLong;
        if (hitmanTrackingFlags.bits.m_bHitmanIsNear)
            iFlags |= VISIBLE_HitmanIsNear;
        if (hitmanTrackingFlags.bits.m_bHitmanIntrudedFriskBox)
            iFlags |= VISIBLE_IntrudedFriskBox;
        if (iFlags & (VISIBLE_DraggingBody | VISIBLE_Attacking | VISIBLE_Lockpicking | VISIBLE_HumanShield | VISIBLE_VisiblyArmed)) {
            ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
            if (pLevelControl)
                pLevelControl->AddWitness(GetRef());
        }
    } else {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
        if (IsGeomType<ZLNKOBJ>(pGeom)) {
            if (pActor->IsDead() || pActor->IsUnconscious() || pActor->IsBeingKilled()) {
                uint32 iBodyFlags = GetDeadBodyFlags(pActor);
                iFlags = iBodyFlags | VISIBLE_Body;
                return;
            }
        }
        if (IsGeomType<ZItemWeapon>(pGeom)) {
            iFlags = VISIBLE_Weapon;
            return;
        }
        if (IsGeomType<ZItem>(pGeom)) {
            iFlags = VISIBLE_Item;
            return;
        }
    }
}

// 0x0036d64c: ZHM3Actor::OnObjectNotVisible (212 bytes)
void ZHM3Actor::OnObjectNotVisible(ZMSG Msg, void *pData) {
    uint32 *aMessageData = static_cast<uint32 *>(pData);
    ZGEOM *pGeom = ZGEOM::RefToPtr(aMessageData[0]);
    if (pGeom && IsGeomType<ZHitman3>(pGeom)) {
        flags.bits.m_bHitmanVisible = false;
        if (!flags.bits.m_bIgnoreDisguise)
            GetHM3GameData()->GetHitman()->OnEndInspection(GetRef());
        aMessageData[1] = VISIBLE_Hitman;
        ResetHitmanTracking();
    }
}

// 0x0036d720: ZHM3Actor::ResetHitmanTracking (132 bytes)
void ZHM3Actor::ResetHitmanTracking() {
    TIMETYPE tSeen(0);
    m_tBeganSeeingHitman = tSeen;
    TIMETYPE tSeenRunning(0);
    m_tBeganSeeingHitmanRunning = tSeenRunning;
    TIMETYPE tSeenStealthy(0);
    m_tBeganSeeingHitmanStealthy = tSeenStealthy;
    hitmanTrackingFlags.bits.m_bHitmanIsNear = false;
    hitmanTrackingFlags.bits.m_bCheckIfHitmanIsArmed = false;
    hitmanTrackingFlags.bits.m_bHitmanRunningTooLong = false;
    hitmanTrackingFlags.bits.m_bHitmanStealthyTooLong = false;
    hitmanTrackingFlags.bits.m_bHitManVisiblyArmed = false;
    hitmanTrackingFlags.bits.m_bHitmanVisiblyLockpicking = false;
    hitmanTrackingFlags.bits.m_bCheckLockpickingHitman = false;
}

// 0x0036d7a4: ZHM3Actor::ClassCommand (1412 bytes)
int32 ZHM3Actor::ClassCommand(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_LnkAnimEnd:
        if (m_pDeathAnim && m_pDeathAnim->sequenceId == *static_cast<int32 *>(pData))
            m_pDeathAnim = 0;
        break;
    case ZMSG_ObjectVisible:
    case ZMSG_ObjectVisibleUpdate:
        OnObjectVisible(Msg, pData);
        break;
    case ZMSG_ObjectNotVisible:
        OnObjectNotVisible(Msg, pData);
        break;
    default:
        if (Msg == m_msgAddItemToInventory) {
            ZEventBase *pEvent = FindEvent("Inventory");
            if (!pEvent)
                AddEvent("ZGEOM_Inventory");
        } else if (Msg == m_msgChangeNude) {
            OnChangeNude();
        } else if (Msg == m_msgChangeNormalCloth) {
            OnChangeNormalCloth();
        } else if (Msg == m_msgChangeMesh) {
            if (pData)
                ChangeMesh(static_cast<ZGROUP *>(pData));
        } else if (Msg == m_msgDragStart) {
            StartDrag(reinterpret_cast<REF>(pData));
        } else if (Msg == m_msgDragEnd) {
            EndDrag();
        } else if (Msg == MSG_HM3_UnderFire && IsHoldingShootableItem()) {
            zmsg_hm3underfire *pUnderFire = static_cast<zmsg_hm3underfire *>(pData);
            V3 vOrigin;
            V3 vDir;
            zmath::vset(vOrigin, pUnderFire->x, pUnderFire->y, pUnderFire->z);
            zmath::vset(vDir, pUnderFire->dx, pUnderFire->dy, pUnderFire->dz);
            CheckShootableItem(vOrigin, vDir, pUnderFire->rweapon, pUnderFire->rattacker);
            return 0;
        } else if (Msg == m_msgProjectileHit) {
            SHitInfo *pHitInfo = static_cast<SHitInfo *>(pData);
            if (!pHitInfo->rShot) {
                OnZHM3Damage(static_cast<ZHM3Damage *>(pData));
            } else {
                if (IsHoldingShootableItem())
                    CheckShootableItem(pHitInfo->pColi->lp, pHitInfo->pColi->ln,
                        pHitInfo->rWeapon, pHitInfo->rWeaponOwner);
                OnProjectileDamage(pHitInfo);
            }
        } else if (Msg == m_msgHitObject) {
            OnHitObject(static_cast<COLI *>(pData));
        } else if (Msg == ZMSG_EnterMirror) {
            sDifficultySettings DifficultySettings =
                GetHM3GameData()->GetDifficultySettings();
            SetVisionRangesAndFOVs(DifficultySettings.factorrelaxedvisionrange, 360.0f,
                DifficultySettings.factoralertvisionrange, 360.0f);
        } else if (Msg == ZMSG_ExitMirror) {
            sDifficultySettings DifficultySettings =
                GetHM3GameData()->GetDifficultySettings();
            SetVisionRangesAndFOVs(DifficultySettings.factorrelaxedvisionrange,
                DifficultySettings.factorrelaxedfov, DifficultySettings.factoralertvisionrange,
                DifficultySettings.factoralertfov);
        } else if (Msg == ZActor::m_msgCanPenetrate) {
            SHM3ProjectilePenetrate *pPenetrate = static_cast<SHM3ProjectilePenetrate *>(pData);
            if (pPenetrate->pWeapon) {
                int32 n = 0;
                if (IsGeomType<ZHM3ItemWeaponCustom>(pPenetrate->pWeapon)) {
                    ZHM3ItemWeaponCustom *pCust = static_cast<ZHM3ItemWeaponCustom *>(pPenetrate->pWeapon);
                    n = 1;
                    if (!pCust->IsUpgradeInList(UT_AmmoMagnum))
                        n = pCust->IsUpgradeInList(UT_AmmoArmorPiercing) ? 2 : 0;
                } else {
                    const char *szName = pPenetrate->pWeapon->GetAmmoTemplate()->Name();
                    if (szName && (!strcasecmp(szName, "Ammo_Magnum_01") || !strcasecmp(szName, "Ammo_Magnum_02")))
                        n = 1;
                }
                switch (n) {
                case 0:
                    pPenetrate->bPenetrate = false;
                    break;
                case 1:
                    if (pPenetrate->nHitCount >= 2)
                        pPenetrate->bPenetrate = false;
                    else
                        pPenetrate->bPenetrate = true;
                    break;
                case 2:
                    if (pPenetrate->nHitCount >= 3)
                        pPenetrate->bPenetrate = false;
                    else
                        pPenetrate->bPenetrate = true;
                    break;
                default:
                    pPenetrate->bPenetrate = false;
                    break;
                }
            }
            hitmanTrackingFlags.bits.m_bBulletWentThroughMe = pPenetrate->bPenetrate;
            return 0;
        } else if (Msg == m_msgWaterBoxEnter) {
            m_bIsInWater = true;
        } else if (Msg == m_msgWaterBoxLeave) {
            m_bIsInWater = false;
        }
        break;
    }
    ZActor::ClassCommand(Msg, pData);
    return 0;
}

// 0x0036dd28: ZHM3Actor::GetCurrentUBAnim (344 bytes)
Animation::Header *ZHM3Actor::GetCurrentUBAnim(ZItem *pRHandItem, ZItem *pLHandItem, bool &bRightHanded) const {
    Animation::Header *pAnim = 0;
    if (m_rDragTarget)
        return pAnim;
    if (!m_bUBHoldAnimsEnabled)
        return pAnim;
    if (!flags.bits.m_bLockUbAnim)
        return ZActor::GetCurrentUBAnim(pRHandItem, pLHandItem, bRightHanded);
    if (flags.bits.m_bScriptUbAnimActive) {
        pAnim = m_pScriptUbAnim;
        return pAnim;
    }
    if (pLHandItem) {
        pAnim = GetItemAssignedUBAnim(pLHandItem);
        if (pAnim)
            return pAnim;
    }
    if (pRHandItem) {
        Animation::Header *pRightAnim = GetItemAssignedUBAnim(pRHandItem);
        if (pRightAnim) {
            if (ZHM3ItemTool::GetHM3Type(pRHandItem) == eHM3ItemScopeVideoCamera || ZHM3ItemTool::GetHM3Type(pRHandItem) == eHM3ItemScopeSLRCamera || ZHM3ItemTool::GetHM3Type(pRHandItem) == eHM3ItemScopeSLRCameraFlash)
                bRightHanded = false;
            else
                bRightHanded = true;
            pAnim = pRightAnim;
            return pAnim;
        }
    }
    return ZActor::GetCurrentUBAnim(pRHandItem, pLHandItem, bRightHanded);
}

// 0x0036de80: ZHM3Actor::GetItemAssignedUBAnim (228 bytes)
Animation::Header *ZHM3Actor::GetItemAssignedUBAnim(ZItem *pItem) const {
    int animIndex = -1;
    if (IsGeomType<ZHM3Item>(pItem)) {
        ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate());
        if (pTemplate)
            animIndex = pTemplate->GetActorHoldAnimIndex();
    } else if (IsGeomType<ZHM3ItemContainer>(pItem)) {
        ZHM3ItemTemplateContainer *pTemplate = static_cast<ZHM3ItemTemplateContainer *>(pItem->GetItemTemplate());
        if (pTemplate)
            animIndex = pTemplate->GetActorHoldAnimIndex();
    }
    if (animIndex != -1)
        return m_aUBAnims[animIndex];
    return 0;
}

// 0x0036df64: ZHM3Actor::CreateWeapon (364 bytes)
REF ZHM3Actor::CreateWeapon() {
    if (!flags.bits.m_bWeaponCreated) {
        ZItem *pItem = CreateItemFromItemTemplate(GetWeaponTemplate());
        m_rWeapon = pItem->GetRef();
        flags.bits.m_bWeaponCreated = true;
        if (pItem && IsGeomType<ZItemWeapon>(pItem)) {
            ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(pItem);
            ZItemTemplateWeapon *pWeaponTemplate = pWeapon->GetWeaponTemplate();
            ZItemTemplateAmmo *pAmmoTemplate = pWeapon->GetAmmoTemplate();
            pWeapon->GetProjectilesInMagazine();
            pWeapon->GetBulletInChamber();
            if (pAmmoTemplate && pWeaponTemplate && pWeaponTemplate->CanFireProjectiles()) {
                pWeapon->SetProjectilesInMagazine(pWeapon->GetProjectilesPerMagazine());
                pWeapon->SetBulletInChamber(true);
            }
        }
    }
    return m_rWeapon;
}

// 0x0036e0d0: ZHM3Actor::ResetWeapon (24 bytes)
void ZHM3Actor::ResetWeapon() {
    m_rWeapon = 0;
    flags.bits.m_bWeaponCreated = false;
}

// 0x0036e0e8: ZHM3Actor::GetWeapon (8 bytes)
REF ZHM3Actor::GetWeapon() const {
    return m_rWeapon;
}

// 0x0036e0f0: ZHM3Actor::SetWeapon (252 bytes)
void ZHM3Actor::SetWeapon(REF rWeapon) {
    if (!m_rWeapon) {
        ZGEOM *pObject = ZGEOM::RefToPtr(rWeapon);
        if (IsGeomType<ZItemWeapon>(pObject)) {
            if (IsGeomType<ZHM3ItemWeapon>(pObject))
                UpdateReloadAnims(static_cast<ZHM3ItemTemplateWeapon *>(static_cast<ZItem *>(ZGEOM::RefToPtr(rWeapon))->GetItemTemplate()));
            m_rWeapon = rWeapon;
            flags.bits.m_bWeaponCreated = true;
            m_rWeaponTemplate = static_cast<ZItemWeapon *>(pObject)->GetWeaponTemplate()->GetRef();
        }
    }
}

// 0x0036e1ec: ZHM3Actor::SetWeaponTemplate (76 bytes)
void ZHM3Actor::SetWeaponTemplate(const REF rWeaponTemplate) {
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate) {
        UpdateReloadAnims(pTemplate);
    }
    m_rWeaponTemplate = rWeaponTemplate;
}

// 0x0036e238: ZHM3Actor::GetWeaponTemplate (8 bytes)
REF ZHM3Actor::GetWeaponTemplate() const {
    return m_rWeaponTemplate;
}

// 0x0036e240: ZHM3Actor::GetItemTemplate (100 bytes)
ZItemTemplate *ZHM3Actor::GetItemTemplate(const REF rItemTemplate) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItemTemplate);
    if (!pGeom)
        return 0;
    return (IsGeomType<ZItemTemplate>(pGeom)) ? static_cast<ZItemTemplate *>(pGeom) : 0;
}

// 0x0036e2a4: ZHM3Actor::CreateItemFromItemTemplate (232 bytes)
ZItem *ZHM3Actor::CreateItemFromItemTemplate(const REF rItemTemplate) {
    ZEventBase *pEvent = FindEvent("Inventory");
    if (!pEvent)
        AddEvent("ZGEOM_Inventory");
    ZItemTemplate *pItemTemplate = GetItemTemplate(rItemTemplate);
    if (!pItemTemplate)
        return 0;
    ZItem *pItem = pItemTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false);
    pItem->SetItemOwner(GetRef(), m_pBaseGeom->ParentGroup(), true, true);
    return pItem;
}

// 0x0036e38c: ZHM3Actor::IsWeaponDrawn (92 bytes)
bool ZHM3Actor::IsWeaponDrawn() {
    if (!m_rWeapon)
        return false;
    return ZGEOM::RefToPtr(m_rWeapon) == GetRHandItem();
}

// 0x0036e3e8: ZHM3Actor::CanPlayAnimSegmentPF (516 bytes)
bool ZHM3Actor::CanPlayAnimSegmentPF(Animation::Header *pAnimHeader, float fFrom, float fTo, bool bMirror) {
    V3 p0;
    M33 m0;
    V3 vStart;
    V3 vEnd;
    V3 vLine;
    V3 vPosition;
    Q4 vQuat;
    vset(p0, 0.0f, 0.0f, 0.0f);
    mreset(m0);
    GetRootMatPos(m0, p0);
    v3copy(vLine, pAnimHeader->m_CycleDist);
    if (bMirror)
        vLine[0] = -vLine[0];
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    pAnimHeader->GetGround(manager, fTo - fFrom, vQuat, vPosition, bMirror);
    float fLineLen = vlen2(vPosition);
    if (vlen2(vLine) < fLineLen)
        v3copy(vLine, vPosition);
    vmmul(vLine, m0);
    vLine[1] = 0.0f;
    fLineLen = vlen(vLine);
    if (fLineLen < 0.01f)
        return true;
    fLineLen += 30.0f;
    vsetlen(vLine, fLineLen);
    V2 target;
    V3 hitline[2];
    V3 dummy;
    bool bHitWall;
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    v3copy(vStart, p0);
    vadd(vEnd, vStart, vLine);
    target[0] = vEnd[0];
    target[1] = vEnd[2];
    pf->FindWallIntersection(m_Entity.GetLocation(), target, fLineLen, hitline, dummy, bHitWall, 0, true, false);
    return bHitWall == false;
}

// 0x0036e5ec: ZHM3Actor::UpdateReloadAnims (276 bytes)
void ZHM3Actor::UpdateReloadAnims(ZHM3ItemTemplateWeapon *pTemplate) {
    ZAnimVariationHandle hReload = GetAnimVariationHandle(pTemplate->GetAnimNameActorReload(0));
    switch (pTemplate->GetWeaponType()) {
    case WT_PISTOL:
        if (hReload.IsValid())
            m_pReloadPistolRight = hReload;
        break;
    case WT_REVOLVER:
        if (hReload.IsValid())
            m_pReloadRevolverRight = hReload;
        break;
    case WT_SUBMACHINEGUN:
        if (hReload.IsValid())
            m_pReloadSubMachineGunRight = hReload;
        break;
    case WT_MACHINEGUN:
    case WT_RIFLE:
        if (hReload.IsValid())
            m_pReloadRifle = hReload;
        break;
    case WT_PUMPGUN:
        if (hReload.IsValid())
            m_pReloadPumpgun = hReload;
        break;
    case WT_SHOTGUN:
        if (hReload.IsValid())
            m_pReloadShotgun = hReload;
        break;
    }
}

// 0x0036e700: ZHM3Actor::ActivateItem (136 bytes)
bool ZHM3Actor::ActivateItem(const REF rItem, int lHand) {
    bool bActivated;
    if (!ZGEOM::RefToPtr(rItem))
        bActivated = false;
    else if (CurrentLnkActionId())
        bActivated = false;
    else {
        AddAction(lHand, rItem);
        bActivated = true;
    }
    return bActivated;
}

// 0x0036e788: ZHM3Actor::ConcealItem (228 bytes)
bool ZHM3Actor::ConcealItem(const REF rItem, bool bRightHand) {
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (!pItem)
        return false;
    if (bRightHand) {
        if (pItem != GetRHandItem())
            return false;
        if (CurrentLnkActionId() != LNKACTION_PutItemAlt)
            AddAction(LNKACTION_PutItemAlt, 0);
    } else {
        if (pItem != GetLHandItem())
            return false;
        if (CurrentLnkActionId() != LNKACTION_PutItem)
            AddAction(LNKACTION_PutItem, 0);
    }
    return true;
}

// 0x0036e86c: ZHM3Actor::GetAmmoFor (8 bytes)
int32 ZHM3Actor::GetAmmoFor(ZItemWeapon *pWeapon) {
    return 999;
}

// 0x0036e874: ZHM3Actor::SetAmmoFor (8 bytes)
void ZHM3Actor::SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo) {}

// 0x0036e87c: ZHM3Actor::Bite (216 bytes)
void ZHM3Actor::Bite(int anim, float *pos, float *dir, float frame, float damage) {
    if (CurrentLnkActionId() == 0) {
        vneg(dir);
        M33 mBite;
        createmat(mBite, dir, 0);
        ZHM3ActorBite *pAction = new ZHM3ActorBite(this, Animation::FromIndex(anim), mBite, pos, frame, damage);
        RunLnkAction(pAction);
    }
}

// 0x0036e954: ZHM3Actor::Punch (352 bytes)
void ZHM3Actor::Punch(bool bIsRight) {
    if (CurrentLnkActionId() == 0) {
        if (IsCarryingTwoHandedWeapon()) {
            RunLnkAction(new ZHM3ActorPunch(this, bIsRight, GetAnimHeaderFromVariation(m_pPunchRifle1), 12));
        } else if (bIsRight) {
            if (IsCarryingOneHandedWeapon()) {
                RunLnkAction(new ZHM3ActorPunch(this, bIsRight, GetAnimHeaderFromVariation(m_pPunchGun), 7));
            } else {
                RunLnkAction(new ZHM3ActorPunch(this, bIsRight, GetAnimHeaderFromVariation(m_pPunchLeft), 10));
            }
        } else {
            RunLnkAction(new ZHM3ActorPunch(this, false, GetAnimHeaderFromVariation(m_pPunchLeft), 10));
        }
    }
}

// 0x0036eab4: ZHM3Actor::StunGunAttack (128 bytes)
void ZHM3Actor::StunGunAttack() {
    if (CurrentLnkActionId() == 0) {
        ZHM3ActorAttackWithStunGun *pAction = static_cast<ZHM3ActorAttackWithStunGun *>(CreateLnkAction(ACTORACTION_AttackWithStunGun));
        pAction->m_pAnim = GetAnimHeaderFromVariation(m_pStunGunAttack);
        RunLnkAction(pAction);
    }
}

// 0x0036eb34: ZHM3Actor::IsCarryingTwoHandedWeapon (96 bytes)
bool ZHM3Actor::IsCarryingTwoHandedWeapon() {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    bool bTwoHanded = false;
    if (pWeapon)
        bTwoHanded = pWeapon->GetItemTemplate()->GetItemHands() == IH_TWOHANDED;
    return bTwoHanded;
}

// 0x0036eb94: ZHM3Actor::IsCarryingOneHandedWeapon (96 bytes)
bool ZHM3Actor::IsCarryingOneHandedWeapon() {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    bool bOneHanded = false;
    if (pWeapon)
        bOneHanded = pWeapon->GetItemTemplate()->GetItemHands() == IH_ONEHANDED;
    return bOneHanded;
}

// 0x0036ebf4: ZHM3Actor::GetListOfActorsWithinBox (296 bytes)
uint32 ZHM3Actor::GetListOfActorsWithinBox(ZActor **pActorsListStart, ZActor **pActorsListEnd, const float *vBoxMatrix,
    const float *vBoxPosition, const float *vBoxSize) {
    uint32 lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        reinterpret_cast<ZBaseGeom **>(pActorsListStart), reinterpret_cast<ZBaseGeom **>(pActorsListEnd), GT_StdObjs,
        vBoxMatrix, vBoxPosition, vBoxSize, COLIMASK_Background, false, true, true);
    ZActor **pCurrentListWrite = pActorsListStart;
    uint32 lNrActors = 0;
    for (uint32 i = 0; i != lNrDynamicGeoms; i++) {
        ZBaseGeom *pPossibleActor = reinterpret_cast<ZBaseGeom *>(*pActorsListStart++);
        if (IsGeomType<ZLNKWHANDS>(pPossibleActor)) {
            ZActor **pActorSlot = pCurrentListWrite;
            lNrActors++;
            pCurrentListWrite++;
            *pActorSlot = static_cast<ZActor *>(pPossibleActor->m_pExtraGeom);
        }
    }
    return lNrActors;
}

// 0x0036ed1c: ZHM3Actor::FireWeapon (1152 bytes)
void ZHM3Actor::FireWeapon(REF rWeapon, bool bAim, float precision, bool bWantEvent) {
    if (static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "HitmanDisabled")) != 0)
        return;
    if (CurrentLnkActionId() == LNKACTION_ReloadWeapon || CurrentLnkActionId() == LNKACTION_ReloadItem)
        return;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (!pWeapon)
        return;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 vTargetPos;
    V3 vErrorVector;
    V3 dist;
    float d;
    float error;
    REF rAimTarget;
    pWeapon->SetWantSoundEvent(bWantEvent);
    pWeapon->GetFirePosition(m0, p0);
    pWeapon->GetItemRootTM(m1, p1);
    vmmul(p0, m1);
    mmmul(m0, m1);
    vreset(vTargetPos);
    vadd(p0, p1);
    if (bAim) {
        if (!GetAimTarget(vTargetPos))
            return;
    } else {
        vaddscalar(vTargetPos, p0, &m0[6], -100.0f);
    }
    vscalar(vErrorVector, m0, 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f);
    vaddscalar(vErrorVector, vErrorVector, &m0[3], 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f);
    vsub(dist, vTargetPos, p0);
    d = vlen(dist);
    error = d * precision * 0.01f;
    if (error > 120.0f) {
        error = 120.0f;
        float offset = (2.0f * g_pSysInterface->FRand(0, 0) - 1.0f) * 3.0f;
        if (offset < 0.0f) {
            offset -= 1.0f;
            error = 140.0f;
        }
        vErrorVector[1] += offset;
    }
    vsetlen(vErrorVector, error);
    v3copy(p1, vTargetPos);
    vadd(vTargetPos, vErrorVector);
    if (GetAimTarget(&rAimTarget) && rAimTarget == GetHM3GameData()->GetHitmanRef()) {
        V3 vOffset;
        v3copy(vOffset, GetHM3GameData()->GetHitman()->m_ActorAimOffset);
        float scale = 1.0f - static_cast<uint32>(GetHM3GameData()->GetDifficulty()) * 0.25f;
        vscalar(vOffset, scale);
        vadd(vTargetPos, vOffset);
    }
    pWeapon->SetTarget(vTargetPos);
    FireShotNotify();
    pWeapon->SetState(IS_ACTIVATE, 0);
    pWeapon->SetState(IS_NORMAL, 0);
}

// 0x0036f19c: ZHM3Actor::OnHitmanChangedClothes (8 bytes)
void ZHM3Actor::OnHitmanChangedClothes() {}

// 0x0036f1a4: ZHM3Actor::TakeDamage (16 bytes)
OBM_FN float ZHM3Actor::TakeDamage(float fDamage) {
    m_fHitpoints -= fDamage;
    return m_fHitpoints;
}

// 0x0036f1b4: ZHM3Actor::DropBloodStain (80 bytes)
void ZHM3Actor::DropBloodStain() {
    if (!flags.bits.m_bBloodStainDropped && !CreateBloodPoolAndCheckRetry()) {
        flags.bits.m_bBloodStainDropped = true;
    }
}

// 0x0036f204: ZHM3Actor::WantBloodStain (32 bytes)
void ZHM3Actor::WantBloodStain(bool bWantIt) {
    flags.bits.m_bBloodStainDropped = bWantIt;
}

// 0x0036f224: ZHM3Actor::GetHealth (44 bytes)
float ZHM3Actor::GetHealth() {
    return m_fStartingHitpoints > 0.0f ? m_fHitpoints / m_fStartingHitpoints : 0.0f;
}

// 0x0036f250: ZHM3Actor::GetWeaponStrength (84 bytes)
float ZHM3Actor::GetWeaponStrength() {
    REF rTemplate = GetWeaponTemplate();
    if (rTemplate) {
        ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(rTemplate));
        if (pTemplate)
            return pTemplate->GetWeaponStrength();
    }
    return 0.0f;
}

// 0x0036f2a4: ZHM3Actor::GetCombatStrength (88 bytes)
float ZHM3Actor::GetCombatStrength() {
    float fWeaponStrength = GetWeaponStrength();
    return fWeaponStrength * ZMAX(GetHealth(), 0.0f);
}

// 0x0036f2fc: ZHM3Actor::GetFlankingPos (584 bytes)
bool ZHM3Actor::GetFlankingPos(REF rTarget, eDirection dir, float *pos) {
    V3 p;
    V3 pMe;
    V3 axis;
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    vsetzero(p);
    pTarget->GetRootPoint(p);
    vsetzero(pMe);
    GetRootPoint(pMe);
    vsub(pos, pMe, p);
    float radius = vlen(pos);
    if (radius > 1500.0f) {
        radius = 1500.0f;
        vsetlen(pos, radius);
    }
    float angle = 0.34906581f;
    if (dir == eDirection_RIGHT)
        angle = -0.34906581f;
    axis[1] = angle;
    axis[0] = 0.0f;
    axis[2] = 0.0f;
    vrot(pos, axis);
    PF4::ZInterface *pf = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation location;
    g_pEngineData->m_pPathfinder4Data->MapLocation(p, location);
    V2 vEnd;
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    vEnd[0] = p[0] + pos[0];
    vEnd[1] = p[2] + pos[2];
    float fDist = pf->FindWallIntersection(location, vEnd, radius, vHitLine, vEvadePoint, bHit, 0, false, false);
    if (bHit)
        vsetlen(pos, fDist);
    vadd(pos, p);
    float l = vdist(p, pos);
    if (l < 200.0f) {
        v3copy(pos, pMe);
        return false;
    }
    return true;
}

// 0x0036f544: ZHM3Actor::SetVisionRangeAndFOV (88 bytes)
void ZHM3Actor::SetVisionRangeAndFOV(float range, float fov) {
    ZCheckVisible *pCheckVisible = ZCheckVisible::m_pCheckVisible;
    pCheckVisible->SetFOV(this, fov);
    ZCheckVisible::m_pCheckVisible->SetVisionRange(this, range);
}

// 0x0036f59c: ZHM3Actor::OnReleaseItemFromHands (112 bytes)
void ZHM3Actor::OnReleaseItemFromHands(ZItem *pItem) {
    if (pItem && IsGeomType<ZHM3ItemWeapon>(pItem)) {
        ZLNKOBJ *pGround = static_cast<ZHM3ItemWeapon *>(pItem)->m_pGround;
        if (pGround)
            pGround->StopAllAnims(false);
    }
}

// 0x0036f60c: ZHM3Actor::OnPickupItem (144 bytes)
void ZHM3Actor::OnPickupItem(ZItem *pItem) {
    if (pItem) {
        if (static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType() == eHM3RemoteBomb) {
            ZHM3ItemBomb *pBomb = static_cast<ZHM3ItemBomb *>(pItem);
            pBomb->SetPlaceBombActionGeom(0);
            pBomb->SendCommand(g_pEngineData->RegisterZMsg("RemoveTriggerLine", 0, 0, 0), 0, 0);
        }
    }
}

// 0x0036f69c: ZHM3Actor::PickupItem (56 bytes)
OBM_FN void ZHM3Actor::PickupItem(ZItem *pItem) {
    ZLNKWHANDS::PickupItem(pItem);
    OnPickupItem(pItem);
}

// 0x0036f6d4: ZHM3Actor::DropItemsInHand (352 bytes)
void ZHM3Actor::DropItemsInHand() {
    if (GetHM3GameData()->GetLevelControl())
        GetHM3GameData()->GetLevelControl()->OnActorDropItemsInHand(this);
    ZItem *lpItem = GetRHandItem();
    if (lpItem) {
        if (GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M09 && lpItem == ZGEOM::RefToPtr(GetWeapon()) && ZHM3ItemTool::GetHM3Type(lpItem) == eHM3Gun_SixShooter_01) {
            HolsterWeaponInstant();
        } else {
            ZLNKWHANDS::SlipRHandItem();
            PerformDrop(lpItem, true, false);
            OnReleaseItemFromHands(lpItem);
        }
    }
    lpItem = GetLHandItem();
    if (lpItem) {
        ZLNKWHANDS::SlipLHandItem();
        PerformDrop(lpItem, true, false);
        OnReleaseItemFromHands(lpItem);
    }
}

// 0x0036f834: ZHM3Actor::DieByForce (276 bytes)
void ZHM3Actor::DieByForce(const float *vHitPos, const float *vHitDir, float fForce, REF rKiller) {
    if (GetActorState() == ACTORSTATE_DEAD)
        return;
    CreateAndHideWeapon();
    if (fForce > 1.0f) {
        fForce = 1.0f;
    }
    ZActor::DieByForce(vHitPos, vHitDir, fForce, rKiller);
    ZGEOM *pSeer = ZGEOM::RefToPtr(GetActorList());
    SendCommand(pSeer, g_pEngineData->RegisterZMsg("Msg_SeerDel", 0, 0, 0),
        reinterpret_cast<void *>(GetRef()));
    DropItemsInHand();
    m_rWeapon = 0;
    ActivateRagdollOrAnim();
}

// 0x0036f948: ZHM3Actor::Die (584 bytes)
void ZHM3Actor::Die() {
    if (GetActorState() == ACTORSTATE_DEAD)
        return;
    ZGEOM *pWeapon = ZGEOM::RefToPtr(m_rWeapon);
    CreateAndHideWeapon();
    if (pWeapon && IsGeomType<ZItemWeapon>(pWeapon) && static_cast<ZItemWeapon *>(pWeapon)->GetItemOwner() == this) {
        ZItemWeapon *pItemWeapon = static_cast<ZItemWeapon *>(pWeapon);
        pItemWeapon->SetProjectilesInMagazine(pItemWeapon->GetProjectilesPerMagazine());
        pItemWeapon->SetBulletInChamber(true);
    }
    DropItemsInHand();
    SetActorState(ACTORSTATE_DEAD);
    ZGEOM *pSeer = ZGEOM::RefToPtr(GetActorList());
    SendCommand(pSeer, g_pEngineData->RegisterZMsg("Msg_SeerDel", 0, 0, 0), reinterpret_cast<void *>(GetRef()));
    ZCheckVisible::m_pCheckVisible->RemoveSeer(this);
    if (!flags2.bits.m_bDoNotAddActorToVisionSystem)
        ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
    EnablePickupClothes();
    flags.bits.m_bBodyReported = false;
    EnableDrag(false);
    if (!flags2.bits.m_bDieWithoutRagdollOneshot)
        ActivateRagdollOrAnim();
    else
        flags2.bits.m_bDieWithoutRagdollOneshot = false;
    SendCommand(static_cast<ZMSG>(m_msgActorDie), 0, 0);
    if (GetHM3GameData()->GetLevelControl())
        GetHM3GameData()->GetLevelControl()->CharacterKilled(GetRef());
}

// 0x0036fb90: ZHM3Actor::ActivateRagdollNextFrame (24 bytes)
void ZHM3Actor::ActivateRagdollNextFrame() {
    flags.bits.m_iRagdollAtNextFrame = 1;
}

// 0x0036fba8: ZHM3Actor::ActivateRagdollOrAnim (1088 bytes)
void ZHM3Actor::ActivateRagdollOrAnim() {
    if (flags2.bits.m_bDieWithoutRagdollOrAnim || flags2.bits.m_bDieWithoutRagdollOneshot)
        return;
    if (m_pDeathAnim)
        return;
    if (!flags2.bits.m_bDoNotMoveHipOutOfGeometry)
        MoveHipOutOfGeometry();
    flags2.bits.m_bDoNotMoveHipOutOfGeometry = false;
    bool bAlwaysUseDieAnim = g_pSysInterface->GetOption("AlwaysUseDieAnims", 0);
    const bool bAllowRigidBodyOnActor = flags.bits.m_bUseRigidBodyOnPush;
    if (bAlwaysUseDieAnim || !ActivateRagdoll(true, true, false)) {
        Animation::Header *pAnim = 0;
        if (!IsOnStairs() && !IsInElevator()) {
            V3 head;
            V3 pelvis;
            V3 v0;
            const ZBone *bone = &m_pBoneModify->GetBones(this)[GetBoneNrFromId(HEAD)];
            v3copy(head, bone->_Pos);
            bone = &m_pBoneModify->GetBones(this)[GetBoneNrFromId(PELVIS)];
            v3copy(pelvis, bone->_Pos);
            v3copy(v0, bone->_Mat);
            if (0.0f < vlen2(m_vLastHitDir)) {
                V3 dir;
                v3copy(dir, m_vLastHitDir);
                GetLocalVect(dir);
                pAnim = GetAnimHeaderFromVariation(0.0f < ZDot(v0, dir) ? m_pDieForward : m_pDieBackward);
            } else {
                vsub(head, head, pelvis);
                pAnim = GetAnimHeaderFromVariation(ZDot(v0, head) < 0.0f ? m_pDieForward : m_pDieBackward);
            }
        }
        if (pAnim) {
            float fMaxAbs = ZAbs(m_ContactNormal[0]) > ZAbs(m_ContactNormal[2]) ? ZAbs(m_ContactNormal[0]) : ZAbs(m_ContactNormal[2]);
            if (fMaxAbs < ZAbs(m_ContactNormal[1]) && 0.03f < fMaxAbs)
                pAnim = 0;
        }
        if (!pAnim)
            pAnim = GetAnimHeaderFromVariation(m_pDieOnSpot);
        if (pAnim && !ZIKLNKOBJ::CanPlayAnimSegment(pAnim, 0.0f, static_cast<float>(pAnim->m_Frames - 1), false)) {
            pAnim = 0;
            if (!bAllowRigidBodyOnActor)
                pAnim = GetAnimHeaderFromVariation(m_pDieOnSpot);
        }
        StopAllAnims(false);
        if (pAnim)
            m_pDeathAnim = ActivateAnim(pAnim, ANIMCON_StopMatching);
        else if (bAllowRigidBodyOnActor) {
            SRigidBodyVelocity vel;
            mreset(vel.m_mMat);
            mreset(vel.m_mOldMat);
            vreset(vel.m_vPos);
            vreset(vel.m_vOldPos);
            ActivateRigidBody(&vel);
        }
        return;
    }
    if (!flags.bits.m_bNearDeath)
        HitRagdoll(m_vLastHitPos, m_vLastHitDir, m_fLastHitForce);
}

// 0x0036ffe8: ZHM3Actor::SetBodyBag (848 bytes)
void ZHM3Actor::SetBodyBag() {
    ZBaseGeom *pAccessories[12];
    int32 nAccessories = 0;
    flags.bits.m_bIsBodyBag = true;
    m_lOriginalPrim = m_pBaseGeom->GetPrimHandle();
    m_lOriginalVariantId = GetVariantId();
    SetVariantId(0);
    if (ChkEvents()) {
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF rGeom = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rGeom);
                if (pEvent && pEvent->EventName() && !strcasecmp(pEvent->EventName(), "AttachGeomToBone")) {
                    ZGEOM *pGeom = static_cast<ZAttachGeomToBone *>(pEvent)->GetGeomToAttach();
                    if (IsGeomType<ZHM3AccessoryGeom>(pGeom)) {
                        pAccessories[nAccessories++] = pGeom->BaseGeom();
                        pGeom->Hide(true);
                    }
                }
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                rGeom = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    }
    ZBaseGeom *pBaseGeoms[12];
    int32 n = m_pBoneModify->GetAttachedBaseGeomsNoGroupTraverse(pBaseGeoms, this);
    for (int32 i = 0; i < n; i++) {
        bool bIsAccessory = false;
        for (int32 j = 0; j < nAccessories; j++) {
            if (pAccessories[j] == pBaseGeoms[i])
                bIsAccessory = true;
        }
        if (!bIsAccessory) {
            uint32 iBone = m_pBoneModify->GetAttachedBaseGeomBoneId(pBaseGeoms[i]);
            m_pBoneModify->DetachBaseGeomFromBone(pBaseGeoms[i], iBone);
            pBaseGeoms[i]->Hide(true);
        }
    }
}

// 0x00370338: ZHM3Actor::OnChangeNude (204 bytes)
void ZHM3Actor::OnChangeNude() {
    DisablePickupClothes();
    flags.bits.m_bWearingClothes = false;
    if (flags.bits.m_bIsBodyBag) {
        ZLNKOBJ::CopyGeometryFrom(m_lOriginalPrim);
        m_pBaseGeom->CalcMaxMin();
        SetVariantId(m_lOriginalVariantId);
        flags.bits.m_bIsBodyBag = false;
        ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
        EnableDrag(false);
    }
    if (m_iNumVariants) {
        SetVariantId(GetVariantId() + 1);
        IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, true);
    }
}

// 0x00370404: ZHM3Actor::OnChangeNormalCloth (124 bytes)
void ZHM3Actor::OnChangeNormalCloth() {
    DisablePickupClothes();
    flags.bits.m_bWearingClothes = true;
    if (!flags.bits.m_bIsBodyBag && m_iNumVariants) {
        SetVariantId(GetVariantId() - 1);
        IDraw::Instance().RemoveBaseGeom(m_pBaseGeom, true);
    }
}

// 0x00370480: ZHM3Actor::EnablePickupClothes (408 bytes)
void ZHM3Actor::EnablePickupClothes() {
    if (flags.bits.m_bWearingClothes && !flags.bits.m_bTakeClothesActionActive) {
        ZHM3HmAs *pHitmanAs = geom_cast<ZHM3HmAs>(ZGEOM::RefToPtr(m_rHitmanAs));
        const char *szAction = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "TakeClothes");
        zstring ExtraOptionName(szAction);
        if (pHitmanAs) {
            ExtraOptionName += " ";
            ExtraOptionName += g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels", pHitmanAs->ExtraOptionName);
        }
        ZAction::AddAction(this, ExtraOptionName.c_str(), szAction, AT_CLOTHES, m_msgChangeSuit, GetRef(), 40, 200);
        flags.bits.m_bTakeClothesActionActive = true;
        flags2.bits.m_bClothActionShown = false;
    }
}

// 0x00370618: ZHM3Actor::DisablePickupClothes (316 bytes)
void ZHM3Actor::DisablePickupClothes() {
    if (flags.bits.m_bTakeClothesActionActive) {
        ZHM3HmAs *pHitmanAs = geom_cast<ZHM3HmAs>(ZGEOM::RefToPtr(m_rHitmanAs));
        const char *szAction = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "TakeClothes");
        zstring ExtraOptionName(szAction);
        if (pHitmanAs) {
            ExtraOptionName += " ";
            ExtraOptionName += g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels", pHitmanAs->ExtraOptionName);
        }
        RemoveCUIAction(this, ExtraOptionName.c_str());
        flags.bits.m_bTakeClothesActionActive = false;
    }
}

// 0x00370754: ZHM3Actor::ResolveStaticResourceRefs (940 bytes)
void ZHM3Actor::ResolveStaticResourceRefs() {
    m_sfLastPush = 0.0f;
    ZAnimTemplatesNames templateNames = ZAnimTemplatesNames();
    templateNames.Init();
    templateNames.FindAnimVariationHandle(m_AnimHandles[eHandlePistolHold], "/FirstPerson/UB_1P_Hold_Taurus");
    templateNames.FindAnimVariationHandle(m_AnimHandles[eHandlePistolRecoil], "/FirstPerson/UB_1P_Recoil_Taurus");
    m_MoodBlinkid = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Blink", Animation::ePoseIdNA));
    m_MoodSadId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Sad", Animation::ePoseIdNA));
    m_MoodTerrorId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Terror", Animation::ePoseIdNA));
    m_MoodRageId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Rage", Animation::ePoseIdNA));
    m_MoodSmile0Id = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Smile_O", Animation::ePoseIdNA));
    m_MoodSmileCId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Smile_C", Animation::ePoseIdNA));
    m_MoodHappyId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Happy", Animation::ePoseIdNA));
    m_MoodYuckId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Yuck", Animation::ePoseIdNA));
    m_MoodAngryId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Angry", Animation::ePoseIdNA));
    m_MoodMouthOpenId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("A_Mouth_Open", Animation::ePoseIdNA));
    m_MoodSneerId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Sneer", Animation::ePoseIdNA));
    m_MoodJawOpenId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("D__Jaw_Open", Animation::ePoseIdNA));
    m_MoodLookUpId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Look_Up", Animation::ePoseIdNA));
    m_MoodWideId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Wide", Animation::ePoseIdNA));
    m_MoodSurpriseId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Surprise", Animation::ePoseIdNA));
    m_MoodYellId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Yell", Animation::ePoseIdNA));
    m_MoodFrownId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("B_Frown", Animation::ePoseIdNA));
    m_MoodWobbleId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("D__Wobble", Animation::ePoseIdNA));
    m_MoodCryCId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Cry_C", Animation::ePoseIdNA));
    m_MoodCry0Id = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Cry_0", Animation::ePoseIdNA));
    m_MoodPain0Id = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Pain_0", Animation::ePoseIdNA));
    m_MoodPainCId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("C_Pain_C", Animation::ePoseIdNA));
    m_MoodMouthPullDownId = static_cast<uint8>(Animation::manager->m_PoseNames.GetId("A_Mouth_PullDown", Animation::ePoseIdNA));
}

// 0x00370b00: ZHM3Actor::CalcAnimRemapNames (1284 bytes)
void ZHM3Actor::CalcAnimRemapNames() {
    ZLNKWHANDS::CalcAnimRemapNames();
    if (!bInitializedStaticAnimsZHM3Actor) {
        m_pPickupItemLeft = GetAnimVariationHandle("/PickPut/Left");
        m_pPickupItemRight = GetAnimVariationHandle("/PickPut/Right");
        m_pPunchLeft = GetAnimVariationHandle("/CloseCombat/Punch_Hand_Left");
        m_pPunchGun = GetAnimVariationHandle("/CloseCombat/Punch_Gun_01");
        m_pPunchRifle1 = GetAnimVariationHandle("/CloseCombat/Punch_Rifle_01");
        m_pPunchRifle2 = GetAnimVariationHandle("/CloseCombat/Punch_Rifle_02");
        m_pDieForward = GetAnimVariationHandle("/Die/Forward");
        m_pDieBackward = GetAnimVariationHandle("/Die/Backward");
        m_pDieOnSpot = GetAnimVariationHandle("/Die/Die_OnSpot");
        m_pDieSyringe = GetAnimVariationHandle("/Die/Syringe");
        m_pDieSyringeCostume = GetAnimVariationHandle("/Die/Syringe_Costume");
        m_pDieSyringeSittingDown = GetAnimVariationHandle("/Die/Syringe_Sit");
        m_pDieStrangle = GetAnimVariationHandle("/Die/Garotte_01");
        m_pAnimDieStrangleChair = GetAnimVariationHandle("/Die/Garotte_Sit");
        m_pAnimHumanShieldGrab = GetAnimVariationHandle("/Human_Shield/Grab");
        m_pAnimHumanShieldAmbient = GetAnimVariationHandle("/Human_Shield/Ambient");
        m_pAnimHumanShieldWalkForward = GetAnimVariationHandle("/Human_Shield/Walk_Forward");
        m_pAnimHumanShieldWalkBackward = GetAnimVariationHandle("/Human_Shield/Walk_Backwards");
        m_pAnimHumanShieldWalkRight = GetAnimVariationHandle("/Human_Shield/Walk_Right");
        m_pAnimHumanShieldWalkLeft = GetAnimVariationHandle("/Human_Shield/Walk_Left");
        m_pAnimHumanShieldTurnLeft = GetAnimVariationHandle("/Human_Shield/Turn_Left_90");
        m_pAnimHumanShieldTurnRight = GetAnimVariationHandle("/Human_Shield/Turn_Right_90");
        m_pAnimHumanShieldAim = GetAnimVariationHandle("/Weapon/UB_Aim_Human_Shield");
        m_pAnimHumanShieldAimWalk = GetAnimVariationHandle("/Weapon/UB_Aim_Human_Shield_Walk");
        m_pAnimHumanShieldAimEnter = GetAnimVariationHandle("/Human_Shield/Aim_Start");
        m_pAnimHumanShieldAimExit = GetAnimVariationHandle("/Human_Shield/Aim_Start");
        m_pAnimHumanShieldKnockout = GetAnimVariationHandle("/Human_Shield/KnockOut");
        m_pAnimHumanShieldReloadDown = GetAnimVariationHandle("/Human_Shield/Reload_Down");
        m_pAnimHumanShieldReloadUp = GetAnimVariationHandle("/Human_Shield/Reload_Up");
        m_pAnimHedgeCutterKill = GetAnimVariationHandle("/Die/HedgeCutter");
        m_pAnimBaseballBatKill = GetAnimVariationHandle("/Die/BaseballBat");
        m_pAnimFireExtinguisherKill = GetAnimVariationHandle("/Die/FireExtinguisher");
        m_pAnimHammerKill = GetAnimVariationHandle("/Die/Hammer_Behind");
        m_pAnimPickAxeKill = GetAnimVariationHandle("/Die/Pickaxe");
        m_pAnimPitchforkKill = GetAnimVariationHandle("/Die/Pitchfork");
        m_pAnimShovelKill = GetAnimVariationHandle("/Die/BaseballBat");
        m_pAnimCaneSwordKill = GetAnimVariationHandle("/Die/Sword");
        m_pAnimStungunKill = GetAnimVariationHandle("/Die/StunGun");
        m_pAnimScrewdriverKill = GetAnimVariationHandle("/Die/Screwdriver");
        m_pAnimStunFront = GetAnimVariationHandle("/CloseCombat/Pacify_Front_01");
        m_pAnimDisarmTakeGun = GetAnimVariationHandle("/CloseCombat/Pacify_Front_Take_Gun01");
        m_pBeingDisposed = GetAnimVariationHandle("/Throw_Body/Throw_Dumpster");
        m_pBeingDisposedToTruck = GetAnimVariationHandle("/Throw_Body/Dump_Truck");
        m_pLieDownFromLeft = GetAnimVariationHandle("/Ambient_02/Sleep_SitDown");
        bInitializedStaticAnimsZHM3Actor = true;
    }
    if ((GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M13) || !GetHM3GameData()->GetLevelLinking()->IsGameInProgress()) {
        m_pPutBodyOnTable = GetAnimVariationHandle("/Throw_Body/Throw_75cm");
    } else {
        m_pPutBodyOnTable = ZAnimVariationHandle();
    }
    if (GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M04) {
        m_pStunGunAttack = GetAnimVariationHandle("/CloseCombat/Stab_Stungun");
    } else {
        m_pStunGunAttack = ZAnimVariationHandle();
    }
}

// 0x00371004: ZHM3Actor::StoreUBHoldAnims (504 bytes)
void ZHM3Actor::StoreUBHoldAnims() {
    int32 i = 0;
    AddUBHoldAnim(i, "/UB/UB_Hold_Toolbox");
    AddUBHoldAnim(i, "/UB/UB_Hold_Suitcase");
    AddUBHoldAnim(i, "/UpperBody/CarryBox");
    AddUBHoldAnim(i, "/_Special/HoldCoffeeCup");
    AddUBHoldAnim(i, "/UB/UB_Hold_Tray");
    AddUBHoldAnim(i, "/UB/UB_Hold_Camera");
    AddUBHoldAnim(i, "/UB/UB_Hold_Glass");
    AddUBHoldAnim(i, "/UB/UB_Hold_Bottle");
    AddUBHoldAnim(i, "/UB/UB_Hold_Crate");
    AddUBHoldAnim(i, "/_Special/UB_Carry_Bucket");
    AddUBHoldAnim(i, "/_Special/UB_Carry_Bible");
    AddUBHoldAnim(i, "/_Special/UB_Hold_Camera");
    AddUBHoldAnim(i, "/_Special/UB_Hold_Cane");
    AddUBHoldAnim(i, "/UB/UB_Hold_Mobile");
    AddUBHoldAnim(i, "/_Special/UB_Hold_Miv");
    AddUBHoldAnim(i, "/Eat_Drink/UB_Hold_Champagne");
    MapUBHoldAnimsToIdx();
}

// 0x003711fc: ZHM3Actor::FindUBAnimIdx (144 bytes)
uint32 ZHM3Actor::FindUBAnimIdx(const char *szAnimName) {
    if (!szAnimName || !*szAnimName) {
        return -1;
    }
    Animation::Header *pAnim = GetAnimHeaderFromHandleName(szAnimName);
    if (!pAnim) {
        return -1;
    }
    for (uint32 i = 0; i < 17; i++) {
        if (m_aUBAnims[i] && !strcasecmp(m_aUBAnims[i]->m_Name, pAnim->m_Name)) {
            return i;
        }
    }
    return -1;
}

// 0x0037128c: ZHM3Actor::MapUBHoldAnimsToIdx (304 bytes)
void ZHM3Actor::MapUBHoldAnimsToIdx() {
    for (int i = 0; i < GetHM3GameData()->GetNumItemTemplates(); i++) {
        ZGEOM *pGeom = GetHM3GameData()->GetItemTemplate(i);
        if (!pGeom)
            continue;
        const char *szNormalAnimName = 0;
        if (IsGeomType<ZHM3ItemTemplate>(pGeom)) {
            ZHM3ItemTemplate *pTemplate = static_cast<ZHM3ItemTemplate *>(pGeom);
            szNormalAnimName = pTemplate->GetActorHoldAnim();
            uint32 iAnim = FindUBAnimIdx(szNormalAnimName);
            if (iAnim != 0xffffffff)
                pTemplate->SetActorHoldAnimIdx(iAnim);
        } else if (IsGeomType<ZHM3ItemTemplateContainer>(pGeom)) {
            ZHM3ItemTemplateContainer *pContainer = static_cast<ZHM3ItemTemplateContainer *>(pGeom);
            szNormalAnimName = pContainer->GetActorHoldAnim();
            uint32 iAnim = FindUBAnimIdx(szNormalAnimName);
            if (iAnim != 0xffffffff)
                pContainer->SetActorHoldAnimIdx(iAnim);
        }
    }
}

// 0x003713bc: ZHM3Actor::OnHitObject (8 bytes)
void ZHM3Actor::OnHitObject(COLI *pColi) {}

// 0x003713c4: ZHM3Actor::SetScriptUBAnim (52 bytes)
void ZHM3Actor::SetScriptUBAnim(Animation::Header *pAnimHeader, bool OnOff) {
    flags.bits.m_bScriptUbAnimActive = OnOff;
    if (flags.bits.m_bScriptUbAnimActive) {
        m_pScriptUbAnim = pAnimHeader;
    }
}

// 0x003713f8: ZHM3Actor::CreateAndHideWeapon (116 bytes)
void ZHM3Actor::CreateAndHideWeapon() {
    ZGEOM::RefToPtr(m_rWeapon);
    if (m_rWeaponTemplate && !m_rWeapon) {
        m_rWeapon = CreateWeapon();
        ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rWeapon));
        if (pWeapon)
            pWeapon->SetState(IS_HIDE, 0);
    }
}

// 0x0037146c: ZHM3Actor::SetActorState (464 bytes)
ZActor::ACTORSTATE ZHM3Actor::SetActorState(const ACTORSTATE ActorState) {
    switch (ActorState) {
    case ACTORSTATE_DEAD:
        if (GetActorState() == ACTORSTATE_AWAKE)
            SendCommand(ZMSG_InventoryOwnerDied, 0, static_cast<ZGEOM *>(0));
        FreeBreathEmitter();
        RemoveAllMouthEmitters();
        break;
    case ACTORSTATE_AWAKE:
        flags.bits.m_bLeaveBloodTrail = true;
        DisableDrag(false);
        DisablePickupClothes();
        ActivateRagdoll(false, false, false);
        ZCheckVisible::m_pCheckVisible->AddSeer(this, 0xffff);
        SendCommand(ZMSG_InventoryOwnerAwake, 0, static_cast<ZGEOM *>(0));
        break;
    case ACTORSTATE_UNCONSCIOUS:
        flags.bits.m_bLeaveBloodTrail = false;
        StopAllAnims(false);
        EnableDrag(false);
        EnablePickupClothes();
        CreateAndHideWeapon();
        DropItemsInHand();
        if (GetActorState() == ACTORSTATE_AWAKE)
            SendCommand(ZMSG_InventoryOwnerDied, 0, static_cast<ZGEOM *>(0));
        break;
    case ACTORSTATE_SLEEPING:
        SendCommand(ZMSG_InventoryOwnerUnconscious, 0, static_cast<ZGEOM *>(0));
        break;
    }
    ACTORSTATE previousState = ZActor::SetActorState(ActorState);
    if (ActorState == ACTORSTATE_UNCONSCIOUS)
        ActivateRagdollOrAnim();
    return previousState;
}

// 0x0037163c: ZHM3Actor::CheckBloodSplatter (396 bytes)
bool ZHM3Actor::CheckBloodSplatter(ZBloodSplatters *bloodsplatter, const float *lp, const float *ln, uint8 lBoneId, ZLNKOBJ *lnkobj, uint32 lSourcePrim, bool bSlide) {
    COLI Coli;
    if (!bloodsplatter->MakeBloodSplatterColiCheck(lp, ln, Coli))
        return false;
    float maxVolume = lnkobj->GetBoneVolume(lnkobj->GetBoneNrFromId(lBoneId)) / 78.0f;
    if (lBoneId == HEAD)
        maxVolume *= 10.0f;
    maxVolume = ZMIN(maxVolume, 100.0f);
    maxVolume = ZMAX(maxVolume, 10.0f);
    float len = 1.0f - Coli.t;
    len *= len;
    len = 1.0f - len;
    bool bOverideDecalVisibility = IsGeomType<ZPlayer>(lnkobj);
    bloodsplatter->CreateBloodSplatter(&Coli, lSourcePrim, (maxVolume - 1.0f) * len + 1.0f, true, bSlide, bOverideDecalVisibility);
    return true;
}

// 0x003717c8: ZHM3Actor::CreateBloodSplatter (876 bytes)
void ZHM3Actor::CreateBloodSplatter(float *vPos, float *vDir, uint8 lBoneId) {
    if (!g_pSysInterface->m_bWantBlood)
        return;
    TScenePropertyID sceneProperty = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("BloodSplatter");
    REF m_rBloodSplatters = CComRead(g_pEngineData->GetSceneCom(), "rBloodSplatters");
    char szDebugText[128];
    if (!WantBloodOnHit())
        return;
    if (sceneProperty.Value() == -1)
        return;
    uint32 lMaterialId = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(m_pBaseGeom->GetPrimHandle());
    int32 rSplatter = lMaterialId ? BS_Runtime::ZMaterialDescriptionDB::Instance().GetProperty<int32>(BS_Runtime::PT_ResID_Scene, lMaterialId, sceneProperty.Value()) : 0;
    if (!rSplatter)
        return;
    ZGEOM *pSplatGeom = g_pEngineData->GeomRefToPtr(rSplatter);
    bool bSlide = true;
    if (pSplatGeom && IsGeomType<ZGROUP>(pSplatGeom)) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(pSplatGeom);
        int32 iSelection = static_cast<int32>(static_cast<float>(pGroup->m_NrAttachGeom) * g_pSysInterface->Rand(0, 0) / 32768.0f);
        bSlide = (iSelection & 3) == 0;
        ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst;
        for (; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
            if (--iSelection == -1)
                break;
        }
        if (IsGeomType<ZSTDOBJ>(pBaseGeom))
            pSplatGeom = pBaseGeom->m_pExtraGeom;
    }
    ZBloodSplatters *bloodsplatter = static_cast<ZBloodSplatters *>(ZGEOM::RefToPtr(m_rBloodSplatters));
    if (!pSplatGeom || !pSplatGeom->PrimHandle())
        return;
    if (!bloodsplatter)
        return;
    V3 lp;
    V3 ln;
    v3copy(lp, vPos);
    v3copy(ln, vDir);
    vnorm(ln);
    vscalar(ln, 350.0f);
    if (!CheckBloodSplatter(bloodsplatter, lp, ln, lBoneId, this, pSplatGeom->PrimHandle(), bSlide)) {
        ln[1] -= 100.0f;
        CheckBloodSplatter(bloodsplatter, lp, ln, lBoneId, this, pSplatGeom->PrimHandle(), bSlide);
    }
    zmath::vset(ln, 0.0f, -200.0f, 0.0f);
    CheckBloodSplatter(bloodsplatter, lp, ln, lBoneId, this, pSplatGeom->PrimHandle(), bSlide);
}

// 0x00371b34: ZHM3Actor::GetSpurtEffect (496 bytes)
ZAllocMany *ZHM3Actor::GetSpurtEffect(EBloodSpurtType eSpurtType) {
    REF rBloodSpurt = 0;
    switch (eSpurtType) {
    case eBloodSpurt:
        rBloodSpurt = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "BloodSpurt"));
        break;
    case eKnifeSlash:
        rBloodSpurt = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "KnifeSlash"));
        break;
    case eKnifeSlit:
        rBloodSpurt = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "KnifeSlit"));
        break;
    case eKnifeImpact:
        rBloodSpurt = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "KnifeImpact"));
        break;
    case eBluntImpact:
        rBloodSpurt = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "BluntImpact"));
        break;
    }
    if (!rBloodSpurt)
        return 0;
    ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rBloodSpurt));
    if (!pGroup)
        return 0;
    for (ZBaseGeom *m_pBaseGeom = pGroup->m_pGroupFirst; m_pBaseGeom; m_pBaseGeom = m_pBaseGeom->Next()) {
        ZGEOM *pGeom = m_pBaseGeom->m_pExtraGeom;
        if (pGeom && IsGeomType<ZAllocMany>(pGeom))
            return geom_cast<ZAllocMany>(pGeom);
    }
    return 0;
}

// 0x00371d24: ZHM3Actor::ActivateBloodSpurt (512 bytes)
void ZHM3Actor::ActivateBloodSpurt(uint32 iBoneIndex, const float (&vSpurtDir)[3], const EBloodSpurtType eSpurtType) {
    if (!g_pSysInterface->m_bWantBlood)
        return;
    if (!flags2.bits.m_bWantBloodOnHit)
        return;
    M33 mEmit;
    V3 vEmit;
    mreset(mEmit);
    vreset(vEmit);
    GetBoneMatPos(mEmit, vEmit, iBoneIndex);
    GetRootMatPos(mEmit, vEmit);
    if (vlen2(vSpurtDir) > 0.0001f) {
        V3 temp;
        createmat(mEmit, vSpurtDir, 0);
        v3copy(temp, &mEmit[0]);
        v3copy(&mEmit[0], &mEmit[3]);
        vneg(&mEmit[0]);
        v3copy(&mEmit[3], temp);
    }
    CreateBloodSplatter(vEmit, &mEmit[3], iBoneIndex);
    ZAllocMany *pAllocMany = GetSpurtEffect(eSpurtType);
    if (!pAllocMany)
        return;
    ZGROUP *pGroup = geom_cast<ZGROUP>(pAllocMany->Duplicate(m_pBaseGeom->ParentGroup(), "blabla", false));
    if (!pGroup)
        return;
    for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (pGeom && IsGeomType<ZParticleEmitter>(pGeom))
            pGeom->SetRootTM(mEmit, vEmit);
    }
}

// 0x00371f24: ZHM3Actor::ActivateBloodSpurt (516 bytes)
void ZHM3Actor::ActivateBloodSpurt(const float (&vLocation)[3], const float (&vSpurtDir)[3], const EBloodSpurtType eSpurtType) {
    if (!g_pSysInterface->m_bWantBlood)
        return;
    if (!flags2.bits.m_bWantBloodOnHit)
        return;
    M33 mEmit;
    V3 vEmit;
    mreset(mEmit);
    v3copy(vEmit, vLocation);
    if (vlen2(vSpurtDir) > 0.0001f) {
        V3 temp;
        createmat(mEmit, vSpurtDir, 0);
        v3copy(temp, &mEmit[0]);
        v3copy(&mEmit[0], &mEmit[3]);
        vneg(&mEmit[0]);
        v3copy(&mEmit[3], temp);
    }
    V3 dir;
    v3copy(dir, &mEmit[3]);
    vneg(dir);
    CreateBloodSplatter(vEmit, dir, 3);
    ZAllocMany *pAllocMany = GetSpurtEffect(eSpurtType);
    if (!pAllocMany)
        return;
    ZGROUP *pGroup = geom_cast<ZGROUP>(pAllocMany->Duplicate(m_pBaseGeom->ParentGroup(), "blabla", false));
    if (!pGroup)
        return;
    for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (pGeom && IsGeomType<ZParticleEmitter>(pGeom))
            pGeom->SetRootTM(mEmit, vEmit);
    }
}

// 0x00372128: ZHM3Actor::OnZHM3Damage (720 bytes)
void ZHM3Actor::OnZHM3Damage(ZHM3Damage *pDamage) {
    flags.bits.m_bLastDamageWeaponOwnerIsHitman = true;
    switch (static_cast<EDamageType>(pDamage->m_eDamageType)) {
    case LARGEBLUNT:
        flags.bits.m_bLeaveBloodTrail = true;
        break;
    case POISON:
        break;
    case ANASTETIC:
        ManageDamage(pDamage);
        SendCommand(static_cast<ZMSG>(m_msgInfectedAnastetic), 0, 0);
        SetActorState(ACTORSTATE_UNCONSCIOUS);
        SetSeeing(false);
        ZCheckVisible::m_pCheckVisible->AddSeeableActor(this, SEEABLE_Actor);
        StopAllAnims(false);
        EnableDrag(false);
        EnablePickupClothes();
        SendCommand(this, g_pEngineData->RegisterZMsg("InventoryOwnerUnconsious", 0, 0, 0), 0);
        CreateAndHideWeapon();
        ActivateRagdollOrAnim();
        return;
    case LAXATIVE_THISISNOTUSED:
        ZDebugBreak();
        return;
    }
    COLI *pColi = pDamage->HitInfo.pColi;
    CopyV3(m_vLastHitPos, pColi->cp);
    CopyV3(m_vLastHitDir, pColi->ln);
    m_fLastHitForce = ZMIN(pDamage->m_fBaseDamage, 1.0f);
    if (pDamage->m_eDamageType == EXPLOSIVE && !flags2.bits.m_bDisableRagdollForShots && pDamage->m_fBaseDamage > m_fStartingHitpoints) {
        if (ActivateRagdoll(true, true, false))
            HitRagdoll(pDamage->GetHitLocation(), pDamage->GetHitNormal(), m_fLastHitForce);
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            REF rWeapon = pDamage->HitInfo.rWeapon;
            pLevelControl->WeaponUsed(rWeapon, GetRef());
        }
        StopSpeech(false);
        SendCommand(ZMSG_ActorDead, 0, 0);
    } else {
        ManageDamage(pDamage);
        if (pDamage->m_eDamageType == CUTTHROAT)
            hitmanTrackingFlags.bits.m_bDressPropertyBloodyDress = true;
    }
}

// 0x003723f8: ZHM3Actor::CCWeaponTriggersBloodSpray (216 bytes)
bool ZHM3Actor::CCWeaponTriggersBloodSpray(ZItem *pWeapon) {
    switch (ZHM3ItemTool::GetHM3Type(pWeapon)) {
    case eHM3CC_BaseballBat_01:
    case eHM3CC_FireExtinguisher_01:
    case eHM3CC_Knife_Bowie_01:
    case eHM3CC_Knife_Butterfly_01:
    case eHM3CC_Knife_Kitchen_01:
    case eHM3CC_Knife_Throwing_01:
    case eHM3CC_NailFile_01:
    case eHM3CC_PickAxe_01:
    case eHM3CC_Sword_Cane_01:
    case eHM3CC_Sword_Cane_03:
    case eHM3CC_Sword_Marine_01:
    case eHM3CC_HedgeCutter_01:
    case eHM3CC_PitchFork_01:
    case eHM3CloseCombatSword:
    case eHM3CloseCombatGolfclub:
    case eHM3CloseCombatKnife:
    case eHM3CCScythe01:
    case eHM3CCKnifeStiletto01:
    case eHM3CCKnifeMeatCleaver01:
    case eHM3CCHammer:
    case eHM3CCShovel:
    case eHM3ItemKnife:
    case eHM3CCScrewdriver01:
    case eHM3CCSwordCane02:
    case eHM3CC_BaseballBat_Used_01:
    case eHM3CC_FireExtinguisher_Used_01:
    case eHM3CC_Shovel_Used_01:
    case eHM3CC_Hammer_Used_01:
    case eHM3CC_HedgeCutter_Used_01:
    case eHM3CC_PickAxe_Used_01:
    case eHM3CC_Screwdriver_Used_01:
        return true;
    default:
        return false;
    }
}

// 0x003724d0: ZHM3Actor::ManageDamage (724 bytes)
OBM_FN void ZHM3Actor::ManageDamage(ZHM3Damage *pDamage) {
    SIKBoneCollision BoneColi;
    int iAnimMode;
    float fDamage;
    flags.bits.m_bLastDamageWeaponOwnerIsHitman = true;
    BoneColi = GetBoneCollision(pDamage->GetHitLocation(), pDamage->GetHitNormal());
    if (pDamage->m_eDamageType == CLOSECOMBAT || pDamage->m_eDamageType == PROJECTILE) {
        ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(pDamage->HitInfo.rWeapon));
        if (pWeapon) {
            if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CC_StunGun_01) {
                SendCommand(ZMSG_ActorUnconscious, 0, 0);
                return;
            }
            if (CCWeaponTriggersBloodSpray(pWeapon)) {
                GetHM3GameData()->GetHitman()->ChangeCurrentWeaponToBloody();
                V3 normal;
                v3copy(normal, pDamage->GetHitNormal());
                vneg(normal);
                V3 location;
                v3copy(location, pDamage->GetHitLocation());
                ActivateBloodSpurt(location, normal, eKnifeImpact);
            }
        }
    }
    fDamage = CalcDamage(&BoneColi, pDamage->m_eDamageType, pDamage->m_fBaseDamage);
    ZHM3HitEvent HitEvent;
    HitEvent.iDamage = static_cast<int>(fDamage);
    v3copy(HitEvent.fHitPos, pDamage->GetHitLocation());
    v3copy(HitEvent.fHitDir, pDamage->GetHitNormal());
    HitEvent.rOwner = pDamage->HitInfo.rWeaponOwner;
    HitEvent.rWeapon = pDamage->HitInfo.rWeapon;
    HitEvent.iDamageType = pDamage->m_eDamageType;
    HitEvent.szAnimName = GetAnimNameFromCollision(&BoneColi, false, iAnimMode);
    HitEvent.iBoneNum = CalcBoneNumber(pDamage->GetHitLocation(), BoneColi);
    zmsg_actordamage _xmit_data;
    _xmit_data.vhitlocationx = HitEvent.fHitPos[0];
    _xmit_data.vhitlocationy = HitEvent.fHitPos[1];
    _xmit_data.vhitlocationz = HitEvent.fHitPos[2];
    _xmit_data.vhitdirectionx = HitEvent.fHitDir[0];
    _xmit_data.vhitdirectiony = HitEvent.fHitDir[1];
    _xmit_data.vhitdirectionz = HitEvent.fHitDir[2];
    _xmit_data.idamage = HitEvent.iDamage;
    _xmit_data.rowner = HitEvent.rOwner;
    _xmit_data.shitanim = HitEvent.szAnimName;
    _xmit_data.ihitlink = HitEvent.iBoneNum;
    _xmit_data.idamagetype = HitEvent.iDamageType;
    _xmit_data.ibigforce = HitEvent.iBigForce;
    _xmit_data.rweapon = HitEvent.rWeapon;
    _xmit_data.ianimmode = iAnimMode;
    SendCommand(MSG_ActorDamage, &_xmit_data, 0);
    if (pDamage->m_eDamageType == STRANGULATE || pDamage->m_eDamageType == FALL || pDamage->m_eDamageType == POISON)
        GetHM3GameData()->GetLevelControl()->IncCleanKills(GetRef());
    m_pLastDamageFromWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(pDamage->HitInfo.rWeapon));
}

// 0x003727a4: ZHM3Actor::CheckShootableItem (1056 bytes)
void ZHM3Actor::CheckShootableItem(float *vOrigin, float *vDir, REF rWeapon, REF rWeaponOwner) {
    if (flags2.bits.m_bIsHoldingShootableItemL) {
        ZItem *pItem = GetLHandItem();
        if (pItem) {
            V3 vOffset;
            V3 vSize;
            float temp;
            M33 mHand;
            V3 pHand;
            V3 vCenterPos;
            float t;
            ZHM3ItemTool::GetBBOffsetSize(pItem, vOffset, vSize);
            vSize[0] += 3.0f;
            vSize[1] += 3.0f;
            vSize[2] += 3.0f;
            temp = vOffset[1];
            vOffset[1] = -vOffset[2];
            vOffset[2] = temp;
            GetBoneMatPos(mHand, pHand, LEFT_HAND_ATTACHER, 0);
            vmmul(vCenterPos, vOffset, mHand);
            vadd(vCenterPos, pHand);
            GetRootMatPos(mHand, vCenterPos);
            vsub(vOrigin, vOrigin, vCenterPos);
            vmtmul(vOrigin, vOrigin, mHand);
            vmtmul(vDir, vDir, mHand);
            vscalar(vDir, 1000.0f);
            if (LineVS_AABB(-vSize[0], -vSize[1], -vSize[2], vSize[0], vSize[1], vSize[2],
                    vOrigin[0], vOrigin[1], vOrigin[2], vDir[0], vDir[1], vDir[2], &t)) {
                THitInfo HitInfo;
                HitInfo.rShot = pItem->GetRef();
                HitInfo.pColi = 0;
                HitInfo.rWeaponOwner = rWeaponOwner;
                HitInfo.rWeapon = rWeapon;
                HitInfo.fRange = 0.0f;
                pItem->SendCommand(m_msgProjectileHit, &HitInfo, 0);
            }
        }
    }
    if (flags2.bits.m_bIsHoldingShootableItemR) {
        ZItem *pItem = GetRHandItem();
        if (pItem) {
            V3 vOffset;
            V3 vSize;
            M33 mHand;
            V3 pHand;
            V3 vCenterPos;
            float t;
            ZHM3ItemTool::GetBBOffsetSize(pItem, vOffset, vSize);
            vSize[0] += 3.0f;
            vSize[1] += 3.0f;
            vSize[2] += 3.0f;
            GetBoneMatPos(mHand, pHand, RIGHT_HAND_ATTACHER, 0);
            vmmul(vCenterPos, vOffset, mHand);
            vadd(vCenterPos, pHand);
            GetRootMatPos(mHand, vCenterPos);
            vsub(vOrigin, vOrigin, vCenterPos);
            vmtmul(vOrigin, vOrigin, mHand);
            vmtmul(vDir, vDir, mHand);
            vscalar(vDir, 1000.0f);
            if (LineVS_AABB(-vSize[0], -vSize[1], -vSize[2], vSize[0], vSize[1], vSize[2],
                    vOrigin[0], vOrigin[1], vOrigin[2], vDir[0], vDir[1], vDir[2], &t)) {
                THitInfo HitInfo;
                HitInfo.rShot = pItem->GetRef();
                HitInfo.pColi = 0;
                HitInfo.rWeaponOwner = rWeaponOwner;
                HitInfo.rWeapon = rWeapon;
                HitInfo.fRange = 0.0f;
                pItem->SendCommand(m_msgProjectileHit, &HitInfo, 0);
            }
        }
    }
}

// 0x00372bc4: ZHM3Actor::OnProjectileDamage (1724 bytes)
void ZHM3Actor::OnProjectileDamage(SHitInfo *pHitInfo) {
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(pHitInfo->rWeaponOwner);
    if (!pWeaponOwner)
        return;
    if (flags2.bits.m_bDisableRagdollForShots)
        return;
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(ZGEOM::RefToPtr(pHitInfo->rWeapon));
    ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(ZGEOM::RefToPtr(pHitInfo->rWeaponTemplate));
    if (!pTemplate)
        return;
    ZItemTemplateAmmo *pAmmo = pTemplate->GetAmmoTemplate(0);
    v3copy(m_vLastHitPos, pHitInfo->pColi->cp);
    if (IsGeomType<ZHitman3>(pWeaponOwner)) {
        V3 vCam;
        V3 vHit;
        zmath::vset(vCam, 0.0f, 0.0f, 1.0f);
        GetHM3GameData()->GetHitman()->m_pCameraControl->GetCurrentCamera()->CameraGeom()->GetRootVect(vCam);
        vnorm(vCam);
        v3copy(vHit, pHitInfo->pColi->ln);
        vnorm(vHit);
        if (ZDot(vHit, vCam) < 0.0f)
            vneg(pHitInfo->pColi->ln);
        flags.bits.m_bLastDamageWeaponOwnerIsHitman = true;
    } else {
        flags.bits.m_bLastDamageWeaponOwnerIsHitman = false;
    }
    v3copy(m_vLastHitDir, pHitInfo->pColi->ln);
    m_fLastHitForce = pTemplate->CalcImpact(0, pHitInfo->fRange);
    if (GetActorState() == ACTORSTATE_DEAD) {
        if (!IsInElevator()) {
            if (ActivateRagdoll(true, true, false))
                HitRagdoll(pHitInfo->pColi->cp, pHitInfo->pColi->ln, m_fLastHitForce);
        }
    } else {
        SIKBoneCollision BoneColi;
        int iAnimMode;
        BoneColi = GetBoneCollision(pHitInfo->pColi->cp, pHitInfo->pColi->ln);
        float fDamage = CalcDamage(&BoneColi, 1, pTemplate->CalcDamage(pWeapon, pHitInfo->fRange));
        ZHM3HitEvent HitEvent;
        HitEvent.rOwner = pHitInfo->rWeaponOwner;
        HitEvent.rWeapon = pHitInfo->rWeapon;
        v3copy(HitEvent.fHitPos, pHitInfo->pColi->cp);
        v3copy(HitEvent.fHitDir, pHitInfo->pColi->ln);
        if (!pAmmo) {
            HitEvent.iDamageType = PROJECTILE;
            if (0.1f < fDamage)
                SetLeaveBloodTrail(true);
        } else {
            if (pAmmo->GetDamageType() == TRANQUILIZING) {
                HitEvent.iDamageType = ANASTETIC;
            } else {
                HitEvent.iDamageType = PROJECTILE;
                if (0.1f < fDamage)
                    SetLeaveBloodTrail(true);
            }
        }
        HitEvent.iDamage = static_cast<int32>(fDamage);
        HitEvent.szAnimName = GetAnimNameFromCollision(&BoneColi, false, iAnimMode);
        HitEvent.iBoneNum = CalcBoneNumber(pHitInfo->pColi->cp, BoneColi);
        HitEvent.rWeapon = pHitInfo->rWeapon;
        if (hitmanTrackingFlags.bits.m_bBulletWentThroughMe) {
            if (HitEvent.iBoneNum == 1 || HitEvent.iBoneNum == 2) {
                fDamage *= 2.0f;
                hitmanTrackingFlags.bits.m_bBulletWentThroughMe = false;
                HitEvent.iDamage = static_cast<int32>(fDamage);
            }
        }
        if (HitEvent.iDamage >= 11 && HitEvent.iBoneNum == 1) {
            V3 vSpurtDir;
            zmath::vset(vSpurtDir, -HitEvent.fHitDir[0], -HitEvent.fHitDir[1], -HitEvent.fHitDir[2]);
            ActivateBloodSpurt(7, vSpurtDir, eBloodSpurt);
        }
        zmsg_actordamage _xmit_data;
        _xmit_data.vhitlocationx = HitEvent.fHitPos[0];
        _xmit_data.vhitlocationy = HitEvent.fHitPos[1];
        _xmit_data.vhitlocationz = HitEvent.fHitPos[2];
        _xmit_data.vhitdirectionx = HitEvent.fHitDir[0];
        _xmit_data.vhitdirectiony = HitEvent.fHitDir[1];
        _xmit_data.vhitdirectionz = HitEvent.fHitDir[2];
        _xmit_data.idamage = HitEvent.iDamage;
        _xmit_data.rowner = HitEvent.rOwner;
        _xmit_data.shitanim = HitEvent.szAnimName;
        _xmit_data.ihitlink = HitEvent.iBoneNum;
        _xmit_data.idamagetype = HitEvent.iDamageType;
        _xmit_data.ibigforce = HitEvent.iBigForce;
        _xmit_data.rweapon = HitEvent.rWeapon;
        _xmit_data.ianimmode = iAnimMode;
        SendCommand(MSG_ActorDamage, &_xmit_data, 0);
        if (m_eActorSpecies == eRat)
            m_ActorState = ACTORSTATE_DEAD;
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        if (pLevelLinking && pLevelLinking->GetCurrentLevelNum() == LEVEL_M09
            && pWeaponOwner == GetHM3GameData()->GetHitman()) {
            ZHitman3 *pHitman = static_cast<ZHitman3 *>(pWeaponOwner);
            pHitman->m_ActionState.m_fInjectingTime = 5.0f;
            pHitman->UpdateObjectVisibleFlags();
            pHitman->SendObjectVisibleUpdate();
        }
        if (GetActorState() != ACTORSTATE_DEAD && IsGeomType<ZHitman3>(pWeaponOwner) && m_eActorSpecies == eHuman
            && GetHM3GameData()->GetLevelControl()) {
            ZHitman3 *pHM = GetHM3GameData()->GetHitman();
            ++ZHM3LevelControl::m_stats.lShotsHit;
            if (CalcBoneNumber(pHitInfo->pColi->cp, BoneColi) == 1
                && g_pSysInterface->FrameTime > pHM->m_fLastHeadShotTime) {
                pHM->m_fLastHeadShotTime = g_pSysInterface->FrameTime;
                if (m_eCharacterType != eCharacterType_Animal)
                    ++ZHM3LevelControl::m_stats.lHeadShots;
                GetHM3GameData()->GetHitman()->DeathSequenceActorHeadShot();
            }
        }
        m_pLastDamageFromWeapon = pWeapon;
    }
}

// 0x00373280: ZHM3Actor::TriggerWeaponPush (296 bytes)
bool ZHM3Actor::TriggerWeaponPush(ZHM3ItemTemplateWeapon *pTemplate) {
    if (m_eActorSpecies != eHuman)
        return false;
    if (!pTemplate)
        return false;
    switch (pTemplate->GetHM3ItemType()) {
    case eHM3CustomSG:
    case eHM3Rifle_Remington_01:
    case eHM3CC_BaseballBat_01:
    case eHM3CC_FireExtinguisher_01:
    case eHM3CloseCombatGolfclub:
    case eHM3CCShovel:
    case eHM3CC_BaseballBat_Used_01:
    case eHM3CC_FireExtinguisher_Used_01:
    case eHM3CC_Shovel_Used_01:
        if (m_sfLastPush + 1.0f < g_pSysInterface->FrameTime) {
            m_sfLastPush = g_pSysInterface->FrameTime;
            V3 dummy;
            OnPushed(dummy, true, false);
        }
        return true;
    }
    return false;
}

// 0x003733a8: ZHM3Actor::CalcDamage (132 bytes)
float ZHM3Actor::CalcDamage(ZIKLNKOBJ::SIKBoneCollision *BoneColi, int32 iDamageType, float fBaseDamage) {
    switch (iDamageType) {
    case PUSHED:
        return 2.0f;
    case STRANGULATE:
        return -1.0f;
    case CUTTHROAT:
        return -2.0f;
    case PROJECTILE:
    case UNARMED:
    case EDGED:
    case EXPLOSIVE:
        return fBaseDamage * GetDamageMultForBone(BoneColi->cBodyPart);
    default:
        return fBaseDamage;
    }
}

// 0x0037342c: ZHM3Actor::CalcBoneNumber (124 bytes)
int32 ZHM3Actor::CalcBoneNumber(float *p0, ZIKLNKOBJ::SIKBoneCollision BoneColi) {
    switch (BoneColi.cBodyPart) {
    case HITBODYPART_LeftHand:
        return 17;
    case HITBODYPART_Torso1:
        return 2;
    case HITBODYPART_Head:
        return 1;
    case HITBODYPART_Torso0:
    case HITBODYPART_Face:
        return 0;
    case HITBODYPART_LeftShoulder:
        return 3;
    case HITBODYPART_LeftLeg:
        return 5;
    case HITBODYPART_RightHand:
        return 21;
    case HITBODYPART_RightShoulder:
        return 4;
    case HITBODYPART_RightLeg:
        return 6;
    }
    return 0;
}

// 0x003734a8: ZHM3Actor::GetAnimNameFromCollision (340 bytes)
const char *ZHM3Actor::GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int &iAnimMode) {
    iAnimMode = ANIMCON_StopMatching;
    const char *animName = 0;
    switch (pCol->cBodyPart) {
    case HITBODYPART_Torso0:
        if (!bBigForce) {
            animName = pCol->bFront ? "/Hit/LeftShoulderFrontBig" : "/Hit/LeftShoulderBackBig";
            iAnimMode |= ANIMCON_Mirror;
            break;
        }
    case HITBODYPART_LeftHand:
    case HITBODYPART_LeftShoulder:
        animName = pCol->bFront ? "/Hit/LeftShoulderFrontBig" : "/Hit/LeftShoulderBackBig";
        break;
    case HITBODYPART_Torso1:
        animName = pCol->bFront ? "/Hit/TorsoFront" : "/Hit/TorsoBack";
        break;
    case HITBODYPART_Head:
    case HITBODYPART_Face:
        animName = "/Hit/HeadFrontBig";
        break;
    case HITBODYPART_LeftLeg:
        animName = pCol->bFront ? "/Hit/LeftLegFrontBig" : "/Hit/LeftLegBackBig";
        break;
    case HITBODYPART_RightHand:
    case HITBODYPART_RightShoulder:
        animName = pCol->bFront ? "/Hit/LeftShoulderFrontBig" : "/Hit/LeftShoulderBackBig";
        iAnimMode |= ANIMCON_Mirror;
        break;
    case HITBODYPART_RightLeg:
        animName = pCol->bFront ? "/Hit/LefttLegFrontBig" : "/Hit/LeftLegBackBig";
        iAnimMode |= ANIMCON_Mirror;
        break;
    }
    if (!GetAnim(animName))
        animName = pCol->bFront ? "/Hit/TorsoFront" : "/Hit/TorsoBack";
    return animName;
}

// 0x003735fc: ZHM3Actor::EnableDrag (280 bytes)
void ZHM3Actor::EnableDrag(bool bActionOnly) {
    if (m_eActorSpecies == eHuman) {
        if (!flags2.bits.m_bForceDisableDragAction && !flags.bits.m_bIsBodyBag && !flags.bits.m_bDrageActionActive) {
            flags.bits.m_bDrageActionActive = true;
            const char *szActionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Drag");
            const char *szOptionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Drag");
            AddCUIAction(this, szActionName, szOptionName, AT_DRAG, 0, 0, 0, 150);
            flags2.bits.m_bDragActionShown = false;
        }
    }
}

// 0x00373714: ZHM3Actor::DisableDrag (228 bytes)
void ZHM3Actor::DisableDrag(bool bActionOnly) {
    if (flags.bits.m_bDrageActionActive) {
        RemoveCUIAction(this, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Drag"));
        flags.bits.m_bDrageActionActive = false;
    }
    if (!bActionOnly) {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman && pHitman->m_rDragTarget == GetRef()) {
            pHitman->DragBody(0);
            DisableDrag(true);
        }
    }
}

// 0x003737f8: ZHM3Actor::StartDrag (144 bytes)
void ZHM3Actor::StartDrag(REF rDragger) {
    m_iDragParticle = 0;
    ZGEOM *pDragger = ZGEOM::RefToPtr(rDragger);
    m_pDragPerson = static_cast<ZIKLNKOBJ *>(pDragger);
    if (IsGeomType<ZLNKOBJ>(pDragger))
        m_iDragBone = m_pDragPerson->GetBoneNrFromId(LEFT_HAND);
    else
        m_iDragBone = -1;
    DisableDrag(true);
}

// 0x00373888: ZHM3Actor::EndDrag (188 bytes)
void ZHM3Actor::EndDrag() {
    m_pBoneModify->UnfixParticle(1);
    m_pBoneModify->UnfixParticle(10);
    m_pBoneModify->UnfixParticle(11);
    m_pBoneModify->UnfixParticle(14);
    m_pBoneModify->UnfixParticle(15);
    m_iDragParticle = 0;
    ActivateRagdoll(true, true, false);
    m_pDragPerson = 0;
    RemoveCUIAction(this, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "DropBody"));
    EnableDrag(true);
}

// 0x00373944: ZHM3Actor::PutBodyOnTable (296 bytes)
void ZHM3Actor::PutBodyOnTable(float *m, float *p, bool bMakeInvisible) {
    m_eBodyPosition = eLyingDown;
    if (bMakeInvisible)
        ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(this);
    DisableDrag(false);
    SetShootIntoGround(false);
    ActivateRagdoll(false, false, false);
    SetActorRootTM(m, p);
    ZVector3f trackerPos(p[0], p[1], p[2]);
    GetBoid()->m_Tracker = trackerPos;
    Animation::Header *pAnim = GetAnimHeaderFromVariation(m_pPutBodyOnTable);
    if (pAnim != 0) {
        StopAllAnims(false);
        ActivateAnim(pAnim, ANIMCON_StopMatching | ANIMCON_Controlled);
    }
}

// 0x00373a6c: ZHM3Actor::StartDrop (456 bytes)
void ZHM3Actor::StartDrop(ZHitman3 *pHitman, ZHM3ActionControl::EDropBodyMode iType, float *m, float *v) {
    int32 nSndIdx;
    Animation::Header *animHeader;
    SetShootIntoGround(false);
    ActivateRagdoll(false, false, false);
    SetActorRootTM(m, v);
    ZVector3f trackerPos(v[0], v[1], v[2]);
    GetBoid()->m_Tracker = trackerPos;
    switch (iType) {
    case ZHM3ActionControl::eDisposeBodyToDumpster:
    case ZHM3ActionControl::eDisposeBodyToCrate:
        StopAllAnims(false);
        PlayAnimSegment(GetAnimHeaderFromVariation(m_pBeingDisposed), 3, 0.0f, -1.0f, 1.0f);
        break;
    case ZHM3ActionControl::eThrowRail:
        StopAllAnims(false);
        animHeader = GetAnimHeaderFromVariation(m_pBeingDisposed);
        nSndIdx = animHeader->m_SoundIndex;
        animHeader->m_SoundIndex = 0;
        PlayAnimSegment(animHeader, 3, 0.0f, animHeader->m_Frames - 6, 1.0f);
        animHeader->m_SoundIndex = nSndIdx;
        break;
    case ZHM3ActionControl::eDisposeBodyGarbageTruck:
        StopAllAnims(false);
        PlayAnimSegment(GetAnimHeaderFromVariation(m_pBeingDisposedToTruck), 3, 0.0f, -1.0f, 1.0f);
        break;
    }
}

// 0x00373c34: ZHM3Actor::IsBodyKnownAndUnchanged (260 bytes)
bool ZHM3Actor::IsBodyKnownAndUnchanged(REF rActor) {
    ZLNKOBJ *pActor;
    uint32 i;
    V3 p0;
    bool bBodyIsNude;
    pActor = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(rActor));
    if (!pActor)
        return false;
    if (!IsGeomType<ZLNKOBJ>(pActor))
        return false;
    i = 0;
    vset(p0, 0.0f, 0.0f, 0.0f);
    pActor->GetRootPoint(p0);
    bBodyIsNude = !static_cast<ZHM3Actor *>(pActor)->IsWearingClothes();
    for (; i < m_iMaxBody; i++) {
        if (m_BodyArray[i].pBody != pActor)
            continue;
        if (m_BodyArray[i].bNude || !bBodyIsNude)
            return true;
        return false;
    }
    return false;
}

// 0x00373d38: ZHM3Actor::RegisterDeadBody (492 bytes)
void ZHM3Actor::RegisterDeadBody(REF rActor) {
    ZLNKOBJ *pActor = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(rActor));
    if (!pActor || !IsGeomType<ZLNKOBJ>(pActor))
        return;
    uint32 i = 0;
    bool bWasKnown = false;
    V3 p0;
    vreset(p0);
    pActor->GetRootPoint(p0);
    bool bBodyIsNude = !static_cast<ZHM3Actor *>(pActor)->IsWearingClothes();
    for (; i < m_iMaxBody; i++) {
        if (m_BodyArray[i].pBody == pActor) {
            bWasKnown = true;
            if (!m_BodyArray[i].bNude && bBodyIsNude)
                m_BodyArray[i].bNude = true;
            m_BodyArray[i].SetPos(p0);
            break;
        }
    }
    if (bWasKnown)
        return;
    m_BodyArray[m_iStoreBody].pBody = pActor;
    m_BodyArray[m_iStoreBody].bNude = bBodyIsNude;
    m_BodyArray[m_iStoreBody].SetPos(p0);
    m_iStoreBody++;
    if (m_iStoreBody >= 10)
        m_iStoreBody = 0;
    if (m_iMaxBody < 10)
        m_iMaxBody++;
}

// 0x00373f24: ZHM3Actor::GetDeadBodyFlags (400 bytes)
uint32 ZHM3Actor::GetDeadBodyFlags(ZLNKOBJ *pActor) {
    uint32 i = 0;
    uint32 iFlags = 0;
    bool bWasKnown = false;
    V3 p0;
    vreset(p0);
    pActor->GetRootPoint(p0);
    bool bBodyIsNude = !static_cast<ZHM3Actor *>(pActor)->IsWearingClothes();
    if (m_iMaxBody == 0)
        iFlags = VISIBLE_NewBody;
    for (; i < m_iMaxBody; i++) {
        if (m_BodyArray[i].pBody == pActor) {
            bWasKnown = true;
            if (!m_BodyArray[i].bNude && bBodyIsNude)
                iFlags |= VISIBLE_BodyStripped;
            V3 oldpos;
            m_BodyArray[i].GetPos(oldpos);
            if (200.0f < vdist(oldpos, p0))
                iFlags |= VISIBLE_BodyMoved;
            break;
        }
    }
    if (static_cast<ZActor *>(pActor)->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS)
        iFlags |= VISIBLE_BodyUnconscious;
    if (!bWasKnown)
        iFlags |= VISIBLE_NewBody;
    if (bBodyIsNude)
        iFlags |= VISIBLE_BodyNude;
    V3 p1;
    GetHM3GameData()->GetHitman()->GetWorldPosition(p1);
    float dist = vdist(p0, p1);
    if (dist < 500.0f)
        iFlags |= VISIBLE_HitmanNearBody;
    return iFlags;
}

// 0x003740b4: ZHM3Actor::IsBeingPushed (52 bytes)
bool ZHM3Actor::IsBeingPushed() const {
    return CurrentLnkActionId() == ACTORACTION_Pushed;
}

// 0x003740e8: ZHM3Actor::OnPushed (416 bytes)
void ZHM3Actor::OnPushed(float *p0, bool bIgnoreAiming, bool bPushedFromHSMode) {
    REF rAimTarget;
    if (!bIgnoreAiming && GetAimTarget(&rAimTarget) && rAimTarget == GetHM3GameData()->m_rHitman)
        return;
    LookAt(0);
    if (CurrentLnkActionId()) {
        RemoveCurrentLnkAction();
        StopAllAnims(false);
    }
    if (!flags.bits.m_bUseRigidBodyOnPush) {
        ZHM3ActorActionPushed *pAction = new ZHM3ActorActionPushed(this, m_pSpecialPushAnim);
        if (pAction) {
            pAction->SetPushedFromHSMode(bPushedFromHSMode);
            RunLnkAction(pAction);
            m_pSpecialPushAnim = 0;
            SetShootIntoGround(false);
        }
    } else {
        SendCommand(MSG_ActorPushedFalling, 0, static_cast<ZGEOM *>(0));
        RemovePath(PATH_CANCELED, eREQUEST, false);
        SetActorState(ACTORSTATE_DEAD);
        ActivateRigidBody(0);
        flags2.bits.m_bRigidBodyInUse = false;
    }
}

// 0x00374288: ZHM3Actor::HasCostumeDieSyringeAnim (60 bytes)
bool ZHM3Actor::HasCostumeDieSyringeAnim() const {
    if (m_pDieSyringeCostume.iIndex < 0)
        return false;
    return GetAnimHeaderFromVariation(m_pDieSyringeCostume) != 0;
}

// 0x003742c4: ZHM3Actor::GetAnimDieSyringe (144 bytes)
Animation::Header *ZHM3Actor::GetAnimDieSyringe() const {
    if (m_eBodyPosition == eNormal) {
        ZAnimVariationHandle hCostumeAnim = m_pDieSyringeCostume;
        if (hCostumeAnim.IsValid()) {
            if (Animation::Header *h = GetAnimHeaderFromVariation(hCostumeAnim))
                return h;
        }
        return GetAnimHeaderFromVariation(m_pDieSyringe);
    }
    if (static_cast<int32>(m_eBodyPosition) > eNormal)
        return GetAnimHeaderFromVariation(m_pDieSyringeSittingDown);
    ZDebugBreak();
    return 0;
}

// 0x00374354: ZHM3Actor::ReloadWeapon (308 bytes)
bool ZHM3Actor::ReloadWeapon(bool forceReload) {
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (pWeapon && pWeapon->GetWeaponTemplate()->CanHaveMagazines()) {
        int ammoLeft = pWeapon->GetProjectilesInMagazine();
        bool bReload = false;
        if (!forceReload) {
            int capacity = pWeapon->GetProjectilesPerMagazine();
            if (capacity < ammoLeft * 3) {
                return false;
            }
            bReload = true;
        }
        if (!m_pActionDispatcher->GetCurrentAction()) {
            if (bReload || forceReload) {
                Reload(pWeapon);
                return true;
            }
            if (!pWeapon->GetBulletInChamber()) {
                Chamber(pWeapon);
                return true;
            }
        }
    }
    return false;
}

// 0x00374488: ZHM3Actor::ThrowKnifeAtRef (264 bytes)
void ZHM3Actor::ThrowKnifeAtRef(REF rKnife, REF rTarget) {
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    V3 vTarget;
    if (IsGeomType<ZCTRLIKLNKOBJ>(pTarget)) {
        ZIKLNKOBJ *pBody = static_cast<ZIKLNKOBJ *>(pTarget);
        pBody->GetIKBonePos(pBody->HeadBoneIndex(), vTarget);
        pTarget->GetRootPoint(vTarget);
    } else {
        vset(vTarget, 0.0f, 0.0f, 0.0f);
        pTarget->GetRootPoint(vTarget);
    }
    ZGEOM *pKnife = ZGEOM::RefToPtr(rKnife);
    ZKnifeThrower *pThrower = static_cast<ZKnifeThrower *>(pKnife->AddEvent("ZGEOM_KnifeThrower"));
    if (pThrower) {
        pThrower->SetTarget(vTarget);
        pThrower->SetOwner(GetRef());
    }
}

// 0x00374590: ZHM3Actor::FindSitDownGeom (1372 bytes)
bool ZHM3Actor::FindSitDownGeom(float *vPos, float *vDir, bool &bIsBarChair, int iSitDirection, REF rGeom) {
    char *pData;
    static bool bDebugFurniture = g_pSysInterface->GetOption("DebugFurniture", &pData);
    m_pChair = 0;
    bIsBarChair = false;
    if (!rGeom) {
        M33 m0;
        V3 p0;
        V3 s0;
        mreset(m0);
        GetRootMat(m0);
        v3copy(p0, m_pBaseGeom->Cen());
        GetRootPoint(p0);
        float fSmallestDist = 300.0f;
        ZGEOM *pObject = 0;
        ZFurniture *pFurniture = 0;
        bool bIsSofa = false;
        zmath::vset(s0, 300.0f, 300.0f, 300.0f);
        V3 vFooScale = { 1.0f, 1.0f, 1.0f };
        ZROOM *pRoomList[16];
        int32 lNrRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(pRoomList, pRoomList + 16, m0, p0, vFooScale, false);
        for (int32 iRoom = 0; iRoom < lNrRooms; iRoom++) {
            ZROOM *pRoom = pRoomList[iRoom];
            const REFTAB *pFurnitureList = &pRoom->m_FurnitureList;
            if (pFurnitureList) {
                RefRun RRun;
                pFurnitureList->RunInitNxtRef(&RRun);
                for (REF rFurniture = pFurnitureList->RunNxtRef(&RRun); RRun._RunPtr; rFurniture = pFurnitureList->RunNxtRef(&RRun)) {
                    ZGEOM *pFurnitureGeom = ZGEOM::RefToPtr(rFurniture);
                    ZFurniture *pFound = static_cast<ZFurniture *>(pFurnitureGeom->FindEvent("Furniture"));
                    if (!pFound->IsOccupied()) {
                        uint32 iType = pFound->GetType();
                        if (iType < 5) {
                            V3 vGeom;
                            vreset(vGeom);
                            pFurnitureGeom->GetRootPoint(vGeom);
                            float fDist = vdist(vGeom, p0);
                            if (fSmallestDist < fDist)
                                continue;
                            fSmallestDist = fDist;
                            pObject = pFurnitureGeom;
                            pFurniture = pFound;
                            bIsSofa = iType == SOFA_2PERS || iType == SOFA_3PERS;
                            bIsBarChair = iType == BARCHAIR;
                        }
                    }
                }
            }
        }
        if (!pObject)
            return false;
        mreset(m0);
        pObject->GetRootMat(m0);
        v3copy(p0, pObject->m_pBaseGeom->Cen());
        pObject->GetRootPoint(p0);
        V3 p1;
        V3 v1;
        M33 m1;
        v3copy(s0, pObject->m_pBaseGeom->Size());
        vreset(p1);
        v3copy(v1, m0);
        m_eBodyPosition = static_cast<EActorBodyPosition>(pFurniture->AddUser(this, p1[0]));
        pObject->GetRootPoint(p1);
        createmat(m1, v1, 0);
        v3copy(m_vUseFurniture, p1);
        SetUseFurnitureMat(m1);
        m_pChair = pObject;
        if (bIsSofa) {
            if (iSitDirection)
                iSitDirection = SITDIRECTION_FRONT;
        }
    } else {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
        M33 m;
        pGeom->GetRootTM(m, m_vUseFurniture);
        SetUseFurnitureMat(m);
        m_eBodyPosition = eUnknown;
    }
    if (bIsBarChair)
        iSitDirection = SITDIRECTION_LEFT;
    switch (iSitDirection) {
    case SITDIRECTION_FRONT:
        zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
        zmath::vset(vPos, 0.0f, 0.0f, -75.0f);
        break;
    case SITDIRECTION_LEFT:
        zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
        zmath::vset(vPos, -75.0f, 0.0f, 0.0f);
        break;
    case SITDIRECTION_RIGHT:
        zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
        zmath::vset(vPos, 75.0f, 0.0f, 0.0f);
        break;
    case SITDIRECTION_UNKNOWN:
        zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
        zmath::vset(vPos, 0.0f, 0.0f, 0.0f);
        break;
    default:
        ZDebugBreak();
        break;
    }
    M33 mSitDown;
    GetUseFurnitureMat(mSitDown);
    vmmul(vDir, mSitDown);
    vmmul(vPos, mSitDown);
    vadd(vPos, m_vUseFurniture);
    V3 s0;
    zmath::vset(s0, 5.0f, 5.0f, 5.0f);
    return true;
}

// 0x00374aec: ZHM3Actor::SitDown (276 bytes)
int32 ZHM3Actor::SitDown(Animation::Header *pAnim, bool bMirror) {
    char *pData;
    static bool bDebugFurniture = g_pSysInterface->GetOption("DebugFurniture", &pData);
    V3 s0 = { 10.0f, 10.0f, 10.0f };
    M33 mSitDown;
    quattomat(mSitDown, m_qUseFurniture);
    SetShootIntoGround(false);
    Animation::ActiveAnimation *pBoneAnim = ActivateAnim(pAnim, (bMirror << 15) | ANIMCON_StopMatching | ANIMCON_Controlled);
    if (pBoneAnim != 0) {
        SetActiveAnimDestination(mSitDown, m_vUseFurniture, static_cast<float>(pAnim->m_Frames - 1));
        return pBoneAnim->sequenceId;
    }
    return 0;
}

// 0x00374c00: ZHM3Actor::SitDownInstant (168 bytes)
int32 ZHM3Actor::SitDownInstant(Animation::Header *pAnim, bool bMirror) {
    SetShootIntoGround(false);
    ZActor::flags.bits.m_bPositionLock = true;
    SetBoneFrameBlend(pAnim, 0.0f, 0.0f, false, (bMirror << 15) | ANIMCON_NoBlend);
    M33 mFurniture;
    quattomat(mFurniture, m_qUseFurniture);
    MoveToMatPos(mFurniture, m_vUseFurniture);
    return 0;
}

// 0x00374ca8: ZHM3Actor::FindLieDownGeom (1716 bytes)
bool ZHM3Actor::FindLieDownGeom(float *vPos, float *vDir, bool bFromLeft) {
    char *pData;
    static bool bDebugFurniture = g_pSysInterface->GetOption("DebugFurniture", &pData);
    m_pChair = 0;
    M33 mActor;
    V3 pActor;
    V3 s0;
    mreset(mActor);
    GetRootMat(mActor);
    v3copy(pActor, m_pBaseGeom->Cen());
    GetRootPoint(pActor);
    float fSmallestDist = 400.0f;
    ZGEOM *pObject = 0;
    ZFurniture *pFurniture = 0;
    zmath::vset(s0, 400.0f, 400.0f, 400.0f);
    V3 vFooScale = { 1.0f, 1.0f, 1.0f };
    ZROOM *pRoomList[16];
    int32 lNrRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(pRoomList, pRoomList + 16, mActor, pActor, vFooScale, false);
    int32 iRoom;
    for (iRoom = 0; iRoom < lNrRooms; iRoom++) {
        ZROOM *pRoom = pRoomList[iRoom];
        const REFTAB *pFurnitureList = &pRoom->m_FurnitureList;
        if (pFurnitureList) {
            RefRun RRun;
            pFurnitureList->RunInitNxtRef(&RRun);
            for (REF rFurniture = pFurnitureList->RunNxtRef(&RRun); RRun._RunPtr; rFurniture = pFurnitureList->RunNxtRef(&RRun)) {
                ZGEOM *pFurnitureGeom = ZGEOM::RefToPtr(rFurniture);
                ZFurniture *pFound = static_cast<ZFurniture *>(pFurnitureGeom->FindEvent("Furniture"));
                if (!pFound->IsOccupied()) {
                    uint32 iType = pFound->GetType();
                    if (iType == BED) {
                        V3 vGeom;
                        vreset(vGeom);
                        pFurnitureGeom->GetRootPoint(vGeom);
                        float fDist = vdist(vGeom, pActor);
                        if (fSmallestDist < fDist)
                            continue;
                        fSmallestDist = fDist;
                        pObject = pFurnitureGeom;
                        pFurniture = pFound;
                    }
                }
            }
        }
    }
    if (!pObject)
        return false;
    M33 m0;
    V3 p0;
    mreset(m0);
    pObject->GetRootMat(m0);
    v3copy(p0, pObject->m_pBaseGeom->Cen());
    pObject->GetRootPoint(p0);
    V3 p1;
    V3 v1;
    M33 m1;
    v3copy(v1, m0);
    vreset(p1);
    m_eBodyPosition = static_cast<EActorBodyPosition>(pFurniture->AddUser(this, p1[0]));
    pObject->GetCen(p1);
    p1[1] = 0.0f;
    pObject->GetRootPoint(p1);
    createmat(m1, v1, 0);
    v3copy(m_vUseFurniture, p1);
    SetUseFurnitureMat(m1);
    m_pChair = pObject;
    V3 vBedSize;
    pObject->GetSize(vBedSize);
    V3 vOutFromCen;
    zmath::vset(vOutFromCen, vBedSize[0], 0.0f, 0.0f);
    vmmul(vOutFromCen, m0);
    V3 vColi;
    vadd(vColi, p1, vOutFromCen);
    vColi[1] = p1[1];
    V3 vColiDir;
    vsub(vColiDir, p1, vColi);
    vColi[1] = p1[1] + 40.0f;
    COLI coli;
    coli.m_bBothSides = false;
    v3copy(coli.lp, vColi);
    v3copy(coli.ln, vColiDir);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
    if (bColi) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
        if (pGeom != pObject) {
            bColi = false;
        } else if (bDebugFurniture) {
            V3 vEndPoint;
            vreset(vEndPoint);
            vadd(vEndPoint, vColi, vColiDir);
        }
    }
    V3 vAnimDest;
    zmath::vset(vDir, -1.0f, 0.0f, 0.0f);
    if (bColi) {
        V3 vDiff;
        V3 vEndPoint;
        vreset(vEndPoint);
        vadd(vEndPoint, vColi, vColiDir);
        vsub(vDiff, vEndPoint, coli.cp);
        zmath::vset(vPos, -75.0f - vlen(vDiff), 0.0f, 0.0f);
    } else {
        zmath::vset(vPos, -vBedSize[0] * 0.5f - 110.0f, 0.0f, 0.0f);
    }
    zmath::vset(vAnimDest, vPos[0] + 80.0f, 0.0f, 0.0f);
    if (!bFromLeft) {
        vneg(vDir);
        vneg(vPos);
        vneg(vAnimDest);
    }
    M33 mLieDown;
    GetUseFurnitureMat(mLieDown);
    vmmul(vDir, mLieDown);
    vmmul(vPos, mLieDown);
    vadd(vPos, m_vUseFurniture);
    vmmul(vAnimDest, mLieDown);
    vadd(vAnimDest, m_vUseFurniture);
    v3copy(m_vUseFurniture, vAnimDest);
    V3 vFoo;
    v3copy(vFoo, vDir);
    zmath::vset(s0, 5.0f, 5.0f, 5.0f);
    vneg(vFoo);
    M33 mAnimDest;
    createmat(mAnimDest, vFoo, 0);
    SetUseFurnitureMat(mAnimDest);
    return true;
}

// 0x0037535c: ZHM3Actor::LieDown (288 bytes)
int32 ZHM3Actor::LieDown(bool bFromLeft) {
    char *pData;
    static bool bDebugFurniture = g_pSysInterface->GetOption("DebugFurniture", &pData);
    V3 s0 = { 10.0f, 10.0f, 10.0f };
    M33 mSitDown;
    quattomat(mSitDown, m_qUseFurniture);
    SetShootIntoGround(false);
    Animation::Header *pAnim = GetAnimHeaderFromVariation(m_pLieDownFromLeft);
    Animation::ActiveAnimation *pBoneAnim = ActivateAnim(pAnim, (bFromLeft << 15) | ANIMCON_StopMatching | ANIMCON_Controlled);
    if (pBoneAnim != 0) {
        SetActiveAnimDestination(mSitDown, m_vUseFurniture, static_cast<float>(pAnim->m_Frames - 1));
        return pBoneAnim->sequenceId;
    }
    return 0;
}

// 0x0037547c: ZHM3Actor::SitUp (80 bytes)
void ZHM3Actor::SitUp() {
    if (m_pChair) {
        ZFurniture *pFurniture = static_cast<ZFurniture *>(m_pChair->FindEvent("Furniture"));
        pFurniture->RemoveUser(this);
        m_pChair = 0;
    }
}

// 0x003754cc: ZHM3Actor::CanHolsterWeapon (104 bytes)
bool ZHM3Actor::CanHolsterWeapon() {
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(ZGEOM::RefToPtr(GetWeaponTemplate()));
    bool bCanHolster;
    if (!pTemplate) {
        bCanHolster = false;
    } else {
        WEAPONTYPE wt = pTemplate->GetWeaponType();
        bCanHolster = wt == WT_PISTOL || wt == WT_REVOLVER || wt == WT_SUBMACHINEGUN || wt == WT_CLOSECOMBAT;
    }
    return bCanHolster;
}

// 0x00375534: ZHM3Actor::HolsterWeapon (176 bytes)
bool ZHM3Actor::HolsterWeapon() {
    REF rWeapon = GetWeapon();
    if (!rWeapon)
        return true;
    RemoveAimTarget(0.0f, 0);
    if (CanHolsterWeapon() && !CurrentLnkActionId()) {
        ConcealItem(rWeapon, true);
        return true;
    }
    return false;
}

// 0x003755e4: ZHM3Actor::HolsterWeaponInstant (280 bytes)
bool ZHM3Actor::HolsterWeaponInstant() {
    REF rWeapon = GetWeapon();
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rWeapon));
    if (!pItem)
        return true;
    RemoveAimTarget(0.0f, 0);
    ZIKHAND *pHand;
    if (pItem == GetRHandItem())
        pHand = GetRHand();
    else if (pItem == GetLHandItem())
        pHand = GetLHand();
    else
        return false;
    if (CanHolsterWeapon()) {
        AttachItemToHand(pHand, 0);
        pItem->SetState(IS_HIDE, 0);
        return true;
    }
    return false;
}

// 0x003756fc: ZHM3Actor::FindLightSwitch (320 bytes)
REF ZHM3Actor::FindLightSwitch() {
    V3 vActor;
    REF rClosestSwitch;
    vset(vActor, 0.0f, 0.0f, 0.0f);
    GetRootPoint(vActor);
    const REFTAB &rSwitches = m_pBaseGeom->GetOwnerRoom()->m_LightSwitches;
    if (&rSwitches) {
        RefRun RRun;
        rSwitches.RunInitNxtRef(&RRun);
        REF rSwitch = rSwitches.RunNxtRef(&RRun);
        if (RRun._RunPtr) {
            float fClosest = 1e38f;
            while (RRun._RunPtr) {
                ZGEOM *pSwitch = ZGEOM::RefToPtr(rSwitch);
                V3 vSwitch;
                V3 vDiff;
                vset(vSwitch, 0.0f, 0.0f, 0.0f);
                pSwitch->GetRootPoint(vSwitch);
                vsub(vDiff, vActor, vSwitch);
                float fDist = vlen2(vDiff);
                if (fDist < fClosest) {
                    fClosest = fDist;
                    rClosestSwitch = rSwitch;
                }
                rSwitch = rSwitches.RunNxtRef(&RRun);
            }
        }
    }
    return rClosestSwitch;
}

// 0x0037583c: ZHM3Actor::IsFriendWithinFireCone (640 bytes)
bool ZHM3Actor::IsFriendWithinFireCone(float *vTargetDir, float fPrecision) {
    PF4::ZInterface::ZResult m_aResults[32];
    vTargetDir[1] = 0.0f;
    float maxdist = vnorm(vTargetDir);
    int m_iNumberOfResults = g_pEngineData->m_pEntityTracker->GetClosest(m_Entity.GetLocation(), m_aResults, 32, maxdist, g_pEngineData->m_pEntityTracker->ActorType());
    float error = maxdist * fPrecision * 0.01f;
    if (error > 120.0f) {
        error = 120.0f;
    }
    if (error < 60.0f) {
        error = 60.0f;
    }
    V3 myPos;
    vreset(myPos);
    GetRootPoint(myPos);
    myPos[1] = 0.0f;
    V3 actorPos;
    v3copy(actorPos, vTargetDir);
    actorPos[1] += error / maxdist;
    vnorm(actorPos);
    float fConeCos = ZDot(actorPos, vTargetDir);
    float fAngle = fast_acos(fConeCos);
    float sinAngle2 = fast_sin(fAngle);
    sinAngle2 *= sinAngle2;
    for (int i = 0; i < m_iNumberOfResults; i++) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(m_aResults[i].pNode->m_Data);
        if (pActor == this) {
            continue;
        }
        if (pActor->GetActorState() != ACTORSTATE_AWAKE) {
            continue;
        }
        vreset(actorPos);
        pActor->GetRootPoint(actorPos);
        actorPos[1] = 0.0f;
        vsub(actorPos, actorPos, myPos);
        float dist = vnorm(actorPos);
        float fDot = ZDot(actorPos, vTargetDir);
        if (0.0f < fDot) {
            if (fConeCos < fDot) {
                return true;
            }
            float dT2 = fDot * dist / fConeCos;
            float dist2 = dist * dist;
            dT2 *= dT2;
            float fResult = dist2 - dist2 * fDot * fDot - sinAngle2 * dT2;
            if (fResult < 900.0f) {
                return true;
            }
        }
    }
    return false;
}

// 0x00375abc: ZHM3Actor::IsAimingAtTarget (876 bytes)
bool ZHM3Actor::IsAimingAtTarget(REF rTarget, float precision, REF &coliRef, float *coliPos) {
    V3 vTargetPos;
    V3 vDistToTarget;
    V3 vWeaponPos;
    M33 mWeaponDir;
    ZItemWeapon *pWeapon;
    M33 m1;
    V3 p1;
    V3 vWeaponDir;
    V3 groundPos;
    float weaponGroundDist;
    uint32 iColiBits;
    bool bColi;
    bool bIsFriendWithinFireCone;
    ZGEOM *pTarget;
    bool bTargetIsLnkObj;

    vreset(vTargetPos);
    pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(GetWeapon()));
    bColi = GetAimTarget(vTargetPos);
    vTargetPos[1] += 10.0f;
    if (!pWeapon || !bColi)
        return false;
    pWeapon->GetFirePosition(mWeaponDir, vWeaponPos);
    pWeapon->GetItemRootTM(m1, p1);
    vmmul(vWeaponPos, m1);
    mmmul(mWeaponDir, m1);
    vadd(vWeaponPos, vWeaponPos, p1);
    vneg(vWeaponDir, &mWeaponDir[6]);
    vreset(groundPos);
    GetRootPoint(groundPos);
    groundPos[1] = vWeaponPos[1];
    weaponGroundDist = vdist(groundPos, vWeaponPos);
    vaddscalar(vWeaponPos, vWeaponPos, vWeaponDir, -weaponGroundDist);
    vsub(vDistToTarget, vTargetPos, vWeaponPos);
    COLI coli;
    coli.ColiRef = 0;
    v3copy(coli.lp, vWeaponPos);
    v3copy(coli.ln, vDistToTarget);
    vscalar(coli.ln, 1.1f);
    coli.m_bBothSides = false;
    iColiBits = (m_pBaseGeom->m_lControl & COLIMASK_All) | COLIMASK_Background | COLIMASK_Shot;
    m_pBaseGeom->SetControl(0, iColiBits);
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background | COLIMASK_Shot, -1, true, true);
    m_pBaseGeom->SetControl(iColiBits, 0);
    bIsFriendWithinFireCone = IsFriendWithinFireCone(vDistToTarget, precision);
    pTarget = ZGEOM::RefToPtr(rTarget);
    bTargetIsLnkObj = IsGeomType<ZLNKOBJ>(pTarget);
    if (bColi && coli.ColiRef != rTarget) {
        coliRef = coli.ColiRef;
        v3copy(coliPos, coli.cp);
    }
    if (bTargetIsLnkObj)
        return bColi && coli.ColiRef == rTarget && !bIsFriendWithinFireCone;
    return !bIsFriendWithinFireCone && 0.9f < coli.t;
}

// 0x00375e28: ZHM3Actor::GetDrawWeaponSpeed (120 bytes)
float ZHM3Actor::GetDrawWeaponSpeed() {
    float fSpeed = g_pSysInterface->FRand(0, 0) * 0.4f + 0.8f;
    return fSpeed * GetHM3GameData()->GetDifficultySettings().fdrawspeedmultiplier;
}

// 0x00375ea0: ZHM3Actor::OnSound (416 bytes)
void ZHM3Actor::OnSound(REFTAB *pTab) {
    if (!pTab)
        return;
    REF *pCurrent;
    RefRun RRun;
    pTab->RunInitNxtRef(&RRun);
    pCurrent = pTab->RunNxtRefPtr(&RRun);
    while (pCurrent) {
        CEVENTINFO *pInfo = reinterpret_cast<CEVENTINFO *>(pCurrent);
        ePerceptionType etype;
        bool bSendPerception = true;
        switch (pInfo->m_dwEvent) {
        case eAudioEvent_SHOT:
            etype = ePerceptionType_Sound_Shot;
            break;
        case eAudioEvent_SHOT_SILENCED1:
        case eAudioEvent_SHOT_SILENCED2:
        case eAudioEvent_SHOT_LOWVELAMMO:
            etype = ePerceptionType_Sound_SilentShot;
            break;
        case eAudioEvent_PAIN:
            etype = ePerceptionType_Sound_Pain;
            break;
        case eAudioEvent_DIE:
            etype = ePerceptionType_Sound_Die;
            break;
        case eAudioEvent_STRANGULATE:
            etype = ePerceptionType_Sound_Strangulated;
            break;
        case eAudioEvent_CUTTHROAT:
            etype = ePerceptionType_Sound_CutThroat;
            break;
        case eAudioEvent_FOOTSTEP:
            etype = ePerceptionType_Sound_FootStep;
            break;
        case eAudioEvent_WEAPON_RELOAD:
            etype = ePerceptionType_Sound_Empty;
            break;
        case eAudioEvent_BULLET_IMPACT:
            etype = ePerceptionType_Sound_Impact;
            break;
        case eAudioEvent_EXPLOSION:
            etype = ePerceptionType_Sound_Explosion;
            break;
        case eAudioEvent_HELPREQUEST:
            etype = ePerceptionType_Sound_HelpRequest;
            break;
        case eAudioEvent_DOOR:
            etype = ePerceptionType_Sound_Door;
            break;
        case eAudioEvent_DISTRACTION:
            etype = ePerceptionType_Sound_Distraction;
            break;
        case eAudioEvent_MOANING:
            etype = ePerceptionType_Sound_Moaning;
            break;
        case eAudioEvent_HITMAN_SUSPICIOUS:
            etype = ePerceptionType_Sound_HitmanSuspicious;
            break;
        case eAudioEvent_HITMAN_THREATENING:
            etype = ePerceptionType_Sound_HitmanThreatening;
            break;
        default:
            bSendPerception = false;
            break;
        }
        if (bSendPerception)
            SendPerception(this, etype, pInfo->m_fDistance, *reinterpret_cast<v3 *>(pInfo->m_pPos), pInfo->m_rOwner, eInterestlevel_Neutral, 0, g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
        pCurrent = pTab->RunNxtRefPtr(&RRun);
    }
}

// 0x00376040: ZHM3Actor::AllocBreathEmitter (132 bytes)
void ZHM3Actor::AllocBreathEmitter() {
    if (GetActorState() != ACTORSTATE_DEAD) {
        if (!m_pBreathEmitter) {
            ZGROUP *pParent = m_pBaseGeom->ParentGroup();
            m_pBreathEmitter = GetHM3GameData()->GetLevelControl()->AllocBreathEmitter(pParent);
        }
        if (m_pBreathEmitter)
            AddMouthEmitter(m_pBreathEmitter->GetRef());
    }
}

// 0x003760c4: ZHM3Actor::FreeBreathEmitter (100 bytes)
void ZHM3Actor::FreeBreathEmitter() {
    if (m_pBreathEmitter) {
        RemoveMouthEmitter(m_pBreathEmitter->GetRef());
        ZAllocMany *pAllocMany = geom_cast<ZAllocMany>(m_pBreathEmitter->m_pBaseGeom->ParentGroup());
        pAllocMany->Free(false);
        m_pBreathEmitter = 0;
    }
}

// 0x00376128: ZHM3Actor::UpdateMouthEmitters (524 bytes)
void ZHM3Actor::UpdateMouthEmitters() {
    if (m_pMouthEmitters && m_pMouthEmitters->Count()) {
        if (GetActorState() == ACTORSTATE_DEAD) {
            RemoveAllMouthEmitters();
            return;
        }
        if (g_pSysInterface->m_lFrameCount < 11)
            return;
        if (m_pMouthEmitters) {
            RefRun RRun;
            m_pMouthEmitters->RunInitNxtRef(&RRun);
            REF rEmitter = m_pMouthEmitters->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZParticleEmitter *pEmitter = geom_cast<ZParticleEmitter>(ZGEOM::RefToPtr(rEmitter));
                if (pEmitter->GetActive()) {
                    M33 mEmit;
                    V3 vEmit;
                    mreset(mEmit);
                    vreset(vEmit);
                    GetBoneMatPos(mEmit, vEmit, HEAD);
                    V3 pOffset = { 13.0f, 0.0f, 1.0f };
                    vmmul(pOffset, pOffset, mEmit);
                    vadd(vEmit, pOffset);
                    m_pBaseGeom->GetRootMatPos(mEmit, vEmit);
                    M33 mRot;
                    mrotaxis(90.0f, mEmit[3], mEmit[4], mEmit[5], mRot);
                    mmmul(mEmit, mRot);
                    pEmitter->SetRootTM(mEmit, vEmit);
                }
                rEmitter = m_pMouthEmitters->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x00376334: ZHM3Actor::AddMouthEmitter (192 bytes)
void ZHM3Actor::AddMouthEmitter(REF rEmitter) {
    if (!m_pMouthEmitters)
        m_pMouthEmitters = new REFTAB(1);
    m_pMouthEmitters->Add(rEmitter);
    ZParticleEmitter *pEmitter = geom_cast<ZParticleEmitter>(ZGEOM::RefToPtr(rEmitter));
    if (pEmitter && pEmitter->GetActive())
        pEmitter->SendCommand(static_cast<ZMSG>(s_msgDeactivate), 0, 0);
}

// 0x003763f4: ZHM3Actor::RemoveMouthEmitter (176 bytes)
void ZHM3Actor::RemoveMouthEmitter(REF rEmitter) {
    if (m_pMouthEmitters && m_pMouthEmitters->Count()) {
        m_pMouthEmitters->Remove(rEmitter);
        ZParticleEmitter *pEmitter = geom_cast<ZParticleEmitter>(ZGEOM::RefToPtr(rEmitter));
        if (pEmitter && pEmitter->GetActive())
            pEmitter->SendCommand(static_cast<ZMSG>(s_msgDeactivate), 0, 0);
    }
}

// 0x003764a4: ZHM3Actor::RemoveAllMouthEmitters (220 bytes)
void ZHM3Actor::RemoveAllMouthEmitters() {
    if (m_pMouthEmitters && m_pMouthEmitters->Count()) {
        if (m_pMouthEmitters) {
            RefRun RRun;
            m_pMouthEmitters->RunInitNxtRef(&RRun);
            REF rEmitter = m_pMouthEmitters->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZParticleEmitter *pEmitter = geom_cast<ZParticleEmitter>(ZGEOM::RefToPtr(rEmitter));
                if (pEmitter && pEmitter->GetActive())
                    pEmitter->SendCommand(static_cast<ZMSG>(s_msgDeactivate), 0, 0);
                rEmitter = m_pMouthEmitters->RunNxtRef(&RRun);
            }
        }
        m_pMouthEmitters->Clear();
    }
}

// 0x00376580: ZHM3Actor::IsHitmanHidingBehindNextDoor (536 bytes)
bool ZHM3Actor::IsHitmanHidingBehindNextDoor(REF &rDoor, float *vDoorCorner) {
    bool bHitmanBehindDoor = false;
    if (m_UseDoorInfo.m_CurrentDoorGeom) {
        M33 m;
        V3 p;
        V3 vHitmanPos;
        V3 vSize;
        vreset(vHitmanPos);
        GetHM3GameData()->GetHitman()->GetRootPoint(vHitmanPos);
        m_UseDoorInfo.m_CurrentDoorGeom->GetRootTM(m, p);
        m_UseDoorInfo.m_CurrentDoorGeom->GetCen(p);
        m_UseDoorInfo.m_CurrentDoorGeom->GetRootPoint(p);
        vsub(vHitmanPos, p);
        m_UseDoorInfo.m_CurrentDoorGeom->GetLocalVect(vHitmanPos);
        v3copy(vSize, m_UseDoorInfo.m_CurrentDoorGeom->m_pBaseGeom->Size());
        if (!IsGeomType<ZGROUP>(m_UseDoorInfo.m_CurrentDoorGeom))
            bHitmanBehindDoor = ZAbs(vHitmanPos[0]) < ZAbs(vSize[0]) && ZAbs(vHitmanPos[2]) < 100.0f;
        else
            bHitmanBehindDoor = ZAbs(vHitmanPos[2]) < ZAbs(vSize[2]) && ZAbs(vHitmanPos[0]) < 200.0f;
        if (bHitmanBehindDoor) {
            vDoorCorner[1] = 0.0f;
            if (vHitmanPos[0] < vDoorCorner[1])
                vDoorCorner[0] = -vSize[0];
            else
                vDoorCorner[0] = vSize[0];
            if (vHitmanPos[2] < 0.0f)
                vDoorCorner[2] = -vSize[2];
            else
                vDoorCorner[2] = vSize[2];
            m_UseDoorInfo.m_CurrentDoorGeom->GetRootVect(vDoorCorner);
            vadd(vDoorCorner, p);
        }
    }
    return bHitmanBehindDoor;
}

// 0x00376798: ZHM3Actor::UpdateDoorUse (476 bytes)
void ZHM3Actor::UpdateDoorUse() {
    if (m_Path.GetSize() <= 0) {
        ResetDoorUse();
        return;
    }
    if (!m_UseDoorInfo.bits.m_bMovingThroughDoor)
        return;
    if (!m_UseDoorInfo.m_CurrentDoorGeom) {
        ResetDoorUse();
        return;
    }
    M33 actorMat;
    V3 actorPos;
    V3 actorDir;
    V3 doorPos;
    int iFirst;
    V3 dirToDoor;
    float distToDoor;
    float fDot;
    GetActorRootTM(actorMat, actorPos);
    v3copy(actorDir, actorMat);
    vneg(actorDir);
    iFirst = m_ProgramQue[m_iQuePos].m_StartIndex;
    m_Path.GetPosition(iFirst, doorPos);
    doorPos[1] = actorPos[1];
    vsub(dirToDoor, doorPos, actorPos);
    distToDoor = vlen(dirToDoor);
    fDot = ZDot(actorDir, dirToDoor);
    if ((distToDoor > 50.0f && fDot < 0.0f) || distToDoor > 300.0f) {
        ResetDoorUse();
        return;
    }
    int32 timeNow = g_pSysInterface->FrameTime.secs;
    if (timeNow - m_UseDoorInfo.m_LastDoorPing < 0x400)
        return;
    SDoorUserInfo userInfo;
    userInfo.user = this;
    userInfo.direction = m_UseDoorInfo.bits.m_iMoveThroughDirection;
    userInfo.keepDoorOpen = true;
    SendCommand(m_UseDoorInfo.m_CurrentDoorGeom, s_msgRegisterNearbyUser, &userInfo);
    m_UseDoorInfo.m_LastDoorPing = timeNow;
}

// 0x00376974: ZHM3Actor::ResetDoorUse (216 bytes)
void ZHM3Actor::ResetDoorUse() {
    if (m_UseDoorInfo.m_CurrentDoorGeom && m_UseDoorInfo.m_LastDoorPing > 0) {
        SendCommand(m_UseDoorInfo.m_CurrentDoorGeom, s_msgUnregisterNearbyUser, this);
        m_UseDoorInfo.m_LastDoorPing = 0;
    }
    m_UseDoorInfo.m_HasPausedSecs = 0.0f;
    m_UseDoorInfo.m_CurrentDoorGeom = 0;
    m_UseDoorInfo.m_LastDoorPing = 0;
    vreset(m_UseDoorInfo.m_DoorNormal);
    m_UseDoorInfo.m_LastDirectPathQuery = 0;
    m_UseDoorInfo.bits.m_bOpenDoorAnimStarted = false;
    m_UseDoorInfo.bits.m_bDoorIsDouble = false;
    m_UseDoorInfo.bits.m_iMoveThroughDirection = 0;
    m_UseDoorInfo.bits.m_iIsDoorOpen = 2;
    m_UseDoorInfo.bits.m_bMovingThroughDoor = false;
    if (GetBoid() && GetBoid()->IsMovementPausing())
        GetBoid()->UnpauseMovement();
}

// 0x00376a4c: TeleportActorBoidFromToElevator (492 bytes)
void TeleportActorBoidFromToElevator(float *vFrom, ZHM3Actor *pActor) {
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    V3 v0;
    V3 v1;
    V3 v2;
    V2 vEnd;
    v3copy(v0, vFrom);
    vreset(v1);
    pActor->GetRootPoint(v1);
    PF4::ZLocation location;
    g_pEngineData->m_pPathfinder4Data->MapLocation(v0, location);
    vEnd[0] = v1[0];
    vEnd[1] = v1[2];
    vsub(v2, v1, v0);
    float fMaxDist = vlen(v2);
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(location, vEnd, fMaxDist, vHitLine, vEvadePoint, bHit, 0, false, false);
    if (bHit) {
        vsub(v0, v1, vFrom);
        vnorm(v0);
        fDist *= 0.7f;
        vscalar(v0, fDist);
        vadd(v0, vFrom, v0);
        pActor->GetBoid()->TeleportPositionBoidOnly(ZVector3f(v0));
    }
}

// 0x00376c38: ZHM3Actor::UpdateElevatorState (1428 bytes)
void ZHM3Actor::UpdateElevatorState(bool bForce) {
    if (!flags2.bits.m_bUpdateElevatorState) {
        if (m_rContainingElevator) {
            flags.bits.m_bDetachFromElevator = true;
        }
        m_rContainingElevator = 0;
        return;
    }
    uint8 iTimeStep = static_cast<uint8>(FCeil(g_pSysInterface->DeltaFrameTime * 128.0f));
    if (iTimeStep <= flags2.bits.m_iTimeToNextElevatorUpdate && !bForce) {
        flags2.bits.m_iTimeToNextElevatorUpdate -= iTimeStep;
        return;
    }
    float fDistanceToNearest = 1000.0f;
    REF rClosestElev = GetHM3GameData()->FindClosestElevator(GetRef(), fDistanceToNearest);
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
        pElevGroup->SendCommand(s_msgGetHatchGeom, &rHatch, 0);
        if (rHatch && !pBound) {
            s0[1] += 100.0f;
        }
        GetRootTM(m1, v1);
        vsub(v2, v1, v0);
        fDistanceToNearest = ZSqrt(v2[0] * v2[0] + v2[2] * v2[2]) - ZSqrt(s0[0] * s0[0] + s0[2] * s0[2]);
        if (fDistanceToNearest < 1.0f) {
            fDistanceToNearest = 1.0f;
        }
        vmtmul(v2, v2, m0);
        if (ZAbs(v2[0]) <= s0[0] && ZAbs(v2[1]) <= s0[1] && ZAbs(v2[2]) <= s0[2]) {
            if (m_rContainingElevator == 0) {
                flags.bits.m_bAttachToElevator = true;
                if (m_sActorElevatorInfo.eAEState != AE_MOVE_INSIDEELEVATOR) {
                    ZGEOM *pElev = ZGEOM::RefToPtr(rClosestElev);
                    V3 vEnter;
                    vreset(vEnter);
                    pElev->GetRootPoint(vEnter);
                    TeleportActorBoidFromToElevator(vEnter, this);
                    m_sActorElevatorInfo.eAEState = AE_INSIDE_ELEVATOR;
                    m_sActorElevatorInfo.rElevator = rClosestElev;
                }
            }
            m_rContainingElevator = rClosestElev;
        } else {
            if (m_rContainingElevator) {
                flags.bits.m_bDetachFromElevator = true;
                if (m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR) {
                    ZGEOM *pElev = ZGEOM::RefToPtr(m_rContainingElevator);
                    V3 vActor;
                    V3 vElev;
                    V3 vDir;
                    vreset(vActor);
                    vreset(vElev);
                    pElev->GetRootPoint(vElev);
                    GetRootPoint(vActor);
                    vsub(vDir, vActor, vElev);
                    vsetlen(vDir, 100.0f);
                    vadd(vActor, vActor, vDir);
                    TeleportActorBoidFromToElevator(vActor, this);
                    m_sActorElevatorInfo.eAEState = AE_NONE;
                    m_sActorElevatorInfo.rElevator = 0;
                }
            }
            m_rContainingElevator = 0;
        }
    } else {
        if (m_rContainingElevator) {
            flags.bits.m_bDetachFromElevator = true;
            if (m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR) {
                ZGEOM *pElev = ZGEOM::RefToPtr(m_rContainingElevator);
                V3 vActor;
                V3 vElev;
                V3 vDir;
                vreset(vActor);
                vreset(vElev);
                pElev->GetRootPoint(vElev);
                GetRootPoint(vActor);
                vsub(vDir, vActor, vElev);
                vsetlen(vDir, 100.0f);
                vadd(vActor, vActor, vDir);
                TeleportActorBoidFromToElevator(vActor, this);
                m_sActorElevatorInfo.eAEState = AE_NONE;
                m_sActorElevatorInfo.rElevator = 0;
            }
        }
        m_rContainingElevator = 0;
    }
    float fTimeToNextUpdate = fDistanceToNearest * 0.32f;
    if (fTimeToNextUpdate > 255.0f) {
        fTimeToNextUpdate = 255.0f;
    }
    flags2.bits.m_iTimeToNextElevatorUpdate = static_cast<uint8>(fTimeToNextUpdate);
}

// 0x003771cc: ZHM3Actor::AttachToElevator (192 bytes)
void ZHM3Actor::AttachToElevator(REF rElevGroup) {
    M33 mRoot;
    V3 vRoot;
    GetRootTM(mRoot, vRoot);
    ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rElevGroup));
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    m_rOldParent = pParent->m_pBaseGeom->ParentGroup()->GetRef();
    pParent->MakeDynamic(false);
    pElevator->AttachGeom(pParent, true);
    SetActorRootTM(mRoot, vRoot);
    ZActor::flags.bits.m_bShootIntoDynamic = true;
}

// 0x0037728c: ZHM3Actor::DetachFromElevator (208 bytes)
void ZHM3Actor::DetachFromElevator() {
    M33 mRoot;
    V3 vRoot;
    GetRootTM(mRoot, vRoot);
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    ZGROUP *pElevator = pParent->m_pBaseGeom->ParentGroup();
    pElevator->DetachGeom(pParent->m_pBaseGeom, false);
    static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rOldParent))->AttachGeom(pParent, true);
    pParent->MakeDynamic(true);
    pParent->SetAutoRoomAssign(true);
    m_rOldParent = 0;
    SetActorRootTM(mRoot, vRoot);
    ZActor::flags.bits.m_bShootIntoDynamic = false;
}

// 0x0037735c: ZHM3Actor::ShootIntoGround (824 bytes)
void ZHM3Actor::ShootIntoGround(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint) {
    if (m_sActorElevatorInfo.eAEState != AE_NONE && !m_rContainingElevator)
        UpdateElevatorState(true);
    if (!ZActor::flags.bits.m_bShootIntoGround)
        return;
    ZActor::ShootIntoGround(vPos, bForce, bMakeDustAndSoundAndCalcHint);
    M33 m0;
    V3 v0;
    V3 s0;
    ZELEVATORBOUND *pBound = 0;
    if (m_rContainingElevator) {
        SendCommand(m_rContainingElevator, g_pEngineData->RegisterZMsg("GETELEVBOUND", 0, 0, 0), &pBound);
        if (pBound) {
            pBound->GetRootTM(m0, v0);
            pBound->GetSize(s0);
        } else {
            ZGEOM::RefToPtr(m_rContainingElevator)->GetRootTM(m0, v0);
            ZGEOM::RefToPtr(m_rContainingElevator)->GetSize(s0);
        }
        float fDx = vPos[0] - v0[0];
        float fDz = vPos[2] - v0[2];
        if (ZAbs(fDx) < s0[0] && ZAbs(fDz) < s0[2]) {
            float fDelta = 0.0f;
            SendCommand(m_rContainingElevator, s_msgGetPivotDelta, &fDelta);
            if (GetActorState() != ACTORSTATE_AWAKE)
                fDelta += 10.0f;
            vPos[1] = v0[1] + fDelta;
        }
    } else if (m_sActorElevatorInfo.eAEState == AE_MOVE_INSIDEELEVATOR || m_sActorElevatorInfo.eAEState == AE_MOVE_OUTSIDEELEVATOR || m_sActorElevatorInfo.eAEState == AE_INSIDE_ELEVATOR) {
        if (m_sActorElevatorInfo.rElevator) {
            SendCommand(m_sActorElevatorInfo.rElevator, g_pEngineData->RegisterZMsg("GETELEVBOUND", 0, 0, 0), &pBound);
            if (pBound) {
                pBound->GetRootTM(m0, v0);
                pBound->GetSize(s0);
            } else {
                ZGEOM::RefToPtr(m_sActorElevatorInfo.rElevator)->GetRootTM(m0, v0);
                ZGEOM::RefToPtr(m_sActorElevatorInfo.rElevator)->GetSize(s0);
            }
            float fDx = vPos[0] - v0[0];
            float fDz = vPos[2] - v0[2];
            if (ZAbs(fDx) < s0[0] && ZAbs(fDz) < s0[2]) {
                float fDelta = 0.0f;
                SendCommand(m_sActorElevatorInfo.rElevator, s_msgGetPivotDelta, &fDelta);
                if (GetActorState() != ACTORSTATE_AWAKE)
                    fDelta += 10.0f;
                vPos[1] = v0[1] + fDelta;
            }
        }
    }
    if (m_rContainingElevator && m_sActorElevatorInfo.eAEState == AE_INSIDE_ELEVATOR)
        GetBoid()->TeleportPositionBoidOnly(ZVector3f(vPos));
}

// 0x00377694: ZHM3Actor::GetElevatorDeltaY (88 bytes)
float ZHM3Actor::GetElevatorDeltaY() const {
    float fDeltaY = 0.0f;
    if (m_rContainingElevator) {
        ZGEOM *pElevator = ZGEOM::RefToPtr(m_rContainingElevator);
        if (pElevator)
            pElevator->SendCommand(m_msgRequestDeltaY, &fDeltaY, 0);
    }
    return fDeltaY;
}

// 0x003776ec: ZHM3Actor::StartActorStrangulatedInElevator (208 bytes)
void ZHM3Actor::StartActorStrangulatedInElevator(ZGEOM *pHatch) {
    if (CurrentLnkActionId())
        RemoveCurrentLnkAction();
    LookAt(0);
    StopSpeech(false);
    SendCommand(MSG_EnterStrangleState, 0, 0);
    ZHM3ActorStrangleInElevator *pAction = static_cast<ZHM3ActorStrangleInElevator *>(CreateLnkAction(ACTORACTION_StrangleInElevator));
    pAction->SetHatchGeom(pHatch);
    RunLnkAction(pAction);
    SetShootIntoGround(true);
}

// 0x003777bc: ZHM3Actor::UpdateAttachDetachElevator (140 bytes)
void ZHM3Actor::UpdateAttachDetachElevator() {
    if (flags.bits.m_bAttachToElevator && m_rContainingElevator) {
        flags.bits.m_bAttachToElevator = false;
        AttachToElevator(m_rContainingElevator);
    } else if (flags.bits.m_bDetachFromElevator && !m_rContainingElevator) {
        flags.bits.m_bDetachFromElevator = false;
        DetachFromElevator();
    }
}

// 0x00377848: ZHM3Actor::OnRoomChange (576 bytes)
void ZHM3Actor::OnRoomChange(ZROOM *pRoom) {
    m_bIsInOutsideLocation = m_pBaseGeom->GetOwnerRoom()->IsOutside();
    int iLightState = pRoom->m_iLightState;
    if (iLightState == eOn)
        return;
    const REFTAB &rSwitches = pRoom->m_LightSwitches;
    if (!&rSwitches)
        return;
    ZGEOM *pClosestSwitch = 0;
    float fSmallestDist = 1e38f;
    V3 vActorPos;
    CopyV3(vActorPos, m_pBaseGeom->m_vCen);
    GetRootPoint(vActorPos);
    RefRun RRun;
    rSwitches.RunInitNxtRef(&RRun);
    REF rGeom = rSwitches.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
        if (pGeom) {
            ZLightSwitch *pSwitch = static_cast<ZLightSwitch *>(pGeom->FindEvent("LightSwitch"));
            if (pSwitch) {
                if (pSwitch->GetState())
                    return;
                if (!pSwitch->IsSubscribed(this))
                    return;
                V3 p0;
                vreset(p0);
                pGeom->GetRootPoint(p0);
                float fDist = vdist(vActorPos, p0);
                if (fDist < fSmallestDist) {
                    fSmallestDist = fDist;
                    pClosestSwitch = pGeom;
                }
            }
        }
        rGeom = rSwitches.RunNxtRef(&RRun);
    }
    if (!pClosestSwitch)
        return;
    if (iLightState == eBroken) {
        REF rThis = GetRef();
        if (pRoom->GetIsActorAwareOfBrokenLight(rThis))
            return;
        SendLightBroken(this, ZGeomBuffer::m_Instance->GeomPtrToRef(pClosestSwitch->m_pBaseGeom));
        pRoom->AddActorAwareOfBrokenLight(rThis);
    } else {
        SendToggleLightSwitchOnEnterRoom(this, ZGeomBuffer::m_Instance->GeomPtrToRef(pClosestSwitch->m_pBaseGeom));
    }
}

// 0x00377a88: ZHM3Actor::GetNormalIcon (104 bytes)
uint32 ZHM3Actor::GetNormalIcon() {
    switch (m_eCharacterType) {
    case eCharacterType_Civilian:
        return ActorMapIcon_Neutral;
    case eCharacterType_Enemy:
        return ActorMapIcon_Enemy;
    case eCharacterType_VIP:
        return ActorMapIcon_VIP;
    case eCharacterType_Target:
        return ActorMapIcon_Target;
    case eCharacterType_Animal:
        return ActorMapIcon_Animal;
    case eCharacterType_Policeman:
        return ActorMapIcon_Police;
    case eCharacterType_OptionalTarget:
        return ActorMapIcon_OptionalTarget;
    }
    return 0;
}

// 0x00377af0: ZHM3Actor::GetDeadIcon (96 bytes)
uint32 ZHM3Actor::GetDeadIcon() {
    switch (m_eCharacterType) {
    case eCharacterType_Civilian:
        return ActorMapIcon_NeutralDead;
    case eCharacterType_Enemy:
        return ActorMapIcon_EnemyDead;
    case eCharacterType_VIP:
        return ActorMapIcon_NeutralDead;
    case eCharacterType_Target:
        return ActorMapIcon_TargetDead;
    case eCharacterType_Animal:
        return ActorMapIcon_AnimalDead;
    case eCharacterType_Policeman:
        return ActorMapIcon_PoliceDead;
    case eCharacterType_OptionalTarget:
        return ActorMapIcon_DeadOptionalTarget;
    }
    return 0;
}

// 0x00377b50: ZHM3Actor::SetMood (32 bytes)
void ZHM3Actor::SetMood(uint8 mood, float weight) {
    if (m_Mood < eDeathMoods) {
        m_Mood = mood;
        m_MoodScale = weight;
    }
}

// 0x00377b70: ZHM3Actor::GetPoseEffects (2084 bytes)
void ZHM3Actor::GetPoseEffects(float *poseWeights, int16 *poseIdToIndex) {
    int cnt = 0;
    int ids[10];
    float w[10];
    int blinkpos;
    int idx;

    if (m_pBoneModify && m_pBoneModify->IsRagdollActive()) {
        if (m_Mood < eDeathMoods) {
            m_Mood = (g_pSysInterface->Rand(0, 0) & 3) + eDeathMoods;
        }
        switch (m_Mood - eDeathMoods) {
        case 0:
            ids[0] = m_MoodMouthOpenId;
            w[0] = 0.2f;
            ids[1] = m_MoodBlinkid;
            w[1] = 0.3f;
            ids[2] = m_MoodSneerId;
            w[2] = 0.2f;
            cnt = 3;
            break;
        case 1:
            ids[0] = m_MoodBlinkid;
            w[0] = 0.4f;
            ids[1] = m_MoodJawOpenId;
            w[1] = 0.25f;
            cnt = m_Mood - (eDeathMoods - 1);
            break;
        case 2:
            ids[0] = m_MoodMouthOpenId;
            w[0] = 0.15f;
            ids[1] = m_MoodLookUpId;
            w[1] = 0.3f;
            ids[2] = m_MoodWideId;
            w[2] = 0.2f;
            cnt = m_Mood - (eDeathMoods - 1);
            break;
        case 3:
            ids[0] = m_MoodLookUpId;
            w[0] = 0.3f;
            ids[1] = m_MoodWideId;
            w[1] = 0.2f;
            ids[2] = m_MoodJawOpenId;
            w[2] = 0.25f;
            ids[3] = m_MoodSurpriseId;
            w[3] = 0.25f;
            cnt = m_Mood - (eDeathMoods - 1);
            ids[cnt] = m_MoodYellId;
            w[cnt] = 0.15f;
            cnt++;
            break;
        }
        for (int c = 0; c < cnt; c++) {
            if (ids[c] != Animation::ePoseIdNA) {
                int idx = poseIdToIndex[ids[c]];
                if (idx != Animation::ePoseIdNA)
                    poseWeights[idx] = w[c];
            }
        }
        return;
    }

    ZLNKWHANDS::GetPoseEffects(poseWeights, poseIdToIndex);

    if (GetAnimationModel()->m_FaceAnimated || !GetAnimationModel()->m_Animated)
        return;

    blinkpos = (m_MoodBlinkid != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodBlinkid] : -1;

    m_MoodScale += g_pSysInterface->DeltaFrameTime * 0.5f;
    m_MoodScale = (m_MoodScale > 0.3f) ? 0.3f : m_MoodScale;

    if (!IsDead() && !m_bBlinkingDisabled && blinkpos > 0) {
        m_BlinkCycle -= g_pSysInterface->DeltaFrameTime;
        if (m_BlinkCycle < 0.0f) {
            m_BlinkCycle = g_pSysInterface->FRand(0, 0) * 4.0f + 0.7f;
            poseWeights[blinkpos] = 0.0f;
        } else if (m_BlinkCycle > 0.3f) {
            poseWeights[blinkpos] = 0.0f;
        } else if (m_BlinkCycle > 0.2f) {
            poseWeights[blinkpos] = 1.0f - (m_BlinkCycle - 0.2f) * 10.0f;
        } else if (m_BlinkCycle > 0.1f) {
            poseWeights[blinkpos] = 1.0f;
        } else {
            poseWeights[blinkpos] = m_BlinkCycle * 10.0f;
        }
        poseWeights[blinkpos] *= 0.4f;
    }

    if (GetPoseAnim())
        return;

    switch (m_Mood) {
    case eSadMood:
        ids[0] = m_MoodSadId;
        w[0] = 0.3f;
        ids[1] = m_MoodTerrorId;
        w[1] = 0.2f;
        cnt = 2;
        break;
    case eRageMood:
        ids[0] = m_MoodMouthOpenId;
        w[0] = 0.15f;
        ids[1] = m_MoodSneerId;
        w[1] = 0.4f;
        ids[2] = m_MoodYellId;
        w[2] = 0.35f;
        cnt = 3;
        break;
    case eSmileMood:
        idx = (m_MoodSmileCId != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodSmileCId] : -1;
        if (idx > 0)
            poseWeights[idx] = m_MoodScale;
        break;
    case eSmile1Mood:
        idx = (m_MoodSmile0Id != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodSmile0Id] : -1;
        if (idx > 0)
            poseWeights[idx] = m_MoodScale;
        break;
    case eHappyMood:
        ids[0] = m_MoodHappyId;
        w[0] = 0.25f;
        ids[1] = m_MoodSmile0Id;
        w[1] = 0.35f;
        ids[2] = m_MoodJawOpenId;
        w[2] = 0.15f;
        cnt = 3;
        break;
    case eScaredMood:
        ids[0] = m_MoodMouthOpenId;
        w[0] = 0.25f;
        ids[1] = m_MoodWideId;
        w[1] = 0.3f;
        ids[2] = m_MoodSurpriseId;
        w[2] = 0.35f;
        cnt = 3;
        break;
    case ePainMood:
        ids[0] = m_MoodMouthOpenId;
        w[0] = 0.35f;
        ids[1] = m_MoodPainCId;
        w[1] = 0.25f;
        ids[2] = m_MoodSneerId;
        w[2] = 0.5f;
        cnt = 3;
        break;
    case eWonderingMood:
        ids[0] = m_MoodSneerId;
        w[0] = 0.5f;
        ids[1] = m_MoodYellId;
        w[1] = 0.25f;
        cnt = 2;
        break;
    case eWorriedMood:
        ids[0] = m_MoodMouthOpenId;
        w[0] = 0.25f;
        ids[1] = m_MoodPain0Id;
        w[1] = 0.15f;
        ids[2] = m_MoodSadId;
        w[2] = 0.35f;
        cnt = 3;
        break;
    case eDisgustMood:
        ids[0] = m_MoodMouthPullDownId;
        w[0] = 0.35f;
        ids[1] = m_MoodFrownId;
        w[1] = 0.35f;
        ids[2] = m_MoodCryCId;
        w[2] = 0.35f;
        cnt = 3;
        break;
    case eAngryMood:
        ids[0] = m_MoodAngryId;
        w[0] = 0.5f;
        ids[1] = m_MoodCry0Id;
        w[1] = 0.25f;
        cnt = 2;
        break;
    case eSneerMood:
        idx = (m_MoodSneerId != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodSneerId] : -1;
        if (idx > 0)
            poseWeights[idx] = m_MoodScale;
        break;
    case eSurpriseMood:
        idx = (m_MoodSurpriseId != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodSurpriseId] : -1;
        if (idx > 0)
            poseWeights[idx] = m_MoodScale;
        break;
    case eYellMood:
        idx = (m_MoodYellId != Animation::ePoseIdNA) ? poseIdToIndex[m_MoodYellId] : -1;
        if (idx > 0)
            poseWeights[idx] = m_MoodScale;
        break;
    case eFrown:
        ids[0] = m_MoodWobbleId;
        w[0] = 0.5f;
        ids[1] = m_MoodFrownId;
        w[1] = 0.25f;
        ids[2] = m_MoodCryCId;
        w[2] = 0.5f;
        cnt = 3;
        break;
    }
    for (int c = 0; c < cnt; c++) {
        if (ids[c] != Animation::ePoseIdNA) {
            int idx = poseIdToIndex[ids[c]];
            if (idx != Animation::ePoseIdNA)
                poseWeights[idx] = w[c];
        }
    }
}

// 0x00378394: ZHM3Actor::PlayAnimSegmentWithCameraBone (112 bytes)
int32 ZHM3Actor::PlayAnimSegmentWithCameraBone(int32 iAnimIndex, uint32 dwMode, float fFrom, float fTo, float fSpeed) {
    return PlayAnimSegmentWithCameraBone(Animation::FromIndex(iAnimIndex), dwMode, fFrom, fTo, fSpeed);
}

// 0x00378404: ZHM3Actor::PlayAnimSegmentWithCameraBone (104 bytes)
int32 ZHM3Actor::PlayAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, uint32 dwMode, float fFrom, float fTo, float fSpeed) {
    char szDebugText[128];
    if (pAnimHeader) {
        Animation::ActiveAnimation *pBoneAnim = ActivateAnimSegmentWithCameraBone(pAnimHeader, dwMode, fFrom, fTo, fSpeed);
        if (pBoneAnim)
            return pBoneAnim->sequenceId;
    }
    zmsg_lnkanimend message;
    message.id = 0;
    SendCommand(ZMSG_LnkAnimEnd, &message, 0);
    return 0;
}

// 0x0037846c: ZHM3Actor::ActivateAnimSegmentWithCameraBone (120 bytes)
Animation::ActiveAnimation *ZHM3Actor::ActivateAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed) {
    Animation::ActiveAnimation *pAnimation = ZLNKOBJ::ActivateAnimSegment(pAnimHeader, AnimCon, fStartFrame, fEndFrame, fAnimSpeed);
    if (pAnimHeader->HasBone(g_pEngineData->m_AnimationManager, Animation::eCamera))
        GetHM3GameData()->GetHitman()->m_pCameraControl->SetAndActivatePositionalCameraFollowCameraBone(this, pAnimation);
    return pAnimation;
}

// 0x003784e4: ZHM3Actor::AnimEnd (80 bytes)
void ZHM3Actor::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {
    ZActor::AnimEnd(pBoneAnim, lControl);
    ZHM3Camera *pCamera = GetHM3GameData()->GetHitman()->m_pCameraControl;
    const int32 &iCameraBoneAnimId = pCamera->GetCameraBoneActiveId();
    if (iCameraBoneAnimId == pBoneAnim->sequenceId)
        pCamera->PopCameraMode(ZHM3Camera::eNoCamera);
}

// 0x00378534: ZHM3Actor::GetBodyCheckPosDir (600 bytes)
bool ZHM3Actor::GetBodyCheckPosDir(float *pos, float *dir) {
    if (GetActorState() == ACTORSTATE_AWAKE)
        return false;
    M33 mSpine;
    V3 pSpine;
    V3 checkDir;
    GetIKBoneMatPos(3, mSpine, pSpine);
    GetRootMatPos(mSpine, pSpine);
    checkDir[0] = 0.0f;
    checkDir[2] = 0.0f;
    checkDir[1] = 1.0f;
    vcross(checkDir, checkDir, mSpine);
    checkDir[1] = 0.0f;
    vnorm(checkDir);
    PF4::ZLocation location;
    g_pEngineData->m_pPathfinder4Data->MapLocation(pSpine, location);
    for (int i = 0; i < 2; i++) {
        vneg(checkDir);
        vaddscalar(pos, pSpine, checkDir, 100.0f);
        PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
        if (pf->PositionInside(pos)) {
            V2 vEnd;
            V3 vHitLine[2];
            V3 vEvadePoint;
            bool bHit;
            vEnd[0] = pos[0];
            vEnd[1] = pos[2];
            pf->FindWallIntersection(location, vEnd, 100.0f, vHitLine, vEvadePoint, bHit, 0, false, false);
            if (!bHit) {
                M33 mHead;
                V3 pHead;
                GetIKBoneMatPos(HeadBoneIndex(), mHead, pHead);
                GetRootMatPos(mHead, pHead);
                vsub(dir, pHead, pos);
                dir[1] = 0.0f;
                vnorm(dir);
                return true;
            }
        }
    }
    return false;
}

// 0x0037878c: ZHM3Actor::SetTension (300 bytes)
void ZHM3Actor::SetTension(eInterestlevel l) {
    float fTension = 0.0f;
    switch (l) {
    case eInterestlevel_Neutral:
    case eInterestlevel_Interesting:
        fTension = 0.0f;
        break;
    case eInterestlevel_Strange:
        fTension = 30.0f;
        break;
    case eInterestlevel_Suspicious:
        fTension = 60.0f;
        break;
    case eInterestlevel_Threatening:
        fTension = 100.0f;
        break;
    case eInterestlevel_Dangerous:
        fTension = 100.0f;
        break;
    }
    if (fTension >= 30.0f && m_fTension < 30.0f && flags.bits.m_bWeaponCreated)
        SetVisionRangeAndFOV(m_fAlertVisionRange, m_fAlertFOV);
    bool bScared = fTension >= 30.0f;
    ZActor::flags.bits.m_bIsScared = bScared;
    m_fTension = fTension;
    if (fTension > 10.0f)
        m_bDecayTension = false;
}

// 0x003788b8: ZHM3Actor::GetPosOnPath (312 bytes)
void ZHM3Actor::GetPosOnPath(REF rActor, float fDist, float *vPos) {
    M33 m0;
    V3 v0;
    V3 v1;
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    PF4::ZPath &path = pActor->m_Path;
    float fReqPos = 0.0f;
    bool bReqRelPos = path.GetSize() < 1;
    if (!bReqRelPos) {
        float fTotalPathLength = path.GetCost();
        float fRemaining = pActor->GetBoid()->TotalRemaining();
        float fActorCurPosOnPath = fTotalPathLength - fRemaining;
        if (fDist < 0.0f) {
            if (fActorCurPosOnPath < ZAbs(fDist))
                bReqRelPos = true;
        } else {
            if (fTotalPathLength < fActorCurPosOnPath + fDist)
                bReqRelPos = true;
        }
        if (!bReqRelPos)
            fReqPos = fActorCurPosOnPath + fDist;
    }
    if (bReqRelPos) {
        pActor->GetRootTM(m0, v0);
        v3copy(v1, m0);
        vneg(v1);
        vscalar(v1, fDist);
        vadd(vPos, v0, v1);
    } else {
        path.PositionAtDistance(fReqPos, vPos);
    }
}

// 0x003789f0: ZHM3Actor::PlaySpeech (152 bytes)
SREF ZHM3Actor::PlaySpeech(uint32 lDefinitionIndex, int32 lSoundEvent, bool bUseFilter) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    uint32 lResourceIdx = GetSoundDef().GetSoundFromEnumIndex(lDefinitionIndex);
    if (bUseFilter)
        return PlaySpeechResource(lResourceIdx, lSoundEvent);
    return PlaySpeechResourceNoFilter(lResourceIdx, lSoundEvent);
}

// 0x00378a88: ZHM3Actor::PlaySpeechWithFilter (148 bytes)
SREF ZHM3Actor::PlaySpeechWithFilter(uint32 lDefinitionIndex, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat) {
    SREF rSound = 0;
    if (g_pSysInterface->m_pSoundDll) {
        uint32 lResourceIdentifier = GetSoundDef().GetSoundFromEnumIndex(lDefinitionIndex);
        rSound = PlaySpeechResourceWithFilter(lResourceIdentifier, lSoundEvent, fActorRepeat, fAnyActorRepeat, fPhraseRepeat);
    }
    return rSound;
}

// 0x00378b1c: ZHM3Actor::PlaySpeechResourceNoFilter (112 bytes)
SREF ZHM3Actor::PlaySpeechResourceNoFilter(uint32 lResourceIdentifier, int32 lSoundEvent) {
    SREF sound = ZLNKWHANDS::PlaySpeechResource(lResourceIdentifier, lSoundEvent);
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(sound);
    if (pSource) {
        pSource->SetCone(120.0f, 250.0f);
        pSource->SetOuterConeVolume(-5);
        pSource->SetCutOffFrequency(0.0f);
    }
    return sound;
}

// 0x00378b8c: ZHM3Actor::PlaySpeechResource (52 bytes)
SREF ZHM3Actor::PlaySpeechResource(uint32 lResourceIdentifier, int32 lSoundEvent) {
    return PlaySpeechResourceWithFilter(lResourceIdentifier, lSoundEvent, 1.0f, 0.0f, 0.0f);
}

// 0x00378bc0: ZHM3Actor::PlaySpeechResourceWithFilter (584 bytes)
SREF ZHM3Actor::PlaySpeechResourceWithFilter(uint32 lResourceIdentifier, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat) {
    float fNow = g_pSysInterface->FrameTime;
    if (CanPlayOneliner(fActorRepeat) && g_pSysInterface->FrameTime - m_TimeOfLastAnyActorSpeech >= fAnyActorRepeat) {
        SREF sound = ZLNKWHANDS::PlaySpeechResource(lResourceIdentifier, lSoundEvent);
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(sound);
        if (pSource) {
            uint32 lResourceIdx = pSource->m_rSound;
            ZPackedBase *pPacked = g_pSysInterface->m_pSoundDll->GetPackedObject(lResourceIdx);
            if (pPacked && pPacked->IsSound() && GetHM3GameData()->GetDialogControl()) {
                TIMETYPE timeLastPlayed = GetHM3GameData()->GetDialogControl()->GetLastTimeSoundPlayed(lResourceIdx);
                if (fNow - timeLastPlayed >= fPhraseRepeat || timeLastPlayed == 0.0f) {
                    GetHM3GameData()->GetDialogControl()->SetLastTimeSoundPlayed(lResourceIdx, float(g_pSysInterface->FrameTime));
                    m_TimeOfLastAnyActorSpeech = fNow;
                    m_fTimeSinceLastOneliner = fNow;
                } else {
                    delete pSource;
                }
            }
        }
        return sound;
    }
    return 0;
}

// 0x00378e08: ZHM3Actor::CanPlayOneliner (140 bytes)
bool ZHM3Actor::CanPlayOneliner(float fTimeThreshold) {
    if (IsSpeechPlaying()) {
        return false;
    }
    return g_pSysInterface->FrameTime - m_fTimeSinceLastOneliner >= fTimeThreshold;
}

// 0x00378e94: ZHM3Actor::PlayFootStep (932 bytes)
SREF ZHM3Actor::PlayFootStep(EFootSide eSide) {
    if (!g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->GetOwnerRoom() != GetOwnerRoom()) {
        V3 vDist;
        vreset(vDist);
        pHitman->GetRootPoint(vDist);
        GetLocalPoint(vDist);
        if (ZAbs(vDist[1]) > 200.0f || vlen2(vDist) > 1000000.0f) {
            return ZLNKWHANDS::PlayFootStep(eSide);
        }
    }
    M33 m0;
    V3 p0;
    switch (eSide) {
    case LEFT:
        GetIKBoneMatPos(LToeBoneIndex(), m0, p0);
        EmitFootDustParticle(g_pSysInterface->FrameTime, LToeBoneIndex());
        break;
    case RIGHT:
        GetIKBoneMatPos(RToeBoneIndex(), m0, p0);
        EmitFootDustParticle(g_pSysInterface->FrameTime, RToeBoneIndex());
        break;
    case CENTER:
    default:
        EmitFootDustParticle(g_pSysInterface->FrameTime, -1);
        mcpy(m0, Mat());
        v3copy(p0, Pos());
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
        if (!FootStepEventsEnabled())
            lEvent = 0;
        return m_pBaseGeom->ParentGroup()->AddSound3d(m0, p0, lResourceIdx, lEvent, GetRef(), 0);
    }
    return 0;
}

// 0x00379238: ZHM3Actor::InitMapIcon (128 bytes)
void ZHM3Actor::InitMapIcon(bool bForceShow) {
    if (GetHM3GameData()->GetIngameMap()) {
        SIconInstance icon;
        icon.iIconIndex = GetNormalIcon();
        icon.bVisible = true;
        icon.rGeomObj = GetRef();
        GetHM3GameData()->GetIngameMap()->AddIcon(&icon, bForceShow);
    }
}

// 0x003792b8: ZHM3Actor::StartActionCIARemoved (384 bytes)
void ZHM3Actor::StartActionCIARemoved(ZHM3Actor *pWarden, ZGEOM *pBed, ZGEOM *pCDoor, ZGEOM *pElevDoor, ZGEOM *pCam1, ZGEOM *pCam2, PF4::ZDynamicObstacle *pObstacle) {
    if (CurrentLnkActionId())
        RemoveCurrentLnkAction();
    LookAt(0);
    ZHM3WardenRemovesCIAAgent *pAction = static_cast<ZHM3WardenRemovesCIAAgent *>(CreateLnkAction(ACTORACTION_WardenRemovesCIAAgent));
    Animation::Header *pWardenAnim1 = pWarden->GetAnimHeaderFromHandleName("/_Special/RemoveCIA_01");
    Animation::Header *pWardenAnim2 = pWarden->GetAnimHeaderFromHandleName("/_Special/RemoveCIA_02");
    Animation::Header *pCIAAnim1 = GetAnimHeaderFromHandleName("/_Special/CIA_Removed");
    Animation::Header *pCIAAnim2 = GetAnimHeaderFromHandleName("/_Special/CIA_Removed_02");
    pAction->SetActionAnims(pWardenAnim1, pWardenAnim2, pCIAAnim1, pCIAAnim2);
    pAction->SetActionParams(pWarden, pBed, pCDoor, pElevDoor, pCam1, pCam2, pObstacle);
    RunLnkAction(pAction);
    SetShootIntoGround(false);
}

// 0x00379438: ZHM3Actor::StartActionRepairUtilBox (180 bytes)
void ZHM3Actor::StartActionRepairUtilBox(ZGEOM *pUtilBox) {
    if (CurrentLnkActionId())
        RemoveCurrentLnkAction();
    LookAt(0);
    ZHM3ActorRepairUtilBox *pAction = static_cast<ZHM3ActorRepairUtilBox *>(CreateLnkAction(ACTORACTION_RepairUtilBox));
    pAction->m_pUtilBox = pUtilBox;
    pAction->m_pAnim = GetAnimHeaderFromHandleName("/Hero_Generic/BreakSatBox");
    RunLnkAction(pAction);
}

// 0x003794ec: ZHM3Actor::StartActionMoveChairIfApplicable (164 bytes)
bool ZHM3Actor::StartActionMoveChairIfApplicable(Animation::Header *pAnim, bool bReset) {
    char szDebugText[128];
    ZFurniture *pFurniture = static_cast<ZFurniture *>(m_pChair->FindEvent("Furniture"));
    bool bStarted = false;
    if (pFurniture && pFurniture->GetType() == MOVEABLECHAIR) {
        if ((bReset && pFurniture->GetPulledIn()) || (!bReset && !pFurniture->GetPulledIn())) {
            StartActionMoveChair(pAnim, bReset);
            bStarted = true;
        } else {
            bStarted = false;
        }
    }
    return bStarted;
}

// 0x00379590: ZHM3Actor::StartActionMoveChair (288 bytes)
void ZHM3Actor::StartActionMoveChair(Animation::Header *pAnim, bool bReset) {
    char szDebugText[128];
    ZFurniture *pFurniture = static_cast<ZFurniture *>(m_pChair->FindEvent("Furniture"));
    pFurniture->SetPulledIn(!bReset);
    if (CurrentLnkActionId())
        RemoveCurrentLnkAction();
    LookAt(0);
    StopAllAnims(false);
    ZHM3ActorMoveChair *pAction = static_cast<ZHM3ActorMoveChair *>(CreateLnkAction(ACTORACTION_MoveChair));
    pAction->m_pAnim = pAnim;
    pAction->m_pChair = m_pChair;
    if (bReset) {
        pAction->m_bReset = true;
        vcopy(pAction->m_vChairResetPos, pFurniture->m_vResetPos);
    }
    RunLnkAction(pAction);
}

// 0x003796b0: ZHM3Actor::ActivateRigidBody (572 bytes)
bool ZHM3Actor::ActivateRigidBody(const SRigidBodyVelocity *initVel) {
    ZEventBase *pEvent = m_pBaseGeom->ParentGroup()->AddEvent("ZGEOM_QRigidBody");
    if (!pEvent)
        return false;
    SRigidBodyVelocity sVelocity;
    StopAllAnims(false);
    SetDefaultBones(m_pBoneModify->GetBones(this), GetBoneDefinitions());
    m_pBoneModify->SetPassive(true);
    SetUpdatePosition(false);
    flags2.bits.m_bRigidBodyInUse = true;
    if (initVel) {
        memcpy(&sVelocity, initVel, sizeof(SRigidBodyVelocity));
    } else {
        V3 vrotAxis;
        V3 hmPos;
        V3 up;
        M33 hmMat;
        M33 mRot;
        m_pBaseGeom->ParentGroup()->GetRootTM(sVelocity.m_mOldMat, sVelocity.m_vOldPos);
        up[0] = 0.0f;
        up[2] = 0.0f;
        up[1] = 1.0f;
        GetHM3GameData()->GetHitman()->m_pBaseGeom->ParentGroup()->GetRootTM(hmMat, hmPos);
        vcross(vrotAxis, hmMat, up);
        vnorm(vrotAxis);
        mcpy(sVelocity.m_mMat, sVelocity.m_mOldMat);
        mrotaxis(5.0f, vrotAxis[0], vrotAxis[1], vrotAxis[2], mRot);
        mmmul(sVelocity.m_mMat, mRot);
        CopyV3(sVelocity.m_vPos, sVelocity.m_vOldPos);
        vaddscalar(sVelocity.m_vPos, sVelocity.m_vPos, hmMat, -40.0f);
        sVelocity.m_fTime = 0.018f;
    }
    pEvent->Call(ZEventBase::ROUTCASE_Command, &sVelocity, g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
    return true;
}

// 0x003798ec: ZHM3Actor::MoveHipOutOfGeometry (772 bytes)
void ZHM3Actor::MoveHipOutOfGeometry() {
    long lLinkNum = GetBoneNrFromId(SPINE);
    M33 m0;
    V3 p0;
    V3 s0;
    const ZBone *pBones = m_pBoneModify->GetBones(this);
    const SBoneDefinition *pBoneDefinition = &GetBoneDefinitions()[lLinkNum];
    v3copy(s0, pBoneDefinition->Size);
    mcpy(m0, pBones[lLinkNum]._Mat);
    v3copy(p0, pBones[lLinkNum]._Pos);
    GetRootMatPos(m0, p0);
    if (s0[1] < 10.0f)
        s0[1] = 10.0f;
    V3 c0;
    vreset(c0);
    c0[1] = -(s0[1] * 0.8f);
    vmmul(c0, m0);
    vadd(p0, c0);
    if (g_pSysInterface->m_pEngineData->m_pPathfinder4Data->PositionInside(p0))
        return;
    COLI coli;
    v3copy(coli.lp, m_Entity.GetPosition());
    coli.lp[1] = p0[1];
    vsub(coli.ln, p0, coli.lp);
    if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false))
        return;
    ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
    if (!striwcmp(pGeom->m_pBaseGeom->Name(), "*Rail*"))
        return;
    V3 vActorPos;
    V3 vMoveDir;
    float l;
    GetActorRootTM(m0, vActorPos);
    SetMovePoolWeight(0.0f);
    vsub(vMoveDir, coli.cp, p0);
    l = vnorm(vMoveDir);
    vscalar(vMoveDir, l + 0.05f);
    vadd(vActorPos, vMoveDir);
    MoveToMatPos(m0, vActorPos);
}

// 0x00379bf0: ZHM3Actor::ActivateRagdoll (384 bytes)
bool ZHM3Actor::ActivateRagdoll(bool bActive, bool bTimeOutActive, bool bDrag) {
    if (m_eActorSpecies != eHuman)
        return false;
    if (flags2.bits.m_bDieWithoutRagdollOrAnim)
        return false;
    bool res = ZIKLNKOBJ::ActivateRagdoll(bActive, bTimeOutActive, bDrag);
    if (flags.bits.m_bUseUBRagdoll && res) {
        DisableDrag(false);
        V3 vPos;
        for (int i = 8; i < 16; i++) {
            if (i == 10 || i == 11)
                continue;
            if (m_pBoneModify->GetParticlePos(vPos, i))
                m_pBoneModify->FixParticle(i, vPos);
        }
        m_pBoneModify->ReinitializeSpecialConstraint(0, 2, 8, 0.0f);
        m_pBoneModify->ReinitializeSpecialConstraint(1, 3, 9, 0.0f);
        m_pBoneModify->ReinitializeSpecialConstraint(9, 2, 15, 90.0f);
        m_pBoneModify->ReinitializeSpecialConstraint(11, 3, 14, 90.0f);
        m_pBoneModify->ReinitializeSpecialConstraint(12, 3, 15, 30.0f);
    }
    return res;
}

// 0x00379d70: ZHM3Actor::CreateLnkAction (432 bytes)
ZLnkAction *ZHM3Actor::CreateLnkAction(uint32 lActionId) {
    switch (lActionId) {
    case ACTORACTION_StrangleInElevator:
        return new ZHM3ActorStrangleInElevator(this);
    case ACTORACTION_Punch:
        return new ZHM3ActorPunch(this);
    case ACTORACTION_Pushed:
        return new ZHM3ActorActionPushed(this, 0);
    case ACTORACTION_Bite:
        return new ZHM3ActorBite(this);
    case ACTORACTION_WardenRemovesCIAAgent:
        return new ZHM3WardenRemovesCIAAgent(this);
    case ACTORACTION_RepairUtilBox:
        return new ZHM3ActorRepairUtilBox(this);
    case ACTORACTION_MoveChair:
        return new ZHM3ActorMoveChair(this);
    case ACTORACTION_AttackWithStunGun:
        return new ZHM3ActorAttackWithStunGun(this);
    default:
        return ZLNKWHANDS::CreateLnkAction(lActionId);
    }
}

// 0x00379f20: ZHM3Actor::ShootIntoGroundCallback (72 bytes)
void ZHM3Actor::ShootIntoGroundCallback(SExtendedImpactInfo *pImpact) {
    if (flags.bits.m_bRelayShootIntoGroundCB) {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl)
            pLevelControl->SetShootIntoGroundData(pImpact);
    }
}

// 0x00379f68: ZHM3Actor::DragBody (268 bytes)
void ZHM3Actor::DragBody(ZHM3Actor *pDragTarget) {
    ZGEOM *pOldDragTarget;
    if (m_rDragTarget == 0) {
        if (pDragTarget) {
            pDragTarget->SendCommand(g_pEngineData->RegisterZMsg("MSG_DRAGSTART", 0, 0, 0),
                reinterpret_cast<void *>(GetRef()), 0);
            m_rDragTarget = pDragTarget->GetRef();
        }
    } else {
        pOldDragTarget = ZGEOM::RefToPtr(m_rDragTarget);
        if (pOldDragTarget)
            pOldDragTarget->SendCommand(g_pEngineData->RegisterZMsg("MSG_DRAGEND", 0, 0, 0), 0, 0);
        m_rDragTarget = 0;
        if (pDragTarget)
            DragBody(pDragTarget);
    }
}

// 0x0037a074: ZHM3Actor::IdleLookAt (152 bytes)
void ZHM3Actor::IdleLookAt(REF rLookAt) {
    flags2.bits.m_iLookAtTime = static_cast<int>(g_pSysInterface->FRand(0, 0) * 4.0f + 3.0f);
    ZActor::LookAt(rLookAt);
}

// 0x0037a10c: ZHM3Actor::LookAt (40 bytes)
void ZHM3Actor::LookAt(REF rGeom) {
    flags2.bits.m_iLookAtTime = 0;
    ZActor::LookAt(rGeom);
}

// 0x0037a134: ZHM3Actor::DeterminePathLookAt (80 bytes)
void ZHM3Actor::DeterminePathLookAt(LocomotionInfo *info, float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir) {
    if (m_pScriptUbAnim || m_sActorElevatorInfo.eAEState == AE_INSIDE_ELEVATOR || m_sActorElevatorInfo.eAEState == AE_MOVE_INSIDEELEVATOR || m_sActorElevatorInfo.eAEState == AE_MOVE_OUTSIDEELEVATOR) {
        m_Locomotion.m_LookMode = ZLocomotionState::None;
        m_Locomotion.m_LookAtTarget = 0;
        return;
    }
    ZActor::DeterminePathLookAt(info, vCurPos, vCurDir, vNewPos, vNewDir);
}

// 0x0037a184: ZHM3Actor::CanLookAt (176 bytes)
bool ZHM3Actor::CanLookAt(ZGEOM *geom) const {
    if (IsGeomType<ZPlayer>(geom))
        return ZCheckVisible::m_pCheckVisible->IsObjectVisibleToSeer(this, geom);
    if ((geom->GetObjectId() & m_Mask) == m_Id)
        return static_cast<ZHM3Actor *>(geom)->m_eActorSpecies != eRat;
    return true;
}

// 0x0037a234: ZHM3Actor::IsOnStairs (72 bytes)
bool ZHM3Actor::IsOnStairs() const {
    ZGEOM *pContact = ZGEOM::RefToPtr(GetContactGeom());
    bool bOnStairs = false;
    if (pContact)
        bOnStairs = (pContact->m_pBaseGeom->m_lControl & BASEGEOM_Stairs) != 0;
    return bOnStairs;
}

// 0x0037a27c: ZHM3Actor::CalculateStopDistanceToAvoidObstacle (632 bytes)
float ZHM3Actor::CalculateStopDistanceToAvoidObstacle() {
    PF4::ZPathRequest pathReq;
    PF4::ZPath path;
    pathReq.m_GoOutside = false;
    pathReq.m_Source = &m_Entity.GetLocation();
    pathReq.m_Dest = &GetHM3GameData()->GetHitman()->m_Entity.GetLocation();
    pathReq.m_ActorKeymask = m_iPathfinderDoorKeyMask;
    pathReq.m_Path = &path;
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    float maxDist = vdist(m_Entity.GetPosition(), GetHM3GameData()->GetHitman()->m_Entity.GetPosition());
    V2 target;
    V3 hitline[2];
    V3 dummy;
    bool bHitWall;
    target[0] = pathReq.m_Dest->Position()[0];
    target[1] = pathReq.m_Dest->Position()[2];
    pf->FindWallIntersection(*pathReq.m_Source, target, maxDist, hitline, dummy, bHitWall, 0, false, false);
    if (!bHitWall)
        return 0.0f;
    pf->FindPath(&pathReq);
    bool validPosFound = false;
    int validPosIndx = 0;
    if (path.GetSize() >= 3) {
        for (int i = path.GetSize() - 2; i > 0; i--) {
            V3 pos;
            path.GetPosition(i, pos);
            target[0] = pos[0];
            target[1] = pos[2];
            pf->FindWallIntersection(*pathReq.m_Dest, target, vdist(pos, pathReq.m_Dest->Position()), hitline, dummy, bHitWall, 0, false, false);
            if (bHitWall)
                break;
            validPosIndx = i;
            validPosFound = true;
            if (path.GetAction(validPosIndx) == PF4::PWA_DOOR)
                break;
        }
    }
    if (validPosFound) {
        float fDist = path.GetDistanceFromStart(validPosIndx) - path.GetCost();
        g_pEngineData->m_pPathfinder4Data->FreePath(&path);
        return fDist;
    }
    g_pEngineData->m_pPathfinder4Data->FreePath(&path);
    return 0.0f;
}

// 0x0037a4f4: ZHM3Actor::SetInterruptable (36 bytes)
void ZHM3Actor::SetInterruptable(bool bInterruptable) {
    flags.bits.m_bIsInInterruptableState = bInterruptable;
}

// 0x0037a518: ZHM3Actor::IsInInterruptableState (20 bytes)
bool ZHM3Actor::IsInInterruptableState() {
    return flags.bits.m_bIsInInterruptableState;
}

// 0x0037a52c: ZHM3Actor::SBodyInfo::LoadSave (104 bytes)
void ZHM3Actor::SBodyInfo::LoadSave(ISerializerStream &stream) {
    stream.Exchange("pBody", pBody);
    stream.Exchange("oldPos", oldpos);
    stream.Exchange("bNude", bNude);
}

// 0x0037a594: ZHM3Actor::OnPathFinished (40 bytes)
void ZHM3Actor::OnPathFinished(uint32 lReason) {
    ZActor::OnPathFinished(lReason);
    ResetDoorUse();
}

// 0x0037a5bc: ZHM3Actor::OnPathCanceled (40 bytes)
void ZHM3Actor::OnPathCanceled(PATH_CANCEL_REASONS lReason) {
    ZActor::OnPathCanceled(lReason);
    ResetDoorUse();
}

// 0x0037a5e4: ZHM3Actor::OnPathCanceledLockedDoor (40 bytes)
void ZHM3Actor::OnPathCanceledLockedDoor(uint32 lReason) {
    ZActor::OnPathCanceledLockedDoor(lReason);
    ResetDoorUse();
}

// 0x0037a60c: ZHM3Actor::OnPathError (40 bytes)
void ZHM3Actor::OnPathError(PATH_ERRORS lReason) {
    ZActor::OnPathError(lReason);
    ResetDoorUse();
}

// 0x0037a634: ZHM3Actor::OnNewPath (40 bytes)
void ZHM3Actor::OnNewPath() {
    ZActor::OnNewPath();
    ResetDoorUse();
}

// 0x0037a65c: ZHM3Actor::WantViewPrimHide (48 bytes)
bool ZHM3Actor::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    if (m_bHidePrimFromCamera) {
        return true;
    }
    return ZLNKOBJ::WantViewPrimHide(lLODControl, bFirstPersonCamera);
}

// 0x0037a68c: ZHM3Actor::HandleClothDragActions (732 bytes)
void ZHM3Actor::HandleClothDragActions() {
    if (!flags.bits.m_bTakeClothesActionActive && !flags.bits.m_bDrageActionActive) {
        flags.bits.m_bMovingRagdoll = true;
        return;
    }
    const bool bOrigMovingRagdoll = m_pBoneModify->IsRagdollMoving();
    const bool bAvailableDragdoll = m_pBoneModify->IsDragdollAvailable();
    const bool bMovingRagdoll = bOrigMovingRagdoll && flags.bits.m_bMovingRagdoll;
    flags.bits.m_bMovingRagdoll = bOrigMovingRagdoll;
    if (flags.bits.m_bTakeClothesActionActive) {
        if ((!bAvailableDragdoll && m_pDragPerson) || bMovingRagdoll) {
            if (flags2.bits.m_bClothActionShown && g_pSysInterface->FrameTime >= TIMETYPE(m_fLastClothActionStatusChange + 1.0f)) {
                flags2.bits.m_bClothActionShown = false;
                m_fLastClothActionStatusChange = g_pSysInterface->FrameTime;
            }
        } else if (!flags2.bits.m_bClothActionShown && g_pSysInterface->FrameTime >= TIMETYPE(m_fLastClothActionStatusChange + 1.0f)) {
            flags2.bits.m_bClothActionShown = true;
            m_fLastClothActionStatusChange = g_pSysInterface->FrameTime;
        }
    }
    if (flags.bits.m_bDrageActionActive) {
        if ((!bAvailableDragdoll && m_pDragPerson) || bMovingRagdoll) {
            if (flags2.bits.m_bDragActionShown && g_pSysInterface->FrameTime >= TIMETYPE(m_fLastDragActionStatusChange + 1.0f)) {
                flags2.bits.m_bDragActionShown = false;
                m_fLastDragActionStatusChange = g_pSysInterface->FrameTime;
            }
        } else if (!flags2.bits.m_bDragActionShown && g_pSysInterface->FrameTime >= TIMETYPE(m_fLastDragActionStatusChange + 1.0f)) {
            flags2.bits.m_bDragActionShown = true;
            m_fLastDragActionStatusChange = g_pSysInterface->FrameTime;
        }
    }
}

// 0x0037a968: ZHM3Actor::GetAimAnim (444 bytes)
Animation::Header *ZHM3Actor::GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags) {
    extraFlags = 0;
    *pRecoil = 0;
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon)
        return 0;
    switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER: {
        ZItemWeapon *pLWeapon = GetLHandWeapon();
        if (pLWeapon && pLWeapon->GetWeaponTemplate()->GetWeaponType() == pWeapon->GetWeaponTemplate()->GetWeaponType())
            return GetAnimHeaderFromVariation(m_pAimRHandGuns);
        *pRecoil = GetAnimHeaderFromVariation(m_AnimHandles[eHandlePistolRecoil]);
        return GetAnimHeaderFromVariation(m_AnimHandles[eHandlePistolHold]);
    }
    case WT_SUBMACHINEGUN:
    case WT_MACHINEGUN:
    case WT_RIFLE:
    case WT_PUMPGUN:
    case WT_SHOTGUN: {
        ZHM3ItemTemplateWeapon *wt = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetWeaponTemplate());
        ZAnimVariationHandle ah = wt->Get1stPersonRecoilId();
        if (ah.IsValid())
            *pRecoil = GetAnimHeaderFromVariation(ah);
        ah = wt->Get1stPersonAimId();
        if (ah.IsValid())
            return GetAnimHeaderFromVariation(ah);
        break;
    }
    case WT_ROCKETLAUNCHER:
    case WT_KNIFE:
    case WT_PIANO:
    case WT_OTHER:
    case WT_GRENADE:
        break;
    }
    return 0;
}

// 0x0037ab24: ZHM3Actor::LocalStateIK (1668 bytes)
void ZHM3Actor::LocalStateIK() {
    if (!IsHumanShield()) {
        GetAnimationModel()->m_PelvisPlacement.m_Quat[0] = -2.0f;
        GetAnimationModel()->m_PelvisPlacement.m_Pos[0] = -2.0f;
        m_HumanShieldWeight = 0.0f;
        return;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    Animation::Model *pHitmanModel = pHitman->GetAnimationModel();
    Q4 hmspine;
    V3 pelvisPos;
    V3 tmp;
    M33 spine;
    M33 groundmat;
    V3 groundpos;
    M33 bm;
    V3 bv;
    M33 b1m;
    V3 b1v;
    M33 b2m;
    V3 b2v;
    V3 npel;
    M33 tmpm;
    float f;
    qmul(hmspine, pHitmanModel->m_State->m_Quats[0], pHitmanModel->m_State->m_Quats[1]);
    v3copy(pelvisPos, pHitmanModel->m_State->m_Floats);
    vscalar(pelvisPos, pHitmanModel->m_ScaleInfo.m_HipScale);
    qtran(tmp, pHitmanModel->m_State->m_Quats[0], &pHitmanModel->m_State->m_Floats[3]);
    vadd(pelvisPos, pelvisPos, tmp);
    quattomat(spine, hmspine);
    mreset(groundmat);
    vreset(groundpos);
    pHitman->GetRootTM(groundmat, groundpos);
    mmmul(spine, groundmat);
    vmmul(pelvisPos, groundmat);
    vadd(pelvisPos, pelvisPos, groundpos);
    zmath::vset(&b1m[6], -0.067063659f, 0.0006839526f, 0.99774843f);
    zmath::vset(&b1m[3], 0.44380009f, -0.89560854f, 0.030443957f);
    zmath::vset(&b1m[0], 0.89361292f, 0.44484255f, 0.059759248f);
    zmath::vset(b1v, -1.4117432f, 0.82309866f, 123.60633f);
    zmath::vset(&b2m[6], -0.07443022f, 0.30030841f, 0.95093375f);
    zmath::vset(&b2m[3], 0.53458589f, -0.79296863f, 0.29226482f);
    zmath::vset(&b2m[0], 0.84183019f, 0.53010911f, -0.101519816f);
    zmath::vset(b2v, 8.999283f, -26.476715f, 121.003044f);
    zmath::vset(bv, 10.411026f, -27.299812f, -2.6032867f);
    mmtmul(bm, b2m, b1m);
    vmtmul(bv, b1m);
    float fSwap = bv[1];
    bv[1] = bv[2];
    bv[2] = fSwap;
    tmat(tmpm, bm);
    SwapMatrixRows(tmpm, npel);
    tmat(bm, tmpm);
    SwapMatrixRows(bm, npel);
    vmmul(bv, spine);
    vadd(pelvisPos, pelvisPos, bv);
    mcpy(tmpm, spine);
    mmmul(spine, bm, tmpm);
    GetRootTM(groundmat, groundpos);
    mmtmul(spine, groundmat);
    vsub(pelvisPos, pelvisPos, groundpos);
    vmtmul(pelvisPos, groundmat);
    float destWeight = g_pGameData->GetPlayer(0)->HumanShieldLockSpineToHero() ? 1.0f : 0.0f;
    PullToValue(m_HumanShieldWeight, destWeight, g_pSysInterface->DeltaFrameTime * 1500.0f);
    GetAnimationModel()->m_PelvisPlacementWeight = m_HumanShieldWeight;
    v3copy(GetAnimationModel()->m_PelvisPlacement.m_Pos, pelvisPos);
    mattoquat(hmspine, spine);
    v4copy(GetAnimationModel()->m_PelvisPlacement.m_Quat, hmspine);
    __builtin_memcpy(npel, s_avShieldSpineOffset, sizeof(npel));
    vadd(npel, npel, pelvisPos);
    v3copy(pelvisPos, GetAnimationModel()->m_State->m_Floats);
    vscalar(pelvisPos, GetAnimationModel()->m_ScaleInfo.m_HipScale);
    f = g_HumanShieldPL * m_HumanShieldWeight;
    vscalar(pelvisPos, 1.0f - f);
    vaddscalar(pelvisPos, npel, f);
    vscalar(pelvisPos, 1.0f / GetAnimationModel()->m_ScaleInfo.m_HipScale);
    v3copy(GetAnimationModel()->m_State->m_Floats, pelvisPos);
}

// 0x0037b1a8: ZHM3Actor::GetVisionPos (148 bytes)
void ZHM3Actor::GetVisionPos(float *vPos) const {
    if (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) {
        ZCTRLIKLNKOBJ::GetVisionPos(vPos);
        return;
    }
    if (GetActorState() == ACTORSTATE_AWAKE) {
        ZCTRLIKLNKOBJ::GetVisionPos(vPos);
        return;
    }
    vreset(vPos);
    GetRootPoint(vPos);
    vPos[1] += 20.0f;
}

// 0x0037b23c: __static_initialization_and_destruction_0 (3688 bytes)

// 0x0037c0a4: global constructors keyed to ZHM3Actor::m_MoodBlinkid (28 bytes)

// 0x0037c0c0: global destructors keyed to ZHM3Actor::m_MoodBlinkid (28 bytes)

// 0x00464d68: geom_cast<ZAllocMany> (88 bytes)
template <> ZAllocMany *geom_cast<ZAllocMany>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZAllocMany>(pObj))
        return static_cast<ZAllocMany *>(pObj);
    return 0;
}

// 0x00464dc0: geom_cast<ZParticleEmitter> (88 bytes)
template <> ZParticleEmitter *geom_cast<ZParticleEmitter>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZParticleEmitter>(pObj))
        return static_cast<ZParticleEmitter *>(pObj);
    return 0;
}

// 0x00464e18: ZHM3Actor::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Actor::GetProperties() const {
    return Info;
}

// 0x00464e24: ZHM3Actor::GetObjectId (12 bytes)
TypeID ZHM3Actor::GetObjectId() const {
    return m_Id;
}

// 0x00464e30: ZHM3Actor::GetObjectIdAndMask (28 bytes)
void ZHM3Actor::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00464e4c: ZHM3Actor::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3Actor::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00464e58: ZHM3Actor::InitializeHitpoints (12 bytes)
void ZHM3Actor::InitializeHitpoints(float fHitpoints) {
    m_fHitpoints = fHitpoints;
    m_fStartingHitpoints = fHitpoints;
}

// 0x00464e64: ZHM3Actor::SetHitpoints (8 bytes)
void ZHM3Actor::SetHitpoints(float fHitpoints) {
    m_fHitpoints = fHitpoints;
}

// 0x00464e6c: ZHM3Actor::GetHitpoints (8 bytes)
float ZHM3Actor::GetHitpoints() { return m_fHitpoints; }

// 0x00464e74: ZHM3Actor::WantBloodOnHit (16 bytes)
bool ZHM3Actor::WantBloodOnHit() const {
    return flags2.bits.m_bWantBloodOnHit;
}

// 0x00464e84: ZHM3Actor::IsDragEnabled (20 bytes)
bool ZHM3Actor::IsDragEnabled() const {
    return flags.bits.m_bDrageActionActive;
}

// 0x00464e98: ZHM3Actor::IsWearingClothes (20 bytes)
bool ZHM3Actor::IsWearingClothes() const {
    return flags.bits.m_bWearingClothes;
}

// 0x00464eac: ZHM3Actor::GetHitmanAs (8 bytes)
REF ZHM3Actor::GetHitmanAs() { return m_rHitmanAs; }

// 0x00464eb4: ZHM3Actor::GetActorProperties (8 bytes)
REF ZHM3Actor::GetActorProperties() { return m_rActorProperties; }

// 0x00464ebc: ZHM3Actor::GetAutoAimTarget (20 bytes)
bool ZHM3Actor::GetAutoAimTarget() {
    return flags.bits.m_bIsAutoaimTarget;
}

// 0x00464ed0: ZHM3Actor::SetAutoAimTarget (32 bytes)
void ZHM3Actor::SetAutoAimTarget(bool bOnOff) {
    flags.bits.m_bIsAutoaimTarget = bOnOff;
}

// 0x00464ef0: ZHM3Actor::IsInElevator (8 bytes)
REF ZHM3Actor::IsInElevator() const {
    return m_rContainingElevator;
}

// 0x00464ef8: ZHM3Actor::WantViewPrimHideUnhideRequest (8 bytes)
bool ZHM3Actor::WantViewPrimHideUnhideRequest() const {
    return false;
}

// 0x00464f00: ZGeomValidator<ZHM3Actor>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3Actor>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00464f14: ZFactoryProducer<ZHM3Actor>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3Actor>::Create(ZGEOMCLASSINFO &);

// 0x00464f5c: znew_placement<ZHM3Actor, char const*, ZBaseGeom*> (48 bytes)
template ZHM3Actor *znew_placement<ZHM3Actor, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

