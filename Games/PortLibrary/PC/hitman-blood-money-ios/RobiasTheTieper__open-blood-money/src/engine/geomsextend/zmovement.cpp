#include "engine/geomsextend/zmovement.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zshape.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/extpolymath.h"

uint32 Link_ZMovementBase;
TAudioPropertyID ZMovementBase::m_MaterialProperty_Sound = 0;

static inline float ZCeil(float a) {
    int32 l = static_cast<int32>(a);
    float f;
    if (a == static_cast<float>(l)) {
        return a;
    }
    if (a < 0.0f) {
        f = static_cast<float>(l);
    } else {
        f = static_cast<float>(l + 1);
    }
    return f;
}

static inline float ZMaxAbs3(const float *v) {
    const float fAbsX = ZAbs(v[0]);
    const float fAbsY = ZAbs(v[1]);
    const float fAbsZ = ZAbs(v[2]);
    if (fAbsY < fAbsX && fAbsZ < fAbsX) {
        return fAbsX;
    }
    return fAbsY < fAbsZ ? fAbsZ : fAbsY;
}

enum PlayerStatusExtraFlag {
    PLAYER_STATUS_Bit27 = 0x08000000
};

// 0x001c9548: ZMovementBase::ZMovementBase (96 bytes)
ZMovementBase::ZMovementBase(ZPlayer *pPlayer, uint32 lType) {
    m_pPlayer = pPlayer;
    m_lType = lType;
    m_bPushOut = true;
    m_fAnimPrc = 0.0f;
    m_fFrameTime = 0.0f;
    m_fDeltaFrameTime = 0.0f;
    m_pCollisionBox = 0;
    m_MaterialProperty_Sound = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("ContactSound");
}

// 0x001c95a8: ZMovementBase::~ZMovementBase (16 bytes)
ZMovementBase::~ZMovementBase() {}

// 0x001c95e8: ZMovementBase::BlendInSpeed (24 bytes)
float ZMovementBase::BlendInSpeed(const Animation::Header *pAnim) {
    return pAnim->m_BlendFrames * 0.04f;
}

// 0x001c9600: ZMovementBase::WantControl (8 bytes)
bool ZMovementBase::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    return true;
}

// 0x001c9608: ZMovementBase::TerminateControl (8 bytes)
bool ZMovementBase::TerminateControl(bool bForce) { return true; }

// 0x001c9610: ZMovementBase::AnimEnd (8 bytes)
void ZMovementBase::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
}

// 0x001c9618: ZMovementBase::OverrideFrameTime (12 bytes)
void ZMovementBase::OverrideFrameTime(float fFrameTime, float fDeltaFrameTime) {
    m_fFrameTime = fFrameTime;
    m_fDeltaFrameTime = fDeltaFrameTime;
}

// 0x001c9624: ZMovementBase::FrameTime (60 bytes)
float ZMovementBase::FrameTime() const {
    return m_fFrameTime == 0.0f ? static_cast<float>(g_pSysInterface->FrameTime) : m_fFrameTime;
}

// 0x001c9660: ZMovementBase::DeltaTime (40 bytes)
float ZMovementBase::DeltaTime() const {
    return m_fDeltaFrameTime == 0.0f ? g_pSysInterface->DeltaFrameTime : m_fDeltaFrameTime;
}

// 0x001c9688: ZMovementBase::CalcNewPosAndSpeed (456 bytes)
void ZMovementBase::CalcNewPosAndSpeed(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    V3 speed;
    V3 angleSpeed;
    float framesPassed = DeltaTime() * 60.0f;
    CalcNewSpeed(mFrom, vFrom, speed, angleSpeed);
    vscalar(angleSpeed, framesPassed);
    mcpy(mTo, mFrom);
    if (!vIsZero(angleSpeed)) {
        mrot(mTo, angleSpeed);
        vnorm(mTo);
        vcross(mTo + 6, mTo + 3, mTo);
        vnorm(mTo + 6);
        vcross(mTo + 3, mTo, mTo + 6);
        vnorm(mTo + 3);
    }
    AddGravityToSpeed(vSpeed, framesPassed);
    vadd(vSpeed, speed);
    m_pPlayer->AdjustMovePoolSpeed(vFrom, vSpeed, framesPassed);
    vaddscalar(vTo, vFrom, vSpeed, framesPassed);
}

// 0x001c9850: ZMovementBase::AddGravityToSpeed (44 bytes)
void ZMovementBase::AddGravityToSpeed(float *vSpeed, float fFramesPassed) {
    vSpeed[0] = 0.0f;
    vSpeed[2] = 0.0f;
    vaddscalar(vSpeed, m_pPlayer->m_vGravity, fFramesPassed);
}

// 0x001c987c: ZMovementBase::GetActiveAnimMovement (388 bytes)
bool ZMovementBase::GetActiveAnimMovement(const float *mFrom, const float *vFrom, float *mTo, float *vTo) const {
    M33 groundMatrix;
    V3 groundPosition;
    M33 identity;
    M33 blendedMatrix;
    V3 origin;
    if (!m_pPlayer->GetActiveAnimMovement(groundMatrix, groundPosition)) {
        mcpy(mTo, mFrom);
        float x = vFrom[0];
        float y = vFrom[1];
        float z = vFrom[2];
        vTo[0] = x;
        vTo[1] = y;
        vTo[2] = z;
        return false;
    }
    float blend = 0.0f;
    if (g_pSysInterface->DeltaFrameTime != 0.0f)
        blend = DeltaTime() / g_pSysInterface->DeltaFrameTime;
    mreset(identity);
    float *zeroPosition = origin;
    zeroPosition[2] = 0.0f;
    zeroPosition[1] = 0.0f;
    zeroPosition[0] = 0.0f;
    mpul(blendedMatrix, identity, groundMatrix, blend);
    vpul(vTo, zeroPosition, groundPosition, blend);
    vmmul(vTo, mFrom);
    mmmul(mTo, mFrom, blendedMatrix);
    vadd(vTo, vFrom);
    return true;
}

// 0x001c9a00: ZMovementBase::ClassInit2 (8 bytes)
void ZMovementBase::ClassInit2() {
}

// 0x001c9a08: ZMovementBase::ChangeDimensions (8 bytes)
bool ZMovementBase::ChangeDimensions(float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const {
    return false;
}

// 0x001c9a10: ZMovementBase::CheckMovingSphereCollision (760 bytes)
bool ZMovementBase::CheckMovingSphereCollision(ZSphereImpact *pSphereImpact, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) const {
    if (!m_pPlayer->m_bCollisionEnabled) {
        return false;
    }
    V3 vRealSpeed;
    vsub(vRealSpeed, vTo, vFrom);
    float fSpeed = ZMaxAbs3(vRealSpeed);
    if (fSpeed > 100000.0f) {
        fSpeed = 1.0f;
    }
    float fNumIters = ZCeil(fSpeed / 10.0f);
    bool bGroundContact = false;
    V3 vSpeedAcc;
    vreset(vSpeedAcc);
    if (fNumIters > 1.0f) {
        V3 vStep;
        V3 vCurrentFrom;
        V3 vCurrentTo;
        v3copy(vCurrentFrom, vFrom);
        for (int32 i = 0; i < fNumIters; i++) {
            vscalar(vStep, vRealSpeed, 1.0f / fNumIters);
            vadd(vCurrentTo, vCurrentFrom, vStep);
            bGroundContact |= m_pCollisionBox->MovingSphereCollision(pSphereImpact, vCurrentFrom, vCurrentTo, m_pPlayer->m_vCenterSize, vStep);
            v3copy(vCurrentFrom, vCurrentTo);
            if (vlen2(vStep) < 0.0001220703125f) {
                break;
            }
            vadd(vSpeedAcc, vStep);
        }
        v3copy(vTo, vCurrentTo);
        float fDeltaTime = DeltaTime();
        if (fDeltaTime != 0.0f) {
            vscalar(vSpeed, vSpeedAcc, 1.0f / 60.0f / fDeltaTime);
        }
    } else {
        return m_pCollisionBox->MovingSphereCollision(pSphereImpact, vFrom, vTo, m_pPlayer->m_vCenterSize, vSpeed);
    }
    return bGroundContact;
}

// 0x001c9d08: ZMovementBase::CheckCollision (840 bytes)
bool ZMovementBase::CheckCollision(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) const {
    bool bRet = false;
    for (int32 iC = 0; iC < 4; iC++) {
        ZPlayer *pPlayer = g_pGameData->GetPlayer(iC);
        if (pPlayer && m_pPlayer != pPlayer && pPlayer->Active()) {
            V3 vPos;
            V3 vLine;
            V3 vSize;
            M33 mObjMat;
            vreset(vPos);
            mreset(mObjMat);
            pPlayer->GetRootTM(mObjMat, vPos);
            pPlayer->GetSize(vSize);
            vsub(vLine, vPos, vTo);
            if (ZAbs(vLine[1]) < vSize[1] * 2.0f) {
                vLine[1] = 0.0f;
                float fDist = vlen(vLine);
                if (fDist < vSize[0]) {
                    float fScale = (vSize[0] - fDist) / (vSize[0] / 2.0f);
                    vneg(vLine);
                    vscalar(vLine, fScale);
                    vadd(vTo, vLine);
                }
            }
        }
    }
    V3 vNewPosition;
    V3 vNewDimensions;
    bRet = CheckMovingSphereCollision(&m_pPlayer->m_SphereImpact, mFrom, vFrom, mTo, vTo, vSpeed);
    if (ChangeDimensions(vNewPosition, vNewDimensions, vTo, m_pPlayer->m_vCenterSize)) {
        v3copy(vTo, vNewPosition);
        v3copy(m_pPlayer->m_vCenterSize, vNewDimensions);
        m_pPlayer->m_fCenterHeight = vNewDimensions[1];
    }
    if (m_pPlayer->m_SphereImpact.m_bGroundContact) {
        m_pPlayer->SetContactMaterialDescID(m_pPlayer->m_SphereImpact.m_iGroundMaterial);
        TMaterialDescID lMaterialDescID(m_pPlayer->m_SphereImpact.m_iGroundMaterial ? m_pPlayer->m_SphereImpact.m_iGroundMaterial : 1);
        ZGEOM *pFootDustTemplate = ZGEOM::RefToPtr(
            BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResourceProperty(lMaterialDescID, ZIKLNKOBJ::ContactDepris));
        m_pPlayer->SetFootDustTemplate(pFootDustTemplate);
        m_pPlayer->SetGroundContact(true);
    } else {
        m_pPlayer->SetGroundContact(false);
    }
    return bRet;
}

// 0x001ca050: ZMovementBase::Move (140 bytes)
void ZMovementBase::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    CalcNewPosAndSpeed(mFrom, vFrom, mTo, vTo, vSpeed);
    CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x001ca0dc: ZMovementBase::CalcNewSpeed (28 bytes)
void ZMovementBase::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    vsetzero(vAngleSpeed);
    vsetzero(vSpeed);
}

// 0x001ca0f8: ZMovementBase::GetAnims (8 bytes)
void ZMovementBase::GetAnims() {
}

// 0x001ca100: ZMovementBase::FindAnimHandle (28 bytes)
// The movement asks the player it belongs to which animation variation carries
// the requested name; the 2-byte handle returns unchanged through v0.
ZAnimVariationHandle ZMovementBase::FindAnimHandle(const char *pSearchName) const {
    return m_pPlayer->GetAnimVariationHandle(pSearchName);
}

// 0x001ca11c: ZMovementBase::GetAnimHeaderFromVariation (28 bytes)
// The movement asks its player for the animation header that the variation
// selects and reports null when the player has no such variation.
Animation::Header *ZMovementBase::GetAnimHeaderFromVariation(ZAnimVariationHandle hAnimVariation) {
    if (Animation::Header *pHeader = m_pPlayer->GetAnimHeaderFromVariation(hAnimVariation)) {
        return pHeader;
    }
    return 0;
}

// 0x001ca138: ZMovementBase::GetActiveAnim (8 bytes)
// The base movement keeps its current animation percentage; the query
// out-parameters are supplied by callers and ignored here.
float ZMovementBase::GetActiveAnim(Animation::Header **, const float *, const float *, const float *, const float *, int32 &) {
    return m_fAnimPrc;
}

// 0x001ca140: ZMovementBase::InitAnimGroundMovement (132 bytes)
void ZMovementBase::InitAnimGroundMovement(Animation::Header *pAnim, float fStartFrame) {
    if (!pAnim) {
        mreset(m_mGroundMovement);
        float *movement = m_vGroundMovement;
        vreset(movement);
    } else {
        m_pPlayer->GetGroundBoneAnimMatPos(m_mGroundMovement, m_vGroundMovement, pAnim, fStartFrame, false);
    }
    m_fGroundMovementLastFrame = fStartFrame;
}

// 0x001ca1c4: ZMovementBase::GetAnimGroundMovement (948 bytes)
void ZMovementBase::GetAnimGroundMovement(Animation::Header *pAnim, float fFrame, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bMirror) {
    M33 m0;
    M33 mDelta;
    V3 p0;
    V3 vDelta;
    m_pPlayer->GetGroundBoneAnimMatPos(m0, p0, pAnim, fFrame, bMirror);
    ZMatrixTransform<6>(mDelta, vDelta, m0, p0, m_mGroundMovement, m_vGroundMovement);
    ZMatrixTransformMul(mTo, vTo, mFrom, vFrom, mDelta, vDelta);
    mcpy(m_mGroundMovement, m0);
    v3copy(m_vGroundMovement, p0);
    m_fGroundMovementLastFrame = fFrame;
    vsub(vSpeed, vTo, vFrom);
}

// 0x001ca578: ZMovementStand::ZMovementStand (80 bytes)
ZMovementStand::ZMovementStand(ZPlayer *pPlayer, uint32 lType) : ZMovementBase(pPlayer, lType) {}

// 0x001ca618: ZMovementStand::~ZMovementStand (36 bytes)
ZMovementStand::~ZMovementStand() {}

// 0x001ca694: ZMovementStand::GetAnims (160 bytes)
void ZMovementStand::GetAnims() {
    m_Stand.SetAnimHandle(m_pPlayer, FindAnimHandle("Std_Pose"));
    m_AmbientStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Stand/Normal"));
    m_DragAmbient.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Ambient"));
    m_SneakAmbient.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Sneak/Stand"));
}

// 0x001ca734: ZMovementStand::GetActiveAnim (188 bytes)
float ZMovementStand::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = 0;
    if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        *pAnim = m_DragAmbient.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
        m_fAnimPrc = m_DragAmbient.GetFramePrc(m_fAnimPrc);
    } else if (!m_pPlayer->GetDialog() && (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_Sneaking)) {
        *pAnim = m_SneakAmbient.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
        m_fAnimPrc = m_SneakAmbient.GetFramePrc(m_fAnimPrc);
    } else {
        *pAnim = m_AmbientStand.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
        m_fAnimPrc = m_AmbientStand.GetFramePrc(m_fAnimPrc);
    }
    return m_fAnimPrc;
}

// 0x001ca7f0: ZMovementBaseMove::ZMovementBaseMove (360 bytes)
ZMovementBaseMove::ZMovementBaseMove(ZPlayer *pPlayer, uint32 lType) : ZMovementBase(pPlayer, lType), m_ttRemoveControlTime(0) {
    m_pCurrentSettings = 0;
    m_ttRemoveControlTime = 0;
}

// 0x001ca958: ZMovementBaseMove::ZMovementBaseMove (360 bytes)

// 0x001caac0: ZMovementBaseMove::~ZMovementBaseMove (36 bytes)
ZMovementBaseMove::~ZMovementBaseMove() {}

// 0x001cab3c: ZMovementBaseMove::WantControl (104 bytes)
bool ZMovementBaseMove::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    if (lStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running | PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight | PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight)) {
        TIMETYPE removeControlTime = g_pSysInterface->FrameTime + TIMETYPE(0.1f);
        m_ttRemoveControlTime = removeControlTime;
        return true;
    }
    return g_pSysInterface->FrameTime.secs < m_ttRemoveControlTime.secs;
}

// 0x001caba4: ZMovementBaseMove::Move (144 bytes)
void ZMovementBaseMove::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    m_pCurrentSettings = 0;
    CalcNewPosAndSpeed(mFrom, vFrom, mTo, vTo, vSpeed);
    CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x001cac34: ZMovementBaseMove::CalcNewSpeed (932 bytes)
void ZMovementBaseMove::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    vsetzero(vSpeed);
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    vsetzero(vAngleSpeed);
    float fStandTurnSpeed = 1.0f;
    float fWalkTurnSpeed = 5.0f;
    if (lStatus & PLAYER_STATUS_TurnLeft) {
        m_pCurrentSettings = &m_TurnLeft;
        vAngleSpeed[1] = -fStandTurnSpeed;
    } else if (lStatus & PLAYER_STATUS_TurnRight) {
        m_pCurrentSettings = &m_TurnRight;
        vAngleSpeed[1] = fStandTurnSpeed;
    }
    if (lStatus & PLAYER_STATUS_LeanLeft) {
        if (lStatus & PLAYER_STATUS_LeanShoot) {
            m_pCurrentSettings = &m_LeanOutLeftShoot;
            if (lStatus & PLAYER_STATUS_LeanReturn)
                vsub(vSpeed, m0 + 6);
            else
                vadd(vSpeed, m0 + 6);
        } else {
            m_pCurrentSettings = &m_LeanOutLeft;
        }
    } else if (lStatus & PLAYER_STATUS_LeanRight) {
        if (lStatus & PLAYER_STATUS_LeanShoot) {
            m_pCurrentSettings = &m_LeanOutRightShoot;
            if (lStatus & PLAYER_STATUS_LeanReturn)
                vadd(vSpeed, m0 + 6);
            else
                vsub(vSpeed, m0 + 6);
        } else {
            m_pCurrentSettings = &m_LeanOutRight;
        }
    }
    ZAnimVariationMoveset *pWalk = GetActiveWalkDefsList();
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        m_pCurrentSettings = pWalk->GetAnimVariationDefFromType(AT_LEFT);
        vadd(vSpeed, m0 + 6);
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        m_pCurrentSettings = pWalk->GetAnimVariationDefFromType(AT_RIGHT);
        vsub(vSpeed, m0 + 6);
    }
    if (lStatus & PLAYER_STATUS_Walking) {
        vAngleSpeed[1] = DegToRad(vAngleSpeed[1] * fWalkTurnSpeed);
        if (lStatus & PLAYER_STATUS_Backward) {
            m_pCurrentSettings = pWalk->GetAnimVariationDefFromType(AT_BACKWARD);
            vadd(vSpeed, m0);
        } else {
            m_pCurrentSettings = pWalk->GetAnimVariationDefFromType(AT_FORWARD);
            vsub(vSpeed, m0);
        }
    } else if (lStatus & PLAYER_STATUS_Running) {
        vAngleSpeed[1] = DegToRad(vAngleSpeed[1] * fWalkTurnSpeed);
        if (lStatus & PLAYER_STATUS_Backward) {
            m_pCurrentSettings = &m_RunBackward;
            vadd(vSpeed, m0);
        } else {
            if (lStatus & PLAYER_STATUS_StrafeLeft)
                m_pCurrentSettings = &m_RunForwardLeft;
            else if (lStatus & PLAYER_STATUS_StrafeRight)
                m_pCurrentSettings = &m_RunForwardRight;
            else
                m_pCurrentSettings = &m_RunForward;
            vsub(vSpeed, m0);
        }
    } else {
        vAngleSpeed[1] = vAngleSpeed[1] * DegToRad(5.0f);
    }
    float fUseSpeed = 1.0f;
    if (m_pCurrentSettings)
        fUseSpeed = m_pCurrentSettings->m_fSpeed;
    vsetlen(vSpeed, fUseSpeed);
}

// 0x001cafd8: ZMovementBaseMove::GetActiveAnim (96 bytes)
float ZMovementBaseMove::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    float fAnimPrc = 0.0f;
    if (m_pCurrentSettings) {
        *pAnim = m_pCurrentSettings->m_pLastAnimHeader;
        fAnimPrc = CalcMovementAnimPrc(*pAnim, m_pCurrentSettings->m_vCycleDir, mFrom, vFrom, mTo, vTo);
    }
    return fAnimPrc;
}

// 0x001cb038: ZMovementBaseMove::CalcMovementAnimPrc (308 bytes)
float ZMovementBaseMove::CalcMovementAnimPrc(Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo) {
    V3 displacement;
    V3 cycleDirection;
    cycleDirection[0] = vCycleDir[0];
    cycleDirection[1] = 0.0f;
    cycleDirection[2] = vCycleDir[2];
    float cycleLength = vnorm(cycleDirection);
    if (cycleLength != 0.0f) {
        float x = vTo[0] - vFrom[0];
        float y = vTo[1] - vFrom[1];
        float z = vTo[2] - vFrom[2];
        displacement[0] = x;
        displacement[1] = y;
        displacement[2] = z;
        vmtmul(displacement, mTo);
        displacement[1] = 0.0f;
        float advance = vlen(displacement) / cycleLength;
        CheckGroundContact(m_fAnimPrc, advance + m_fAnimPrc);
        m_fAnimPrc += advance;
    }
    m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
    if (m_fAnimPrc < 0.0f)
        m_fAnimPrc += 1.0f;
    return m_fAnimPrc;
}

// 0x001cb16c: ZMovementBase::CheckGroundContact (428 bytes)
void ZMovementBase::CheckGroundContact(float fOldAnimPrc, float fAnimPrc) {
    ZPlayer *pPlayer = m_pPlayer;
    int32 lStatus = pPlayer->m_CurrentStatus;
    if (lStatus & PLAYER_STATUS_Bit27) {
        return;
    }
    if (lStatus == PLAYER_STATUS_Running) {
        pPlayer->m_bRunning = true;
    } else {
        pPlayer->m_bRunning = false;
    }
    if (ZAbs(fOldAnimPrc - fAnimPrc) < 0.5f) {
        if ((fOldAnimPrc <= 0.25f && fAnimPrc > 0.25f) || (fOldAnimPrc > 0.75f && fAnimPrc <= 0.75f)) {
            pPlayer->EmitFootDustParticle(g_pSysInterface->FrameTime, pPlayer->RToeBoneIndex());
            pPlayer->MakeFootPrint(true);
        } else if ((fOldAnimPrc <= 0.75f && fAnimPrc > 0.75f) || (fOldAnimPrc > 0.25f && fAnimPrc <= 0.25f)) {
            pPlayer->EmitFootDustParticle(g_pSysInterface->FrameTime, pPlayer->LToeBoneIndex());
            pPlayer->MakeFootPrint(false);
        }
    }
}

// 0x001cb318: ZMovementBaseMove::GetActiveWalkDefsList (108 bytes)
ZAnimVariationMoveset *ZMovementBaseMove::GetActiveWalkDefsList() {
    ZAnimVariationMoveset *pMoveset = &m_NormalWalk;
    if (!m_pPlayer->GetDialog()) {
        if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_Sneaking) {
            pMoveset = &m_SneakWalk;
        }
    }
    if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        pMoveset = &m_DragWalk;
    }
    return pMoveset;
}

// 0x001cb384: ZMovementBaseMove::GetAnims (832 bytes)
void ZMovementBaseMove::GetAnims() {
    m_RunForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Forward"));
    m_RunForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Left"));
    m_RunForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Right"));
    m_RunBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Backwards"));
    m_RunStop.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Stop"));
    m_WalkForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Forward"));
    m_WalkBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Backwards"));
    m_WalkLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Left"));
    m_WalkRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Right"));
    m_DragForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Forward"));
    m_DragBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Backward"));
    m_DragLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Left"));
    m_DragRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Right"));

    m_NormalWalk.Add(&m_WalkForward, AT_FORWARD);
    m_NormalWalk.Add(&m_WalkBackward, AT_BACKWARD);
    m_NormalWalk.Add(&m_WalkLeft, AT_LEFT);
    m_NormalWalk.Add(&m_WalkRight, AT_RIGHT);

    m_SneakWalk.Add(&m_SneakForward, AT_FORWARD);
    m_SneakWalk.Add(&m_SneakBackward, AT_BACKWARD);
    m_SneakWalk.Add(&m_SneakLeft, AT_LEFT);
    m_SneakWalk.Add(&m_SneakRight, AT_RIGHT);

    m_DragWalk.Add(&m_DragForward, AT_FORWARD);
    m_DragWalk.Add(&m_DragBackward, AT_BACKWARD);
    m_DragWalk.Add(&m_DragLeft, AT_LEFT);
    m_DragWalk.Add(&m_DragRight, AT_RIGHT);

    float *vLeftCycleDir = m_LeanOutLeftShoot.m_vCycleDir;
    zmath::vset(vLeftCycleDir, 70.0f, 0.0f, 0.0f);
    m_LeanOutLeftShoot.m_fSpeed = 6.0f;

    float *vRightCycleDir = m_LeanOutRightShoot.m_vCycleDir;
    zmath::vset(vRightCycleDir, -70.0f, 0.0f, 0.0f);
    m_LeanOutRightShoot.m_fSpeed = 6.0f;
}

// 0x001cb6c4: ZMovementGuide::ZMovementGuide (112 bytes)
ZMovementGuide::ZMovementGuide(ZPlayer *pPlayer, uint32 lType) : ZMovementBaseMove(pPlayer, lType) {
    m_vOffset[0] = 0.0f;
    m_fActiveGuideTime = 0.0f;
    m_pGuideList = 0;
    m_fLadderAnimPrc = -1.0f;
    m_bOnLadder = false;
    m_bClimbOut = false;
    m_pActiveGuide = 0;
    m_bRewersed = false;
    float *vOffset = m_vOffset;
    vOffset[1] = 0.0f;
    vOffset[2] = 0.0f;
}

// 0x001cb734: ZMovementGuide::ZMovementGuide (112 bytes)

// 0x001cb7a4: ZMovementGuide::~ZMovementGuide (36 bytes)
ZMovementGuide::~ZMovementGuide() {}

// 0x001cb820: ZMovementGuide::ClassInit2 (72 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZMovementGuide::ClassInit2() {
    m_pGuideList = static_cast<ZLIST *>(g_pEngineData->m_pRoot->FindGeom("T1GuideList", 0));
}
#endif

// 0x001cb868: ZMovementGuide::GetAnims (72 bytes)
void ZMovementGuide::GetAnims() {
    ZMovementBaseMove::GetAnims();
    m_ClimbLadder.SetAnimHandle(m_pPlayer, FindAnimHandle("Climb_Ladder"));
}

// 0x001cb8b0: ZMovementGuide::TerminateControl (36 bytes)
bool ZMovementGuide::TerminateControl(bool bForce) {
    m_pActiveGuide = 0;
    m_pPlayer->m_CurrentStatus &= ~PLAYER_STATUS_AttachedToGuide;
    return true;
}

// 0x001cb8d4: ZMovementGuide::GotControl (24 bytes)
void ZMovementGuide::GotControl() {
    m_pPlayer->m_CurrentStatus |= PLAYER_STATUS_AttachedToGuide;
}

// 0x001cb8ec: ZMovementGuide::WantControl (1324 bytes)
bool ZMovementGuide::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide) {
        return true;
    }
    V3 vPlayerSpeed;
    V3 p1;
    V3 vGround;
    V3 v0;
    V3 v1;
    V3 vSegmentPos;
    v3copy(vPlayerSpeed, vSpeed);
    vPlayerSpeed[1] = 0.0f;
    if (vlen2(vPlayerSpeed) < 0.0001220703125f) {
        return false;
    }
    if (!m_pGuideList) {
        return false;
    }
    v3copy(vGround, p0);
    m_bRewersed = false;
    vGround[1] -= m_pPlayer->CenterSize()[1];
    if (!m_pGuideList->m_pZList) {
        return false;
    }
    RefRun RRun;
    m_pGuideList->m_pZList->RunInitNxtRef(&RRun);
    for (;;) {
        REF Ref = m_pGuideList->m_pZList->RunNxtRef(&RRun);
        if (!RRun._RunPtr) {
            break;
        }
        ZSHAPE *pShape = static_cast<ZSHAPE *>(ZGEOM::RefToPtr(Ref));
        uint32 a;
        p1[0] = vGround[0];
        p1[1] = vGround[1] + 105.0f;
        p1[2] = vGround[2];
        pShape->GetLocalPoint(p1);
        if (pShape->GetPointBoundDistance(p1) > 50.0f) {
            continue;
        }
        V3 vShapeEnds[2];
        float *pSegments[2];
        uint32 lUse = 0;
        for (a = 0; a != 2; a++) {
            float *pSegment = const_cast<float *>(pShape->GetSegment(static_cast<float>(a), 0));
            float fDist = pShape->GetDistToSegment(vSegmentPos, pSegment, p1);
            pSegments[a] = pSegment;
            v3copy(vShapeEnds[a], vSegmentPos);
            if (fDist < 50.0f) {
                lUse |= 1 << a;
            }
        }
        if (!lUse) {
            continue;
        }
        v3copy(v0, vShapeEnds[0]);
        v3copy(v1, vShapeEnds[1]);
        pShape->GetRootPoint(v0);
        pShape->GetRootPoint(v1);
        uint32 lNrIsTop = 0;
        if (v1[1] > v0[1]) {
            lNrIsTop = 1;
        }
        for (a = 0; a != 2; a++) {
            if (!(lUse & (1 << a))) {
                continue;
            }
            float *pSegment = pSegments[a];
            V1 fDot;
            v3copy(vSegmentPos, vShapeEnds[a]);
            v3copy(v1, vSegmentPos);
            pShape->GetRootPoint(v1);
            vsub(v1, vGround);
            v1[1] = 0.0f;
            if (ZDot(v1, vPlayerSpeed) < 0.0f) {
                continue;
            }
            pShape->GetSplineVelocity(v0, static_cast<float>(a));
            pShape->GetRootVect(v0);
            if (!a) {
                vneg(v0);
            }
            vnorm(v0);
            fDot = ZDot(m0, v0);
            if (lNrIsTop == a || fDot > 0.0f) {
                uint32 lStatus = m_pPlayer->m_CurrentStatus;
                if (!(lStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running))) {
                    if (lNrIsTop != a) {
                        continue;
                    }
                    fDot = -1.0f;
                }
                v3copy(m_vForward, v0);
                m_bRewersed = false;
                m_bLeftAsForward = false;
                m_bRightAsForward = false;
                if (lNrIsTop == a) {
                    if (fDot > 0.0f) {
                        m_bRewersed = true;
                    } else {
                        vneg(m_vForward);
                    }
                }
                if (!(lStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running))) {
                    if (lStatus & PLAYER_STATUS_StrafeLeft) {
                        m_bLeftAsForward = true;
                    } else {
                        if (lStatus & PLAYER_STATUS_StrafeRight) {
                            m_bRightAsForward = true;
                        }
                    }
                }
                m_pActiveGuide = pShape;
                float fTime = pShape->GetTimeFromPos(p1, pSegment);
                m_fActiveGuideTime = fTime;
                m_pActiveGuide->GetSplinePos(vSegmentPos, fTime);
                pShape->GetRootPoint(vSegmentPos);
                vSegmentPos[1] -= 105.0f;
                vsub(m_vOffset, vGround, vSegmentPos);
                m_bTurnOnExitRunning = false;
                return true;
            }
        }
    }
    return false;
}

// 0x001cbe18: ZMovementGuide::CalcNewSpeed (452 bytes)
void ZMovementGuide::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    ZMovementBaseMove::CalcNewSpeed(m0, p0, vSpeed, vAngleSpeed);
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    vsetzero(vSpeed);
    if (!(lStatus & (PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight))) {
        m_bRightAsForward = false;
        m_bLeftAsForward = false;
    }
    if (!(lStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running))) {
        if (!m_bOnLadder) {
            if (m_bLeftAsForward || m_bRightAsForward || m_bRewersed) {
                lStatus = PLAYER_STATUS_Walking;
                if (!m_bRewersed) {
                    lStatus = PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
                }
            }
        } else {
            if ((m_bLeftAsForward && (lStatus & PLAYER_STATUS_StrafeLeft)) || (m_bRightAsForward && (lStatus & PLAYER_STATUS_StrafeRight))) {
                lStatus = PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
            } else {
                if (m_bRewersed) {
                    vneg(m_vForward);
                    m_bRewersed = false;
                }
                return;
            }
        }
    }
    if (lStatus & PLAYER_STATUS_Backward) {
        vaddscalar(vSpeed, m_vForward, 1.0f);
        if (m_bRewersed) {
            vaddscalar(vSpeed, m0 + 3, 1.0f);
        } else {
            vaddscalar(vSpeed, m0 + 3, -1.0f);
        }
    } else {
        vaddscalar(vSpeed, m_vForward, -1.0f);
        if (m_bRewersed) {
            vaddscalar(vSpeed, m0 + 3, -1.0f);
        } else {
            vaddscalar(vSpeed, m0 + 3, 1.0f);
        }
    }
    float fUseSpeed = 3.0f;
    if (lStatus & PLAYER_STATUS_Running) {
        fUseSpeed = 5.0f;
    }
    vsetlen(vSpeed, fUseSpeed);
}

// 0x001cbfdc: ZMovementGuide::Move (256 bytes)
void ZMovementGuide::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    V3 speed;
    V3 angleSpeed;
    CalcNewSpeed(mFrom, vFrom, speed, angleSpeed);
    v3copy(vSpeed, speed);
    vscalar(speed, DeltaTime() * 25.0f);
    vadd(vTo, vFrom, speed);
    mcpy(mTo, mFrom);
    RunGuide(vFrom, mTo, vTo, speed);
}

// 0x001cc0dc: ZMovementGuide::RunGuide (1528 bytes)
void ZMovementGuide::RunGuide(const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        return;
    }
    V3 vGroundFrom;
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    V3 v0;
    V3 v1;
    V3 p2;
    const float fMaxTurnAngle = DegToRad(10.0f);
    v3copy(vGroundFrom, vFrom);
    vGroundFrom[1] -= m_pPlayer->CenterSize()[1];
    if (vlen2(vSpeed) < 0.0001220703125f) {
        m_pActiveGuide->GetSplinePosVelocity(p2, v0, m_fActiveGuideTime);
    } else {
        V3 vMove;
        v3copy(vMove, vSpeed);
        m_pActiveGuide->GetLocalVect(vMove);
        m_fActiveGuideTime = m_pActiveGuide->GetSplinePosVelocity(p2, v0, m_fActiveGuideTime, vMove);
        if (vlen(v0) < 0.0001220703125f) {
            m_pActiveGuide->GetSplinePosVelocity(p2, v0, 1.0f, vMove);
            zmath::vset(v0, 0.0f, 0.0f, 1.0f);
        }
    }
    m_pActiveGuide->GetRootPoint(p2);
    p2[1] -= 105.0f;
    v3copy(vTo, p2);
    m_pActiveGuide->GetRootVect(v0);
    vsub(v1, vTo, vFrom);
    vnorm(v1);
    vnorm(v0);
    if (ZAbs(v0[1]) < 0.9f) {
        V3 v2;
        V3 vToZ;
        if (ZDot(v0, v1) < 0.0f) {
            vneg(v0);
        }
        m_pActiveGuide->GetLocalVect(v1);
        m_pActiveGuide->GetSplinePosVelocity(p2, v2, m_fActiveGuideTime, v1);
        m_pActiveGuide->GetRootVect(v2);
        m_pActiveGuide->GetRootPoint(p2);
        p2[1] -= 105.0f;
        vnorm(v2);
        v3copy(vToZ, mTo);
        if (lStatus & (PLAYER_STATUS_Walking | PLAYER_STATUS_Running)) {
            if (m_bTurnOnExitRunning || (m_bOnLadder && m_bRewersed)) {
                m_bTurnOnExitRunning = true;
                vneg(v0);
                vangpul(v2, vToZ, v0, fMaxTurnAngle);
                vnorm(mTo, v2);
                zmath::vset(mTo + 3, 0.0f, 1.0f, 0.0f);
                vcross(mTo + 6, mTo + 3, mTo);
                vnorm(mTo + 6);
                vcross(mTo, mTo + 6, mTo + 3);
                vnorm(mTo);
            }
        }
        m_bOnLadder = false;
    } else {
        V3 p3;
        V3 p4;
        float *pSegment = const_cast<float *>(m_pActiveGuide->GetSegment(m_fActiveGuideTime, 0));
        v3copy(p3, pSegment + 9);
        v3copy(p4, pSegment);
        m_pActiveGuide->GetRootPoint(p3);
        m_pActiveGuide->GetRootPoint(p4);
        V1 t = m_pActiveGuide->GetSegmentStartTime(pSegment) - 0.0001220703125f;
        m_pActiveGuide->m_S.GetSplineVelocity(v0, t);
        m_pActiveGuide->GetRootVect(v0);
        if (p4[1] < p3[1]) {
            vneg(v0);
            V3 vtemp;
            v3copy(vtemp, p3);
            v3copy(p3, p4);
            vcpy(p4, vtemp);
        }
        V3 v2;
        v3copy(m_vLadderTop, p4);
        m_vLadderTop[1] -= 105.0f;
        vangpul(v2, mTo, v0, fMaxTurnAngle);
        v3copy(mTo, v2);
        vnorm(mTo);
        zmath::vset(mTo + 3, 0.0f, 1.0f, 0.0f);
        vcross(mTo + 6, mTo + 3, mTo);
        vnorm(mTo + 6);
        vcross(mTo, mTo + 6, mTo + 3);
        vnorm(mTo);
        m_bOnLadder = true;
    }
    if (vnorm(v0, m_vOffset) < 2.0f) {
        zmath::vset(m_vOffset, 0.0f, 0.0f, 0.0f);
    } else {
        vaddscalar(m_vOffset, v0, -2.0f);
    }
    vadd(vTo, m_vOffset);
    vTo[1] += m_pPlayer->CenterSize()[1];
    if (m_fActiveGuideTime >= 1.0f || m_fActiveGuideTime <= 0.0f) {
        m_fActiveGuideTime = 0.0f;
        m_pActiveGuide = 0;
    }
}

// 0x001cc6d4: ZMovementGuide::GetActiveAnim (156 bytes)
float ZMovementGuide::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    V3 v0;
    V3 vGroundTo;
    if (!m_bOnLadder) {
        return ZMovementBaseMove::GetActiveAnim(pAnim, mFrom, vFrom, mTo, vTo, iControl);
    }
    m_fAnimPrc = 1.0f;
    *pAnim = m_ClimbLadder.GetCurrentAnimHeader();
    vcopy(vGroundTo, vTo);
    vGroundTo[1] -= m_pPlayer->CenterSize()[1];
    vsub(v0, m_vLadderTop, vGroundTo);
    return 0.0f;
}

// 0x001cc770: ZMovementAnimation::ZMovementAnimation (56 bytes)
ZMovementAnimation::ZMovementAnimation(ZPlayer *pPlayer, uint32 lType) : ZMovementBase(pPlayer, lType) {
    m_bCollision = false;
    m_bPushOut = false;
}

// 0x001cc804: ZMovementAnimation::WantControl (8 bytes)
bool ZMovementAnimation::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    return false;
}

// 0x001cc80c: ZMovementAnimation::Move (268 bytes)
void ZMovementAnimation::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    GetActiveAnimMovement(mFrom, vFrom, mTo, vTo);
    vsub(vSpeed, vTo, vFrom);
    float elapsedFrames = DeltaTime() * 60.0f;
    if (elapsedFrames != 0.0f)
        vscalar(vSpeed, 1.0f / elapsedFrames);
    m_bCollision = CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
    NormalizeMat(mTo);
}

// 0x001cc918: ZMovementAnimation::GetActiveAnim (8 bytes)
float ZMovementAnimation::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    return 0.0f;
}

// 0x001cc920: ZAnimVariationDefs::ZAnimVariationDefs (32 bytes)
ZAnimVariationDefs::ZAnimVariationDefs() {
    m_pLastAnimHeader = 0;
    m_AnimHandle.iIndex = -1;
    SetAnimProperties();
}

// 0x001cc940: ZAnimVariationDefs::SetAnimHandle (80 bytes)
void ZAnimVariationDefs::SetAnimHandle(ZLNKOBJ *pLnkObj, ZAnimVariationHandle ahandle) {
    m_AnimHandle = ahandle;
    if (ahandle.iIndex >= 0) {
        m_pLastAnimHeader = pLnkObj->GetAnimHeaderFromVariation(ahandle);
    } else {
        m_pLastAnimHeader = 0;
    }
    SetAnimProperties();
}

// 0x001cc990: ZAnimVariationDefs::SetAnimProperties (160 bytes)
void ZAnimVariationDefs::SetAnimProperties() {
    if (m_pLastAnimHeader) {
        vcopy(m_vCycleDir, m_pLastAnimHeader->m_CycleDist);
        float fCycleLength = vlen(m_vCycleDir);
        m_lNrFrames = m_pLastAnimHeader->m_Frames - 1;
        m_fSpeed = fCycleLength / (m_lNrFrames * 2.3999999f);
    } else {
        m_fSpeed = 0.0f;
        m_lNrFrames = 0;
        vsetzero(m_vCycleDir);
    }
}

// 0x001cca30: ZAnimVariationDefs::GetFramePrc (116 bytes)
float ZAnimVariationDefs::GetFramePrc(float fCurrentPrc) {
    if (!m_pLastAnimHeader) {
        return 0.0f;
    }
    fCurrentPrc += g_pSysInterface->DeltaFrameTime * 25.0f / (m_pLastAnimHeader->m_Frames - 1);
    return fast_mod(fCurrentPrc, 1.0f);
}

// 0x001ccaa4: ZAnimVariationDefs::GetActiveAnimHeader (124 bytes)
Animation::Header *ZAnimVariationDefs::GetActiveAnimHeader(ZLNKOBJ *pLnkObj, float fCurrentPrc) {
    if (m_AnimHandle.iIndex >= 0) {
        float fFramePrc = GetFramePrc(fCurrentPrc);
        Animation::Header *pAnimHeader = m_pLastAnimHeader;
        if (pAnimHeader && fCurrentPrc < fFramePrc) {
            return pAnimHeader;
        }
        m_pLastAnimHeader = pLnkObj->GetAnimHeaderFromVariation(m_AnimHandle);
        SetAnimProperties();
    }
    return m_pLastAnimHeader;
}

// 0x001ccb20: ZAnimVariationMoveset::ZAnimVariationMoveset (40 bytes)
ZAnimVariationMoveset::ZAnimVariationMoveset() {
    for (int i = 0; i < AT_LAST_ITEM; ++i) {
        m_Anims[i] = 0;
    }
}

// 0x001ccb48: ZAnimVariationMoveset::GetAnimVariationDefFromType (16 bytes)
ZAnimVariationDefs *ZAnimVariationMoveset::GetAnimVariationDefFromType(ANIMTYPE lType) {
    return m_Anims[lType];
}

// 0x001ccb58: ZAnimVariationMoveset::Add (16 bytes)
void ZAnimVariationMoveset::Add(ZAnimVariationDefs *pAnim, ANIMTYPE lType) {
    m_Anims[lType] = pAnim;
}

// 0x001ccb68: __static_initialization_and_destruction_0 (32 bytes)

// 0x001ccb88: global constructors keyed to Link_ZMovementBase (28 bytes)

// 0x00445aac: ZMovementBase::GetProperties (12 bytes)
const ZPropertyInfo &ZMovementBase::GetProperties() const {
    return Info;
}

// 0x00445ab8: ZMovementBase::GotControl (8 bytes)
void ZMovementBase::GotControl() {}

// 0x00445ac0: ZMovementBase::RemoveControl (8 bytes)
void ZMovementBase::RemoveControl() {}

// 0x00445ac8: ZMovementBase::FrameUpdate (8 bytes)
void ZMovementBase::FrameUpdate() {}

// 0x00445ad0: ZMovementBase::DisableUpperBody (8 bytes)
bool ZMovementBase::DisableUpperBody() {
    // Base movements do not disable the upper body.
    return false;
}

// 0x00445ad8: ZMovementBase::DisableHeadDirection (8 bytes)
bool ZMovementBase::DisableHeadDirection() {
    // Base movements leave head tracking enabled.
    return false;
}

// 0x00445ae0: ZMovementBase::GetCurrentUBAnim (8 bytes)
Animation::Header *ZMovementBase::GetCurrentUBAnim(uint32 *pFrameControl) { return 0; }

// 0x00445ae8: ZMovementBase::LoadObject (20 bytes)
void ZMovementBase::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x00445afc: ZMovementBase::SaveObject (20 bytes)
void ZMovementBase::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

// 0x00445b10: ZMovementBase::LoadSave (8 bytes)
void ZMovementBase::LoadSave(ISerializerStream &stream, const bool bSaving) {}

// 0x00445b18: ZMovementBase::PostLoad (8 bytes)
// Movement state is rebuilt by the owning actor; the base has nothing to load.
bool ZMovementBase::PostLoad(ISerializerStream &stream) {
    return true;
}

// 0x00445b20: ZMovementBase::PostProcess (8 bytes)
bool ZMovementBase::PostProcess(uint32 filter, uint32 pass) {
    return true;
}

// 0x00445b28: ZMovementStand::GetProperties (12 bytes)
const ZPropertyInfo &ZMovementStand::GetProperties() const {
    return Info;
}

// 0x00445b34: ZMovementBaseMove::GetProperties (12 bytes)
const ZPropertyInfo &ZMovementBaseMove::GetProperties() const {
    return Info;
}

// 0x00445b40: ZMovementGuide::GetProperties (12 bytes)
const ZPropertyInfo &ZMovementGuide::GetProperties() const {
    return Info;
}

// 0x00445b4c: ZMovementGuide::DisableUpperBody (8 bytes)
bool ZMovementGuide::DisableUpperBody() {
    return true;
}

// 0x00445b54: ZMovementGuide::DisableHeadDirection (8 bytes)
bool ZMovementGuide::DisableHeadDirection() {
    return true;
}

// 0x00445b5c: ZMovementAnimation::GetProperties (12 bytes)
const ZPropertyInfo &ZMovementAnimation::GetProperties() const {
    return Info;
}

// 0x00445b68: ZMovementAnimation::DisableHeadDirection (8 bytes)
bool ZMovementAnimation::DisableHeadDirection() {
    return true;
}

// 0x00445b70: ZMovementAnimation::GetCollision (8 bytes)
bool ZMovementAnimation::GetCollision() const {
    return m_bCollision;
}

