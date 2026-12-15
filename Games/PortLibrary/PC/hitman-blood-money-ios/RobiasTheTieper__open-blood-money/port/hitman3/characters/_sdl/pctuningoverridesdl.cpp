// 47's port behaviour for the PC version's tuning (Settings().bPcTuning, pc_tuning;
// docs/guide/enhancements.md#pc-version-tuning,
// docs/development/pc-differences/README.md#every-real-difference).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
// Each function is the game's text with the PC version's change marked "Port:";
// with the setting off it is the PS2 code.
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/background/hitmanguide.h"
#include "hitman3/background/humanflow.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/animation/animation.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sysinput.h"
#include "engine/system/_sdl/activecontrollersdl.h"
#include "engine/system/sysinputhaptics.h"
#include "hitman3/gui/osd.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"

// Copy of the file-static helper of src/hitman3/characters/zhitman3movement.cpp.
static inline void StartGuideHaptic()
{
    PortActiveController()->StartHaptic(HE_BUMP_SMALL, 0.0f, 1.0f, false);
}

// The PC version's first-person pelvis drop (PC 0x8009b8, read by LocalStateIK at
// 0x5ebf60); the PS2's g_1PPelvis is -23.
static const float PC_1P_PELVIS = -18.0f;

// The PC version's laser dot (ZLaserAim::DrawBufferViewUpdate, PC 0x651b10): a
// camera-space square of 3 + 12 * fPercent units (0x762e10, 0x768818).
static const float PC_LASER_DOT_MIN = 3.0f;
static const float PC_LASER_DOT_GROWTH = 12.0f;

// Port copy of 0x003203f4: ZHitman3::LocalStateIK (1024 bytes) (src/hitman3/characters/zhitman3.cpp)
void ZHitman3::LocalStateIK()
{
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
    // Port: the PC version lowers the first-person pelvis by 18 units, the PS2 by
    // g_1PPelvis (-23), so the first-person camera sits 5 units lower on the PC.
    const float f1PPelvis = Settings().bPcTuning ? PC_1P_PELVIS : g_1PPelvis;
    GetAnimationModel()->m_State->m_Floats[2] -= f1PPelvis / GetAnimationModel()->m_ScaleInfo.m_HipScale;
    GetAnimationModel()->m_State->m_Floats[7] -= f1PPelvis;
    GetAnimationModel()->m_State->m_Floats[12] -= f1PPelvis;
    qmul(GetAnimationModel()->m_PelvisPlacement.m_Quat, GetAnimationModel()->m_State->m_Quats[1]);
}

// Port copy of 0x002da76c: ZHM3HitmanMovementGuide::InitializeClimbWindowGuide (448 bytes) (src/hitman3/background/hitmanguide.cpp)
void ZHM3HitmanMovementGuide::InitializeClimbWindowGuide()
{
    vcopy(m_vGuideOrigo, m_pBaseGeom->m_vCen);
    m_vGuideOrigo[1] += m_pBaseGeom->m_vSize[1];
    GetRootPoint(m_vGuideOrigo);
    V3 normal;
    zmath::vset(normal, 0.0f, 0.0f, -1.0f);
    GetRootVect(normal);
    createmat(m_mGuide, normal, 0);
    if (Settings().bPcTuning) {
        // Port: the PC version (0x5bffe0) starts both sides of the window at the
        // middle of its top edge, (0, size y, -/+ size z) from the centre, with no
        // offsets. The PS2 starts them at the lower corners, (-/+ (size x - 30),
        // -size y, -/+ (size z + 20)). The port takes the PC's middle and depth
        // but keeps the PS2's height: with the PC's, 47 climbed 2 x size y (100
        // units) above the opening, through the wall over it, from the disc and
        // from the PC installation alike (M04's ObstacleGuide_Window_100cm_01,
        // OPENBLOOD_PCTUNING_TEST=climb; docs/guide/enhancements.md).
        const float *size = m_pBaseGeom->m_vSize;
        zmath::vset(m_vGuideStartPosA, 0.0f, -size[1], -size[2]);
        vadd(m_vGuideStartPosA, m_vGuideStartPosA, m_pBaseGeom->m_vCen);
        GetRootPoint(m_vGuideStartPosA);
        zmath::vset(m_vGuideStartPosB, 0.0f, -size[1], size[2]);
        vadd(m_vGuideStartPosB, m_vGuideStartPosB, m_pBaseGeom->m_vCen);
        GetRootPoint(m_vGuideStartPosB);
        return;
    }
    {
        const float *size = m_pBaseGeom->m_vSize;
        float x = -size[0];
        float y = -size[1];
        float z = -size[2];
        float *start = m_vGuideStartPosA;
        start[0] = x;
        start[1] = y;
        start[2] = z;
    }
    vadd(m_vGuideStartPosA, m_vGuideStartPosA, m_pBaseGeom->m_vCen);
    m_vGuideStartPosA[2] -= 20.0f;
    m_vGuideStartPosA[0] += 30.0f;
    GetRootPoint(m_vGuideStartPosA);
    {
        const float *size = m_pBaseGeom->m_vSize;
        float x = size[0];
        float y = -size[1];
        float z = size[2];
        float *start = m_vGuideStartPosB;
        start[0] = x;
        start[1] = y;
        start[2] = z;
    }
    vadd(m_vGuideStartPosB, m_vGuideStartPosB, m_pBaseGeom->m_vCen);
    m_vGuideStartPosB[2] += 20.0f;
    m_vGuideStartPosB[0] -= 30.0f;
    GetRootPoint(m_vGuideStartPosB);
}

// Port copy of 0x0035aa4c: ZHM3MovementClimbThroughWindow::GotControl (252 bytes) (src/hitman3/characters/zhitman3movement.cpp)
void ZHM3MovementClimbThroughWindow::GotControl()
{
    StartGuideHaptic();
    Hitman()->m_bCameraToggleAllowed = false;
    Hitman()->DragBody(0);
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
    if (Settings().bPcTuning) {
        // Port: the PC version (0x6231c0) holds the attacher bone of the hand that
        // grabs the frame still for the climb: m_DontAnimateAttachers is a mask of
        // the attacher bones ZOldDraw restores from ZLNKWHANDS::m_AttachBones
        // instead of animating them (bit 0 eLHandAttacher, bit 1 eRHandAttacher;
        // ZOldDrawPS2 and ZOldDrawSDL::FinishBones). 2 for the mirrored climb, 1
        // otherwise, and 0 while 47 carries a suitcase in his left hand.
        if (Hitman()->IsCarryingSuitcase(false)) {
            Hitman()->m_DontAnimateAttachers = 0;
        } else if (m_bPlayAnimMirrored) {
            Hitman()->m_DontAnimateAttachers = 2;
        } else {
            Hitman()->m_DontAnimateAttachers = 1;
        }
    }
    Hitman()->m_bLandingOnLedge = false;
    if (m_eStatus == eTurningOnLedge) {
        if (Hitman()->IsCollisionEnabled()) {
            Hitman()->DisableCollision();
        }
    }
}

// Port copy of 0x0035ab48: ZHM3MovementClimbThroughWindow::TerminateControl (140 bytes) (src/hitman3/characters/zhitman3movement.cpp)
bool ZHM3MovementClimbThroughWindow::TerminateControl(bool bForce)
{
    StartGuideHaptic();
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    m_bPlayAnimMirrored = false;
    Hitman()->OnGenericGuideLeave();
    // Port: the PC version (0x623360) clears the mask GotControl set.
    if (Settings().bPcTuning) {
        Hitman()->m_DontAnimateAttachers = 0;
    }
    return true;
}

// Port copy of 0x00391a80: ZLaserAim::DrawBufferViewUpdate (1240 bytes) (src/hitman3/characters/hm3weapons.cpp)
bool ZLaserAim::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace)
{
    if (!m_lAimPrim || !m_Aims.TotalNrEntries()) {
        return true;
    }
    if (bNoLaser) {
        m_Aims.Clear();
        return true;
    }
    for (int i = 0; i < MAX_AIMS; i++) {
        zmath::vset(m_vAimPos[i], 1.0e38f, 1.0e38f, 1.0e38f);
    }
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V2 v2d;
    V2 v2d1;
    uint32 a;
    SSpriteArrayElementRaw *pSprites = m_pSprites;
    uint32 lNumberSprites = 0;
    mreset(m1);
    mreset(m0);
    v2d[1] = 0.5f / static_cast<float>(g_pSysInterface->m_lResolution[1]);
    v2d[0] = 0.5f / static_cast<float>(g_pSysInterface->m_lResolution[0]);
    int32 lFrame = g_pSysInterface->FrameTime.secs;
    float fuvx1 = static_cast<float>((lFrame >> 5) & 3) * 0.25f;
    float fuvx2 = fuvx1 + 0.25f;
    vreset(p0);
    vreset(p1);
    v2scalar(v2d, 2.0f);
    for (a = 0; a != m_Aims.TotalNrEntries(); a++) {
        ZAim &aim = m_Aims[a];
        COLI Coli;
        Coli.t = 1.0f;
        vcopy(Coli.lp, aim.m_vFrom);
        vsub(Coli.ln, aim.m_vTo, aim.m_vFrom);
        Coli.m_bBothSides = true;
        if (!GetHM3GameData()->GetHitman()->IsFirstPersonCamera()) {
            GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(0, COLIMASK_Background);
        }
        bool bColi = false;
        ZHFlow *pCrowd = static_cast<ZHFlow *>(ZGEOM::RefToPtr(m_rCrowd));
        if (pCrowd) {
            bColi = pCrowd->ChkLineColiNoStateChange(&Coli);
        }
        if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true) || bColi) {
            vcopy(p0, Coli.cp);
            vcopy(p1, Coli.cp);
            vcopy(m_vAimPos[a], Coli.cp);
            pCameraSpace->GetLocalMatPos(m1, p1);
            V3 v0;
            float fPercent = p1[2] / 2000.0f;
            if (fPercent > 1.0f) {
                fPercent = 1.0f;
            }
            if (Settings().bPcTuning) {
                // Port: the PC version (0x651b10) sizes the dot in camera space,
                // 3 units near and 15 units at 2000 and beyond, so it grows with
                // the distance in the world (and on screen shrinks by less than
                // the distance). The PS2 sizes it in screen pixels, from 4.5 near
                // to 1.3 at 2000, through Proj3D.
                const float fSize = fPercent * PC_LASER_DOT_GROWTH + PC_LASER_DOT_MIN;
                pSprites->ResetVerticies();
                for (int i = 0; i < 4; i++) {
                    vscalar(pSprites->vertex[i], fSize);
                    pSprites->vertex[i][2] = -2.0f;
                }
            } else {
                float fSize = fPercent * -3.2f + 4.5f;
                v0[2] = p1[2];
                v2scalar(v2d1, v2d, fSize);
                pCameraSpace->Proj3D(v0, v2d1);
                zmath::vset(pSprites->vertex[0], v0[0], v0[1], -2.0f);
                zmath::vset(pSprites->vertex[1], v0[0], -v0[1], -2.0f);
                zmath::vset(pSprites->vertex[2], -v0[0], -v0[1], -2.0f);
                zmath::vset(pSprites->vertex[3], -v0[0], v0[1], -2.0f);
            }
            vcopy(pSprites->p, p1);
            pSprites->uv[0] = fuvx1;
            pSprites->uv[1] = 1.0f;
            pSprites->uv[2] = fuvx2;
            pSprites->uv[3] = 1.0f;
            pSprites->uv[4] = fuvx2;
            pSprites->uv[5] = 0.0f;
            pSprites->uv[6] = fuvx1;
            pSprites->uv[7] = 0.0f;
            pSprites++;
            lNumberSprites++;
        }
        if (!GetHM3GameData()->GetHitman()->IsFirstPersonCamera()) {
            GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(COLIMASK_Background, 0);
        }
    }
    m_pSpriteArrays->lNumSprites = lNumberSprites;
    vreset(p0);
    pDrawBuffer->DrawSpriteArray(m_lAimPrim, m_pSpriteArrays, m0, p0, 8, true, 0);
    m_Aims.Clear();
    return false;
}
