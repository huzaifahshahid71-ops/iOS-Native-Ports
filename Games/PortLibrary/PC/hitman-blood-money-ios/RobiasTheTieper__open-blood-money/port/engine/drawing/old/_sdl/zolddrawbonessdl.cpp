#include "engine/drawing/old/_sdl/zolddrawsdl.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/BoneMatFixPS2.h"
#include "engine/drawing/old/_ps2/BoneParentMatPS2.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/watermanager.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/_ps2/ps2_optimize.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>

enum EBoneScratchpadSDL {
    SPR_BONE_MATRICES = 0x0,
    SPR_BONE_POSITION = 0x24,
    SPR_BONE_BLEND_BONES = 0x1b30,
    SPR_BONE_PARENTS = 0x3660,
    SPR_BONE_STATE_SAVED = 0x38b0,
    SPR_BONE_STATE_SIZE = 0x1a0
};

enum {
    BONE_LIST_MAX_HEROES = 8,
    BONE_LIST_MAX = 256,
    BONE_COUNT_POSES = 0x33,
    BONE_COUNT_POSE_EFFECTS = 0x3d
};

static const float BONE_FAR_DISTANCE = 300.0f;
static const float BONE_LIGHT_EASE = 0.2f;

static void *Scratchpad(uint32 lOffset)
{
    return g_Scratchpad + lOffset;
}

static ZBone *ScratchpadBones()
{
    return static_cast<ZBone *>(Scratchpad(SPR_BONE_MATRICES));
}

static const SPrimBoneStripsPS2 *BoneStrips(ZBaseGeom *pBaseGeom)
{
    return static_cast<const SPrimBoneStripsPS2 *>(static_cast<const void *>(ResolvePrim(pBaseGeom->GetPrimHandle())));
}

static void CopyBlendBonesToBones(Animation::Model *pModel)
{
    SDL_memcpy(pModel->m_Bones + 1, pModel->m_BlendBones + 1, (pModel->m_BoneCount - 1) * sizeof(ZBone));
}

static void RestoreAttacherBone(ZBone *pBones, const Animation::ZBlendBone *pBlendBones, int iIndex)
{
    if (iIndex == 0xff)
        return;
    float *pBone = reinterpret_cast<float *>(&pBones[iIndex]);
    const float *pBlendBone = reinterpret_cast<const float *>(&pBlendBones[iIndex]);
    v4copy(pBone, pBlendBone);
    v4copy(pBone + 4, pBlendBone + 4);
}

static void RestoreAttacherBones(ZGEOM *pGeom, Animation::Model *pModel)
{
    if (!IsGeomType<ZLNKWHANDS>(pGeom))
        return;
    ZLNKWHANDS *pHands = static_cast<ZLNKWHANDS *>(pGeom);
    int iMask = pHands->DontAnimateAttachers();
    pHands->SetAttachBones(~iMask);
    if (!iMask)
        return;
    pHands->GetAttachBones(iMask);
    if (iMask & 1)
        RestoreAttacherBone(pModel->m_Bones, pModel->m_BlendBones, pModel->m_BoneIdToIndexLookup[Animation::eLHandAttacher]);
    if (iMask & 2)
        RestoreAttacherBone(pModel->m_Bones, pModel->m_BlendBones, pModel->m_BoneIdToIndexLookup[Animation::eRHandAttacher]);
}

static void PoseEffects(ZGEOM *pGeom, Animation::Model *pModel)
{
    if (pModel->m_BoneCount < BONE_COUNT_POSE_EFFECTS || !pModel->m_State || !pModel->m_PoseWeights || !pModel->m_Poses.m_PoseIdx)
        return;
    if (IsGeomType<ZLNKWHANDS>(pGeom))
        static_cast<ZLNKWHANDS *>(pGeom)->GetPoseEffects(pModel->m_PoseWeights, pModel->m_Poses.idToPosLookup());
    pModel->PoseRotationAndTranslation();
}

static void UpdateGlobalBones(ZGEOM *pGeom, ZIKLNKOBJ *pLnkObj, ZBoneModifyBase *pBoneModify, Animation::Model *pModel, uint32 lPrim)
{
    if (!pGeom->IsLinkBaseObj()) {
        pBoneModify->UpdateGlobalIK(pModel->m_Bones, lPrim, pLnkObj);
    } else {
        pLnkObj->ForceFacing(reinterpret_cast<const float *>(pModel->m_Bones));
        pLnkObj->DisableControls();
        pLnkObj->ForceFacing(0);
    }
}

void ZOldDrawSDL::FinishBones(ZGeomDrawEntry *pRenderEntryBones, ZGEOM *pGeom, ZBoneModifyBase *pBoneModify, Animation::Model *pModel, const SBoneDefinition *pBoneDefinition)
{
    if (pRenderEntryBones->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES) {
        SDL_memcpy(pRenderEntryBones->Bones2(), pModel->m_Bones, pModel->m_BoneCount * sizeof(ZBone));
        pBoneModify->AnimDone();
    }
    if (pBoneModify->GetDistanceFromCamera() > BONE_FAR_DISTANCE) {
        v3copy(pBoneModify->m_vCenter, pGeom->BaseGeom()->Cen());
        v3copy(pBoneModify->m_vSize, pGeom->BaseGeom()->Size());
    } else {
        pBoneModify->CalcCenSize(pModel->m_Bones, pBoneDefinition);
    }
    pModel->m_Bones = pRenderEntryBones->Bones();
    SDL_memcpy(pModel->m_Bones, ScratchpadBones(), pModel->m_BoneCount * sizeof(ZBone));
}

void ZOldDrawSDL::UpdateBoneModifiers()
{
    ZGeomDrawEntry *apHeroes[BONE_LIST_MAX_HEROES];
    ZGeomDrawEntry *apHumans[BONE_LIST_MAX];
    ZGeomDrawEntry *apItems[BONE_LIST_MAX];
    uint32 lNrHeroes = 0;
    uint32 lNrHumans = 0;
    uint32 lNrItems = 0;
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_ActiveBoneGeoms.begin();
    while (it != m_ActiveBoneGeoms.end()) {
        ZGeomDrawEntry *pRenderEntryBones = *it;
        if (!pRenderEntryBones->IsActive()) {
            m_ActiveBoneGeoms.erase(it);
            continue;
        }
        ++it;
        ZGEOM *pGeom = pRenderEntryBones->m_pBaseGeom->m_pExtraGeom;
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeom);
        Animation::Model *pModel = pLnkObj->GetAnimationModel();
        if (!pModel->m_State) {
            if (lNrItems != BONE_LIST_MAX)
                apItems[lNrItems++] = pRenderEntryBones;
        } else if ((pGeom->GetObjectId() & ZPlayer::m_Mask) == ZPlayer::m_Id) {
            if (lNrHeroes != BONE_LIST_MAX_HEROES)
                apHeroes[lNrHeroes++] = pRenderEntryBones;
        } else if (pLnkObj->GetBoneModifier()->DoAnimations() && pModel->m_Animated) {
            if (lNrHumans != BONE_LIST_MAX)
                apHumans[lNrHumans++] = pRenderEntryBones;
        } else if (lNrItems != BONE_LIST_MAX) {
            apItems[lNrItems++] = pRenderEntryBones;
        }
    }
    for (uint32 i = 0; i != lNrHeroes; i++)
        UpdateBoneModifiersIKH0(apHeroes[i]);
    for (uint32 i = 0; i != lNrHumans; i++)
        UpdateBoneModifiersIKH0(apHumans[i]);
    for (uint32 i = 0; i != lNrItems; i++)
        UpdateBoneModifiersIKH0(apItems[i]);
    for (uint32 i = 0; i != lNrHeroes; i++)
        UpdateBoneModifiersIK(apHeroes[i]);
    for (uint32 i = 0; i != lNrItems; i++)
        UpdateBoneModifiersIK(apItems[i]);
    for (uint32 i = 0; i != lNrHumans; i++)
        UpdateBoneModifiersIKH1(apHumans[i]);
    for (uint32 i = 0; i != lNrHumans; i++)
        UpdateBoneModifiersIKH2(apHumans[i]);
}

void ZOldDrawSDL::UpdateBoneModifiersIKH0(ZGeomDrawEntry *pRenderEntryBones)
{
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pBaseGeom->m_pExtraGeom);
    Animation::Model *pModel = pLnkObj->GetAnimationModel();
    ZBoneModifyBase *pBoneModify = pLnkObj->m_pBoneModify;
    pBoneModify->SetVisibleDistanceFromCamera(GetNearestVisibleDistance(pBaseGeom->m_lDrawEntryId));
    pLnkObj->GetBoneDefinitions();
    if (!pModel->m_Valid)
        return;
    pRenderEntryBones->UpdateActiveNumBones();
    pModel->m_BoneCount = pBoneModify->NumActiveBones();
    pModel->PrepareAnim();
}

void ZOldDrawSDL::UpdateBoneModifiersIKH1(ZGeomDrawEntry *pRenderEntryBones)
{
    ZGEOM *pGeom = pRenderEntryBones->m_pBaseGeom->m_pExtraGeom;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeom);
    Animation::Model *pModel = pLnkObj->GetAnimationModel();
    ZHumanState *pState = pModel->m_State;
    if (!pLnkObj->GetBoneModifier()->NumActiveBones())
        return;
    if (IsGeomType<ZLNKWHANDS>(pGeom))
        static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(3);
    ZHumanState *pSavedState = static_cast<ZHumanState *>(Scratchpad(SPR_BONE_STATE_SAVED));
    SDL_memcpy(pSavedState, pState, SPR_BONE_STATE_SIZE);
    pModel->m_State = pSavedState;
    if (pModel->m_BoneCount >= BONE_COUNT_POSES && pModel->m_Poses.m_PoseIdx)
        pModel->BlendOutPoseWeights();
    pModel->m_Bones = ScratchpadBones();
    pGeom->GetRootTM(static_cast<float *>(Scratchpad(SPR_BONE_MATRICES)), static_cast<float *>(Scratchpad(SPR_BONE_POSITION)));
    pModel->AnimateState(g_pSysInterface->m_pEngineData->m_AnimationManager, g_pSysInterface->DeltaFrameTime);
    pModel->m_Bones = pRenderEntryBones->Bones();
    SDL_memcpy(pState, pSavedState, SPR_BONE_STATE_SIZE);
    pModel->m_State = pState;
}

void ZOldDrawSDL::UpdateBoneModifiersIKH2(ZGeomDrawEntry *pRenderEntryBones)
{
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pGeom);
    Animation::Manager *pManager = g_pEngineData->m_AnimationManager;
    Animation::Model *pModel = pLnkObj->GetAnimationModel();
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    uint32 lPrim = pBaseGeom->GetPrimHandle();
    if (!pBoneModify->NumActiveBones() || !pBoneModify->DoAnimations() || !pModel->m_Animated)
        return;
    Animation::ZBlendBone *pBlendBones = pModel->m_BlendBones;
    uint32 lBoneSize = pModel->m_BoneCount * sizeof(ZBone);
    SDL_memcpy(Scratchpad(SPR_BONE_BLEND_BONES), pBlendBones, lBoneSize);
    pModel->m_BlendBones = static_cast<Animation::ZBlendBone *>(Scratchpad(SPR_BONE_BLEND_BONES));
    pModel->m_Bones = ScratchpadBones();
    ZHumanState *pState = pModel->m_State;
    if (IsGeomType<ZLNKWHANDS>(pGeom))
        static_cast<ZLNKWHANDS *>(pGeom)->GetAttachBones(3);
    const SPrimBoneStripsPS2 *pBoneStrips = BoneStrips(pBaseGeom);
    SDL_memcpy(Scratchpad(SPR_BONE_PARENTS), ResolvePrim(pBoneStrips->lParentBones), (pModel->m_BoneCount - 1) * sizeof(uint32));
    ZHumanState *pSavedState = static_cast<ZHumanState *>(Scratchpad(SPR_BONE_STATE_SAVED));
    SDL_memcpy(pSavedState, pState, SPR_BONE_STATE_SIZE);
    pModel->m_State = pSavedState;
    CopyBlendBonesToBones(pModel);
    pGeom->GetRootTM(reinterpret_cast<float *>(pModel->m_Bones), reinterpret_cast<float *>(pModel->m_Bones) + 9);
    if (pModel->m_BoneCount >= BONE_COUNT_POSES)
        pLnkObj->LocalStateIK();
    Animation::ZAngelBone Temp;
    if (IsGeomType<ZPlayer>(pGeom)) {
        pModel->Bank(g_pSysInterface->DeltaFrameTime);
        pModel->LookAt(&Temp, pManager, g_pSysInterface->DeltaFrameTime);
    }
    pModel->StateFit(&Temp);
    pModel->m_State = pState;
    mreset(reinterpret_cast<float *>(pModel->m_Bones));
    vreset(reinterpret_cast<float *>(pModel->m_Bones) + 9);
    pModel->AnimateQuats(pManager);
    pModel->BlendQuats();
    RestoreAttacherBones(pGeom, pModel);
    pModel->m_BlendBones = pBlendBones;
    SDL_memcpy(pBlendBones, Scratchpad(SPR_BONE_BLEND_BONES), lBoneSize);
    if (pGeom->IsLinkBaseObj()) {
        pLnkObj->EnableControls();
        pLnkObj->DisableIK();
        pLnkObj->EnableControls();
    }
    PoseEffects(pGeom, pModel);
    VU0ExecParentBoneMatsSafe(ScratchpadBones(), static_cast<const uint32 *>(Scratchpad(SPR_BONE_PARENTS)), pModel->m_BoneCount - 1);
    UpdateGlobalBones(pGeom, pLnkObj, pBoneModify, pModel, lPrim);
    FinishBones(pRenderEntryBones, pGeom, pBoneModify, pModel, pLnkObj->GetBoneDefinitions());
}

void ZOldDrawSDL::UpdateBoneModifiersIK(ZGeomDrawEntry *pRenderEntryBones)
{
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pGeom);
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    Animation::Manager *pManager = g_pEngineData->m_AnimationManager;
    Animation::Model *pModel = pLnkObj->GetAnimationModel();
    uint32 lPrim = pBaseGeom->GetPrimHandle();
    if (!pBoneModify->NumActiveBones())
        return;
    pBoneModify->SetVisibleDistanceFromCamera(GetNearestVisibleDistance(pBaseGeom->m_lDrawEntryId));
    const SBoneDefinition *pBoneDefinition = pLnkObj->GetBoneDefinitions();
    if (!pModel->m_Valid)
        return;
    ZHumanState *pState = pModel->m_State;
    Animation::ZBlendBone *pBlendBones = pModel->m_BlendBones;
    uint32 lBoneSize = pModel->m_BoneCount * sizeof(ZBone);
    if (!pBoneModify->DoAnimations() || (!pModel->m_Animated && !pModel->m_State && !pGeom->IsLinkBaseObj() && pBoneModify->m_fGlobalScale == 1.0f)) {
        SDL_memcpy(ScratchpadBones(), pModel->m_Bones, lBoneSize);
        pModel->m_Bones = ScratchpadBones();
        UpdateGlobalBones(pGeom, pLnkObj, pBoneModify, pModel, lPrim);
        FinishBones(pRenderEntryBones, pGeom, pBoneModify, pModel, pBoneDefinition);
        return;
    }
    SDL_memcpy(Scratchpad(SPR_BONE_BLEND_BONES), pBlendBones, lBoneSize);
    pModel->m_BlendBones = static_cast<Animation::ZBlendBone *>(Scratchpad(SPR_BONE_BLEND_BONES));
    pModel->m_Bones = ScratchpadBones();
    if (IsGeomType<ZLNKWHANDS>(pGeom))
        static_cast<ZLNKWHANDS *>(pGeom)->GetAttachBones(3);
    const SPrimBoneStripsPS2 *pBoneStrips = BoneStrips(pBaseGeom);
    SDL_memcpy(Scratchpad(SPR_BONE_PARENTS), ResolvePrim(pBoneStrips->lParentBones), (pModel->m_BoneCount - 1) * sizeof(uint32));
    ZHumanState *pSavedState = static_cast<ZHumanState *>(Scratchpad(SPR_BONE_STATE_SAVED));
    if (pState) {
        SDL_memcpy(pSavedState, pState, SPR_BONE_STATE_SIZE);
        pModel->m_State = pSavedState;
    }
    CopyBlendBonesToBones(pModel);
    if (pModel->m_State) {
        Animation::ZAngelBone Temp;
        if (pModel->m_BoneCount >= BONE_COUNT_POSES && pModel->m_Poses.m_PoseIdx)
            pModel->BlendOutPoseWeights();
        pGeom->GetRootTM(reinterpret_cast<float *>(pModel->m_Bones), reinterpret_cast<float *>(pModel->m_Bones) + 9);
        pModel->AnimateState(g_pSysInterface->m_pEngineData->m_AnimationManager, g_pSysInterface->DeltaFrameTime);
        if (IsGeomType<ZPlayer>(pGeom))
            ZCopyQuadWords(SPR_ANIM_STATE, pModel->m_State, SPR_BONE_STATE_SIZE);
        if (pModel->m_BoneCount >= BONE_COUNT_POSES)
            pLnkObj->LocalStateIK();
        if (IsGeomType<ZPlayer>(pGeom)) {
            pModel->Bank(g_pSysInterface->DeltaFrameTime);
            pModel->LookAt(&Temp, pManager, g_pSysInterface->DeltaFrameTime);
        }
        pModel->StateFit(&Temp);
        if (IsGeomType<ZPlayer>(pGeom))
            ZCopyQuadWords(pModel->m_State, SPR_ANIM_STATE, SPR_BONE_STATE_SIZE);
        SDL_memcpy(pState, pSavedState, SPR_BONE_STATE_SIZE);
        pModel->m_State = pState;
    }
    mreset(reinterpret_cast<float *>(pModel->m_Bones));
    vreset(reinterpret_cast<float *>(pModel->m_Bones) + 9);
    pModel->AnimateQuats(pManager);
    pModel->BlendQuats();
    RestoreAttacherBones(pGeom, pModel);
    pModel->m_BlendBones = pBlendBones;
    SDL_memcpy(pBlendBones, Scratchpad(SPR_BONE_BLEND_BONES), lBoneSize);
    if (pGeom->IsLinkBaseObj()) {
        static_cast<ZLinkBase *>(pGeom)->SetBonePtr(reinterpret_cast<ZBoneQuat *>(pModel->m_Bones));
        static_cast<ZLinkBase *>(pGeom)->LocalBoneUpdate();
        static_cast<ZLinkBase *>(pGeom)->SetBonePtr(static_cast<ZBoneQuat *>(0));
    }
    PoseEffects(pGeom, pModel);
    VU0ExecParentBoneMatsSafe(ScratchpadBones(), static_cast<const uint32 *>(Scratchpad(SPR_BONE_PARENTS)), pModel->m_BoneCount - 1);
    UpdateGlobalBones(pGeom, pLnkObj, pBoneModify, pModel, lPrim);
    FinishBones(pRenderEntryBones, pGeom, pBoneModify, pModel, pBoneDefinition);
}

void ZOldDrawSDL::CreateDeformBones()
{
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_ActiveBoneGeoms.begin(); it != m_ActiveBoneGeoms.end(); ++it) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        const SPrimBoneStripsPS2 *pBoneStrips = BoneStrips(pGeomDrawEntry->m_pBaseGeom);
        const float *pInverse = static_cast<const float *>(static_cast<const void *>(ResolvePrim(pBoneStrips->lInvertGlobalBones)));
        uint32 lNrBones = SDL_min(static_cast<uint32>(pBoneStrips->lTotalNumBones), static_cast<uint32>(pGeomDrawEntry->m_lNumAllocatedBones));
        if (!pInverse || !lNrBones)
            continue;
        VU0ExecBoneMats(pGeomDrawEntry->Bones(), pInverse, pGeomDrawEntry->DeformBones(), lNrBones);
        if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES)
            VU0ExecBoneMats(pGeomDrawEntry->Bones2(), pInverse, pGeomDrawEntry->DeformBones2(), lNrBones);
    }
}

void ZOldDrawSDL::CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum)
{
    ZOldDrawBase::CreateDefaultBones(pGeomDrawEntry, bFirstTime, lFirstBoneNum);
    if (!bFirstTime)
        return;
    ZMatrix *pBonesDest = pGeomDrawEntry->DeformBones();
    for (uint32 i = 0; i != pGeomDrawEntry->m_lNumAllocatedBones; i++) {
        mreset(pBonesDest->m0[0]);
        vsetzero(pBonesDest[1].m0[2]);
        pBonesDest++;
    }
    SLightInfo *pLights = pGeomDrawEntry->DirectLights();
    SDL_memset(pLights, 0, sizeof(*pLights));
    pLights->aLights[0].lUpdateMarker = BONE_LIGHTS_NEED_UPDATE;
}

// The environment light's share of a character's bone lights, the PC's way
// (LightsPcEnvironment). CalcBoneLightSources (PS2 0x275c70) gives the third
// bone light the environment's front colour times the multiplier and the
// static shadow multiplier, less the back colour (at least 0), with the back
// colour as the ambient. The PC's (CalcBoneLightSources, PC 0x4af470) keeps
// the front colour whole: the back colour is not subtracted. The PS2 code
// eases the stored light towards the new one by fEase; this redoes that step
// from the stored light before the call with the PC's colour.
static void PcBoneEnvironmentLight(ZOldDrawBase *pDraw, ZGeomDrawEntry *pGeomDrawEntry, const float *pPreviousColor, float fEase)
{
    float *pColor3 = pGeomDrawEntry->DirectLights()->aLights[2].vColor;
    ZBaseGeom *pLightBase = pDraw->CalcBoneEnvironment(pGeomDrawEntry->m_pBaseGeom);
    if (!pLightBase || static_cast<int32>(pLightBase->GetPrimHandle()) <= 0)
        return;
    const SPrimLightEnvironment *pPrimLight = static_cast<const SPrimLightEnvironment *>(ResolvePrim(pLightBase->GetPrimHandle()));
    if (!pPrimLight)
        return;
    const float fMultiplier = pPrimLight->fMultiplier;
    // The PS2 code tests the multiplier times the flag: the plain multiplier
    // when both are set, else the shadowed one (also 0 for a 0 multiplier).
    const bool bIgnoreShadow = fMultiplier != 0.0f && (pPrimLight->lLightControl & PRIMLIGHT_IGNORE_SHADOW_MULT) != 0;
    const float fShadowed = bIgnoreShadow ? fMultiplier : fMultiplier * pGeomDrawEntry->GetStaticShadowMultiplier();
    const uint32 lFront = pPrimLight->lDiffuseColor;
    float vColor[3];
    vColor[0] = fShadowed * static_cast<float>((lFront >> 17) & 0x7f);
    vColor[1] = fShadowed * static_cast<float>((lFront >> 9) & 0x7f);
    vColor[2] = fShadowed * static_cast<float>((lFront >> 1) & 0x7f);
    for (uint32 c = 0; c != 3; c++)
        pColor3[c] = pPreviousColor[c] + (vColor[c] - pPreviousColor[c]) * fEase;
}

// OPENBLOOD_TRACE_LIGHTS=N: at the Nth dynamic update, every light the draw
// knows: geom name, type, control, colour, multiplier, ranges, cone, root
// position and axis (row 0, the PS2 lighting's direction).
static void TraceLights(ZOldDrawList<ZLightDrawEntry *, ZArrayBlock> &Lights)
{
    static int32 s_lAt = -2;
    static int32 s_lCount;
    if (s_lAt == -2) {
        const char *pszValue = SDL_getenv("OPENBLOOD_TRACE_LIGHTS");
        s_lAt = pszValue ? SDL_atoi(pszValue) : -1;
    }
    if (s_lAt < 0 || s_lCount++ != s_lAt)
        return;
    for (ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator it = Lights.begin(); it != Lights.end(); ++it) {
        ZLightDrawEntry *pEntry = *it;
        if (!pEntry->IsActive() || !pEntry->m_pBaseGeom || static_cast<int32>(pEntry->m_pBaseGeom->GetPrimHandle()) <= 0)
            continue;
        const SPrimLightSpot *pLight = static_cast<const SPrimLightSpot *>(ResolvePrim(pEntry->m_pBaseGeom->GetPrimHandle()));
        if (!pLight)
            continue;
        const ZMatrix &M = pEntry->m_RootMatrix;
        const bool bRanged = pLight->lLightType <= 2;
        SDL_Log("light: %s type %u control 0x%x geom 0x%x colour %06x x %.2f range %.0f..%.0f cone %.3f..%.3f at %.0f %.0f %.0f axis %.2f %.2f %.2f",
            pEntry->m_pBaseGeom->Name() ? pEntry->m_pBaseGeom->Name() : "?", pLight->lLightType, static_cast<uint32>(pLight->lLightControl),
            static_cast<uint32>(pEntry->m_pBaseGeom->m_lControl), static_cast<uint32>(pLight->lDiffuseColor) & 0xffffff, static_cast<float>(pLight->fMultiplier),
            bRanged ? static_cast<float>(pLight->fNearRange) : 0.0f, bRanged ? static_cast<float>(pLight->fFarRange) : 0.0f,
            pLight->lLightType != 1 && bRanged ? static_cast<float>(pLight->fCosFallOff) : 0.0f,
            pLight->lLightType != 1 && bRanged ? static_cast<float>(pLight->fCosHotSpot) : 0.0f, M.p0[0], M.p0[1], M.p0[2], M.m0[0][0], M.m0[0][1],
            M.m0[0][2]);
    }
}

void ZOldDrawSDL::UpdateDynamic()
{
    TraceLights(m_Lights);
    // Frames that went through ZOldDrawBase::Update were updated before their
    // draw list was built; see ZOldDrawSDL::UpdateDynamicBeforeDraw.
    if (m_bDynamicUpdatedForDraw) {
        m_bDynamicUpdatedForDraw = false;
        return;
    }
    if (PcDataActive())
        WaterEnsureManager();
    if (g_pWaterManager)
        g_pWaterManager->FrameUpdate(g_pSysInterface->FrameTime);
    ZOldDrawBase::UpdateDynamic();
    CreateDeformBones();
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_ActiveBoneGeoms.begin(); it != m_ActiveBoneGeoms.end(); ++it) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        ZBoneModifyBase *pBoneModify = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->GetGeom())->GetBoneModifier();
        float *pBoundingBox = pGeomDrawEntry->BoundingBox();
        v3copy(pBoundingBox, pBoneModify->m_vCenter);
        v3copy(pBoundingBox + 4, pBoneModify->m_vSize);
        if (!LightsPcEnvironment()) {
            CalcBoneLightSources(pGeomDrawEntry);
            continue;
        }
        // CalcBoneLightSources eases towards the new lights by 0.2 unless the
        // entry is new or in a cut sequence.
        const SLightInfo *pDirectLights = pGeomDrawEntry->DirectLights();
        float vPreviousColor[3];
        v3copy(vPreviousColor, pDirectLights->aLights[2].vColor);
        int32 lUpdateMarker = pDirectLights->aLights[0].lUpdateMarker;
        const ZLNKOBJ *pLnkObj = static_cast<const ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
        const float fEase = (!pLnkObj->IsInCutSequence() && lUpdateMarker != BONE_LIGHTS_NEED_UPDATE) ? BONE_LIGHT_EASE : 1.0f;
        CalcBoneLightSources(pGeomDrawEntry);
        PcBoneEnvironmentLight(this, pGeomDrawEntry, vPreviousColor, fEase);
    }
}
