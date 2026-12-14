#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "engine/zstdlib/reftab.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/fysix/rigidbody.h"
#include "engine/geomsbase/zroom.h"
#include "engine/audio/soundengine/sound.h"

TypeID ZLNKWHANDS::m_Id = 0;
float ZLNKWHANDS::m_fDmgMultFace = 15.0f;
float ZLNKWHANDS::m_fDmgMultHead = 10.0f;
float ZLNKWHANDS::m_fDmgMultTorso = 4.0f;
float ZLNKWHANDS::m_fDmgMultDefault = 1.0f;
float ZLNKWHANDS::m_fDmgMultLeftArm = 2.0f;
float ZLNKWHANDS::m_fDmgMultLeftLeg = 2.0f;
float ZLNKWHANDS::m_fDmgMultLeftHand = 1.0f;
float ZLNKWHANDS::m_fDmgMultRightArm = 2.0f;
float ZLNKWHANDS::m_fDmgMultRightLeg = 2.0f;
float ZLNKWHANDS::m_fDmgMultRightHand = 1.0f;
ZMSG ZLNKWHANDS::s_msgCutSequenceEnd = 0;
bool ZLNKWHANDS::bInitializedStaticAnimsZLNKWHANDS = false;

TypeID ZLNKWHANDS::m_Mask = 0;
ZFactoryProducer<ZLNKWHANDS> ZLNKWHANDS_Producer(0x200073,
    ZGEOMCLASSINFO("ZLNKWHANDS", sizeof(ZLNKWHANDS), 0, 0x200073, 0, "ZCTRLIKLNKOBJ",
        ZGeomValidator<ZLNKWHANDS>::SetTypeIDAndMask, &ZLNKWHANDS::m_Id, &ZLNKWHANDS::m_Mask));
ZGEOMCLASSINFO &ZLNKWHANDS::m_OldClassInfo = ZLNKWHANDS_Producer.m_Data;
ZMessageResolver ZLNKWHANDS::m_msgCalcMats("MSG_CALCMATS");
ZMessageResolver ZLNKWHANDS::m_msgDropItem("MSG_DROPITEM");
ZMessageResolver ZLNKWHANDS::m_msgUseItem("MSG_USEITEM");
ZMessageResolver ZLNKWHANDS::m_msgPickupItem("MSG_PICKUPITEM");
ZMessageResolver ZLNKWHANDS::m_msgCanPickupItem("MSG_CANPICKUPITEM");
ZMessageResolver ZLNKWHANDS::m_msgEnterItemRange("MSG_ENTERITEMRANGE");
ZMessageResolver ZLNKWHANDS::m_msgLeaveItemRange("MSG_LEAVEITEMRANGE");
ZMessageResolver ZLNKWHANDS::m_msgReloadWeapon("MSG_RELOADWEAPON");
ZMessageResolver ZLNKWHANDS::m_msgSoundStartet("MSG_SOUNDNOTIFYSTARTED");
ZMessageResolver ZLNKWHANDS::m_msgSoundStopped("MSG_SOUNDNOTIFYSTOPPED");
ZMessageResolver ZLNKWHANDS::m_msgNotifyMetaStreamReady("MSG_SOUNDMETASTREAMREADY");
TAudioPropertyID ZLNKWHANDS::m_MaterialProperty_SoundContact = 0;
TAudioPropertyID ZLNKWHANDS::m_MaterialProperty_SoundMaterial = 0;
ZAnimVariationHandle ZLNKWHANDS::m_pPullGunRight;
ZAnimVariationHandle ZLNKWHANDS::m_pPutItemLeft;
ZAnimVariationHandle ZLNKWHANDS::m_pPutItemRight;
ZAnimVariationHandle ZLNKWHANDS::m_pPutGunLeft;
ZAnimVariationHandle ZLNKWHANDS::m_pPutGunRight;
ZAnimVariationHandle ZLNKWHANDS::m_pDropItemLeft;
ZAnimVariationHandle ZLNKWHANDS::m_pDropItemRight;
ZAnimVariationHandle ZLNKWHANDS::m_pAimRHandGuns;
ZAnimVariationHandle ZLNKWHANDS::m_pListen[2];
ZAnimVariationHandle ZLNKWHANDS::m_pTalk[2];
ZAnimVariationHandle ZLNKWHANDS::m_pChamberGunLeft;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberGunRight;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberRifle;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberShotgun;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberPumpgun;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberRPG;
ZAnimVariationHandle ZLNKWHANDS::m_pChamberGrenade;

// 0x001bded8: ZIKHAND::ZIKHAND (180 bytes)
ZIKHAND::ZIKHAND(uint32 lBoneId) {
    float *offset = m_vItemOffset;
    vsetzero(offset);
    if (lBoneId == LEFT_HAND)
        m_msgInventorySetActive = g_pEngineData->RegisterZMsg("MSG_INVERTORYSETACTIVELEFT", 0, 0, 0);
    else
        m_msgInventorySetActive = g_pEngineData->RegisterZMsg("MSG_INVERTORYSETACTIVERIGHT", 0, 0, 0);
    m_lBoneId = lBoneId;
    m_HandInfo.m_rItem = 0;
    m_HandInfo.m_bIKItemEnabled = false;
}

// 0x001bdf8c: ZIKHAND::GetItemType (100 bytes)
ITEMHANDS ZIKHAND::GetItemType() const {
    ITEMHANDS eHands = IH_NONE;
    ZItem *pItem = GetItem();
    if (pItem) {
        ZItemTemplate *pTemplate = pItem->GetItemTemplate();
        if (pTemplate) {
            eHands = pTemplate->GetItemHands();
        }
    }
    return eHands;
}

// 0x001bdff0: ZIKHAND::SetTarget (152 bytes)
void ZIKHAND::SetTarget(ZIKLNKOBJ *pIkLnkObj, const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack) {
    CallBackAndRemove(pIkLnkObj);
    SetMatPosGeom(m0, p0, 0);
    SetCallBack(pIkLnkObj, CallBack);
    SetTime(fTime, false);
    Enable(true);
}

// 0x001be088: ZIKHAND::PlaceItem (248 bytes)
void ZIKHAND::PlaceItem(ZIKLNKOBJ *pIkLnkObj, ZItem *pItem) {
    M33 mBone;
    V3 vBone;
    V3 vOffset;
    pIkLnkObj->GetIKBoneMatPos(pIkLnkObj->GetBoneNrFromId(m_lBoneId), mBone, vBone);
    pIkLnkObj->GetRootMatPos(mBone, vBone);
    pItem->m_pBaseGeom->ParentGroup()->GetLocalMatPos(mBone, vBone);
    vmmul(vOffset, m_vItemOffset, mBone);
    vadd(vBone, vOffset);
    pItem->Place(mBone, vBone);
}

// 0x001be180: ZIKHAND::AttachItem (380 bytes)
REF ZIKHAND::AttachItem(ZIKLNKOBJ *pIkLnkObj, REF rItem) {
    if (rItem && rItem == m_HandInfo.m_rItem) {
        return rItem;
    }
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (pItem) {
        m_HandInfo.m_bIKItemEnabled = true;
        pItem->SetItemOwner(pIkLnkObj->GetRef(), g_pEngineData->m_pRoot, true, true);
        V3 p0;
        M33 m0;
        pItem->GetMainMatPos(m0, p0, m_lBoneId);
        pIkLnkObj->AttachBaseGeomToBone(pItem->m_pBaseGeom, m_lBoneId, m0, p0);
        pItem->m_pBaseGeom->SetOwnerDraw(true);
    } else {
        pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_HandInfo.m_rItem));
        if (!pItem) {
            return 0;
        }
        pIkLnkObj->DetachBaseGeomFromBone(pItem->m_pBaseGeom, m_lBoneId);
        pItem->m_pBaseGeom->SetOwnerDraw(false);
        PlaceItem(pIkLnkObj, pItem);
        m_HandInfo.m_bIKItemEnabled = false;
        rItem = 0;
    }
    if (rItem) {
        pIkLnkObj->SendCommand(m_msgInventorySetActive, reinterpret_cast<void *>(rItem), 0);
    } else {
        pIkLnkObj->SendCommand(m_msgInventorySetActive, reinterpret_cast<void *>(2), 0);
    }
    REF rOldItem = m_HandInfo.m_rItem;
    m_HandInfo.m_rItem = rItem;
    return rOldItem;
}

// 0x001be2fc: ZIKHAND::Reset (40 bytes)
void ZIKHAND::Reset() {
    ZTARGET::Clear();
    m_HandInfo.m_rItem = 0;
}

// 0x001be324: ZIKHAND::GetItem (44 bytes)
ZItem *ZIKHAND::GetItem() const {
    if (!m_HandInfo.m_bIKItemEnabled) {
        return 0;
    }
    return static_cast<ZItem *>(ZGEOM::RefToPtr(m_HandInfo.m_rItem));
}

// 0x001be350: ZIKHAND::SlipItem (88 bytes)
void ZIKHAND::SlipItem(ZIKLNKOBJ *pIkLnkObj) {
    if (GetItem()) {
        AttachItem(pIkLnkObj, 0);
    }
}

// 0x001be3a8: ZLNKWHANDS::ZLNKWHANDS (444 bytes)
ZLNKWHANDS::ZLNKWHANDS(const char *Name, ZBaseGeom *pBaseGeom)
    : ZCTRLIKLNKOBJ(Name, pBaseGeom), m_bInMotion(false), m_ContactMaterialDescID(1), m_rMaterial(0), m_fRecoil(0.0f), m_pszHitAnim(0), m_LHand(LEFT_HAND), m_RHand(RIGHT_HAND) {
    flags.bits.m_bDialog = false;
    flags.bits.m_bAimDisabled = false;
    float *vOffset = m_LHand.m_vItemOffset;
    zmath::vset(vOffset, 0.0f, -4.0f, 0.0f);
    m_pNearItems = 0;
    s_msgCutSequenceEnd = g_pEngineData->RegisterZMsg("CutSequence_End", 0, 0, 0);
    for (int c = 0; c < 2; c++) {
        m_AttachBones[c].m_Quat[0] = 0.0f;
        m_AttachBones[c].m_Quat[3] = 1.0f;
        m_AttachBones[c].m_Quat[1] = 0.0f;
        m_AttachBones[c].m_Quat[2] = 0.0f;
        m_AttachBones[c].m_MagicNr = -1;
        float fZero = m_AttachBones[c].m_Quat[0];
        float *pPos = m_AttachBones[c].m_Pos;
        pPos[2] = fZero;
        pPos[1] = fZero;
        pPos[0] = fZero;
        m_AttachBones[c].m_Blend = fZero;
    }
    m_MaterialProperty_SoundContact = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("ContactSound");
    m_MaterialProperty_SoundMaterial = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("SoundMaterial");
    EnableFootStepSounds(false);
    EnableFootStepEvents(false);
    SetFootStepEvent(0);
}

// 0x001be720: ZLNKWHANDS::~ZLNKWHANDS (104 bytes)
ZLNKWHANDS::~ZLNKWHANDS() {
    delete m_pNearItems;
    bInitializedStaticAnimsZLNKWHANDS = false;
}

// 0x001be788: ZLNKWHANDS::~ZLNKWHANDS (104 bytes)

// 0x001be7f0: ZLNKWHANDS::~ZLNKWHANDS (108 bytes)

// 0x001be85c: ZLNKWHANDS::ClassInit (132 bytes)
void ZLNKWHANDS::ClassInit() {
    ZIKLNKOBJ::ClassInit();
    if (GetBoneNrFromId(LEFT_HAND_ATTACHER) != -1) {
        m_LHand.m_lBoneId = LEFT_HAND_ATTACHER;
        float *offset = m_LHand.m_vItemOffset;
        vsetzero(offset);
    }
    if (GetBoneNrFromId(RIGHT_HAND_ATTACHER) != -1)
        m_RHand.m_lBoneId = RIGHT_HAND_ATTACHER;
}

// 0x001be8e0: ZLNKWHANDS::StaticReset (12 bytes)
void ZLNKWHANDS::StaticReset() {
    bInitializedStaticAnimsZLNKWHANDS = false;
}

// 0x001be8ec: ZLNKWHANDS::ClassInit2 (20 bytes)
void ZLNKWHANDS::ClassInit2() {
    ZIKLNKOBJ::ClassInit2();
}

// 0x001be900: ZLNKWHANDS::Reset (64 bytes)
void ZLNKWHANDS::Reset() {
    ZIKLNKOBJ::Reset();
    m_AimTarget.Clear();
    m_fRecoil = 0;
    flags.bits.m_bAimInPosition = false;
}

// 0x001be940: ZLNKWHANDS::AddNearItem (156 bytes)
void ZLNKWHANDS::AddNearItem(REF rItem) {
    if (!m_pNearItems)
        m_pNearItems = new REFTAB(4, 0);
    if (ZGEOM::RefToPtr(rItem)->Active())
        m_pNearItems->Add(rItem);
}

// 0x001be9dc: ZLNKWHANDS::OnMoving (64 bytes)
void ZLNKWHANDS::OnMoving() {
    if (GetVisionID() != ZCheckVisible::NOID) {
        m_fLastUpdatedPosition = g_pSysInterface->FrameTime;
        m_bInMotion = 1;
    }
}

// 0x001bea1c: ZLNKWHANDS::GetPoseEffects (308 bytes)
void ZLNKWHANDS::GetPoseEffects(float *poseWeights, int16 *poseIdToIndex) {
    if (!GetPoseAnim())
        return;
    for (int32 nPose = GetPoseAnim()->m_lStartCount; nPose < GetPoseAnim()->m_lCount; nPose++) {
        uint8 poseId = GetPoseAnim()->GetPoseName(nPose);
        float blend = GetPoseAnim()->GetPoseWeight(nPose, g_pSysInterface->RealTime());
        if (blend <= -5.0f || blend >= 5.0f)
            continue;
        if (poseId >= Animation::MaxPoseIDs)
            continue;
        int16 poseIndex = GetAnimationModel()->m_Poses.idToPosLookup()[poseId];
        if (poseIndex == -1)
            continue;
        GetAnimationModel()->m_PoseWeights[poseIndex] = blend * 0.5f;
    }
}

// 0x001beb50: ZLNKWHANDS::OnMoved (64 bytes)
void ZLNKWHANDS::OnMoved() {
    if (GetVisionID() != ZCheckVisible::NOID) {
        ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
        m_bInMotion = 0;
    }
}

// 0x001beb90: ZLNKWHANDS::RemoveNearItem (104 bytes)
void ZLNKWHANDS::RemoveNearItem(REF rItem) {
    if (m_pNearItems && m_pNearItems->Exists(rItem)) {
        m_pNearItems->Remove(rItem);
    }
}

// 0x001bebf8: ZLNKWHANDS::ResetTargets (20 bytes)
void ZLNKWHANDS::ResetTargets() {
    ZIKLNKOBJ::ResetTargets();
}

// 0x001bec0c: ZLNKWHANDS::RemoveTargets (20 bytes)
void ZLNKWHANDS::RemoveTargets() {
    ZIKLNKOBJ::RemoveTargets();
}

// 0x001bec20: ZLNKWHANDS::UpdateTargets (72 bytes)
void ZLNKWHANDS::UpdateTargets() {
    ZIKLNKOBJ::UpdateTargets();
    UpdateAimTarget();
    m_LHand.Update(this);
    m_RHand.Update(this);
}

// 0x001bec68: ZLNKWHANDS::UpdateVisibilityPosition (240 bytes)
void ZLNKWHANDS::UpdateVisibilityPosition() {
    if (m_bInMotion && GetVisionID() != ZCheckVisible::NOID) {
        float fTime = g_pSysInterface->FrameTime;
        if (fTime - m_fLastUpdatedPosition > 0.5f) {
            ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
            m_fLastUpdatedPosition = fTime;
        }
    }
    if (IsInElevator() && GetVisionID() != ZCheckVisible::NOID && ZAbs(GetElevatorDeltaY()) > 0.0f) {
        ZCheckVisible::m_pCheckVisible->UpdateSeeableActor(this);
    }
}

// 0x001bed58: ZLNKWHANDS::UpdateItemActions (12 bytes)
void ZLNKWHANDS::UpdateItemActions() {
    ZDebugBreak();
}

// 0x001bed64: ZLNKWHANDS::AddAction (252 bytes)
void ZLNKWHANDS::AddAction(int32 lAction, REF rItem) {
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    ZLnkAction *pAction;
    switch (lAction) {
    case LNKACTION_GetItem:
        pAction = CreateLnkAction(lAction);
        static_cast<ZActionGetItem *>(pAction)->SetItem(pItem);
        break;
    case LNKACTION_GetItemAlt:
        pAction = CreateLnkAction(lAction);
        static_cast<ZActionGetItem *>(pAction)->SetItem(pItem);
        break;
    case LNKACTION_PickupItem:
        pAction = CreateLnkAction(lAction);
        static_cast<ZActionPickupItem *>(pAction)->SetItem(pItem);
        break;
    case LNKACTION_PickupItemAlt:
        pAction = CreateLnkAction(lAction);
        static_cast<ZActionPickupItem *>(pAction)->SetItem(pItem);
        break;
    case LNKACTION_PutItem:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_PutItemAlt:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_DropItem:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_DropItemAlt:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_SwapItems:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_ReloadWeapon:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_ReloadItem:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_ChamberItem:
        pAction = CreateLnkAction(lAction);
        break;
    case LNKACTION_ChamberItemAlt:
        pAction = CreateLnkAction(lAction);
        break;
    default:
        ZDebugBreak();
        break;
    }
    RunLnkAction(pAction);
}

// 0x001bee60: ZLNKWHANDS::CreateLnkAction (1544 bytes)
ZLnkAction *ZLNKWHANDS::CreateLnkAction(uint32 lActionId) {
    switch (lActionId) {
    case LNKACTION_GetItem:
        return new ZActionGetItem(LNKACTION_GetItem, this, &m_LHand, GetAnimHeaderFromVariation(m_pPullItemRight), GetAnimHeaderFromVariation(m_pPullGunRight), true);
    case LNKACTION_PickupItem:
        return new ZActionPickupItem(LNKACTION_PickupItem, this, &m_LHand, GetAnimHeaderFromVariation(m_pPickupItemLeft));
    case LNKACTION_PickupItemAlt:
        return new ZActionPickupItem(LNKACTION_PickupItemAlt, this, &m_RHand, GetAnimHeaderFromVariation(m_pPickupItemRight));
    case LNKACTION_PutItem:
        return new ZActionPutItem(LNKACTION_PutItem, this, &m_LHand, GetAnimHeaderFromVariation(m_pPutItemLeft), GetAnimHeaderFromVariation(m_pPutGunLeft), true);
    case LNKACTION_PutItemAlt:
        return new ZActionPutItem(LNKACTION_PutItemAlt, this, &m_RHand, GetAnimHeaderFromVariation(m_pPutItemRight), GetAnimHeaderFromVariation(m_pPutGunRight), true);
    case LNKACTION_GetItemAlt:
        return new ZActionGetItem(LNKACTION_GetItemAlt, this, &m_RHand, GetAnimHeaderFromVariation(m_pPullItemRight), GetAnimHeaderFromVariation(m_pPullGunRight), true);
    case LNKACTION_DropItem:
        return new ZActionDropItem(LNKACTION_DropItem, this, &m_LHand, GetAnimHeaderFromVariation(m_pDropItemLeft));
    case LNKACTION_DropItemAlt:
        return new ZActionDropItem(LNKACTION_DropItemAlt, this, &m_RHand, GetAnimHeaderFromVariation(m_pDropItemRight));
    case LNKACTION_SwapItems:
        return new ZActionSwapItems(LNKACTION_SwapItems, this, &m_RHand, &m_LHand, GetAnimHeaderFromVariation(m_pSwapItems));
    case LNKACTION_ReloadWeapon:
        return new ZActionReloadItem(LNKACTION_ReloadWeapon, this, &m_LHand, GetAnimHeaderFromVariation(m_pReloadRevolverLeft), GetAnimHeaderFromVariation(m_pReloadPistolRight), GetAnimHeaderFromVariation(m_pReloadSubMachineGunRight), GetAnimHeaderFromVariation(m_pReloadRifle), GetAnimHeaderFromVariation(m_pReloadShotgun), GetAnimHeaderFromVariation(m_pReloadPumpgun), GetAnimHeaderFromVariation(m_pReloadRPG));
    case LNKACTION_ReloadItem:
        return new ZActionReloadItem(LNKACTION_ReloadItem, this, &m_RHand, GetAnimHeaderFromVariation(m_pReloadRevolverRight), GetAnimHeaderFromVariation(m_pReloadPistolRight), GetAnimHeaderFromVariation(m_pReloadSubMachineGunRight), GetAnimHeaderFromVariation(m_pReloadRifle), GetAnimHeaderFromVariation(m_pReloadShotgun), GetAnimHeaderFromVariation(m_pReloadPumpgun), GetAnimHeaderFromVariation(m_pReloadRPG));
    case LNKACTION_ChamberItem:
        return new ZActionChamberItem(LNKACTION_ChamberItem, this, &m_RHand, GetAnimHeaderFromVariation(m_pChamberGunRight), GetAnimHeaderFromVariation(m_pChamberRifle), GetAnimHeaderFromVariation(m_pChamberShotgun), GetAnimHeaderFromVariation(m_pChamberPumpgun), GetAnimHeaderFromVariation(m_pChamberRPG), GetAnimHeaderFromVariation(m_pChamberGrenade));
    case LNKACTION_ChamberItemAlt:
        return new ZActionChamberItem(LNKACTION_ChamberItemAlt, this, &m_LHand, GetAnimHeaderFromVariation(m_pChamberGunLeft), GetAnimHeaderFromVariation(m_pChamberRifle), GetAnimHeaderFromVariation(m_pChamberShotgun), GetAnimHeaderFromVariation(m_pChamberPumpgun), GetAnimHeaderFromVariation(m_pChamberRPG), GetAnimHeaderFromVariation(m_pChamberGrenade));
    default:
        return ZIKLNKOBJ::CreateLnkAction(lActionId);
    }
}

// 0x001bf468: ZLNKWHANDS::GetLHandItem (24 bytes)
ZItem *ZLNKWHANDS::GetLHandItem() const {
    return m_LHand.GetItem();
}

// 0x001bf480: ZLNKWHANDS::GetRHandItem (24 bytes)
ZItem *ZLNKWHANDS::GetRHandItem() const {
    return m_RHand.GetItem();
}

// 0x001bf498: ZLNKWHANDS::GetRHandWeapon (100 bytes)
ZItemWeapon *ZLNKWHANDS::GetRHandWeapon() const {
    ZItem *pItem = m_RHand.GetItem();
    if (!pItem) {
        return 0;
    }
    return IsGeomType<ZItemWeapon>(pItem) ? static_cast<ZItemWeapon *>(pItem) : 0;
}

// 0x001bf4fc: ZLNKWHANDS::GetLHandWeapon (100 bytes)
ZItemWeapon *ZLNKWHANDS::GetLHandWeapon() const {
    ZItem *pItem = m_LHand.GetItem();
    if (!pItem) {
        return 0;
    }
    return IsGeomType<ZItemWeapon>(pItem) ? static_cast<ZItemWeapon *>(pItem) : 0;
}

// 0x001bf560: ZLNKWHANDS::SetLHandItemState (76 bytes)
void ZLNKWHANDS::SetLHandItemState(ITEMSTATE lState) {
    ZItem *pItem = GetLHandItem();
    if (pItem) {
        pItem->SetState(lState, 0);
    }
}

// 0x001bf5ac: ZLNKWHANDS::SetRHandItemState (76 bytes)
void ZLNKWHANDS::SetRHandItemState(ITEMSTATE lState) {
    ZItem *pItem = GetRHandItem();
    if (pItem) {
        pItem->SetState(lState, 0);
    }
}

// 0x001bf5f8: ZLNKWHANDS::GetLHandItemType (24 bytes)
ITEMHANDS ZLNKWHANDS::GetLHandItemType() const {
    return m_LHand.GetItemType();
}

// 0x001bf610: ZLNKWHANDS::GetRHandItemType (24 bytes)
ITEMHANDS ZLNKWHANDS::GetRHandItemType() const {
    return m_RHand.GetItemType();
}

// 0x001bf628: ZLNKWHANDS::AttachItemToHand (80 bytes)
REF ZLNKWHANDS::AttachItemToHand(ZIKHAND *pHand, REF rItem) {
    if (pHand == &m_LHand) {
        return AttachLHandItem(rItem);
    }
    if (pHand == &m_RHand) {
        return AttachRHandItem(rItem);
    }
    return 0;
}

// 0x001bf678: ZLNKWHANDS::AttachLHandItem (36 bytes)
REF ZLNKWHANDS::AttachLHandItem(REF rItem) {
    return m_LHand.AttachItem(this, rItem);
}

// 0x001bf69c: ZLNKWHANDS::AttachRHandItem (36 bytes)
REF ZLNKWHANDS::AttachRHandItem(REF rItem) {
    return m_RHand.AttachItem(this, rItem);
}

// 0x001bf6c0: ZLNKWHANDS::ForceLHandItem (364 bytes)
void ZLNKWHANDS::ForceLHandItem(ZItem *pZItem, bool bBruteForce) {
    ITEMHANDS lType = GetLHandItemType();
    if (!bBruteForce && lType) {
        if (lType == IH_ONEHANDED) {
            ZItem *pRHandItem = m_RHand.GetItem();
            if (!pRHandItem) {
                return;
            }
            pRHandItem->SetState(IS_HIDE, 0);
            m_RHand.Remove(this, 0.0f, 0);
            m_RHand.AttachItem(this, 0);
            return;
        }
        ZItem *pLHandItem = m_LHand.GetItem();
        if (pLHandItem) {
            m_LHand.Remove(this, 0.0f, 0);
            LetItemFall(pLHandItem);
        }
        return;
    }
    if (!pZItem) {
        AttachLHandItem(0);
    } else {
        REF rItem = pZItem->GetRef();
        AttachLHandItem(rItem);
        pZItem->SetState(IS_NORMAL, 0);
    }
}

// 0x001bf82c: ZLNKWHANDS::ForceRHandItem (408 bytes)
void ZLNKWHANDS::ForceRHandItem(ZItem *pZItem, bool bBruteForce) {
    ITEMHANDS lHand = GetRHandItemType();
    if (pZItem == m_RHand.GetItem()) {
        return;
    }
    if (!bBruteForce && lHand) {
        if (lHand == IH_ONEHANDED) {
            ZItem *pItem = m_RHand.GetItem();
            if (!pItem) {
                return;
            }
            pItem->SetState(IS_HIDE, 0);
            m_RHand.Remove(this, 0.0f, 0);
            m_RHand.AttachItem(this, 0);
        } else {
            ZItem *pItem = m_RHand.GetItem();
            if (!pItem) {
                return;
            }
            m_RHand.Remove(this, 0.0f, 0);
            LetItemFall(pItem);
        }
        return;
    }
    if (!pZItem) {
        AttachRHandItem(0);
    } else {
        REF rItem = pZItem->GetRef();
        AttachRHandItem(rItem);
        pZItem->SetState(IS_NORMAL, 0);
    }
}

// 0x001bf9c4: ZLNKWHANDS::EmptyHands (76 bytes)
void ZLNKWHANDS::EmptyHands() {
    ForceLHandItem(0, false);
    ForceRHandItem(0, false);
}

// 0x001bfa10: ZLNKWHANDS::SlipRHandItem (28 bytes)
void ZLNKWHANDS::SlipRHandItem() {
    m_RHand.SlipItem(this);
}

// 0x001bfa2c: ZLNKWHANDS::SlipLHandItem (28 bytes)
void ZLNKWHANDS::SlipLHandItem() {
    m_LHand.SlipItem(this);
}

// 0x001bfa48: ZLNKWHANDS::DestroyRHandItem (152 bytes)
void ZLNKWHANDS::DestroyRHandItem() {
    ZItem *pItem = GetRHandItem();
    ForceRHandItem(0, true);
    pItem->SetState(IS_NORMAL, 0);
    pItem->SetItemOwner(0, 0, true, true);
    pItem->Delete();
}

// 0x001bfae0: ZLNKWHANDS::DestroyLHandItem (152 bytes)
void ZLNKWHANDS::DestroyLHandItem() {
    ZItem *pItem = GetLHandItem();
    ForceLHandItem(0, true);
    pItem->SetState(IS_NORMAL, 0);
    pItem->SetItemOwner(0, 0, true, true);
    pItem->Delete();
}

// 0x001bfb78: ZLNKWHANDS::SetAimInPosition (32 bytes)
void ZLNKWHANDS::SetAimInPosition(const bool bAimInPosition) {
    flags.bits.m_bAimInPosition = bAimInPosition;
}

// 0x001bfb98: ZLNKWHANDS::CheckRHandFireTarget (404 bytes)
bool ZLNKWHANDS::CheckRHandFireTarget() {
    if (m_RHand.m_HandInfo.m_bIKItemEnabled) {
        ZItemWeapon *pWeapon = GetRHandWeapon();
        if (pWeapon) {
            ZGEOM *pZGeom = pWeapon->GetMuzzleExitPos();
            if (pZGeom) {
                ZGEOM *pTgt = ZGEOM::RefToPtr(m_AimTarget.Geom());
                if (!pTgt) {
                    return false;
                }
                V3 p0;
                V3 p1;
                v3copy(p0, pZGeom->m_pBaseGeom->Pos());
                pWeapon->GetRootPoint(p0);
                vsetzero(p1);
                pTgt->GetRootPoint(p1);
                vsub(p1, p0);
                COLI Coli;
                v3copy(Coli.lp, p0);
                v3copy(Coli.ln, p1);
                g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background, -1, true, false);
                return Coli.ColiRef == m_AimTarget.Geom();
            }
        }
    }
    return false;
}

// 0x001bfd2c: ZLNKWHANDS::GetRHandFireTarget (392 bytes)
REF ZLNKWHANDS::GetRHandFireTarget() {
    if (m_RHand.m_HandInfo.m_bIKItemEnabled) {
        ZItemWeapon *pWeapon = GetRHandWeapon();
        V3 vTarget;
        if (pWeapon && m_AimTarget.GetPos(vTarget)) {
            GetRootPoint(vTarget);
            pWeapon->SetTarget(vTarget);
            ZGEOM *pZGeom = pWeapon->GetMuzzleExitPos();
            if (pZGeom) {
                V3 p0;
                const float *pos = pZGeom->m_pBaseGeom->m_vPos;
                float x = pos[0];
                float y = pos[1];
                float z = pos[2];
                p0[0] = x;
                p0[1] = y;
                p0[2] = z;
                pWeapon->GetRootPoint(p0);
                V3 p1;
                vsub(p1, vTarget, p0);
                vsetlen(p1, 10000.0f);
                COLI Coli;
                v3copy(Coli.lp, p0);
                v3copy(Coli.ln, p1);
                if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background, -1, true, false))
                    return Coli.ColiRef;
            }
        }
    }
    return 0;
}

// 0x001bfeb4: ZLNKWHANDS::CallBackItemAction (12 bytes)
void ZLNKWHANDS::CallBackItemAction() {
    ZDebugBreak();
}

// 0x001bfec0: ZLNKWHANDS::LetItemFall (40 bytes)
void ZLNKWHANDS::LetItemFall(ZItem *pItem) {
    PerformDrop(pItem, true, false);
}

// 0x001bfee8: ZLNKWHANDS::GetAmmoFor (12 bytes)
int32 ZLNKWHANDS::GetAmmoFor(ZItemWeapon *pWeapon) {
    ZDebugBreak();
    return 0;
}

// 0x001bfef4: ZLNKWHANDS::SetAmmoFor (12 bytes)
void ZLNKWHANDS::SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo) {
    ZDebugBreak();
}

// 0x001bff00: ZLNKWHANDS::ReloadItem (220 bytes)
void ZLNKWHANDS::ReloadItem(ZItem *pReloadItem) {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(pReloadItem);
    int32 lAmmo = GetAmmoFor(pWeapon);
    int32 lPerMagazine = pWeapon->GetProjectilesPerMagazine();
    int32 lInMagazine = pWeapon->GetProjectilesInMagazine();
    int32 lFilled = lAmmo + lInMagazine;
    if (lPerMagazine < lFilled) {
        lFilled = lPerMagazine;
    }
    int32 lLoaded = lFilled - lInMagazine;
    SetAmmoFor(pWeapon, lAmmo - lLoaded);
    pWeapon->SetProjectilesInMagazine(lLoaded + lInMagazine);
    pWeapon->SetBulletInChamber(true);
}

// 0x001bffdc: ZLNKWHANDS::SetLHandIKTarget (56 bytes)
void ZLNKWHANDS::SetLHandIKTarget(const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack) {
    m_LHand.SetTarget(this, m0, p0, fTime, CallBack);
}

// 0x001c0014: ZLNKWHANDS::SetRHandIKTarget (56 bytes)
void ZLNKWHANDS::SetRHandIKTarget(const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack) {
    m_RHand.SetTarget(this, m0, p0, fTime, CallBack);
}

// 0x001c004c: ZLNKWHANDS::SetHandTarget (64 bytes)
void ZLNKWHANDS::SetHandTarget(int hand, float *worldPos, float weight) {
    Animation::Model *model = GetAnimationModel();
    hand += Animation::eLeftHand;
    if (model) {
        float x = worldPos[0];
        float y = worldPos[1];
        float z = worldPos[2];
        float *destination = model->m_Targets[hand].m_Pos;
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        model->m_Targets[hand].m_Weight = weight;
    }
}

// 0x001c008c: ZLNKWHANDS::RemoveLHandIKTarget (40 bytes)
void ZLNKWHANDS::RemoveLHandIKTarget(V1 fTime, ZIKCALLBACK CallBack) {
    m_LHand.Remove(this, fTime, CallBack);
}

// 0x001c00b4: ZLNKWHANDS::RemoveRHandIKTarget (40 bytes)
void ZLNKWHANDS::RemoveRHandIKTarget(V1 fTime, ZIKCALLBACK CallBack) {
    m_RHand.Remove(this, fTime, CallBack);
}

// 0x001c00dc: ZLNKWHANDS::RemoveAimTarget (292 bytes)
void ZLNKWHANDS::RemoveAimTarget(V1 fTime, ZIKCALLBACK CallBack) {
    if (flags.bits.m_bAimDisabled) {
        return;
    }
    if (GetBoneControl(RHandBoneIndex()) & ANIMCON_Priority2) {
        fTime = 0.0f;
    }
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (pWeapon) {
        V3 zerovec;
        vsetzero(zerovec);
        pWeapon->SetTarget(zerovec);
    }
    m_AimTarget.SetCallBack(this, CallBack);
    if (fTime == 0.0f) {
        m_AimTarget.SetTime(0.0f, true);
        UpdateAimTarget();
    } else if (!m_AimTarget.Removing()) {
        m_AimTarget.SetTime(fTime, true);
    }
}

// 0x001c0200: ZLNKWHANDS::UpdateAimTarget (1460 bytes)
bool ZLNKWHANDS::UpdateAimTarget() {
    if (!m_AimTarget.IsEnabled()) {
        flags.bits.m_bAimInPosition = false;
        m_fRecoil = 0.0f;
        return false;
    }
    if (m_Active & ACTIVE_AIM_FROZEN) {
        m_fRecoil = 0.0f;
        return flags.bits.m_bAimInPosition;
    }
    V1 fTimePrc = m_AimTarget.GetTimePrc();
    if (fTimePrc == 1.0f) {
        flags.bits.m_bAimInPosition = true;
    }
    V3 vTarget;
    REF rGeom = m_AimTarget.Geom();
    ZGEOM *pZGeom = 0;
    if (rGeom && (pZGeom = ZGEOM::RefToPtr(rGeom)) != 0) {
        vreset(vTarget);
        CalcAimTarget(pZGeom, vTarget, m_AimTarget.BoneId());
        V3 vOffset;
        V1 fAngle = g_pSysInterface->FrameTime * 2.0f;
        zmath::vset(vOffset, fast_cos(fAngle) * 10.0f, fast_sin(fAngle) * 30.0f + 10.0f, 0.0f);
        vmmul(vOffset, pZGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom->m_mMat);
        vadd(vTarget, vOffset);
    } else {
        v3copy(vTarget, m_AimTarget.Pos());
    }
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        pWeapon = GetLHandWeapon();
    }
    if (pWeapon) {
        pWeapon->SetTarget(vTarget);
    }
    Animation::Header *pRecoil;
    uint32 extraFlags;
    Animation::Header *pAnimHeader = GetAimAnim(&pRecoil, extraFlags);
    V1 recoil = 0.0f;
    if (m_fRecoil != 0.0f) {
        ZItemWeapon *pRHandItem = GetRHandWeapon();
        if (pRHandItem) {
            ZItemTemplateWeapon *pRItemTemplate = pRHandItem->GetWeaponTemplate();
            recoil = pRItemTemplate->GetRecoil() * m_fRecoil * 0.1f;
        }
        if (pRecoil) {
            m_fRecoil = m_fRecoil - (g_pSysInterface->DeltaFrameTime * 25.0f) / static_cast<float>(pRecoil->m_Frames - 1);
            if (m_fRecoil < 0.0f) {
                m_fRecoil = 0.0f;
            }
        } else {
            m_fRecoil = m_fRecoil * (1.0f - g_pSysInterface->DeltaFrameTime * 23.999998f);
            if (m_fRecoil < 0.1f) {
                m_fRecoil = 0.0f;
            }
        }
    }
    if (!IsInCutSequence()) {
        V3 p0;
        v3copy(p0, vTarget);
        GetLocalPoint(p0);
        m_pBoneModify->SetAimTarget(fTimePrc, p0);
    }
    if (CurrentLnkActionId() != LNKACTION_ReloadItem && pAnimHeader) {
        int32 slot = 0;
        for (; slot < 4; slot++) {
            if ((GetAnimationModel()->m_ActiveAnims[slot].mode & Animation::ePlayMode) == 0) {
                break;
            }
            if (GetAnimationModel()->m_ActiveAnims[slot].header == pAnimHeader) {
                break;
            }
        }
        if (slot != 4) {
            GetAnimationModel()->m_ActiveAnims[slot].header = pAnimHeader;
            GetAnimationModel()->m_ActiveAnims[slot].frame = 0.0f;
            GetAnimationModel()->m_ActiveAnims[slot].mode = extraFlags | Animation::ePrio1 | Animation::eAimTarget | Animation::eFrame;
            GetAnimationModel()->m_ActiveAnims[slot].blend = m_pBoneModify->GetAimBlendSpeed() * 25.0f;
        }
        GetAnimationModel()->m_Targets[Animation::eLeftHand].m_Aim.m_RecoilVert = 0.0f;
        if (IsGeomType<ZPlayer>(this)) {
            if (!(extraFlags & Animation::eAimNoCamCorection)) {
                M33 m2;
                V3 p2;
                static_cast<ZPlayer *>(this)->GetCameraOrientation(m2, p2);
                vneg(GetAnimationModel()->m_AimDir, m2);
            }
        }
        v3copy(GetAnimationModel()->m_Targets[Animation::eAim].m_Pos, vTarget);
        GetAnimationModel()->m_Targets[Animation::eAim].m_Aim.m_RecoilVert = recoil;
        GetAnimationModel()->m_Targets[Animation::eAim].m_Aim.m_RecoilHorz = 0.0f;
        if (IsFirstPersonCamera()) {
            GetAnimationModel()->m_Targets[Animation::eAim].m_Aim.m_Mode = Animation::eAim1st;
        } else {
            GetAnimationModel()->m_Targets[Animation::eAim].m_Aim.m_Mode = Animation::eAimNormal;
        }
        GetAnimationModel()->m_ActiveAnims[slot].frame = 0.0f;
        if (m_fRecoil != GetAnimationModel()->m_ActiveAnims[slot].frame && pRecoil) {
            GetAnimationModel()->m_ActiveAnims[slot].header = pRecoil;
            GetAnimationModel()->m_ActiveAnims[slot].frame =
                (1.0f - m_fRecoil) * static_cast<float>(pRecoil->m_Frames - 1);
        }
    }
    m_AimTarget.CallBackIfTime(this);
    return flags.bits.m_bAimInPosition;
}

// 0x001c07b4: ZLNKWHANDS::GetAimAnim (284 bytes)
Animation::Header *ZLNKWHANDS::GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags) {
    *pRecoil = 0;
    extraFlags = 0;
    ZItemWeapon *pWeapon = GetRHandWeapon();
    if (!pWeapon) {
        return 0;
    }
    switch (pWeapon->GetWeaponTemplate()->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER: {
        ZItemWeapon *pLWeapon = GetLHandWeapon();
        if (!pLWeapon) {
            break;
        }
        return (pLWeapon->GetWeaponTemplate()->GetWeaponType() != pWeapon->GetWeaponTemplate()->GetWeaponType()) ? 0 : GetAnimHeaderFromVariation(m_pAimRHandGuns);
    }
    case WT_SUBMACHINEGUN:
        return 0;
    case WT_MACHINEGUN:
        return 0;
    case WT_RIFLE:
        return 0;
    case WT_PUMPGUN:
        return 0;
    case WT_SHOTGUN:
        return 0;
    case WT_ROCKETLAUNCHER:
        return 0;
    case WT_KNIFE:
        return 0;
    case WT_PIANO:
        return 0;
    case WT_OTHER:
        return 0;
    case WT_GRENADE:
        return 0;
    }
    return 0;
}

// 0x001c08d0: ZLNKWHANDS::FireShotNotify (48 bytes)
void ZLNKWHANDS::FireShotNotify() {
    if (m_fRecoil < 0.3f) {
        m_fRecoil = 1.0f;
    }
}

// 0x001c0900: ZLNKWHANDS::ClassCommand (2020 bytes)
int32 ZLNKWHANDS::ClassCommand(ZMSG Msg, void *pData) {
    REF rItem = 0;
    ZItem *pZItem = 0;
    ZItemTemplate *pItemTemplate = 0;
    if (Msg != m_msgCalcMats) {
        if (Msg == m_msgDropItem || Msg == m_msgUseItem || Msg == m_msgCanPickupItem || Msg == m_msgPickupItem || Msg == m_msgReloadWeapon) {
            rItem = CComRead(static_cast<CSharedCom *>(pData), "rItem");
            pZItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (pZItem)
                pItemTemplate = pZItem->GetItemTemplate();
            if (Msg == m_msgCanPickupItem)
                static_cast<CSharedCom *>(pData)->SetVal("lGrey", 1);
        }
    }
    if (Msg == m_msgDropItem) {
        ControlDrop(pZItem);
        return 0;
    }
    if (Msg == m_msgUseItem) {
#if defined(OPENBLOOD_TARGET_PS2)
        REFTAB32 *pItems = reinterpret_cast<REFTAB32 *>(static_cast<int32>(CComRead(static_cast<CSharedCom *>(pData), "lItems")));
#else
        REFTAB32 *pItems = reinterpret_cast<REFTAB32 *>(static_cast<REF>(CComRead(static_cast<CSharedCom *>(pData), "lItems")));
#endif
        int32 lType = static_cast<int32>(CComRead(static_cast<CSharedCom *>(pData), "lItemType"));
        if (pItems && pItems->Count()) {
            REF rUseItem1 = pItems->GetRefNr(0);
            REF rUseItem2 = 0;
            if (pItems->Count() == 2)
                rUseItem2 = pItems->GetRefNr(1);
            if (lType == IH_TWOHANDED) {
                if (rUseItem2)
                    ControlUseTwo(rUseItem1, rUseItem2);
                else
                    ControlUseOneExtra(rUseItem1);
            } else {
                ControlUseOneAlone(rUseItem1);
            }
        }
        return 0;
    }
    if (Msg == m_msgEnterItemRange) {
        AddNearItem(reinterpret_cast<REF>(pData));
    } else if (Msg == m_msgLeaveItemRange) {
        RemoveNearItem(reinterpret_cast<REF>(pData));
    }
    if (Msg == m_msgPickupItem || Msg == m_msgCanPickupItem) {
        if (pItemTemplate->GetItemHands() != IH_NONE) {
            M33 m0;
            M33 m1;
            V3 p0;
            V3 p1;
            V3 v0;
            pZItem->GetRootTM(m0, p0);
            GetIKBoneMatPos(PelvisBoneIndex(), m1, p1);
            GetRootMatPos(m1, p1);
            vsub(v0, p0, p1);
            if (ZAbs(v0[1]) < 200.0f) {
                v0[1] = 0.0f;
                if (Msg == m_msgCanPickupItem && vlen2(v0) < 6400.0f) {
                    if (Msg == m_msgCanPickupItem)
                        static_cast<CSharedCom *>(pData)->SetVal("lGrey", 0);
                } else {
                    HANDSPICKUP lResBoth = ControlPickup(pZItem);
                    if (lResBoth) {
                        ZGEOM *pItemOwner = pZItem->GetItemOwner();
                        if (pItemOwner) {
                            if (IsGeomType<ZActor>(pItemOwner)) {
                                ZActor::ACTORSTATE s = static_cast<ZActor *>(pItemOwner)->GetActorState();
                                if (s == ZActor::ACTORSTATE_DEAD || s == ZActor::ACTORSTATE_UNCONSCIOUS || s == ZActor::ACTORSTATE_SLEEPING) {
                                    pZItem->SetItemOwner(0, 0, true, true);
                                    pZItem->SetState(IS_HIDE, 0);
                                }
                            }
                        }
                    }
                    if (lResBoth == BP_RIGHT_SWAP) {
                        AddAction(LNKACTION_PickupItemAlt, rItem);
                        AddAction(LNKACTION_SwapItems, 0);
                    } else if (lResBoth == BP_LEFT) {
                        AddAction(LNKACTION_PickupItem, rItem);
                    } else if (lResBoth == BP_RIGHT) {
                        AddAction(LNKACTION_PickupItemAlt, rItem);
                    } else if (lResBoth == BP_LEFTRIGHT) {
                        if (v0[0] > 0.0f)
                            AddAction(LNKACTION_PickupItem, rItem);
                        else
                            AddAction(LNKACTION_PickupItemAlt, rItem);
                    } else if (lResBoth == BP_LEFT_HIDE) {
                        AddAction(LNKACTION_PickupItem, rItem);
                        AddAction(LNKACTION_PutItem, 0);
                    } else if (lResBoth == BP_RIGHT_HIDE) {
                        ZItem *pRemItem = GetRHandItem();
                        if (pRemItem)
                            AddAction(LNKACTION_PutItemAlt, 0);
                        AddAction(LNKACTION_PickupItemAlt, rItem);
                        AddAction(LNKACTION_PutItemAlt, 0);
                        if (pRemItem)
                            AddAction(LNKACTION_GetItemAlt, pRemItem->GetRef());
                    } else if (lResBoth == BP_RIGHT_HIDE_NOUESOLD) {
                        AddAction(LNKACTION_PickupItemAlt, rItem);
                        AddAction(LNKACTION_PutItemAlt, 0);
                    }
                }
            }
        }
    }
    if (Msg == s_msgCutSequenceEnd) {
        if (m_rCutSequence == reinterpret_cast<REF>(pData)) {
            if (GetLHandItem())
                GetLHandItem()->Hide(false);
        }
    } else if (Msg == m_msgNotifyMetaStreamReady) {
        SSourceStarted *pMsg = static_cast<SSourceStarted *>(pData);
        if (g_pSysInterface->m_pSoundDll) {
            ZSoundObject *pSnd = g_pEngineData->SRefToPtr(pMsg->rObject);
            if (pSnd && pSnd->GetPoseData() && !memcmp(pSnd->GetPoseData(), "LIP", sizeof("LIP") - 1)) {
                int32 iPitch = pSnd->GetPitch();
                if (pSnd->GetGroup())
                    iPitch = static_cast<int32>(pSnd->GetPitch() + pSnd->GetGroup()->GetPitch());
                float fTimeMultiplier = 1.0f / g_pSysInterface->m_pSoundDll->GetPitchChange(iPitch);
                ZPoseAnim *pPoseAnim = ActivatePoseAnim(pSnd->GetPoseData(), pSnd->GetTimeLeft(), pMsg->rObject, fTimeMultiplier);
                if (pPoseAnim)
                    pPoseAnim->GetExpressionID();
            }
        }
    } else if (Msg == m_msgSoundStopped) {
        SSndMsg *pMsg = static_cast<SSndMsg *>(pData);
        if (g_pSysInterface->m_pSoundDll) {
            if (g_pEngineData->SRefToPtr(pMsg->rObject))
                StopPoseAnim(pMsg->rObject, false);
        }
    } else if (Msg == m_msgReloadWeapon) {
        Reload(pZItem);
    }
    if (!pItemTemplate)
        ZGEOM::ClassCommand(Msg, pData);
    return 0;
}

// 0x001c10e4: ZLNKWHANDS::ControlPickup (588 bytes)
HANDSPICKUP ZLNKWHANDS::ControlPickup(ZItem *pPickupItem) {
    if (CurrentLnkActionId() == LNKACTION_PickupItemAlt)
        return BP_NONE;
    if (CurrentLnkActionId() == LNKACTION_PickupItem)
        return BP_NONE;
    pPickupItem->GetItemTemplate();
    if (IsGeomType<ZItemContainer>(pPickupItem)) {
        if (CurrentLnkActionId() == LNKACTION_PickupItem)
            return BP_NONE;
        ZItem *pLHandItem = GetLHandItem();
        if (pLHandItem) {
            if (pLHandItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                if (CurrentLnkActionId() != LNKACTION_PutItem) {
                    AddAction(LNKACTION_PutItem, 0);
                    return BP_LEFT;
                }
            } else if (CurrentLnkActionId() != LNKACTION_DropItem) {
                AddAction(LNKACTION_DropItem, 0);
                return BP_LEFT;
            }
            return BP_NONE;
        }
        return BP_LEFT;
    }
    if (CurrentLnkActionId() != LNKACTION_PickupItemAlt)
        return BP_NONE;
    ZItem *pRHandItem = GetRHandItem();
    if (pRHandItem) {
        if (pRHandItem->GetItemTemplate()->GetItemHands() == IH_TWOHANDED) {
            if (CurrentLnkActionId() != LNKACTION_DropItemAlt) {
                AddAction(LNKACTION_DropItemAlt, 0);
                return BP_RIGHT;
            }
        } else {
            if (pRHandItem->GetItemTemplate()->GetItemSize() != ITEMSIZE_SMALL)
                return BP_RIGHT;
            if (CurrentLnkActionId() != LNKACTION_PutItemAlt) {
                AddAction(LNKACTION_PutItemAlt, 0);
                return BP_RIGHT;
            }
        }
        return BP_NONE;
    }
    return BP_RIGHT;
}

// 0x001c1330: ZLNKWHANDS::ModifyPickupAction (8 bytes)
void ZLNKWHANDS::ModifyPickupAction(ITEMHANDS &lLHand, ITEMHANDS &lRHand, ITEMHANDS &lPHand, ZItemTemplate *pItemTemplate) const {}

// 0x001c1338: ZLNKWHANDS::ControlUseTwo (12 bytes)
void ZLNKWHANDS::ControlUseTwo(REF rUseItem1, REF rUseItem2) {
    ZDebugBreak();
}

// 0x001c1344: ZLNKWHANDS::ControlUseOneExtra (12 bytes)
void ZLNKWHANDS::ControlUseOneExtra(REF rUseItem) {
    ZDebugBreak();
}

// 0x001c1350: ZLNKWHANDS::ControlUseOneAlone (340 bytes)
void ZLNKWHANDS::ControlUseOneAlone(REF rUseItem) {
    ZItem *useItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rUseItem));
    ZItem *rightItem = GetRHandItem();
    ZItem *leftItem = GetLHandItem();
    if (useItem == rightItem)
        return;
    if (useItem && useItem == leftItem) {
        AddAction(LNKACTION_SwapItems, 0);
        return;
    }
    if (rightItem) {
        if (rightItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL)
            AddAction(LNKACTION_PutItemAlt, 0);
        else if (rightItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED && !leftItem)
            AddAction(LNKACTION_SwapItems, 0);
        else
            AddAction(LNKACTION_DropItemAlt, 0);
    }
    if (rUseItem)
        AddAction(LNKACTION_GetItemAlt, rUseItem);
}

// 0x001c14a4: ZLNKWHANDS::ControlDrop (220 bytes)
void ZLNKWHANDS::ControlDrop(ZItem *pUseItem) {
    if (pUseItem) {
        pUseItem->GetRef();
        ZItem *pLHandItem = GetLHandItem();
        ZItem *pRHandItem = GetRHandItem();
        if (pLHandItem == pUseItem) {
            if (CurrentLnkActionId() != LNKACTION_DropItem)
                AddAction(LNKACTION_DropItem, 0);
        } else if (pRHandItem == pUseItem) {
            if (CurrentLnkActionId() != LNKACTION_DropItemAlt)
                AddAction(LNKACTION_DropItemAlt, 0);
        }
    } else {
        if (CurrentLnkActionId() != LNKACTION_DropItemAlt)
            AddAction(LNKACTION_DropItemAlt, 0);
    }
}

// 0x001c1580: CreateAAColiBox (740 bytes)
void CreateAAColiBox(float *m0, float *v0, float *m1, float *v1, float *size, float *vCen, float *vSize) {
    V3 BoxVertices[8];
    V3 BoxVertices2[8];
    V3 vMin;
    V3 vMax;
    V3 vVertMin;
    V3 vVertMax;
    int i;

    v3copy(vMin, v0);
    vmin(vMin, v1);
    v3copy(vMax, v0);
    vmax(vMax, v1);
    zmath::vset(BoxVertices[0], size[0], size[1], size[2]);
    zmath::vset(BoxVertices[1], size[0], size[1], -size[2]);
    zmath::vset(BoxVertices[2], -size[0], size[1], size[2]);
    zmath::vset(BoxVertices[3], -size[0], size[1], -size[2]);
    zmath::vset(BoxVertices[4], size[0], -size[1], size[2]);
    zmath::vset(BoxVertices[5], size[0], -size[1], -size[2]);
    zmath::vset(BoxVertices[6], -size[0], -size[1], size[2]);
    zmath::vset(BoxVertices[7], -size[0], -size[1], -size[2]);
    memcpy(BoxVertices2, BoxVertices, sizeof(BoxVertices));
    for (i = 0; i < 8; i++)
        vmmul(BoxVertices[i], BoxVertices[i], m0);
    for (i = 0; i < 8; i++)
        vmmul(BoxVertices2[i], BoxVertices[i], m1);
    v3copy(vVertMin, BoxVertices[0]);
    for (i = 1; i < 8; i++)
        vmin(vVertMin, BoxVertices[i]);
    v3copy(vVertMax, BoxVertices2[0]);
    for (i = 1; i < 8; i++)
        vmax(vVertMax, BoxVertices2[i]);
    vadd(vMin, vVertMin);
    vadd(vMax, vVertMax);
    vsub(vSize, vMax, vMin);
    vscalar(vSize, 0.5f);
    vadd(vCen, vMin, vSize);
}

// 0x001c1864: ZLNKWHANDS::PerformDrop (1504 bytes)
void ZLNKWHANDS::PerformDrop(ZItem *pItem, bool bAddRigidBody, bool bSilent) {
    M33 m0;
    M33 m1;
    M33 m2;
    V3 p0;
    V3 p1;
    V3 p2;
    V1 fLastGoodTime = 0.0f;
    V3 vCen;
    char Data[51200];
    ZCollisionBox *pCollisionBox;
    V3 vSize;
    M33 m;
    ZItemTemplate *pItemTemplate;
    uint32 Material[1];

    pItem->SetState(IS_NORMAL, 0);
    pItem->BaseGeom()->CalcMaxMin();
    pItem->GetItemRootTM(m0, p0);
    vmmul(p1, pItem->m_pBaseGeom->m_vCen, m0);
    vadd(p0, p0, p1);
    GetRootCenter(m1, p1);
    v3copy(vCen, &m1[0]);
    v3copy(&m1[0], &m1[3]);
    vcpy(&m1[3], vCen);
    v3copy(vCen, &m1[6]);
    v3copy(&m1[6], &m1[0]);
    vcpy(&m1[0], vCen);
    mcpy(m2, m1);
    v3copy(p2, p1);
    pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
    CreateAAColiBox(m1, p1, m0, p0, pItem->m_pBaseGeom->m_vSize, vCen, vSize);
    mreset(m);
    pCollisionBox->SetBox(m, vCen, vSize);
    pCollisionBox->GetStrips(COLIMASK_Sight);
    for (V1 fTime = 0.1f; fTime <= 1.0f; fTime += 0.1f) {
        mpul(m2, m1, m0, fTime);
        vpul(p2, p1, p0, fTime);
        if (pCollisionBox->CheckBoxCollision(m2, p2, pItem->m_pBaseGeom->m_vSize))
            break;
        fLastGoodTime = fTime;
    }
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    mpul(m0, m1, m0, fLastGoodTime);
    vpul(p0, p1, p0, fLastGoodTime);
    pItem->SetItemOwner(0, GetOwner(false), true, true);
    vmmul(p1, pItem->m_pBaseGeom->m_vCen, m0);
    vsub(p0, p0, p1);
    pItem->SetRootTM(m0, p0);
    ZGEOM::RefToPtr(GetContactGeom());
    pItemTemplate = pItem->GetItemTemplate();
    if (pItemTemplate)
        Material[0] = pItemTemplate->GetMaterial();
    if (bAddRigidBody) {
        ZEventBase *pEvent = static_cast<ZEventBase *>(pItem->AddEvent("ZGEOM_QRigidBody"));
        if (pEvent) {
            if (pItemTemplate)
                pEvent->Call(ZEventBase::ROUTCASE_Command, Material,
                    g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
            bool bSendImpactEvent[1];
            bSendImpactEvent[0] = pItem->GetItemTemplate()->GetSendImpactEvent();
            if (!bSendImpactEvent[0])
                pEvent->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent,
                    g_pEngineData->RegisterZMsg("SendImpactEvent", 0, 0, 0));
            SRigidBodyVelocity sVelocity;
            V3 vrnd;
            M33 mRot;
            static_cast<CRigidBody *>(pEvent)->m_bDoNotAddSoundEvent = bSilent;
            pItem->GetRootTM(sVelocity.m_mOldMat, sVelocity.m_vOldPos);
            mcpy(sVelocity.m_mMat, sVelocity.m_mOldMat);
            vrand(vrnd);
            mrotaxis(5.0f, vrnd[0], vrnd[1], vrnd[2], mRot);
            mmmul(sVelocity.m_mMat, mRot);
            v3copy(sVelocity.m_vPos, sVelocity.m_vOldPos);
            sVelocity.m_fTime = 0.018f;
            pEvent->Call(ZEventBase::ROUTCASE_Command, &sVelocity,
                g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
        }
    }
}

// 0x001c1e44: ZLNKWHANDS::GetPickupAction (12 bytes)
int32 ZLNKWHANDS::GetPickupAction(HANDPICKUP &lResLHand, HANDPICKUP &lResRHand, HANDSPICKUP &lResBoth, ITEMHANDS lLHand, ITEMHANDS lRHand, ITEMHANDS lPickup, bool bPickupFit) const {
    ZDebugBreak();
    return 0;
}

// 0x001c1e50: ZLNKWHANDS::UseItem (200 bytes)
void ZLNKWHANDS::UseItem(ZItem *pZItem, int32 lType) {
    CCom Com;
    REFTAB32 Items;
    if (pZItem)
        Items.Add(pZItem->GetRef());
    else
        Items.Add(0);
#if defined(OPENBLOOD_TARGET_PS2)
    Com.SetVal("lItems", reinterpret_cast<int32>(&Items));
#else
    REFTAB32 *pItems = &Items;
    Com.CSharedCom::AddValOfType("lItems", CCOM_FORMAT_int32, CCOM_TYPE_INT32, reinterpret_cast<const char *>(&pItems), sizeof(pItems));
#endif
    Com.SetVal("lItemType", lType);
    ClassCommand(static_cast<ZMSG>(m_msgUseItem.m_MessageID), &Com);
}

// 0x001c1f18: ZLNKWHANDS::DropItem (116 bytes)
void ZLNKWHANDS::DropItem(ZItem *pZItem) {
    CCom Com;
    Com.SetVal("rItem", static_cast<int32>(pZItem->GetRef()));
    ClassCommand(static_cast<ZMSG>(m_msgDropItem.m_MessageID), &Com);
}

// 0x001c1f8c: ZLNKWHANDS::PickupItem (116 bytes)
void ZLNKWHANDS::PickupItem(ZItem *pZItem) {
    CCom Com;
    Com.SetVal("rItem", static_cast<int32>(pZItem->GetRef()));
    ClassCommand(static_cast<ZMSG>(m_msgPickupItem.m_MessageID), &Com);
}

// 0x001c2000: ZLNKWHANDS::Reload (224 bytes)
void ZLNKWHANDS::Reload(ZItem *pZItem) {
    if (GetAmmoFor(static_cast<ZItemWeapon *>(pZItem))) {
        if (pZItem == GetRHandItem()) {
            if (CurrentLnkActionId() != LNKACTION_ReloadItem)
                AddAction(LNKACTION_ReloadItem, pZItem->GetRef());
        } else if (pZItem == GetLHandItem()) {
            if (CurrentLnkActionId() != LNKACTION_ReloadWeapon)
                AddAction(LNKACTION_ReloadWeapon, pZItem->GetRef());
        }
    }
}

// 0x001c20e0: ZLNKWHANDS::Chamber (200 bytes)
void ZLNKWHANDS::Chamber(ZItem *pZItem) {
    if (pZItem == GetRHandItem()) {
        if (CurrentLnkActionId() != LNKACTION_ChamberItem)
            AddAction(LNKACTION_ChamberItem, pZItem->GetRef());
    } else if (pZItem == GetLHandItem()) {
        if (CurrentLnkActionId() != LNKACTION_ChamberItemAlt)
            AddAction(LNKACTION_ChamberItemAlt, pZItem->GetRef());
    }
}

// 0x001c21a8: ZLNKWHANDS::CalcAnimRemapNames (752 bytes)
void ZLNKWHANDS::CalcAnimRemapNames() {
    if (!bInitializedStaticAnimsZLNKWHANDS) {
        m_pPullGunRight = GetAnimVariationHandle("/Weapon/PullGun_Right");
        m_pAimRHandGuns = GetAnimVariationHandle("/FirstPerson/UB_1P_Hold_Dual_HardB");
        m_pPutItemLeft = GetAnimVariationHandle("/Weapon/PutGun_Left");
        m_pPutItemRight = GetAnimVariationHandle("/Weapon/PutGun_Right");
        m_pPutGunLeft = GetAnimVariationHandle("/Weapon/PutGun_Left");
        m_pPutGunRight = GetAnimVariationHandle("/Weapon/PutGun_Right");
        m_pDropItemLeft = GetAnimVariationHandle("/PickPut/UB_DropItem_Left");
        m_pDropItemRight = GetAnimVariationHandle("/PickPut/UB_DropItem_Right");
        m_pChamberGunLeft = GetAnimVariationHandle("/Reload/Gun_OneHand");
        m_pChamberGunRight = GetAnimVariationHandle("/Reload/Gun_OneHand");
        m_pListen[0] = GetAnimVariationHandle("/Talk_Listen/Listen_01");
        m_pListen[1] = GetAnimVariationHandle("/Talk_Listen/Listen_02");
        m_pTalk[0] = GetAnimVariationHandle("/Talk_Listen/Talk_01");
        m_pTalk[1] = GetAnimVariationHandle("/Talk_Listen/Talk_02");

        ZAnimVariationHandle pDefaultTalk;
        ZAnimVariationHandle pDefaultListen;
        pDefaultTalk = m_pTalk[0];
        pDefaultListen = m_pListen[0];
        if (!pDefaultTalk.IsValid())
            pDefaultTalk = pDefaultListen;
        else if (!pDefaultListen.IsValid())
            pDefaultListen = pDefaultTalk;
        if (!m_pTalk[0].IsValid())
            m_pTalk[0] = pDefaultTalk;
        if (!m_pTalk[1].IsValid())
            m_pTalk[1] = pDefaultTalk;
        if (!m_pListen[0].IsValid())
            m_pListen[0] = pDefaultListen;
        if (!m_pListen[1].IsValid())
            m_pListen[1] = pDefaultListen;
        bInitializedStaticAnimsZLNKWHANDS = true;
    }

    m_pPickupItemLeft = GetAnimVariationHandle("/PickPut/Left");
    m_pPickupItemRight = GetAnimVariationHandle("/PickPut/Right");
    m_pPullItemRight = GetAnimVariationHandle("/Weapon/PullGun_Right");
    m_pReloadRevolverLeft = GetAnimVariationHandle("/Reload/Magnum");
    m_pReloadRevolverRight = GetAnimVariationHandle("/Reload/Magnum");
    m_pReloadPistolRight = GetAnimVariationHandle("/Reload/Hardballer");
    m_pReloadSubMachineGunRight = GetAnimVariationHandle("/Reload/Mp5");
    m_pReloadRifle = GetAnimVariationHandle("/Reload/Rifle_AK");
    m_pReloadShotgun = GetAnimVariationHandle("/Reload/Buckmark");
    m_pReloadPumpgun = GetAnimVariationHandle("/Reload/Ruger");
    m_pReloadGunOneHand = GetAnimVariationHandle("/Reload/Gun_OneHand");
}

// 0x001c2498: ZLNKWHANDS::SetAimTarget (52 bytes)
void ZLNKWHANDS::SetAimTarget(const float *p0, V1 fTime, ZIKCALLBACK CallBack) {
    SetAimTarget(0, p0, fTime, CallBack, 4);
}

// 0x001c24cc: ZLNKWHANDS::SetAimTarget (432 bytes)
void ZLNKWHANDS::SetAimTarget(REF rGeom, const float *p0, V1 fTime, ZIKCALLBACK CallBack, int32 lBoneId) {
    if (flags.bits.m_bAimDisabled)
        return;
    m_pBoneModify->SetAimBlendSpeed(fTime);
    if (IsAiming() && rGeom && m_AimTarget.Geom() == rGeom) {
        m_Active &= ~ACTIVE_AIM_FROZEN;
        return;
    }
    V3 p;
    float x = p0[0];
    float y = p0[1];
    float z = p0[2];
    p[0] = x;
    p[1] = y;
    p[2] = z;
    GetRootPoint(p);
    m_Active &= ~ACTIVE_AIM_FROZEN;
    m_AimTarget.SetMatPosGeom(0, p, rGeom);
    m_AimTarget.SetBoneId(lBoneId);
    m_AimTarget.SetCallBack(this, CallBack);
    if (!m_AimTarget.IsEnabled())
        m_AimTarget.SetTime(fTime, false);
    if (!m_AimTarget.IsEnabled() || m_AimTarget.Removing() || rGeom) {
        if (m_AimTarget.GetTimePrc() != 1.0f)
            m_AimTarget.SetTime(fTime, false);
    }
    m_AimTarget.Enable(true);
}

// 0x001c267c: ZLNKWHANDS::FreezeAimTarget (60 bytes)
void ZLNKWHANDS::FreezeAimTarget() {
    if (m_AimTarget.IsEnabled()) {
        m_Active |= ACTIVE_AIM_FROZEN;
    }
}

// 0x001c26b8: ZLNKWHANDS::DisableAim (72 bytes)
void ZLNKWHANDS::DisableAim() {
    RemoveAimTarget(0.0f, 0);
    flags.bits.m_bAimDisabled = true;
}

// 0x001c2700: ZLNKWHANDS::EnableAim (20 bytes)
void ZLNKWHANDS::EnableAim() {
    flags.bits.m_bAimDisabled = false;
}

// 0x001c2714: ZLNKWHANDS::GetAimTarget (196 bytes)
bool ZLNKWHANDS::GetAimTarget(float *vTarget) {
    REF rAimGeom = m_AimTarget.Geom();
    if (rAimGeom) {
        ZGEOM *pAimGeom = ZGEOM::RefToPtr(rAimGeom);
        if (pAimGeom) {
            CalcAimTarget(pAimGeom, vTarget, m_AimTarget.BoneId());
            return true;
        }
    }
    const float *vAimPosition = m_AimTarget.Pos();
    if (vAimPosition) {
        float x = vAimPosition[0];
        float y = vAimPosition[1];
        float z = vAimPosition[2];
        vTarget[0] = x;
        vTarget[1] = y;
        vTarget[2] = z;
        GetRootPoint(vTarget);
        return true;
    }
    return false;
}

// 0x001c27d8: ZLNKWHANDS::GetAimTarget (52 bytes)
bool ZLNKWHANDS::GetAimTarget(REF *prTarget) const {
    *prTarget = m_AimTarget.Geom();
    return *prTarget != 0;
}

// 0x001c280c: ZLNKWHANDS::CalcAimTarget (300 bytes)
void ZLNKWHANDS::CalcAimTarget(ZGEOM *pZGeom, float *vTarget, int32 iBodyPart) {
    ZIKLNKOBJ *pIkLnkObj = static_cast<ZIKLNKOBJ *>(pZGeom);
    M33 m1;
    V3 p1;
    if (IsGeomType<ZIKLNKOBJ>(pZGeom)) {
        if (!pIkLnkObj->GetIKBoneMatPos(pIkLnkObj->GetBoneNrFromId(iBodyPart), m1, p1)) {
            pIkLnkObj->GetFocusMatPos(m1, p1);
            p1[1] += 30.0f;
        }
        pIkLnkObj->GetRootMatPos(m1, p1);
        vmmul(vTarget, m1);
        vadd(vTarget, p1);
    } else {
        pZGeom->GetRootPoint(vTarget);
    }
}

// 0x001c2938: ZLNKWHANDS::GetAnimNameFromCollision (708 bytes)
const char *ZLNKWHANDS::GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, ZItemTemplateWeapon *pITW) {
    int32 iWeaponType = WT_PISTOL;
    if (pITW)
        iWeaponType = pITW->GetWeaponType();
    if (IsGeomType<ZPlayer>(this))
        bBigForce = false;
    if (iWeaponType == WT_PIANO) {
        if (!striwcmp(pITW->Name(), "*Poison*"))
            return "Die_Poison";
        return "Die_Carrot";
    }
    if (iWeaponType == WT_KNIFE && bBigForce)
        return "Die_Carrot";
    const char *pszHitAnim = 0;
    switch (pCol->cBodyPart) {
    case HITBODYPART_Torso0:
        if (!bBigForce) {
            pszHitAnim = pCol->bFront ? "*HitShoulderLeftFrontSmall" : "*HitShoulderLeftBackSmall";
            break;
        }
        pszHitAnim = pCol->bFront ? "*HitShoulderLeftFrontBig" : "*HitShoulderLeftBackBig";
        break;
    case HITBODYPART_Torso1:
        if (bBigForce)
            pszHitAnim = pCol->bFront ? "*HitTorsoFrontBig" : "*HitTorsoBackBig";
        else
            pszHitAnim = pCol->bFront ? "*HitTorsoFrontSmall" : "*HitTorsoBackSmall";
        break;
    case HITBODYPART_Head:
    case HITBODYPART_Face:
        pszHitAnim = "*HitHeadFrontSmall";
        break;
    case HITBODYPART_LeftHand:
    case HITBODYPART_LeftShoulder:
        if (bBigForce)
            pszHitAnim = pCol->bFront ? "*HitShoulderLeftFrontBig" : "*HitShoulderLeftBackBig";
        else
            pszHitAnim = pCol->bFront ? "*HitShoulderLeftFront" : "*HitShoulderLeftBack";
        break;
    case HITBODYPART_LeftLeg:
        if (bBigForce)
            pszHitAnim = pCol->bFront ? "*HitLegLeftFrontBig" : "*HitLegLeftBackBig";
        else
            pszHitAnim = pCol->bFront ? "*HitLegLeftFrontSmall" : "*HitLegLeftBackSmall";
        break;
    case HITBODYPART_RightHand:
    case HITBODYPART_RightShoulder:
        if (bBigForce)
            pszHitAnim = pCol->bFront ? "*HitShoulderRightFrontBig" : "*HitShoulderRightBackBig";
        else
            pszHitAnim = pCol->bFront ? "*HitShoulderRightBack" : "*HitShoulderRightfRONT";
        break;
    case HITBODYPART_RightLeg:
        if (bBigForce)
            pszHitAnim = pCol->bFront ? "*HitLegRightFrontBig" : "*HitLegRightBackBig";
        else
            pszHitAnim = pCol->bFront ? "*HitLegRightFrontSmall" : "*HitLegRightBackSmall";
        break;
    }
    if (!GetAnim(pszHitAnim))
        pszHitAnim = pCol->bFront ? "*Hit*FrontSmall" : "*Hit*BackSmall";
    return pszHitAnim;
}

// 0x001c2bfc: ZLNKWHANDS::SetDialog (36 bytes)
void ZLNKWHANDS::SetDialog(const bool bEnable) {
    if (bEnable) {
        flags.bits.m_bDialog = true;
    } else {
        flags.bits.m_bDialog = false;
    }
}

// 0x001c2c20: ZLNKWHANDS::DialogListen (132 bytes)
void ZLNKWHANDS::DialogListen(int32 lType) {
    int32 lIndex = lType < 0 ? 0 : (lType > 1 ? 1 : lType);
    PlayAnimSegment(GetAnimHeaderFromVariation(m_pListen[lIndex]), ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
}

// 0x001c2ca4: ZLNKWHANDS::DialogTalk (132 bytes)
void ZLNKWHANDS::DialogTalk(int32 lType) {
    int32 lIndex = lType < 0 ? 0 : (lType > 1 ? 1 : lType);
    PlayAnimSegment(GetAnimHeaderFromVariation(m_pTalk[lIndex]), ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, 1.0f);
}

// 0x001c2d28: ZLNKWHANDS::GetDamageMultForBone (172 bytes)
float ZLNKWHANDS::GetDamageMultForBone(uint8 cBodyPart) const {
    switch (cBodyPart) {
    case DAMAGEMULT_Face:
        return m_fDmgMultFace;
    case DAMAGEMULT_Default:
        return m_fDmgMultDefault;
    case DAMAGEMULT_Torso:
        return m_fDmgMultTorso;
    case DAMAGEMULT_Head:
        return m_fDmgMultHead;
    case DAMAGEMULT_LeftHand:
        return m_fDmgMultLeftHand;
    case DAMAGEMULT_LeftArm:
        return m_fDmgMultLeftArm;
    case DAMAGEMULT_LeftLeg:
        return m_fDmgMultLeftLeg;
    case DAMAGEMULT_RightHand:
        return m_fDmgMultRightHand;
    case DAMAGEMULT_RightArm:
        return m_fDmgMultRightArm;
    case DAMAGEMULT_RightLeg:
        return m_fDmgMultRightLeg;
    default:
        ZDebugBreak();
        return 0;
    }
}

// 0x001c2dd4: ZLNKWHANDS::SetDamageMultForBone (168 bytes)
void ZLNKWHANDS::SetDamageMultForBone(uint8 cBodyPart, float fDamageMult) {
    ZDebugBreak();
    switch (cBodyPart) {
    case DAMAGEMULT_Face:
        m_fDmgMultFace = fDamageMult;
        break;
    case DAMAGEMULT_Torso:
        m_fDmgMultTorso = fDamageMult;
        break;
    case DAMAGEMULT_Head:
        m_fDmgMultHead = fDamageMult;
        break;
    case DAMAGEMULT_LeftHand:
        m_fDmgMultLeftHand = fDamageMult;
        break;
    case DAMAGEMULT_LeftArm:
        m_fDmgMultLeftArm = fDamageMult;
        break;
    case DAMAGEMULT_LeftLeg:
        m_fDmgMultLeftLeg = fDamageMult;
        break;
    case DAMAGEMULT_RightHand:
        m_fDmgMultRightHand = fDamageMult;
        break;
    case DAMAGEMULT_RightArm:
        m_fDmgMultRightArm = fDamageMult;
        break;
    case DAMAGEMULT_RightLeg:
        m_fDmgMultRightLeg = fDamageMult;
        break;
    case DAMAGEMULT_Default:
        m_fDmgMultDefault = fDamageMult;
        break;
    }
}

// 0x001c2e7c: ZLNKWHANDS::IsSpeechPlaying (52 bytes)
bool ZLNKWHANDS::IsSpeechPlaying() {
    if (m_rSpeechSound == 0) {
        return false;
    }
    return g_pEngineData->SRefToPtr(m_rSpeechSound) != 0;
}

// 0x001c2eb0: ZLNKWHANDS::PlaySpeech (108 bytes)
SREF ZLNKWHANDS::PlaySpeech(uint32 lDefinitionIndex, int32 lSoundEvent, bool bUseFilter) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    uint32 lResourceIdx = m_SoundDef.GetSoundFromEnumIndex(lDefinitionIndex);
    return PlaySpeechResource(lResourceIdx, lSoundEvent);
}

// 0x001c2f1c: ZLNKWHANDS::PlaySpeechResource (312 bytes)
SREF ZLNKWHANDS::PlaySpeechResource(uint32 lResourceIdentifier, int32 lSoundEvent) {
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    StopSpeech(false);
    if (!lResourceIdentifier)
        return 0;
    M33 m0;
    V3 p0;
    GetIKBoneMatPos(HeadBoneIndex(), m0, p0);
    m_rSpeechSound = m_pBaseGeom->ParentGroup()->AddSound3d(&m0[6], p0, lResourceIdentifier, lSoundEvent, GetRef(), 0);
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_rSpeechSound);
    if (!pSource)
        return m_rSpeechSound;
    int32 lPitch = static_cast<int32>(m_fActorPitch);
    pSource->m_lDeltaPitch = lPitch - pSource->m_lPitch;
    pSource->m_lPitch = lPitch;
    pSource->AddNotifyStarted(GetRef());
    pSource->AddNotifyTarget(GetRef());
    return m_rSpeechSound;
}

// 0x001c3054: ZLNKWHANDS::StopSpeech (148 bytes)
void ZLNKWHANDS::StopSpeech(bool bRemoveNotifyTargets) {
    if (m_rSpeechSound) {
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_rSpeechSound);
        if (pSource) {
            StopPoseAnim(0, true);
            if (bRemoveNotifyTargets)
                pSource->RemoveAllNotifyTargets();
            delete pSource;
        }
        m_rSpeechSound = 0;
    }
}

// 0x001c30e8: ZLNKWHANDS::PlayFootStep (548 bytes)
SREF ZLNKWHANDS::PlayFootStep(EFootSide ePosition) {
    if (!g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    M33 m0;
    V3 p0;
    switch (ePosition) {
    case LEFT:
        GetIKBoneMatPos(LToeBoneIndex(), m0, p0);
        break;
    case RIGHT:
        GetIKBoneMatPos(RToeBoneIndex(), m0, p0);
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
    if (lObjectMaterial && m_MaterialProperty_SoundMaterial.Value() > 0) {
        BS_Runtime::ZMaterialDescriptionDB &db = BS_Runtime::ZMaterialDescriptionDB::Instance();
        lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lObjectMaterial,
            m_ContactMaterialDescID
                ? db.GetProperty<int>(BS_Runtime::PT_ResID_Audio, m_ContactMaterialDescID,
                      m_MaterialProperty_SoundMaterial.Value())
                : 0);
    }
    if (!lResourceIdx) {
        return 0;
    }
    if (!FootStepSoundsEnabled()) {
        lResourceIdx = 0;
    }
    int32 lEvent = m_lFootStepEvent;
    if (!FootStepEventsEnabled()) {
        lEvent = 0;
    }
    ZGROUP *pGroup = m_pBaseGeom->ParentGroup();
    return pGroup->AddSound3d(m0, p0, lResourceIdx, lEvent, GetRef(), 0);
}

// 0x001c330c: SHandInfo::LoadSave (84 bytes)
void SHandInfo::LoadSave(ISerializerStream &stream, bool saving) {
    stream.Exchange("m_rItem", m_rItem);
    stream.Exchange("m_bIKItemEnabled", m_bIKItemEnabled);
}

// 0x001c3360: ZIKHAND::LoadSave (124 bytes)
void ZIKHAND::LoadSave(ZIKLNKOBJ *pIkLnkObj, ISerializerStream &stream, bool saving) {
    ZTARGET::LoadSave(pIkLnkObj, stream, saving);
    m_HandInfo.LoadSave(stream, saving);
    stream.Exchange("m_lBoneId", m_lBoneId);
    stream.ExchangeArray("m_vItemOffset", m_vItemOffset, 3);
}

// 0x001c33dc: ZLNKWHANDS::LoadSave (584 bytes)
void ZLNKWHANDS::LoadSave(ISerializerStream &stream, const bool saving) {
    ZCTRLIKLNKOBJ::LoadSave(stream, saving);
    stream.Exchange("m_fLastUpdatedPosition", m_fLastUpdatedPosition);
    stream.Exchange("m_bInMotion", m_bInMotion);
    stream.Exchange("m_rSpeechSound", m_rSpeechSound);
    stream.Exchange("m_bFootStepSoundsEnabled", m_bFootStepSoundsEnabled);
    stream.Exchange("m_bFootStepEventsEnabled", m_bFootStepEventsEnabled);
    stream.Exchange("m_lFootStepEvent", m_lFootStepEvent);
    int32 lContactMaterialDescID = m_ContactMaterialDescID;
    stream.Exchange("m_ContactMaterialDescID", lContactMaterialDescID);
    m_ContactMaterialDescID = lContactMaterialDescID;
    stream.Exchange("m_rMaterial", m_rMaterial);
    stream.Exchange("m_fRecoil", m_fRecoil);
    m_AimTarget.LoadSave(this, stream, saving);
    m_LHand.LoadSave(this, stream, saving);
    m_RHand.LoadSave(this, stream, saving);
    stream.Exchange("m_Mask1", flags.m_Mask1);
    stream.Exchange("m_fDmgMultDefault", m_fDmgMultDefault);
    stream.Exchange("m_fDmgMultLeftArm", m_fDmgMultLeftArm);
    stream.Exchange("m_fDmgMultRightArm", m_fDmgMultRightArm);
    stream.Exchange("m_fDmgMultLeftLeg", m_fDmgMultLeftLeg);
    stream.Exchange("m_fDmgMultRightLeg", m_fDmgMultRightLeg);
    stream.Exchange("m_fDmgMultTorso", m_fDmgMultTorso);
    stream.Exchange("m_fDmgMultHead", m_fDmgMultHead);
    stream.Exchange("m_fDmgMultFace", m_fDmgMultFace);
    stream.Exchange("m_fDmgMultLeftHand", m_fDmgMultLeftHand);
    stream.Exchange("m_fDmgMultRightHand", m_fDmgMultRightHand);
}

// 0x001c3624: ZLNKWHANDS::GetAttachBones (232 bytes)
void ZLNKWHANDS::GetAttachBones(int hands) {
    Animation::Model *pModel = GetAnimationModel();
    int id0 = pModel->m_BoneIdToIndexLookup[Animation::eLHandAttacher];
    int id1 = pModel->m_BoneIdToIndexLookup[Animation::eRHandAttacher];
    if (id0 != eBoneIndexNA) {
        if (hands & 1) {
            v4copy(pModel->m_BlendBones[id0].m_Quat, m_AttachBones[0].m_Quat);
            v3copy(pModel->m_BlendBones[id0].m_Pos, m_AttachBones[0].m_Pos);
        }
    }
    if (id1 != eBoneIndexNA) {
        if (hands & 2) {
            v4copy(pModel->m_BlendBones[id1].m_Quat, m_AttachBones[1].m_Quat);
            v3copy(pModel->m_BlendBones[id1].m_Pos, m_AttachBones[1].m_Pos);
        }
    }
}

// 0x001c370c: ZLNKWHANDS::SetAttachBones (232 bytes)
void ZLNKWHANDS::SetAttachBones(int hands) {
    Animation::Model *pModel = GetAnimationModel();
    int id0 = pModel->m_BoneIdToIndexLookup[Animation::eLHandAttacher];
    int id1 = pModel->m_BoneIdToIndexLookup[Animation::eRHandAttacher];
    if (id0 != eBoneIndexNA) {
        if (hands & 1) {
            v4copy(m_AttachBones[0].m_Quat, pModel->m_BlendBones[id0].m_Quat);
            v3copy(m_AttachBones[0].m_Pos, pModel->m_BlendBones[id0].m_Pos);
        }
    }
    if (id1 != eBoneIndexNA) {
        if (hands & 2) {
            v4copy(m_AttachBones[1].m_Quat, pModel->m_BlendBones[id1].m_Quat);
            v3copy(m_AttachBones[1].m_Pos, pModel->m_BlendBones[id1].m_Pos);
        }
    }
}

// 0x001c37f4: ZLNKWHANDS::GetListOfLWHObjectsWithinBox (296 bytes)
uint32 ZLNKWHANDS::GetListOfLWHObjectsWithinBox(ZLNKWHANDS **pActorsListStart, ZLNKWHANDS **pActorsListEnd, const float *vBoxMatrix, const float *vBoxPosition, const float *vBoxSize) {
    uint32 lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        reinterpret_cast<ZBaseGeom **>(pActorsListStart),
        reinterpret_cast<ZBaseGeom **>(pActorsListEnd),
        GT_StdObjs, vBoxMatrix, vBoxPosition, vBoxSize, COLIMASK_Background, false, true, true);
    ZLNKWHANDS **pCurrentListWrite = pActorsListStart;
    uint32 lNrActors = 0;
    for (uint32 i = 0; i != lNrDynamicGeoms; i++) {
        ZBaseGeom *pPossibleActor = reinterpret_cast<ZBaseGeom *>(*pActorsListStart++);
        if (IsGeomType<ZLNKWHANDS>(pPossibleActor)) {
            ZLNKWHANDS **pActorSlot = pCurrentListWrite;
            lNrActors++;
            pCurrentListWrite++;
            *pActorSlot = static_cast<ZLNKWHANDS *>(pPossibleActor->m_pExtraGeom);
        }
    }
    return lNrActors;
}

// 0x001c391c: __static_initialization_and_destruction_0 (1976 bytes)

// 0x001c40d4: global constructors keyed to ZLNKWHANDS::m_Id (28 bytes)

// 0x001c40f0: global destructors keyed to ZLNKWHANDS::m_Id (28 bytes)

// 0x00444c44: ZLNKWHANDS::GetProperties (12 bytes)
const ZPropertyInfo &ZLNKWHANDS::GetProperties() const {
    return Info;
}

// 0x00444c50: ZLNKWHANDS::GetObjectId (12 bytes)
TypeID ZLNKWHANDS::GetObjectId() const {
    return m_Id;
}

// 0x00444c5c: ZLNKWHANDS::GetObjectIdAndMask (28 bytes)
void ZLNKWHANDS::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444c78: ZLNKWHANDS::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLNKWHANDS::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444c84: vcpy<float, float> (28 bytes)
template <class Dest, class Source>
void vcpy(Dest *v0, const Source *v1) {
    Dest x = v1[0];
    Dest y = v1[1];
    Dest z = v1[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
}

template void vcpy<float, float>(float *, const float *);

// 0x00444ca0: ZGeomValidator<ZLNKWHANDS>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLNKWHANDS>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444cb4: ZFactoryProducer<ZLNKWHANDS>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLNKWHANDS>::Create(ZGEOMCLASSINFO &);

// 0x00444cfc: znew_placement<ZLNKWHANDS, char const*, ZBaseGeom*> (48 bytes)
template ZLNKWHANDS *znew_placement<ZLNKWHANDS, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

