#include "openblood/replaceable.h"
#include "engine/geomsextend/zmovement.h"
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/boids/clients/human.h"
#include "engine/boids/boidsystem/boidsystem.h"
#include "openblood/zfactoryproducerpure.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/eventsbase/coli.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/sysinterface.h"
#include "engine/system/actions_new.h"
#include "engine/drawing/renderbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/debugbreak.h"
#include "hitman3/characters/zhitman3.h"
#include "openblood/crt.h"

const char *PlayerTestControl;
Action::ZHandle a_ToggleDebugDisplay("ToggleDebugDisplay");
Action::ZHandle a_RunModi("RunModi");
Action::ZHandle a_MovementUp("MovementUp");
Action::ZHandle a_MovementDown("MovementDown");
Action::ZHandle a_MovementLeft("MovementLeft");
Action::ZHandle a_MovementRight("MovementRight");
Action::ZHandle a_Action("Action");
TypeID ZPlayer::m_Id = 0;
TypeID ZPlayer::m_Mask = 0;
ZFactoryProducerPure<ZPlayer> ZPlayer_Producer(0x80200014,
    ZGEOMCLASSINFO("ZPlayer", sizeof(ZPlayer), 0, 0x80200014, 0, "ZLNKWHANDS",
        ZGeomValidator<ZPlayer>::SetTypeIDAndMask, &ZPlayer::m_Id, &ZPlayer::m_Mask));
ZGEOMCLASSINFO &ZPlayer::m_OldClassInfo = ZPlayer_Producer.m_Data;

static inline bool IsSavedGameStream(const ISerializerStream &stream) {
    uint8 bSavedGame = stream.IsSavedGame();
    return bSavedGame;
}

int g_lGodMode = 0;
float g_PelvisBob = 0.003f;
float g_PelvisBobStrideLength = 200.0f;

// 0x001ccba8: ZPlayer::PreLoad (100 bytes)
void ZPlayer::PreLoad(ISerializerStream &stream) {
    if (!IsSavedGameStream(stream)) {
        SetController(CONTROLLER_HUMAN);
        CreateMovements();
    }
}

// 0x001ccc0c: ZPlayer::PostLoad (236 bytes)
bool ZPlayer::PostLoad(ISerializerStream &stream) {
    ZLNKOBJ::PostLoad(stream);
    int32 success = 1;
    g_pGameData->SetPlayer(this, m_iPlayerNum);
    m_pBaseGeom->SetControl(0, 1);
    CreateExData();
    m_pBaseGeom->ParentGroup()->m_pBaseGeom->SetControl(0, 1);
    m_pRemLastAnim = 0;
    for (uint32 i = 0; i < m_lHighestMovementType; ++i) {
        if (m_Movements[i] && !m_Movements[i]->PostLoad(stream))
            success = 0;
    }
    return success;
}

// 0x001cccf8: ZPlayer::PostProcess (148 bytes)
bool ZPlayer::PostProcess(const FILTER filter, const uint32 pass) {
    for (uint32 lType = 0; lType < m_lHighestMovementType; lType++) {
        if (m_Movements[lType]) {
            m_Movements[lType]->PostProcess(filter, pass);
        }
    }
    return true;
}

// 0x001ccd8c: ZPlayer::ZPlayer (132 bytes)
ZPlayer::ZPlayer(const char *Name, ZBaseGeom *pBaseGeom)
    : ZLNKWHANDS(Name, pBaseGeom) {
    Initialize(Name, pBaseGeom);
}

// 0x001cce10: ZPlayer::Initialize (524 bytes)
void ZPlayer::Initialize(const char *Name, ZBaseGeom *pBaseGeom) {
    m_RealPosSet = false;
    float *realPos = m_RealPos;
    vreset(realPos);
    m_CamHorizontalDelta = 0.0f;
    m_CamVerticalDelta = 0.0f;
    m_fSpeed = 0.0f;
    float *gravity = m_vGravity;
    zmath::vset(gravity, 0.0f, -3.0f, 0.0f);
    m_UseCamFacing = false;
    m_iPlayerNum = 0;
    m_pMovements = &m_Movements;
    m_lHighestMovementType = 0;
    m_pActiveMovement = 0;
    memset(m_Movements, 0, sizeof(m_Movements));
    m_bControlsEnabled = true;
    m_bCollisionEnabled = true;
    float *centerSpeed = m_vCenterSpeed;
    m_vCenterSpeed[0] = 0.0f;
    centerSpeed[1] = 0.0f;
    centerSpeed[2] = 0.0f;
    m_bGroundContact = false;
    m_CurrentStatus = 256;
    m_lPushPopStateLockCount = 0;
    m_lControlsLockCount = 0;
    m_lCollisionLockCount = 0;
    m_bDisplayCollisionsBounds = false;
    m_bT1Disabled = false;
    m_pRemLastAnim = 0;
    mreset(m_mPrevContact);
    float *prevContact = m_vPrevContact;
    m_vPrevContact[0] = 0.0f;
    prevContact[1] = 0.0f;
    prevContact[2] = 0.0f;
    m_rRemContactGeom = 0;
    float *centerSize = m_vCenterSize;
    zmath::vset(centerSize, 35.0f, 100.0f, 35.0f);
    m_fCenterHeight = 100.0f;
    m_bReady = false;
    m_msgDragDeadBody = g_pEngineData->RegisterZMsg("DragdeadBody", 0, 0, 0);
    m_msgDestroyDrag = g_pEngineData->RegisterZMsg("MSG_DESTROYDRAG", 0, 0, 0);
    m_msgEnableControls = g_pEngineData->RegisterZMsg("msg_EnableControls", 0, 0, 0);
    m_msgDisableControls = g_pEngineData->RegisterZMsg("msg_DisableControls", 0, 0, 0);
    m_msgMoveModify = g_pEngineData->RegisterZMsg("MSG_MOVEMODIFY", 0, 0, 0);
    DragBody(0);
    m_bControlGotDisabled = false;
}

// 0x001cd01c: ZPlayer::~ZPlayer (180 bytes)
ZPlayer::~ZPlayer() {
    for (uint32 movementType = 0; movementType <= m_lHighestMovementType; ++movementType) {
        delete m_Movements[movementType];
    }
    delete m_pkBoid;
    if (g_pEngineData->m_pEntityTracker) {
        g_pEngineData->m_pEntityTracker->PathFinder()->RemoveNode(&m_Entity);
    }
}

// 0x001cd0d0: ZPlayer::~ZPlayer (180 bytes)

// 0x001cd184: ZPlayer::~ZPlayer (184 bytes)

// 0x001cd23c: ZPlayer::LoadObject (216 bytes)
void ZPlayer::LoadObject(IInputSerializerStream &stream) {
    if (IsSavedGameStream(stream)) {
        int32 lActiveMovementType;
        stream.Exchange("ActiveMovementType", lActiveMovementType);
        for (uint32 lType = 0; lType < m_lHighestMovementType; lType++) {
            if (m_Movements[lType]) {
                m_Movements[lType]->LoadObject(stream);
            }
        }
        SetActiveMovement(lActiveMovementType);
    }
    ZLNKWHANDS::LoadObject(stream);
}

// 0x001cd314: ZPlayer::SaveObject (228 bytes)
void ZPlayer::SaveObject(IOutputSerializerStream &stream) {
    if (IsSavedGameStream(stream)) {
        uint32 lActiveMovementType = m_pActiveMovement->GetType();
        stream.Exchange(stream.GetToken("ActiveMovementType"), lActiveMovementType);
        for (uint32 lType = 0; lType < m_lHighestMovementType; lType++) {
            if (m_Movements[lType]) {
                m_Movements[lType]->SaveObject(stream);
            }
        }
    }
    ZLNKWHANDS::SaveObject(stream);
}

// 0x001cd3f8: ZPlayer::LoadSave (156 bytes)
void ZPlayer::LoadSave(ISerializerStream &stream, const bool bSaving) {
    ZLNKWHANDS::LoadSave(stream, bSaving);
    for (uint32 lType = 0; lType < m_lHighestMovementType; lType++) {
        if (m_Movements[lType]) {
            m_Movements[lType]->LoadSave(stream, bSaving);
        }
    }
}

// 0x001cd494: ZPlayer::CopyData (92 bytes)
void ZPlayer::CopyData(const ZGEOM *pZSource) {
    ZLNKOBJ::CopyData(pZSource);
    m_iPlayerNum = static_cast<const ZPlayer *>(pZSource)->m_iPlayerNum;
    m_pBaseGeom->SetControl(0, 1);
    m_pBaseGeom->ParentGroup()->m_pBaseGeom->SetControl(0, 1);
}

// 0x001cd4f0: ZPlayer::PushState (200 bytes)
void ZPlayer::PushState() {
    if (++m_lPushPopStateLockCount == 1) {
        RemoveTargets();
        GetRootCenter(m_mRemPush, m_vRemPush);
        m_rRemContactGeom = GetContactGeom();
        ZGEOM *pContactGeom = ZGEOM::RefToPtr(m_rRemContactGeom);
        if (pContactGeom) {
            pContactGeom->GetLocalMatPos(m_mRemPush, m_vRemPush);
        } else {
            m_rRemContactGeom = 0;
        }
        ZIKLNKOBJ::PushState();
        DisableControls();
    }
}

// 0x001cd5b8: ZPlayer::PopState (200 bytes)
void ZPlayer::PopState() {
    if (--m_lPushPopStateLockCount == 0) {
        ZIKLNKOBJ::PopState();
        StopAllAnims(false);
        EnableControls();
        if (m_rRemContactGeom) {
            ZGEOM *pContactGeom = ZGEOM::RefToPtr(m_rRemContactGeom);
            if (pContactGeom) {
                pContactGeom->GetRootMatPos(m_mRemPush, m_vRemPush);
                MoveCenterToMatPos(m_mRemPush, m_vRemPush);
            }
        } else {
            MoveCenterToMatPos(m_mRemPush, m_vRemPush);
        }
    }
}

// 0x001cd680: ZPlayer::GetSuit (8 bytes)
const char *ZPlayer::GetSuit() {
    return 0;
}

// 0x001cd688: ZPlayer::DisplayCollisionsBounds (12 bytes)
void ZPlayer::DisplayCollisionsBounds(bool bEnabled) {
    m_bDisplayCollisionsBounds = bEnabled;
}

// 0x001cd694: ZPlayer::DisableT1 (12 bytes)
void ZPlayer::DisableT1() {
    m_bT1Disabled = true;
}

// 0x001cd6a0: ZPlayer::EnableT1 (8 bytes)
// The flag is stored inverted: DisableT1 sets m_bT1Disabled and EnableT1
// clears it, matching the reference's zero byte store at 0x6f4.
void ZPlayer::EnableT1() {
    m_bT1Disabled = false;
}

// 0x001cd6a8: ZPlayer::DisableCollision (20 bytes)
void ZPlayer::DisableCollision() {
    m_bCollisionEnabled = false;
    m_lCollisionLockCount++;
}

// 0x001cd6bc: ZPlayer::EnableCollision (32 bytes)
void ZPlayer::EnableCollision() {
    if (--m_lCollisionLockCount == 0) {
        m_bCollisionEnabled = true;
    }
}

// 0x001cd6dc: ZPlayer::DisableControls (216 bytes)
void ZPlayer::DisableControls() {
    if (m_lControlsLockCount == 0) {
        REF rCUI = CComRead(g_pEngineData->GetSceneCom(), "CUI");
        if (rCUI) {
            SendCommand(rCUI, g_pEngineData->RegisterZMsg("MSG_CUILOCK", 0, 0, 0), 0);
        }
    }
    m_lControlsLockCount++;
    m_bControlsEnabled = false;
    m_CurrentStatus |= PLAYER_STATUS_ControlsLocked;
}

// 0x001cd7b4: ZPlayer::EnableControls (220 bytes)
void ZPlayer::EnableControls() {
    m_lControlsLockCount--;
    if (m_lControlsLockCount == 0) {
        m_CurrentStatus &= ~PLAYER_STATUS_ControlsLocked;
        m_bControlsEnabled = true;
        REF rCUI = CComRead(g_pEngineData->GetSceneCom(), "CUI");
        if (rCUI) {
            SendCommand(rCUI, g_pEngineData->RegisterZMsg("MSG_CUIUNLOCK", 0, 0, 0), 0);
        }
    }
}

// 0x001cd890: ZPlayer::AnimEnd (92 bytes)
void ZPlayer::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {
    ZIKLNKOBJ::AnimEnd(pBoneAnim, lControl);
    if (pBoneAnim->mode & Animation::eNotifyMovment) {
        m_pActiveMovement->AnimEnd(pBoneAnim);
    }
}

// 0x001cd8ec: ZPlayer::CalcAnimRemapNames (112 bytes)
void ZPlayer::CalcAnimRemapNames() {
    ZLNKWHANDS::CalcAnimRemapNames();
    for (uint32 lType = m_lHighestMovementType; lType != 0; lType--) {
        if (m_Movements[lType]) {
            m_Movements[lType]->GetAnims();
        }
    }
}

// 0x001cd95c: ZPlayer::ClassInit2 (124 bytes)
void ZPlayer::ClassInit2() {
    ZLNKWHANDS::ClassInit2();
    for (uint32 lType = 1; lType <= m_lHighestMovementType; lType++) {
        if (m_Movements[lType]) {
            m_Movements[lType]->ClassInit2();
        }
    }
}

// 0x001cd9d8: ZPlayer::ClassInit (612 bytes)
void ZPlayer::ClassInit() {
    ZLNKWHANDS::ClassInit();
    GetBoneModifier()->m_bIsPlayer = true;
    m_pRemLastAnim = 0;
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    M33 m0;
    V3 p0;
    GetRootTM(m0, p0);
    m_bReady = true;
    m_Entity.m_Data = this;
    ZEntityTracker *pTracker = g_pEngineData->m_pEntityTracker;
    if (pTracker)
        pTracker->AddHero(&m_Entity, p0);
    MoveToMatPos(m0, p0);
    m_pBaseGeom->CalcMaxMin();
    ZLIST *pList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->FindGeom("ActionReceiverList", 0));
    if (!pList)
        pList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->CreateGeom("ActionReceiverList", GEOMCLASS_List, true));
    pList->AddGeom(this);
    m_pkBoid = new ZHumanBoid(1000, g_pEngineData->m_pPathfinder4Data, &m_Entity, this);
    m_pkBoid->SetMode(eHero);
    m_pkBoid->TeleportPosition(ZVector3f(p0[0], p0[1], p0[2]));
    V3 startNormal;
    vreset(startNormal);
    m_pkBoid->SetTarget(p0, startNormal, 0.0f, true);
    if (g_pGameData)
        g_pGameData->m_pkBoidSystem->AddBoid(m_pkBoid);
    m_Entity.m_pBoid = m_pkBoid;
    vreset(m_RealPos);
    m_RealPosSet = false;
    m_bBreathe_Inhale = true;
    m_fBreathe_Interval = 0.0f;
    m_fBreathe_Intensity = 0.2f;
    m_fBreathe_WantedIntensity = 0.2f;
    m_pkBoid->SetMode(eInActive);
}

// 0x001cdc3c: ZPlayer::DragBody (376 bytes)
void ZPlayer::DragBody(ZGEOM *pDragTarget) {
    if (!(m_CurrentStatus & PLAYER_STATUS_DraggingBody)) {
        m_rDragTarget = 0;
        if (pDragTarget && IsGeomType<ZActor>(pDragTarget)) {
            GetLHandItemType();
            m_CurrentStatus |= PLAYER_STATUS_DraggingBody;
            ZMSG dragStart = g_pEngineData->RegisterZMsg("MSG_DRAGSTART", 0, 0, 0);
            pDragTarget->SendCommand(dragStart, reinterpret_cast<void *>(GetRef()), 0);
            m_rDragTarget = pDragTarget->GetRef();
        }
    } else {
        m_CurrentStatus &= ~PLAYER_STATUS_DraggingBody;
        ZGEOM *dragTarget = ZGEOM::RefToPtr(m_rDragTarget);
        if (dragTarget) {
            ZMSG dragEnd = g_pEngineData->RegisterZMsg("MSG_DRAGEND", 0, 0, 0);
            dragTarget->SendCommand(dragEnd, 0, 0);
        }
        m_rDragTarget = 0;
        if (pDragTarget)
            DragBody(pDragTarget);
    }
}

// 0x001cddb4: ZPlayer::PositionCollisionBox (456 bytes)
void ZPlayer::PositionCollisionBox(ZCollisionBox *pCollisionBox, ZBaseGeom *pDynamicParent, const float *vFrom, const float *vTo, const float *vCenterSize) {
    V3 p0;
    V3 s0;
    if (vTo)
        vsub(s0, vTo, vFrom);
    else {
        vsetzero(s0);
    }
    vscalar(s0, 0.5f);
    vadd(p0, s0, vFrom);
    vabs(s0);
    if (vCenterSize)
        vadd(s0, vCenterSize);
    else
        vadd(s0, m_vCenterSize);
    s0[0] += 25.0f;
    s0[1] += 50.0f;
    s0[2] += 25.0f;
    if (m_bPushBox) {
        s0[0] += 50.0f;
        s0[2] += 50.0f;
    }
    M33 m0;
    V3 p1;
    mreset(m0);
    if (pDynamicParent) {
        pDynamicParent->GetRootTM(m0, p1);
        TransformBox(m0, s0);
    }
    pCollisionBox->SetBox(m0, p0, s0);
}

// 0x001cdf7c: ZPlayer::CheckMoveObjectTorso (1096 bytes)
V1 ZPlayer::CheckMoveObjectTorso(float *cp, float *cm, ZBaseGeom *pBaseGeom, const float *m0, const float *p0,
    const float *m1, const float *p1, const float *m2, const float *p2) {
    V1 fDot;
    V1 fDotLimit;
    V1 fLength;
    V1 fLengthSubdivideLimit;
    V1 fDotSubdivideLimit;
    V1 fSubDivideLimit;
    fLength = ZDot(m0 + 6, m1 + 6);
    fDot = fLength;
    fLength = ZDot(m0 + 3, m1 + 3);
    if (fLength < fDot)
        fDot = fLength;
    fLength = ZDot(m0, m1);
    if (fLength < fDot)
        fDot = fLength;
    fDot = 1.0f - (fDot + 1.0f) * 0.5f;
    fDotLimit = 1.0f - (fast_cos(DegToRad(1.0f)) + 1.0f) * 0.5f;
    fLength = vdist(p0, p1);
    fLengthSubdivideLimit = 1.0f;
    fDotSubdivideLimit = 1.0f;
    if (fLength != 0.0f)
        fLengthSubdivideLimit = 0.5f / fLength;
    if (fDot != 0.0f)
        fDotSubdivideLimit = fDotLimit / fDot;
    fSubDivideLimit = fDotSubdivideLimit < fLengthSubdivideLimit ? fDotSubdivideLimit : fLengthSubdivideLimit;
    if (fSubDivideLimit > 0.5f)
        fSubDivideLimit = 0.5f;
    if (fSubDivideLimit < 0.0001f)
        fSubDivideLimit = 0.0001f;
    V1 t = 0.0f;
    V1 dt = 1.0f;
    M33 m3;
    V3 p3;
    V1 bestt = 0.0f;
    V3 pp;
    V3 p4;
    M33 pm;
    M33 m4;
    V3 vLocalSpherePos;
    M33 mLocalSphereMat;
    V3 v0;
    vcopy(cp, p0);
    mcpy(cm, m0);
    if (IsGeomType<ZGROUP>(pBaseGeom)) {
        ZDebugBreak();
    } else if (IsGeomType<ZSTDOBJ>(pBaseGeom)) {
        mcpy(m4, m2);
        vcopy(p4, p2);
        pBaseGeom->m_pParent->GetLocalMatPos(m4, p4);
        while (t != 1.0f && fSubDivideLimit < dt) {
            t += dt;
            mpul(m3, m0, m1, t);
            vpul(p3, p0, p1, t);
            vmmul(v0, pBaseGeom->m_vCen, m3);
            vadd(v0, p3);
            vsub(vLocalSpherePos, p4, p3);
            vmtmul(vLocalSpherePos, m3);
            mmtmul(mLocalSphereMat, m4, m3);
            if (ZCollisionBase::s_pCollisionBase->CheckSphereCollision(
                    pBaseGeom->GetPrimHandle(), COLIMASK_Sight, vLocalSpherePos, mLocalSphereMat, m_vCenterSize)) {
                t -= dt;
                vcopy(pp, p3);
                mcpy(pm, m3);
            } else {
                bestt = t;
                vcopy(cp, p3);
                mcpy(cm, m3);
            }
            dt *= 0.5f;
        }
    }
    return bestt;
}

// 0x001ce3c4: ZPlayer::ClassCommand (1488 bytes)
int32 ZPlayer::ClassCommand(ZMSG Msg, void *pData) {
    if (!m_bReady)
        return 0;
    if (Msg == ZLNKWHANDS::m_msgDropItem || Msg == ZLNKWHANDS::m_msgUseItem || Msg == ZLNKWHANDS::m_msgPickupItem || Msg == ZLNKWHANDS::m_msgReloadWeapon) {
        DragBody(0);
    } else if (Msg == m_msgDragDeadBody) {
        ZGEOM *pDragTarget = ZGEOM::RefToPtr(reinterpret_cast<REF>(pData));
        DragBody(pDragTarget);
    } else if (Msg == m_msgMoveModify) {
        if (m_CurrentStatus & PLAYER_STATUS_Dead)
            return 0;
        ZMoveNotify *pNotify = static_cast<ZMoveNotify *>(pData);
        M33 m0;
        M33 cm;
        V3 p0;
        V3 s0;
        V3 cp;
        GetCenterSphere(m0, p0, s0);
        if (pNotify->m_fWeight > 1.0f) {
            ZCollisionBox *pCollisionBox;
            V3 vRemp0;
            ZBaseGeom *pContactGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(GetContactGeom());
            if (pContactGeom == pNotify->m_pBaseGeom)
                return 0;
            pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(0, 0);
            PositionCollisionBox(pCollisionBox, 0, p0, 0, 0);
            pCollisionBox->SetPushBox(pNotify->m_m1, pNotify->m_p1, pNotify->m_vSize);
            vcopy(vRemp0, p0);
            if (pCollisionBox->PushSphereOut(p0, s0)) {
                V3 v0;
                vsub(v0, pNotify->m_p1, pNotify->m_p0);
                if (m_bCollisionEnabled) {
                    if (vlen(v0) > 0.0001220703125f) {
                        vmtmul(v0, pNotify->m_m0);
                        int32 lMajorAxis = 0;
                        V3 c0;
                        V3 s0Size;
                        M33 m1;
                        V3 p1;
                        if (v0[lMajorAxis] < v0[1])
                            lMajorAxis = 1;
                        if (v0[lMajorAxis] < v0[2])
                            lMajorAxis = 2;
                        vcopy(s0Size, pNotify->m_vSize);
                        vsetzero(c0);
                        if (c0[0] < v0[lMajorAxis])
                            c0[lMajorAxis] += s0Size[lMajorAxis];
                        else
                            c0[lMajorAxis] -= s0Size[lMajorAxis];
                        s0Size[lMajorAxis] = 20.0f;
                        pNotify->m_pBaseGeom->GetRootTM(m1, p1);
                        vmmul(v0, c0, m1);
                        vadd(p1, v0);
                        pCollisionBox->SetPushBox(m1, p1, s0Size);
                        vcopy(p1, vRemp0);
                        if (pCollisionBox->PushSphereOut(p1, s0Size)) {
                            V3 vHitPos;
                            V3 vHitDir;
                            ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
                            vreset(vHitPos);
                            vreset(vHitDir);
                            return 0;
                        }
                        OnMoveNotifyLargeObj(pNotify);
                    }
                }
                if (vdist(vRemp0, p0) > 50.0f) {
                    SetContactGeom(ZGeomBuffer::m_Instance->GeomPtrToRef(pNotify->m_pBaseGeom));
                } else {
                    TIMETYPE tTime(m_fLastUpdateTime);
                    mcpy(m_mPushBoxMatrixFrom, pNotify->m_m0);
                    vcopy(m_vPushBoxPositionFrom, pNotify->m_p0);
                    mcpy(m_mPushBoxMatrixTo, pNotify->m_m1);
                    m_bPushBox = true;
                    vcopy(m_vPushBoxPositionTo, pNotify->m_p1);
                    vcopy(m_vPushBoxSize, pNotify->m_vSize);
                }
            }
            ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
            return 0;
        }
        float t = CheckMoveObjectTorso(cp, cm, pNotify->m_pBaseGeom, pNotify->m_m0, pNotify->m_p0,
            pNotify->m_m1, pNotify->m_p1, m0, p0);
        pNotify->m_t = t;
        vcopy(pNotify->m_p1, cp);
        mcpy(pNotify->m_m1, cm);
        pNotify->m_bDeny = true;
        return 0;
    } else if (Msg == m_msgDestroyDrag) {
        ZGEOM *pDragTarget = ZGEOM::RefToPtr(m_rDragTarget);
        DragBody(0);
        if (pDragTarget)
            pDragTarget->m_pBaseGeom->ParentGroup()->Delete();
    } else if (Msg == m_msgEnableControls)
        EnableControls();
    else if (Msg == m_msgDisableControls)
        DisableControls();
    ZLNKWHANDS::ClassCommand(Msg, pData);
    return 0;
}

// 0x001ce994: ZPlayer::GetAnimNameFromCollision (192 bytes)
const char *ZPlayer::GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int32 iWeaponType) {
    const char *pszHitAnim = 0;
    switch (pCol->cBodyPart) {
    case HITBODYPART_Torso0:
    case HITBODYPART_LeftHand:
    case HITBODYPART_LeftShoulder:
        pszHitAnim = pCol->bFront ? "HitShoulderLeftFront" : "HitShoulderLeftBack";
        break;
    case HITBODYPART_RightHand:
    case HITBODYPART_RightShoulder:
        pszHitAnim = pCol->bFront ? "HitShoulderRightFront" : "HitShoulderRightBack";
        break;
    case HITBODYPART_LeftLeg:
        pszHitAnim = "HitLegLeftFront";
        break;
    case HITBODYPART_RightLeg:
        pszHitAnim = "HitLegRightFront";
        break;
    case HITBODYPART_Torso1:
        pszHitAnim = pCol->bFront ? "HitTorsoFront" : "HitTorsoBack";
        break;
    case HITBODYPART_Head:
    case HITBODYPART_Face:
        pszHitAnim = pCol->bFront ? "HitTorsoFront" : "HitTorsoBack";
        break;
    }
    return pszHitAnim;
}

// 0x001cea54: ZPlayer::ClassFrameUpdate (968 bytes)
void ZPlayer::ClassFrameUpdate() {
    M33 mFrom;
    M33 mTo;
    V3 vFrom;
    V3 vTo;
    m_pkBoid->SetMode(eHero);
    if (m_bT1Disabled) {
        ZIKLNKOBJ::ClassFrameUpdate();
        return;
    }
    if (!m_bReady)
        return;
    if (m_pBaseGeom->ParentGroup()->m_pBaseGeom->m_lControl & BASEGEOM_Hidden)
        return;
    ControlBody();
    UpdateAnimationsAndGroundLink(-1.0f);
    GetCenterMatPos(mFrom, vFrom);
    if (!IsInCutSequence() && m_RealPosSet && m_pkBoid->GetWeight() != 0.0f) {
        float dx = vFrom[0] - m_RealPos[0];
        float dz = vFrom[2] - m_RealPos[2];
        if (dx * dx + dz * dz < 10000.0f) {
            vFrom[0] = m_RealPos[0];
            vFrom[2] = m_RealPos[2];
        }
    }
    MovementControl(mFrom, vFrom, mTo, vTo);
    CalcBonesFromMotion(mFrom, vFrom, mTo, vTo);
    if (m_bControlGotDisabled) {
        v3copy(vTo, vFrom);
        mcpy(mTo, mFrom);
    }
    if (m_pkBoid) {
        ZVector3f newBoidPos(vTo);
        newBoidPos.y -= GetCenterHeight();
        m_pkBoid->SetPositionAndSpeed(newBoidPos, g_pSysInterface->DeltaFrameTime);
    }
    v3copy(m_RealPos, vTo);
    m_RealPosSet = true;
    if (m_pkBoid->GetWeight() != 0.0f) {
        vTo[0] += m_pkBoid->m_Displacement[0];
        vTo[2] += m_pkBoid->m_Displacement[1];
    }
    if (g_pSysInterface->DeltaFrameTime > 0.0f) {
        float dx = vFrom[0] - vTo[0];
        float dz = vFrom[2] - vTo[2];
        float speed = ZSqrt(dx * dx + dz * dz) / g_pSysInterface->DeltaFrameTime;
        if (speed > 600.0f)
            speed = 600.0f;
        m_StrideLength = 120.0f;
        m_PelvisBob = 0.007f;
        m_StrideLength = g_PelvisBobStrideLength;
        m_PelvisBob = g_PelvisBob;
        if (g_PelvisBob > 0.0f && g_PelvisBobStrideLength > 0.0f) {
            m_PelvisBobAmplitude = m_PelvisBobAmplitude * 0.9f + speed * g_PelvisBob * 0.1f;
            m_PelvisBobPhase += m_PelvisBobAmplitude * (2.0f * 3.1415927f / m_StrideLength) * (g_pSysInterface->DeltaFrameTime / g_PelvisBob);
        } else {
            m_PelvisBobAmplitude *= 0.9f;
        }
    }
    {
        V3 vNewDir;
        vNewDir[1] = 0.0f;
        vNewDir[0] = mTo[0];
        vNewDir[2] = mTo[2];
        vnorm(vNewDir);
        createmat(mTo, vNewDir, 0);
    }
    SetGroupPos(mTo, vTo);
    UpdateBreathing();
}

// 0x001cee1c: ZPlayer::GetActiveAnimMovement (128 bytes)
bool ZPlayer::GetActiveAnimMovement(float *mGroundMatrix, float *vGroundPosition) const {
    bool bAnimated = GroundAnimated();
    bool bMoved = false;
    if (bAnimated) {
        mcpy(mGroundMatrix, GetGround()._Mat);
        vcopy(vGroundPosition, GetGround()._Pos);
        bMoved = true;
    }
    return bMoved;
}

// 0x001cee9c: ZPlayer::UseMovementAnimation (80 bytes)
bool ZPlayer::UseMovementAnimation() {
    if (!GetGroundAnimation()) {
        return false;
    }
    int32 lControl = GetBoneControl(0) & ANIMCON_Controlled;
    return lControl == 0;
}

// 0x001ceeec: ZPlayer::SetMovementStatePointer (8 bytes)
void ZPlayer::SetMovementStatePointer(ZMovementBase *(*pMovementStatePointer)[32]) {
    m_pMovements = pMovementStatePointer;
}

// 0x001ceef4: NukeZPlayer (8 bytes)
void NukeZPlayer() {}

// 0x001ceefc: ZPlayer::MovementControl (1816 bytes)
void ZPlayer::MovementControl(float *mFrom, float *vFrom, float *mTo, float *vTo) {
    ZMovementBase *pMovement;
    char Data[65600];
    ZCollisionBox *pCollisionBox;
    float fFrameStep;
    float fCurrentUpdateTime;
    float fLastUpdateTime;
    ZGEOM *pContactGeom;
    ZBaseGeom *pDynamicParent;
    M33 mCurrentFrom;
    V3 vCurrentFrom;
    ZBaseGeom *pContactBaseGeom;

    if (UseMovementAnimation()) {
        pMovement = GetMovement(PLAYER_MOVEMENT_Animation);
    } else {
        uint32 a = m_lHighestMovementType;
        while (a) {
            if ((*m_pMovements)[a] && (*m_pMovements)[a]->WantControl(mFrom, vFrom, m_vCenterSpeed)) {
                if ((*m_pMovements)[a] == m_pActiveMovement || !m_pActiveMovement->TerminateControl(false))
                    break;
                m_pActiveMovement->RemoveControl();
                SetActiveMovement(a);
                m_pActiveMovement->GotControl();
                break;
            }
            a--;
        }
        pMovement = m_pActiveMovement;
    }
    pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
    pMovement->m_pCollisionBox = pCollisionBox;
    fFrameStep = g_pSysInterface->DeltaFrameTime;
    fCurrentUpdateTime = 0.0f;
    fLastUpdateTime = 0.0f;
    pContactGeom = ZGEOM::RefToPtr(GetContactGeom());
    if (pContactGeom) {
        pDynamicParent = pContactGeom->m_pBaseGeom->GetDynamicParent();
        if (pDynamicParent) {
            pDynamicParent->GetRootTM(mCurrentFrom, vCurrentFrom);
            vsub(vFrom, m_vPrevContact);
            vmtmul(vFrom, m_mPrevContact);
            mmtmul(mFrom, m_mPrevContact);
            vmmul(vFrom, mCurrentFrom);
            mmmul(mFrom, mCurrentFrom);
            vadd(vFrom, vCurrentFrom);
        }
    }
    mcpy(mCurrentFrom, mFrom);
    v3copy(vCurrentFrom, vFrom);
    for (;;) {
        fCurrentUpdateTime += fFrameStep;
        if (fCurrentUpdateTime > fFrameStep - fFrameStep * 0.1f)
            fCurrentUpdateTime = fFrameStep;
        PositionCollisionBox(pCollisionBox, 0, vCurrentFrom, 0, 0);
        if (m_bPushBox) {
            M33 m0;
            V3 p0;
            float t = (fCurrentUpdateTime - (fFrameStep - g_pSysInterface->DeltaFrameTime)) / g_pSysInterface->DeltaFrameTime;
            mpul(m0, m_mPushBoxMatrixFrom, m_mPushBoxMatrixTo, t);
            vpul(p0, m_vPushBoxPositionFrom, m_vPushBoxPositionTo, t);
            pCollisionBox->SetPushBox(m0, p0, m_vPushBoxSize);
        }
        if (m_bCollisionEnabled) {
            pCollisionBox->GetStrips(COLIMASK_Sight);
        }
        float fDeltaUpdateTime = fCurrentUpdateTime - fLastUpdateTime;
        pMovement->OverrideFrameTime(fCurrentUpdateTime, fDeltaUpdateTime);
        fLastUpdateTime = fCurrentUpdateTime;
        pCollisionBox->OverrideFrameTime(fCurrentUpdateTime, fDeltaUpdateTime);
        pMovement->Move(mCurrentFrom, vCurrentFrom, mTo, vTo, m_vCenterSpeed);
        if (fCurrentUpdateTime == fFrameStep)
            break;
        mcpy(mCurrentFrom, mTo);
        v3copy(vCurrentFrom, vTo);
    }
    if (fFrameStep > 0.0f) {
        V3 vSpeed;
        vsub(vSpeed, vTo, vFrom);
        m_fSpeed = vlen(vSpeed) / fFrameStep;
    }
    pContactBaseGeom = 0;
    if (pContactGeom)
        pContactBaseGeom = pContactGeom->m_pBaseGeom;
    pContactBaseGeom = pCollisionBox->GetDynamicContactGeom(&m_SphereImpact, pContactBaseGeom);
    if (pContactBaseGeom) {
        ZBaseGeom *pOldDynamicParent = 0;
        if (pContactGeom)
            pOldDynamicParent = pContactGeom->m_pBaseGeom->GetDynamicParent();
        pDynamicParent = pContactBaseGeom->GetDynamicParent();
        if (pDynamicParent && pDynamicParent != pOldDynamicParent && IsGeomType<ZLinkBase>(pDynamicParent))
            pContactBaseGeom = 0;
        if (pContactBaseGeom)
            SetContactGeom(pContactBaseGeom->m_pExtraGeom->GetRef());
    }
    m_CurrentStatus &= ~PLAYER_STATUS_StairsMask;
    if (pContactGeom && (pContactGeom->m_pBaseGeom->m_lControl & BASEGEOM_Stairs)) {
        m_CurrentStatus |= PLAYER_STATUS_StairsContact;
        float fStairsMinMoveDiff = fFrameStep * 10.0f;
        if (vCurrentFrom[1] + fStairsMinMoveDiff < vTo[1])
            m_CurrentStatus |= PLAYER_STATUS_StairsUp;
        if (vTo[1] + fStairsMinMoveDiff < vCurrentFrom[1])
            m_CurrentStatus |= PLAYER_STATUS_StairsDown;
    }
    pCollisionBox->OverrideFrameTime(0, 0.0f);
    pMovement->OverrideFrameTime(0.0f, 0.0f);
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    pMovement->FrameUpdate();
}

// 0x001cf614: ZPlayer::SetContactGeom (116 bytes)
void ZPlayer::SetContactGeom(const REF rContactGeom) {
    ZGEOM *pContactGeom = ZGEOM::RefToPtr(rContactGeom);
    if (pContactGeom) {
        ZBaseGeom *pDynamicParent = pContactGeom->m_pBaseGeom->GetDynamicParent();
        if (pDynamicParent) {
            pDynamicParent->GetRootTM(m_mPrevContact, m_vPrevContact);
        }
        if (GetContactGeom() != rContactGeom) {
            m_rContactGeom = rContactGeom;
        }
    } else {
        m_rContactGeom = 0;
    }
}

// 0x001cf688: ZPlayer::UpdateAllDisplay (8 bytes)
void ZPlayer::UpdateAllDisplay() {}

// 0x001cf690: ZPlayer::Die (64 bytes)
void ZPlayer::Die(const float (&)[3], const float (&)[3], const float fDamage) {
    RemoveCurrentLnkAction();
    m_pActiveMovement->TerminateControl(true);
}

// 0x001cf6d0: ZPlayer::AdjustMovePoolSpeed (8 bytes)
void ZPlayer::AdjustMovePoolSpeed(const float *vFrom, float *vSpeed, float fFramesPassed) {}

// 0x001cf6d8: ZPlayer::SetMoveSpeeds (32 bytes)
void ZPlayer::SetMoveSpeeds(const float *vMoveSpeed) {
    float *vCenterSpeed = m_vCenterSpeed;
    float x = vMoveSpeed[0];
    float y = vMoveSpeed[1];
    float z = vMoveSpeed[2];
    vCenterSpeed[0] = x;
    vCenterSpeed[1] = y;
    vCenterSpeed[2] = z;
}

// 0x001cf6f8: ZPlayer::GetMoveSpeeds (32 bytes)
void ZPlayer::GetMoveSpeeds(float *vMoveSpeed) const {
    const float *vCenterSpeed = m_vCenterSpeed;
    float x = vCenterSpeed[0];
    float y = vCenterSpeed[1];
    float z = vCenterSpeed[2];
    vMoveSpeed[0] = x;
    vMoveSpeed[1] = y;
    vMoveSpeed[2] = z;
}

// 0x001cf718: ZPlayer::SetDialog (100 bytes)
void ZPlayer::SetDialog(const bool bEnable) {
    if (!bEnable && GetDialog()) {
        StopAllAnims(false);
    }
    ZLNKWHANDS::SetDialog(bEnable);
}

// 0x001cf77c: ZPlayer::GodMode (16 bytes)
bool ZPlayer::GodMode() const {
    return g_lGodMode != 0;
}

// 0x001cf78c: ZPlayer::SetGodMode (16 bytes)
void ZPlayer::SetGodMode(bool bGodMode) {
    g_lGodMode = bGodMode;
}

// 0x001cf79c: ZPlayer::MoveCenterToMatPos (656 bytes)
void ZPlayer::MoveCenterToMatPos(const float *m0, const float *p0) {
    V3 p1;
    M33 m1;
    v3copy(p1, p0);
    mcpy(m1, m0);
    if (!IsInCutSequence()) {
        char pMemBuffer[65536];
        ZCollisionBox *pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(pMemBuffer, 65536);
        ZMovementBase *pMovement = GetMovement(PLAYER_MOVEMENT_Stand);
        pMovement->m_pCollisionBox = pCollisionBox;
        V3 vFrom;
        V3 vTo;
        V3 vSpeed;
        v3copy(vFrom, p1);
        v3copy(vTo, p1);
        vFrom[1] += 50.0f;
        vTo[1] -= 10.0f;
        PositionCollisionBox(pCollisionBox, 0, vFrom, vTo, 0);
        pCollisionBox->GetStrips(COLIMASK_Sight);
        vreset(vSpeed);
        SetContactGeom(0);
        if (pMovement->CheckMovingSphereCollision(&m_SphereImpact, m1, vFrom, m1, vTo, vSpeed)) {
            v3copy(p1, vTo);
            SetGroundContact(true);
        } else {
            SetGroundContact(false);
        }
        vsetzero(m_vCenterSpeed);
        ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
        pMovement->m_pCollisionBox = 0;
    }
    CalcBonesFromMotion(m1, p1, m1, p1);
    SetGroupPos(m1, p1);
    UpdateTargets();
}

// 0x001cfa2c: ZPlayer::MoveToMatPos (72 bytes)
void ZPlayer::MoveToMatPos(const float *m0, const float *p0) {
    V3 vCenter;
    vCenter[0] = p0[0];
    vCenter[1] = p0[1] + m_fCenterHeight;
    vCenter[2] = p0[2];
    MoveCenterToMatPos(m0, vCenter);
}

// 0x001cfa74: ZPlayer::SetActiveUpperBody (216 bytes)
void ZPlayer::SetActiveUpperBody(V1 fAnimPrc) {
    if (!(m_CurrentStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running))) {
        fAnimPrc = 0.0f;
    }
    uint32 iFrameControl = 0;
    Animation::Header *pAnimHeader[2] = { 0, 0 };
    float fDualFrameBlendPrc = 0.0f;
    GetCurrentUBAnim(pAnimHeader, &iFrameControl, &fDualFrameBlendPrc);
    if (pAnimHeader[0]) {
        SetBoneFrameBlend(pAnimHeader[0], fAnimPrc, pAnimHeader[0]->m_BlendFrames * 0.04f, false, iFrameControl);
    }
    if (pAnimHeader[1]) {
        SetBoneFrameBlend(pAnimHeader[1], 0.0f, 0.0f, false, iFrameControl);
        pAnimHeader[1] = 0;
    }
}

// 0x001cfb4c: ZPlayer::GetCurrentUBAnim (56 bytes)
void ZPlayer::GetCurrentUBAnim(Animation::Header **pAnimHeader, uint32 *pFrameControl, float *fDualFrameBlendPrc) {
    pAnimHeader[0] = GetCurrentUBAnim(pFrameControl);
    pAnimHeader[1] = 0;
}

// 0x001cfb84: ZPlayer::CalcBonesFromMotion (456 bytes)
void ZPlayer::CalcBonesFromMotion(const float *mFrom, const float *vFrom, const float *mTo, const float *vTo) {
    if (!UseMovementAnimation()) {
        Animation::Header *pUseAnim = 0;
        int32 iControl = 0;
        float fAnimPrc = m_pActiveMovement->GetActiveAnim(&pUseAnim, mFrom, vFrom, mTo, vTo, iControl);
        if (fAnimPrc < m_fLastAnimPrc && pUseAnim) {
            bool bUpperBody = pUseAnim->m_Mask & Animation::HEADERMASK_UpperBody;
            StartAnimSound(pUseAnim->m_SoundIndex, !bUpperBody, 0, 0.0f, false, 0);
        }
        m_fLastAnimPrc = fAnimPrc;
        if (!pUseAnim)
            pUseAnim = m_pRemLastAnim;
        if (pUseAnim && !(m_CurrentStatus & PLAYER_STATUS_Dead)) {
            if (m_pRemLastAnim != pUseAnim) {
                if (m_pRemLastAnim)
                    m_fRemLastAnimStartTime = float(g_pSysInterface->FrameTime);
                else
                    m_fRemLastAnimStartTime = -1000.0f;
                m_pRemLastAnim = pUseAnim;
            }
            SetBoneFrameBlend(pUseAnim, fAnimPrc, m_pActiveMovement->BlendInSpeed(pUseAnim), false, iControl);
            if (!m_pActiveMovement->DisableUpperBody())
                SetActiveUpperBody(fAnimPrc);
        }
    }
    UpdateCurrentLnkAction();
}

// 0x001cfd4c: ZPlayer::CallBackAimInPosition (360 bytes)
void ZPlayer::CallBackAimInPosition() {
    SetRHandItemState(IS_ACTIVATE);
    ZItemWeapon *pRW = GetRHandWeapon();
    ZItemWeapon *pLW = GetLHandWeapon();
    if (pRW && pLW) {
        uint32 wtR = pRW->GetWeaponTemplate()->GetWeaponType();
        uint32 wtL = pLW->GetWeaponTemplate()->GetWeaponType();
        if (wtR < WT_SUBMACHINEGUN && wtL < WT_SUBMACHINEGUN)
            SetLHandItemState(IS_ACTIVATE);
    }
    REF rOSD = CComRead(g_pEngineData->GetSceneCom(), "rOSD");
    if (rOSD)
        SendCommand(rOSD, g_pEngineData->RegisterZMsg("MSG_UPDATEITEMINFO", 0, 0, 0), 0);
}

// 0x001cfeb4: ZPlayer::UpdateBreathing (8 bytes)
void ZPlayer::UpdateBreathing() {}

// 0x001cfebc: CheckPointInsideBox (172 bytes)
bool CheckPointInsideBox(const float *vPoint, const float *m0, const float *p0, const float *s0) {
    V3 vOffset;
    vsub(vOffset, vPoint, p0);
    vmmul(vOffset, m0);
    if (ZAbs(vOffset[0]) > s0[0] || ZAbs(vOffset[1]) > s0[1] || ZAbs(vOffset[2]) > s0[2])
        return false;
    return true;
}

// 0x001cff68: ZPlayer::GetNearestEnemy (876 bytes)
OBM_FN REF ZPlayer::GetNearestEnemy(const float *v0, const float *s0) {
    REF rNearest = 0;
    V1 fNearestDistance = 1e38f;
    M33 m0;
    V3 p0;
    V3 v1;
    GetRootCenter(m0, p0);
    vmmul(v1, v0, m0);
    vadd(p0, p0, v1);
    REFTAB32 rtGeoms;
    ZBaseGeom *GroupList[2048];
    uint32 lNrGroups = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(GroupList, GroupList + 2048, GT_Groups, m0, p0, s0, COLIMASK_Background, false, true, true);
    for (uint32 a = 0; a != lNrGroups; a++) {
        for (ZBaseGeom *pZGeom = static_cast<ZGROUP *>(GroupList[a]->m_pExtraGeom)->m_pGroupFirst;
            pZGeom; pZGeom = pZGeom->Next()) {
            if (!pZGeom->m_pExtraGeom)
                continue;
            if (!stristr(pZGeom->m_pExtraGeom->Name(), "ground"))
                continue;
            ZGEOM *pEnemy = pZGeom->m_pExtraGeom;
            if (!IsGeomType<ZActor>(pEnemy))
                continue;
            if (!static_cast<ZActor *>(pEnemy)->GetActorState())
                continue;
            if (!IsValidEnemy(pEnemy))
                continue;
            V3 p1;
            pEnemy->GetCen(p1);
            p1[1] += 25.0f;
            pEnemy->GetRootPoint(p1);
            if (!CheckPointInsideBox(p1, m0, p0, s0))
                continue;
            M33 m0;
            M33 m1;
            V3 v0;
            V3 v1;
            GetBoneMatPos(m0, v0, HEAD);
            GetRootPoint(v0);
            static_cast<ZLNKOBJ *>(pEnemy)->GetBoneMatPos(m1, v1, HEAD);
            pEnemy->GetRootPoint(v1);
            v1[1] += 20.0f;
            v0[1] += 20.0f;
            COLI coli;
            coli.m_bBothSides = true;
            v3copy(coli.lp, v0);
            vsub(coli.ln, v1, v0);
            if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Sight, -1, true, false))
                continue;
            V1 fDistance = vdist(p0, p1);
            if (fDistance < fNearestDistance) {
                fNearestDistance = fDistance;
                rNearest = pEnemy->GetRef();
            }
        }
    }
    return rNearest;
}

// 0x001d02d4: ZPlayer::SetGroupPos (160 bytes)
void ZPlayer::SetGroupPos(const float *Mat, const float *Pos) {
    if (g_pEngineData->m_pEntityTracker)
        g_pEngineData->m_pEntityTracker->PathFinder()->TeleportNode(&m_Entity, Pos);
    V3 groupPosition;
    vaddscalar(groupPosition, Pos, Mat + 3, -m_fCenterHeight);
    m_pBaseGeom->ParentGroup()->SetRootTM(Mat, groupPosition);
}

// 0x001d0374: ZPlayer::GetRootCenter (36 bytes)
void ZPlayer::GetRootCenter(float *m0, float *p0) const {
    GetCenterMatPos(m0, p0);
}

// 0x001d0398: ZPlayer::GetCenterMatPos (76 bytes)
void ZPlayer::GetCenterMatPos(float *m0, float *p0) const {
    GetRootTM(m0, p0);
    vaddscalar(p0, &m0[3], m_fCenterHeight);
}

// 0x001d03e4: ZPlayer::GetCenterSphere (84 bytes)
void ZPlayer::GetCenterSphere(float *m0, float *p0, float *s0) const {
    GetCenterMatPos(m0, p0);
    const float *pSize = m_vCenterSize;
    float x = pSize[0];
    float y = pSize[1];
    float z = pSize[2];
    s0[0] = x;
    s0[1] = y;
    s0[2] = z;
}

// 0x001d0438: ZPlayer::ReloadLHandItem (36 bytes)
void ZPlayer::ReloadLHandItem(ZItem *pReloadItem) {
    DragBody(0);
}

// 0x001d045c: ZPlayer::ReloadRHandItem (36 bytes)
void ZPlayer::ReloadRHandItem(ZItem *pReloadItem) {
    DragBody(0);
}

// 0x001d0480: ZPlayer::ForceLHandItem (216 bytes)
void ZPlayer::ForceLHandItem(ZItem *pItem, bool bBruteForce) {
    ITEMHANDS eItemHands = GetLHandItemType();
    if (!bBruteForce && eItemHands) {
        if (eItemHands == IH_ONEHANDED) {
            AddAction(LNKACTION_PutItem, 0);
        } else {
            AddAction(LNKACTION_DropItem, 0);
        }
    } else if (!pItem) {
        AttachLHandItem(0);
    } else {
        AttachLHandItem(pItem->GetRef());
        pItem->SetState(IS_NORMAL, 0);
    }
}

// 0x001d0558: ZPlayer::ForceRHandItem (216 bytes)
void ZPlayer::ForceRHandItem(ZItem *pItem, bool bBruteForce) {
    ITEMHANDS eItemHands = GetRHandItemType();
    if (!bBruteForce && eItemHands) {
        if (eItemHands == IH_ONEHANDED) {
            AddAction(LNKACTION_PutItemAlt, 0);
        } else {
            AddAction(LNKACTION_DropItemAlt, 0);
        }
    } else if (!pItem) {
        AttachRHandItem(0);
    } else {
        AttachRHandItem(pItem->GetRef());
        pItem->SetState(IS_NORMAL, 0);
    }
}

// 0x001d0630: ZPlayer::RegisterMovement (40 bytes)
void ZPlayer::RegisterMovement(ZMovementBase *pMovementBase) {
    m_Movements[pMovementBase->GetType()] = pMovementBase;
    if (m_lHighestMovementType < pMovementBase->GetType()) {
        m_lHighestMovementType = pMovementBase->GetType();
    }
}

// 0x001d0658: ZPlayer::SetActiveMovement (48 bytes)
void ZPlayer::SetActiveMovement(uint32 lType) {
    m_pActiveMovement = GetMovement(lType);
}

// 0x001d0688: ZPlayer::GetMovement (16 bytes)
ZMovementBase *ZPlayer::GetMovement(uint32 lType) const {
    return m_Movements[lType];
}

// 0x001d0698: ZPlayer::GetActiveMovementType (12 bytes)
uint32 ZPlayer::GetActiveMovementType() const {
    return m_pActiveMovement->GetType();
}

// 0x001d06a4: ZPlayer::GetActiveMovement (8 bytes)
ZMovementBase *ZPlayer::GetActiveMovement() const {
    return m_pActiveMovement;
}

// 0x001d06ac: ZPlayer::CreateMovements (300 bytes)
void ZPlayer::CreateMovements() {
    uint32 movementType = 0;
    if (m_lHighestMovementType) {
        ZMovementBase **movement = m_Movements;
        do {
            delete *movement++;
            ++movementType;
        } while (movementType != m_lHighestMovementType);
    }
    memset(m_Movements, 0, sizeof(m_Movements));
    RegisterMovement(CreateMovementAnimation());
    RegisterMovement(CreateMovementBaseMove());
    RegisterMovement(CreateMovementStand());
    RegisterMovement(CreateMovementGuide());
    SetActiveMovement(PLAYER_MOVEMENT_Stand);
}

// 0x001d07d8: ZPlayer::CreateMovementBaseMove (72 bytes)
ZMovementBase *ZPlayer::CreateMovementBaseMove() {
    return new ZMovementBaseMove(this, PLAYER_MOVEMENT_BaseMove);
}

// 0x001d0820: ZPlayer::CreateMovementStand (72 bytes)
ZMovementBase *ZPlayer::CreateMovementStand() {
    return new ZMovementStand(this, PLAYER_MOVEMENT_Stand);
}

// 0x001d0868: ZPlayer::CreateMovementGuide (72 bytes)
ZMovementBase *ZPlayer::CreateMovementGuide() {
    return new ZMovementGuide(this, PLAYER_MOVEMENT_Guide);
}

// 0x001d08b0: ZPlayer::CreateMovementAnimation (72 bytes)
ZMovementBase *ZPlayer::CreateMovementAnimation() {
    return new ZMovementAnimation(this, PLAYER_MOVEMENT_Animation);
}

// 0x001d08f8: ZPlayer::GetCamera (52 bytes)
ZCAMERA *ZPlayer::GetCamera() const {
    return static_cast<ZCAMERA *>(ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
}

// 0x001d092c: ZPlayer::SetMovePoolWeight (20 bytes)
void ZPlayer::SetMovePoolWeight(float w) {
    if (m_pkBoid) {
        m_pkBoid->SetWeight(w);
    }
}

// 0x001d0940: ZPlayer::GetMovePoolWeight (24 bytes)
float ZPlayer::GetMovePoolWeight() {
    if (m_pkBoid) {
        return m_pkBoid->GetWeight();
    }
    return 0.0f;
}

// 0x001d0958: __static_initialization_and_destruction_0 (896 bytes)

// 0x001d0cd8: global constructors keyed to PlayerTestControl (28 bytes)

// 0x001d0cf4: global destructors keyed to PlayerTestControl (28 bytes)

// 0x00445b78: ZPlayer::GetProperties (12 bytes)
const ZPropertyInfo &ZPlayer::GetProperties() const {
    return Info;
}

// 0x00445b84: ZPlayer::GetObjectId (12 bytes)
TypeID ZPlayer::GetObjectId() const {
    return m_Id;
}

// 0x00445b90: ZPlayer::GetObjectIdAndMask (28 bytes)
void ZPlayer::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00445bac: ZPlayer::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPlayer::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00445bb8: ZPlayer::OperateObject (8 bytes)
void ZPlayer::OperateObject(ZAction *pAction) {}

// 0x00445bc0: ZPlayer::GetGroundContact (8 bytes)
// The reference loads the one-byte flag at 0x520 and returns it unchanged;
// SetGroundContact writes the same field.
bool ZPlayer::GetGroundContact() const {
    return m_bGroundContact;
}

// 0x00445bc8: ZPlayer::SetGroundContact (12 bytes)
void ZPlayer::SetGroundContact(bool bGroundContact) {
    m_bGroundContact = bGroundContact;
}

// 0x00445bd4: ZPlayer::GetCenterHeight (8 bytes)
// The reference returns the center height member at 0x54c; no other state is
// read.
float ZPlayer::GetCenterHeight() const {
    return m_fCenterHeight;
}

// 0x00445bdc: ZPlayer::CenterSpeed (12 bytes)
const V3 &ZPlayer::CenterSpeed() const {
    return m_vCenterSpeed;
}

// 0x00445be8: ZPlayer::GetActualSpeed (8 bytes)
// The reference loads the scalar speed at 0x548 and returns it; no other state
// is read.
float ZPlayer::GetActualSpeed() {
    return m_fSpeed;
}

// 0x00445bf0: ZPlayer::ControlsEnabled (8 bytes)
bool ZPlayer::ControlsEnabled() const {
    return m_bControlsEnabled;
}

// 0x00445bf8: ZPlayer::GetStatus (8 bytes)
// The reference returns the status word at 0x388; IsSneaking and IsDead test
// individual bits of the same field, and the controls lock methods save it.
int32 ZPlayer::GetStatus() const {
    return m_CurrentStatus;
}

// 0x00445c00: ZPlayer::IsWalking (16 bytes)
bool ZPlayer::IsWalking() const {
    return (m_CurrentStatus & PLAYER_STATUS_Walking) != 0;
}

// 0x00445c10: ZPlayer::IsRunning (16 bytes)
bool ZPlayer::IsRunning() const {
    return (m_CurrentStatus & PLAYER_STATUS_Running) != 0;
}

// 0x00445c20: ZPlayer::IsSneaking (16 bytes)
bool ZPlayer::IsSneaking() const {
    return (m_CurrentStatus & PLAYER_STATUS_Sneaking) != 0;
}

// 0x00445c30: ZPlayer::IsDead (16 bytes)
bool ZPlayer::IsDead() const {
    return (m_CurrentStatus & PLAYER_STATUS_Dead) != 0;
}

// 0x00445c40: ZPlayer::GetLastAnimPrc (8 bytes)
float ZPlayer::GetLastAnimPrc() const {
    return m_fLastAnimPrc;
}

// 0x00445c48: ZPlayer::SetLastAnimPrc (8 bytes)
void ZPlayer::SetLastAnimPrc(float fPrc) {
    m_fLastAnimPrc = fPrc;
}

// 0x00445c50: ZPlayer::HumanShieldLockSpineToHero (8 bytes)
bool ZPlayer::HumanShieldLockSpineToHero() { return false; }

// 0x00445c58: ZPlayer::GetCurrentUBAnim (8 bytes)
Animation::Header *ZPlayer::GetCurrentUBAnim(uint32 *pFrameControl) { return 0; }

// 0x00445c60: ZPlayer::GetSpeedModifier (28 bytes)
void ZPlayer::GetSpeedModifier(float *v0) {
    zmath::vset(v0, 1.0f, 1.0f, 1.0f);
}

// 0x00445c7c: ZPlayer::OnCollision (8 bytes)
void ZPlayer::OnCollision(const float *p0, const float *s0, ZMoveNotify *pMoveModify) {}

// 0x00445c84: ZPlayer::IsCollisionEnabled (8 bytes)
bool ZPlayer::IsCollisionEnabled() const {
    return m_bCollisionEnabled;
}

// 0x00445c8c: ZPlayer::OnMoveNotifyLargeObj (8 bytes)
void ZPlayer::OnMoveNotifyLargeObj(ZMoveNotify *pMoveModify) {}

// 0x00445c94: ZPlayer::IsValidEnemy (8 bytes)
bool ZPlayer::IsValidEnemy(ZGEOM *pEnemy) {
    return true;
}

// 0x00445c9c: ZPlayer::GetCameraOrientation (8 bytes)
void ZPlayer::GetCameraOrientation(float *m, float *p) {}

// 0x00445ca4: ZGeomValidator<ZPlayer>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZPlayer>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00445cb8: ZFactoryProducerPure<ZPlayer>::Create (8 bytes)
template ZGEOM *ZFactoryProducerPure<ZPlayer>::Create(ZGEOMCLASSINFO &);

