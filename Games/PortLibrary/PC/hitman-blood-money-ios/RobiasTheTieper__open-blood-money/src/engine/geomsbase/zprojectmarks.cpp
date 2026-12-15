#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/replaceable.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/drawing/renderdrawbase.h"
#if !defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/watermanager.h"
#endif
#include "engine/fysix/fysix_vector.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/coli.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zroom.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/drawing/old/zoldgeometrydecal.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/zmath.h"

float g_fBloodSlideSpeed = 0.5f;
TypeID ZBulletMarks::m_Id = 0;
TypeID ZBulletMarks::m_Mask = 0;
ZFactoryProducer<ZBulletMarks> ZBulletMarks_Producer(0x2000ee,
    ZGEOMCLASSINFO("ZBulletMarks", sizeof(ZBulletMarks), 0, 0x2000ee, 0, "ZSTDOBJ",
        ZGeomValidator<ZBulletMarks>::SetTypeIDAndMask, &ZBulletMarks::m_Id, &ZBulletMarks::m_Mask));
ZGEOMCLASSINFO &ZBulletMarks::m_OldClassInfo = ZBulletMarks_Producer.m_Data;
TypeID ZBloodSplatters::m_Id = 0;
TypeID ZBloodSplatters::m_Mask = 0;
ZFactoryProducer<ZBloodSplatters> ZBloodSplatters_Producer(0x2000f1,
    ZGEOMCLASSINFO("ZBloodSplatters", sizeof(ZBloodSplatters), 0, 0x2000f1, 0, "ZSTDOBJ",
        ZGeomValidator<ZBloodSplatters>::SetTypeIDAndMask, &ZBloodSplatters::m_Id, &ZBloodSplatters::m_Mask));
ZGEOMCLASSINFO &ZBloodSplatters::m_OldClassInfo = ZBloodSplatters_Producer.m_Data;
TypeID ZBloodStains::m_Id = 0;
TypeID ZBloodStains::m_Mask = 0;
ZFactoryProducer<ZBloodStains> ZBloodStains_Producer(0x2000ef,
    ZGEOMCLASSINFO("ZBloodStains", sizeof(ZBloodStains), 0, 0x2000ef, 0, "ZSTDOBJ",
        ZGeomValidator<ZBloodStains>::SetTypeIDAndMask, &ZBloodStains::m_Id, &ZBloodStains::m_Mask));
ZGEOMCLASSINFO &ZBloodStains::m_OldClassInfo = ZBloodStains_Producer.m_Data;
TypeID ZBloodTrails::m_Id = 0;
TypeID ZBloodTrails::m_Mask = 0;
ZFactoryProducer<ZBloodTrails> ZBloodTrails_Producer(0x200111,
    ZGEOMCLASSINFO("ZBloodTrails", sizeof(ZBloodTrails), 0, 0x200111, 0, "ZSTDOBJ",
        ZGeomValidator<ZBloodTrails>::SetTypeIDAndMask, &ZBloodTrails::m_Id, &ZBloodTrails::m_Mask));
ZGEOMCLASSINFO &ZBloodTrails::m_OldClassInfo = ZBloodTrails_Producer.m_Data;

// 0x0018e36c: MarkCallBack (48 bytes)
void MarkCallBack(ZDecalCallBack *pDecalCallBack, void *pData, uint32 lValue) {
    static_cast<ZProjectMarks *>(pData)->CallBack(pDecalCallBack, lValue);
}

// 0x0018e39c: ZProjectMarks::ZProjectMarks (128 bytes)
ZProjectMarks::ZProjectMarks(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom), m_bStoreUV(false), m_ttLastSeeableDecal(0) {
    m_fFade = 8.0f;
    m_lWriteCount = 0;
    m_lReadCount = 0;
    m_lNrRemove = 0;
    m_lNrActive = 0;
    m_lFrameCount = 0;
    m_lMaxNrMarks = 0;
    m_lMaxNrMarksTypes = 0;
    m_lMaxPersistentMarks = 0;
    m_fRemove = 10.0f;
    m_lArrayIndex = -1;
}

// 0x0018e41c: ZProjectMarks::~ZProjectMarks (36 bytes)
ZProjectMarks::~ZProjectMarks() {}

// 0x0018e440: ZProjectMarks::~ZProjectMarks (36 bytes)

// 0x0018e464: ZProjectMarks::~ZProjectMarks (52 bytes)

// 0x0018e498: ZProjectMarks::SaveCleanup (8 bytes)
void ZProjectMarks::SaveCleanup(bool bBeforeSave) {}

// 0x0018e4a0: ZProjectMarks::ClassInit (52 bytes)
void ZProjectMarks::ClassInit() {
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    ZSTDOBJ::ClassInit();
}

// 0x0018e4d4: ZProjectMarks::FadeMark (96 bytes)
void ZProjectMarks::FadeMark(uint32 lIndex, float fPrc) {
    IDraw::Instance().ModifyMark(m_pProjectMarksIds[lIndex], fPrc);
}

// 0x0018e534: ZProjectMarks::CreateMark (52 bytes)
uint32 ZProjectMarks::CreateMark(const COLI *pColi, uint32 lSourcePrim, float fRadius, float fExtraTextureSize, float fRotation) {
    float extraTextureSize[4] = { fExtraTextureSize, fExtraTextureSize, fExtraTextureSize, fExtraTextureSize };
    return CreateMark(pColi, lSourcePrim, fRadius, fRadius, extraTextureSize, fRotation);
}

// 0x0018e568: ZProjectMarks::CreateMark (268 bytes)
uint32 ZProjectMarks::CreateMark(const COLI *pColi, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, float fRotation) {
    if (!m_lMaxNrMarks)
        return -1;
    if (m_lArrayIndex == -1)
        m_lArrayIndex = IDraw::Instance().AddPrimArray(m_PrimsArray, m_lMaxNrMarks);
    uintptr lMark = IDraw::Instance().AddMark(pColi->cp, pColi->ln, m_lArrayIndex, lSourcePrim, fRadiusX, fRadiusY, fExtraTextureSize, m_bStoreUV, fRotation);
    if (!lMark)
        return -1;
    uint32 lIndex = AddActive();
    m_pProjectMarksIds[lIndex] = lMark;
    return lIndex;
}

// 0x0018e674: ZProjectMarks::RemoveMark (112 bytes)
void ZProjectMarks::RemoveMark(uint32 lIndex) {
    if (!m_pProjectMarksIds[lIndex])
        ZDebugBreak();
    IDraw::Instance().RemoveMark(m_pProjectMarksIds[lIndex]);
    m_pProjectMarksIds[lIndex] = 0;
}

// 0x0018e6e4: ZProjectMarks::IsTimeForSeeableDecal (104 bytes)
bool ZProjectMarks::IsTimeForSeeableDecal() {
    TIMETYPE t = g_pSysInterface->FrameTime;
    if (t - m_ttLastSeeableDecal >= TIMETYPE(m_fTimeBetweenVisibleMarks)) {
        m_ttLastSeeableDecal = t;
        return true;
    }
    return false;
}

// 0x0018e74c: ZProjectMarks::ClassFrameUpdate (20 bytes)
void ZProjectMarks::ClassFrameUpdate() {
    UpdateActiveMarks();
}

// 0x0018e760: ZProjectMarks::UpdateActiveMarks (764 bytes)
void ZProjectMarks::UpdateActiveMarks() {
    int32 lCount = m_lWriteCount - m_lReadCount;
    if (lCount < 0)
        lCount += m_lMaxNrMarks;
    uint32 lFadeCount = m_lReadCount;
    if (static_cast<int32>(m_lMaxPersistentMarks) < lCount)
        lFadeCount = (m_lWriteCount - m_lMaxPersistentMarks) & (m_lMaxNrMarks - 1);

    m_lFrameCount = static_cast<int>(g_pSysInterface->FrameTime * 60);
    int32 lRemoveFrame = static_cast<int>((g_pSysInterface->FrameTime - m_fRemove) * 60);

    while (m_lReadCount != m_lWriteCount) {
        if (m_lReadCount == lFadeCount)
            break;
        uint32 lIndex = m_pActivePrims[m_lReadCount];
        if (!m_pStartFrame[lIndex])
            m_pStartFrame[lIndex] = m_lFrameCount;
        if (lRemoveFrame < m_pStartFrame[lIndex])
            break;
        RemoveActive(lIndex);
        m_lReadCount = (m_lReadCount + 1) & (m_lMaxNrMarks - 1);
    }

    int32 lFadeFrame = static_cast<int>((g_pSysInterface->FrameTime - m_fFade) * 60);
    float fFadeScalar = 1.0f / static_cast<float>(lRemoveFrame - lFadeFrame);
    uint32 lReadCount = m_lReadCount;
    while (lReadCount != m_lWriteCount) {
        if (lReadCount == lFadeCount)
            break;
        uint32 lIndex = m_pActivePrims[lReadCount++];
        lReadCount &= m_lMaxNrMarks - 1;
        RunMark(lIndex);
        if (!m_pStartFrame[lIndex])
            m_pStartFrame[lIndex] = m_lFrameCount;
        if (lFadeFrame < m_pStartFrame[lIndex])
            continue;
        FadeMark(lIndex, static_cast<float>(m_pStartFrame[lIndex] - lFadeFrame) * fFadeScalar);
    }

    while (lReadCount != m_lWriteCount) {
        RunMark(m_pActivePrims[lReadCount++]);
        lReadCount &= m_lMaxNrMarks - 1;
    }
}

// 0x0018ea5c: ZProjectMarks::GetRemovePrimIndex (180 bytes)
uint32 ZProjectMarks::GetRemovePrimIndex() {
    uint32 lIndex;
    if (m_lNrRemove) {
        lIndex = m_pRemovePrims[0];
        m_pRemovePrims[0] = m_pRemovePrims[--m_lNrRemove];
    } else {
        if (m_lNrActive == m_lMaxNrMarks - 1) {
            lIndex = m_pActivePrims[m_lReadCount++];
            RemoveMark(lIndex);
            m_lReadCount &= m_lMaxNrMarks - 1;
        } else {
            lIndex = m_lNrActive++;
        }
    }
    return lIndex;
}

// 0x0018eb10: ZProjectMarks::RemoveActive (60 bytes)
void ZProjectMarks::RemoveActive(uint32 lIndex) {
    m_pRemovePrims[m_lNrRemove++] = lIndex;
    RemoveMark(lIndex);
}

// 0x0018eb4c: ZProjectMarks::AddActive (96 bytes)
uint32 ZProjectMarks::AddActive() {
    uint32 lIndex = GetRemovePrimIndex();
    m_pActivePrims[m_lWriteCount++] = lIndex;
    m_pStartFrame[lIndex] = 0;
    m_lWriteCount &= m_lMaxNrMarks - 1;
    return lIndex;
}

// 0x0018ebac: ZBulletMarks::ZBulletMarks (116 bytes)
ZBulletMarks::ZBulletMarks(const char *pName, ZBaseGeom *pBaseGeom) : ZProjectMarks(pName, pBaseGeom) {
    m_lMaxNrMarks = 32;
    m_pProjectMarksIds = m_ProjectMarksIds;
    m_pActivePrims = m_ActivePrims;
    m_lArrayIndex = -1;
    m_pRemovePrims = m_RemovePrims;
    m_pStartFrame = m_StartFrame;
    m_lMaxNrMarksTypes = 32;
    m_lMaxPersistentMarks = 16;
    m_PrimsArray = m_PreCalcPrims;
}

// 0x0018ec20: ZBulletMarks::~ZBulletMarks (36 bytes)
ZBulletMarks::~ZBulletMarks() {}

// 0x0018ec44: ZBulletMarks::~ZBulletMarks (52 bytes)

// 0x0018ec78: ZBulletMarks::ClassInit (160 bytes)
void ZBulletMarks::ClassInit() {
    REF rPrevious = CComRead(g_pEngineData->GetSceneCom(), "rBulletMarks");
    char szDebugText[128];
    g_pEngineData->GetSceneCom()->SetVal("rBulletMarks", GetRef(), CCOM_TYPE_GEOMREF);
    ZProjectMarks::ClassInit();
}

// 0x0018ed18: ZBulletMarks::CreateBulletMark (124 bytes)
void ZBulletMarks::CreateBulletMark(const COLI *pColi, uint32 lSourcePrim, float fRadius, float fRotation) {
    CreateMark(pColi, lSourcePrim, fRadius, 0.0f, fRotation);
    if (m_bMakeVisible && IsTimeForSeeableDecal()) {
        ZCheckVisible::m_pCheckVisible->AddSeeableDecalIfNecessary(pColi, m_fFade, 4, m_fMinDistBetweenSeeables);
    }
}

// 0x0018ed94: ZBloodSplatters::ZBloodSplatters (168 bytes)
ZBloodSplatters::ZBloodSplatters(const char *pName, ZBaseGeom *pBaseGeom) : ZProjectMarks(pName, pBaseGeom) {
    m_pProjectMarksIds = m_ProjectMarksIds;
    m_pActivePrims = m_ActivePrims;
    m_pRemovePrims = m_RemovePrims;
    m_pStartFrame = m_StartFrame;
    m_PrimsArray = m_PreCalcPrims;
    m_lMaxNrMarks = 16;
    m_lMaxNrMarksTypes = 4;
    m_bStoreUV = true;
    m_lMaxPersistentMarks = 0;
    m_bLoadedDecalsRestored = false;
}

// 0x0018ee3c: ZBloodSplatters::~ZBloodSplatters (36 bytes)
ZBloodSplatters::~ZBloodSplatters() {}

// 0x0018ee60: ZBloodSplatters::~ZBloodSplatters (52 bytes)

// 0x0018ee94: ZBloodSplatters::ClassInit (160 bytes)
void ZBloodSplatters::ClassInit() {
    REF rPrevious = CComRead(g_pEngineData->GetSceneCom(), "rBloodSplatters");
    char szDebugText[128];
    g_pEngineData->GetSceneCom()->SetVal("rBloodSplatters", GetRef(), CCOM_TYPE_GEOMREF);
    ZProjectMarks::ClassInit();
}

// 0x0018ef34: ZBloodSplatters::CreateBloodSplatter (916 bytes)
uint32 ZBloodSplatters::CreateBloodSplatter(const COLI *pColi, uint32 lSourcePrim, float fSize, bool fadeDown, bool bSlide, bool bOverrideVisibility) {
    if (!g_pSysInterface->m_bWantBlood)
        return 0;
    uint32 oldWriteCount = m_lWriteCount;
    float fSplatterSize = fSize < 15.0f ? 15.0f : fSize;
    V3 norm;
    V3 vEdge0;
    V3 vEdge1;
    vsub(vEdge0, pColi->vP2, pColi->vP1);
    vsub(vEdge1, pColi->vP3, pColi->vP1);
    vcross(norm, vEdge1, vEdge0);
    vnorm(norm);
    ZGeomBuffer::m_Instance->GeomRefToBasePtr(pColi->ColiRef)->GetRootVect(norm);
    uint32 lIndex;
    if (ZAbs(norm[1]) < 0.3f) {
        const float fTextureSizes[4] = { 0.0f, 0.5f, 0.0f, 0.0f };
        lIndex = CreateMark(pColi, lSourcePrim, fSplatterSize * 0.59999996f, fSplatterSize * 1.5f, fTextureSizes, 0.0f);
        if (!bOverrideVisibility && m_bMakeVisible && IsTimeForSeeableDecal())
            ZCheckVisible::m_pCheckVisible->AddSeeableDecalIfNecessary(pColi, m_fFade, 2, m_fMinDistBetweenSeeables);
        if (m_lWriteCount != oldWriteCount)
            m_fSlideCount[m_pActivePrims[oldWriteCount]] = bSlide ? g_fBloodSlideSpeed : 0.0f;
    } else {
        lIndex = CreateMark(pColi, lSourcePrim, fSplatterSize * 0.75f, 0.0f, 0.0f);
        if (!bOverrideVisibility && m_bMakeVisible && IsTimeForSeeableDecal())
            ZCheckVisible::m_pCheckVisible->AddSeeableDecalIfNecessary(pColi, m_fFade, 2, m_fMinDistBetweenSeeables);
        if (m_lWriteCount != oldWriteCount)
            m_fSlideCount[m_pActivePrims[oldWriteCount]] = 0.0f;
    }
#if !defined(OPENBLOOD_TARGET_PS2)
    if (lIndex >= m_lMaxNrMarks)
        return lIndex;
#endif
    float fSlideCount = m_fSlideCount[m_pActivePrims[oldWriteCount]];
    SBloodSplatterData &data = m_BloodSplatterData[lIndex];
    data = SBloodSplatterData(pColi->lp, pColi->ln, lSourcePrim, fSplatterSize, fSlideCount, fadeDown, bSlide, bOverrideVisibility);
    if (m_lWriteCount != oldWriteCount) {
        if (fadeDown) {
            m_fRadius[m_pActivePrims[oldWriteCount]] = fSplatterSize;
            FadeMark(m_pActivePrims[oldWriteCount], 0.0f);
        } else
            m_fRadius[m_pActivePrims[oldWriteCount]] = 0.0f;
    }
    return lIndex;
}

#if !defined(OPENBLOOD_TARGET_PS2)
static bool FindBloodMarkSurface(COLI &coli, uint32 mask) {
    if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, mask, -1, true, false))
        return false;
    return !g_pWaterManager || !g_pWaterManager->CrossesSurface(coli.lp, coli.cp);
}
#endif

// 0x0018f2c8: ZBloodSplatters::MakeBloodSplatterColiCheck (132 bytes)
bool ZBloodSplatters::MakeBloodSplatterColiCheck(const float *startPos, const float *dirAndLength, COLI &coli) const {
    vcopy(coli.lp, startPos);
    vcopy(coli.ln, dirAndLength);
#if defined(OPENBLOOD_TARGET_PS2)
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, false);
#else
    return FindBloodMarkSurface(coli, COLIMASK_Background | COLIMASK_Shot);
#endif
}

// 0x0018f34c: ZBloodSplatters::FadeMark (92 bytes)
void ZBloodSplatters::FadeMark(uint32 lIndex, float fPrc) {
    if (60.0f < m_fRadius[lIndex])
        fPrc += (m_fRadius[lIndex] - 60.0f) / 80.0f;
    fPrc = ZMIN(fPrc, 1.0f);
    ZProjectMarks::FadeMark(lIndex, fPrc);
}

// 0x0018f3a8: ZBloodSplatters::ClassFrameUpdate (80 bytes)
OBM_FN void ZBloodSplatters::ClassFrameUpdate() {
    m_fRunMarkMultiplier = 0.99f;
    ZProjectMarks::ClassFrameUpdate();
    if (!m_bLoadedDecalsRestored)
        RestoreLoadedMarks();
}

// 0x0018f3f8: ZBloodSplatters::CallBack (392 bytes)
void ZBloodSplatters::CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex) {
    float *pStoredUV = pDecalCallBack->m_pStoredUV;
    for (uint32 i = 0; i != pDecalCallBack->m_lNumEntries; i++) {
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pDecalCallBack->m_Entries[i].m_rBaseGeom);
        if (!pBaseGeom->m_lDrawId)
            continue;
        uint32 lPrim = pDecalCallBack->m_Entries[i].m_lPrim;
        uint32 lNrTriangles = g_pRenderDll->m_pPrimControl->GetActiveNrTriangles(lPrim);
        float fSlideCount = m_fSlideCount[lIndex];
        // Each frame the slide distance decays towards zero by the run mark multiplier.
        float fScale = fSlideCount + 1.0f;
        fScale = (fSlideCount * m_fRunMarkMultiplier + 1.0f) / fScale;
        m_fSlideCount[lIndex] = fSlideCount * m_fRunMarkMultiplier;
        float *pUV = pStoredUV;
        for (uint32 t = 0; t != lNrTriangles; t++) {
            for (int k = 0; k < 6; k += 2)
                pUV[k] = pUV[k] * fScale;
            pUV += 6;
        }
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(lPrim, PRIMDATA_UVS, pStoredUV, 3 * lNrTriangles);
        m_BloodSplatterData[lIndex].m_fSlideCount = m_fSlideCount[lIndex];
        pStoredUV += 6 * lNrTriangles;
    }
}

// 0x0018f580: ZBloodSplatters::RunMark (156 bytes)
void ZBloodSplatters::RunMark(int lIndex) {
    if (!g_pEngineData->m_bPause) {
        if (m_fSlideCount[lIndex] > 0.01f) {
            IDraw::Instance().SetMarkCallBack(m_pProjectMarksIds[lIndex], MarkCallBack, this, lIndex);
        }
    }
}

// 0x0018f61c: ZBloodSplatters::RemoveMark (68 bytes)
void ZBloodSplatters::RemoveMark(uint32 lIndex) {
    ZProjectMarks::RemoveMark(lIndex);
    m_BloodSplatterData[lIndex].Reset();
}

// 0x0018f660: ZBloodSplatters::RestoreLoadedMarks (464 bytes)
void ZBloodSplatters::RestoreLoadedMarks() {
    SBloodSplatterData bloodSplatterData[16];
    for (int i = 0; i < 16; i++) {
        SBloodSplatterData &dst = bloodSplatterData[i];
        SBloodSplatterData &src = m_BloodSplatterData[i];
        dst = src;
        m_BloodSplatterData[i].Reset();
    }
    for (int i = 0; i < 16; i++) {
        if (bloodSplatterData[i].m_fSize > 0.0f) {
            COLI coli;
            if (MakeBloodSplatterColiCheck(bloodSplatterData[i].m_vStartPos, bloodSplatterData[i].m_vDirAndLength, coli)) {
                uint32 lIndex = CreateBloodSplatter(&coli, bloodSplatterData[i].m_lSourcePrim, bloodSplatterData[i].m_fSize,
                    bloodSplatterData[i].m_bFadeDown, bloodSplatterData[i].m_bSlide, true);
                if (lIndex < 16) {
                    m_fSlideCount[lIndex] = bloodSplatterData[i].m_fSlideCount;
                    m_BloodSplatterData[lIndex].m_fSlideCount = bloodSplatterData[i].m_fSlideCount;
                }
            }
        }
    }
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate)->ActivateFrameUpdate(false);
    m_bLoadedDecalsRestored = true;
}

// 0x0018f830: ZBloodSplatters::LoadSave (440 bytes)
void ZBloodSplatters::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGEOM::LoadSave(stream, isSaving);
    for (int i = 0; i < 16; i++) {
        stream.Exchange("m_vStartPos", m_BloodSplatterData[i].m_vStartPos);
        stream.Exchange("m_vDirAndLength", m_BloodSplatterData[i].m_vDirAndLength);
        stream.Exchange("m_lSourcePrim", m_BloodSplatterData[i].m_lSourcePrim);
        stream.Exchange("m_fSize", m_BloodSplatterData[i].m_fSize);
        stream.Exchange("m_fSlideCount", m_BloodSplatterData[i].m_fSlideCount);
        bool bVal = m_BloodSplatterData[i].m_bFadeDown;
        stream.Exchange("m_bFadeDown", bVal);
        m_BloodSplatterData[i].m_bFadeDown = bVal;
        bVal = m_BloodSplatterData[i].m_bSlide;
        stream.Exchange("m_bSlide", bVal);
        m_BloodSplatterData[i].m_bSlide = bVal;
        bVal = m_BloodSplatterData[i].m_bOverrideVisibility;
        stream.Exchange("m_bOverrideVisibility", bVal);
        m_BloodSplatterData[i].m_bOverrideVisibility = bVal;
    }
    if (!isSaving) {
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    }
}

// 0x0018f9e8: ZBloodSplatters::SBloodSplatterData::SBloodSplatterData (20 bytes)
ZBloodSplatters::SBloodSplatterData::SBloodSplatterData() {
    Reset();
}

// 0x0018f9fc: ZBloodSplatters::SBloodSplatterData::SBloodSplatterData (132 bytes)
ZBloodSplatters::SBloodSplatterData::SBloodSplatterData(const float *startPos, const float *dirAndLength, uint32 lSourcePrim, float fSize, float fSlideCount, bool fadeDown, bool bSlide, bool bOverrideVisibility) {
    vcopy(m_vStartPos, startPos);
    vcopy(m_vDirAndLength, dirAndLength);
    m_lSourcePrim = lSourcePrim;
    m_fSize = fSize;
    m_fSlideCount = fSlideCount;
    m_bFadeDown = fadeDown;
    m_bSlide = bSlide;
    m_bOverrideVisibility = bOverrideVisibility;
}

// 0x0018fa80: ZBloodSplatters::SBloodSplatterData::Reset (80 bytes)
void ZBloodSplatters::SBloodSplatterData::Reset() {
    vreset(m_vStartPos);
    float *dirAndLength = m_vDirAndLength;
    vreset(dirAndLength);
    m_lSourcePrim = 0;
    m_fSlideCount = m_fSize = 0.0f;
    m_bFadeDown = false;
    m_bSlide = false;
    m_bOverrideVisibility = false;
}

// 0x0018fad0: ZBloodStains::ZBloodStains (168 bytes)
ZBloodStains::ZBloodStains(const char *pName, ZBaseGeom *pBaseGeom) : ZProjectMarks(pName, pBaseGeom) {
    m_pProjectMarksIds = m_ProjectMarksIds;
    m_pActivePrims = m_ActivePrims;
    m_pRemovePrims = m_RemovePrims;
    m_pStartFrame = m_StartFrame;
    m_PrimsArray = m_PreCalcPrims;
    m_lMaxNrMarks = 16;
    m_lMaxNrMarksTypes = 1;
    m_lMaxPersistentMarks = 8;
    m_bLoadedDecalsRestored = false;
    m_bStoreUV = true;
}

// 0x0018fb78: ZBloodStains::~ZBloodStains (36 bytes)
ZBloodStains::~ZBloodStains() {}

// 0x0018fb9c: ZBloodStains::~ZBloodStains (52 bytes)

// 0x0018fbd0: ZBloodStains::ClassInit (160 bytes)
void ZBloodStains::ClassInit() {
    REF rPrevious = CComRead(g_pEngineData->GetSceneCom(), "rBloodStains");
    char szDebugText[128];
    g_pEngineData->GetSceneCom()->SetVal("rBloodStains", GetRef(), CCOM_TYPE_GEOMREF);
    ZProjectMarks::ClassInit();
}

// 0x0018fc70: ZBloodStains::CreateBloodStain (420 bytes)
uint32 ZBloodStains::CreateBloodStain(const COLI *pColi, uint32 lSourcePrim, float fSize, bool bOverrideVisibility) {
    if (!g_pSysInterface->m_bWantBlood)
        return 0;
    uint32 oldWriteCount = m_lWriteCount;
    uint32 lIndex = CreateMark(pColi, lSourcePrim, fSize, 0.0f, 0.0f);
#if !defined(OPENBLOOD_TARGET_PS2)
    if (lIndex >= m_lMaxNrMarks)
        return lIndex;
#endif
    if (lIndex != static_cast<uint32>(-1))
        IDraw::Instance().SetMarkCallBack(m_pProjectMarksIds[lIndex], MarkCallBack, this, lIndex);
    if (m_bMakeVisible && IsTimeForSeeableDecal() && !bOverrideVisibility)
        ZCheckVisible::m_pCheckVisible->AddSeeableDecalIfNecessary(pColi, m_fFade, 1, m_fMinDistBetweenSeeables);
    if (m_lWriteCount != oldWriteCount)
        m_fRunFrameTime[m_pActivePrims[oldWriteCount]] = 15.0f;
    SBloodStainData &stain = m_BloodStainData[lIndex];
    stain = SBloodStainData(pColi->lp, lSourcePrim, fSize, 15.0f, bOverrideVisibility);
    return lIndex;
}

// 0x0018fe14: ZBloodStains::MakeBloodStainColiCheck (132 bytes)
bool ZBloodStains::MakeBloodStainColiCheck(const float *pos, COLI &coli) const {
    vcopy(coli.lp, pos);
    float *pDir = coli.ln;
    zmath::vset(pDir, 0.0f, -200.0f, 0.0f);
#if defined(OPENBLOOD_TARGET_PS2)
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background, -1, true, false);
#else
    return FindBloodMarkSurface(coli, COLIMASK_All | COLIMASK_Background);
#endif
}

// 0x0018fe98: ZBloodStains::ClassFrameUpdate (64 bytes)
void ZBloodStains::ClassFrameUpdate() {
    ZProjectMarks::ClassFrameUpdate();
    if (!m_bLoadedDecalsRestored) {
        RestoreLoadedMarks();
    }
}

// 0x0018fed8: ZBloodStains::CallBack (416 bytes)
void ZBloodStains::CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex) {
    float *pUVCds = pDecalCallBack->m_pStoredUV;
    float fMult = m_fRunFrameTime[lIndex] / 15.0f;
    fMult = fMult * fMult;
    fMult = fMult * fMult;
    fMult = fMult * 10.0f + 1.0f;
    for (uint32 a = 0; a != pDecalCallBack->m_lNumEntries; a++) {
        uint32 lPrim;
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pDecalCallBack->m_Entries[a].m_rBaseGeom);
        if (!pBaseGeom->m_lDrawId)
            continue;
        lPrim = pDecalCallBack->m_Entries[a].m_lPrim;
        uint32 lNrTrisInMark = g_pRenderDll->m_pPrimControl->GetActiveNrTriangles(lPrim);
        float *pNewUVCds = static_cast<float *>(__builtin_alloca(6 * lNrTrisInMark * sizeof(float)));
        for (uint32 t = 0; t != 6 * lNrTrisInMark; t++)
            pNewUVCds[t] = (pUVCds[t] - 0.5f) * fMult + 0.5f;
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(lPrim, PRIMDATA_UVS, pNewUVCds, 3 * lNrTrisInMark);
        pUVCds += 6 * lNrTrisInMark;
    }
}

// 0x00190078: ZBloodStains::RunMark (192 bytes)
void ZBloodStains::RunMark(int lIndex) {
    if (!g_pEngineData->m_bPause) {
        float fZero = 0.0f;
        float fFrameTime = m_fRunFrameTime[lIndex];
        if (fFrameTime > fZero) {
            m_fRunFrameTime[lIndex] = ZMAX(fZero, fFrameTime - g_pSysInterface->DeltaFrameTime);
            IDraw::Instance().SetMarkCallBack(m_pProjectMarksIds[lIndex], MarkCallBack, this, lIndex);
            m_BloodStainData[lIndex].m_fRunFrameTime = m_fRunFrameTime[lIndex];
        }
    }
}

// 0x00190138: ZBloodStains::RemoveMark (68 bytes)
void ZBloodStains::RemoveMark(uint32 lIndex) {
    ZProjectMarks::RemoveMark(lIndex);
    m_BloodStainData[lIndex].Reset();
}

// 0x0019017c: ZBloodStains::RestoreLoadedMarks (400 bytes)
void ZBloodStains::RestoreLoadedMarks() {
    SBloodStainData bloodStainData[16];
    for (int i = 0; i < 16; i++) {
        SBloodStainData &dst = bloodStainData[i];
        SBloodStainData &src = m_BloodStainData[i];
        dst = src;
        src.Reset();
    }
    for (int i = 0; i < 16; i++) {
        if (bloodStainData[i].m_fSize > 0.0f) {
            COLI coli;
            if (MakeBloodStainColiCheck(bloodStainData[i].m_vPos, coli)) {
                uint32 lIndex = CreateBloodStain(&coli, bloodStainData[i].m_lSourcePrim, bloodStainData[i].m_fSize, true);
                if (lIndex < 16) {
                    m_fRunFrameTime[lIndex] = bloodStainData[i].m_fRunFrameTime;
                    m_BloodStainData[lIndex].m_fRunFrameTime = bloodStainData[i].m_fRunFrameTime;
                }
            }
        }
    }
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate)->ActivateFrameUpdate(false);
    m_bLoadedDecalsRestored = true;
}

// 0x0019030c: ZBloodStains::LoadSave (292 bytes)
void ZBloodStains::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGEOM::LoadSave(stream, isSaving);
    for (int i = 0; i < 16; i++) {
        stream.Exchange("m_vPos", m_BloodStainData[i].m_vPos);
        stream.Exchange("m_lSourcePrim", m_BloodStainData[i].m_lSourcePrim);
        stream.Exchange("m_fSize", m_BloodStainData[i].m_fSize);
        stream.Exchange("m_fRunFrameTime", m_BloodStainData[i].m_fRunFrameTime);
        bool bOverrideVisibility = m_BloodStainData[i].m_bOverrideVisibility;
        stream.Exchange("m_bOverrideVisibility", bOverrideVisibility);
        m_BloodStainData[i].m_bOverrideVisibility = bOverrideVisibility;
    }
    if (!isSaving) {
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    }
}

// 0x00190430: ZBloodStains::SBloodStainData::SBloodStainData (20 bytes)
ZBloodStains::SBloodStainData::SBloodStainData() {
    Reset();
}

// 0x00190444: ZBloodStains::SBloodStainData::SBloodStainData (64 bytes)
ZBloodStains::SBloodStainData::SBloodStainData(const float *pos, uint32 lSourcePrim, float fSize, float fRunFrameTime, bool bOverrideVisibility) {
    vcopy(m_vPos, pos);
    m_lSourcePrim = lSourcePrim;
    m_fSize = fSize;
    m_fRunFrameTime = fRunFrameTime;
    m_bOverrideVisibility = bOverrideVisibility;
}

// 0x00190484: ZBloodStains::SBloodStainData::Reset (48 bytes)
void ZBloodStains::SBloodStainData::Reset() {
    vreset(m_vPos);
    m_lSourcePrim = 0;
    m_fRunFrameTime = m_fSize = 0.0f;
    m_bOverrideVisibility = false;
}

// 0x001904b4: ZBloodTrails::ZBloodTrails (188 bytes)
ZBloodTrails::ZBloodTrails(const char *pName, ZBaseGeom *pBaseGeom)
    : ZProjectMarks(pName, pBaseGeom), m_MaterialProperty_BloodTrails(0) {
    m_pProjectMarksIds = m_ProjectMarksIds;
    m_pActivePrims = m_ActivePrims;
    m_pRemovePrims = m_RemovePrims;
    m_pStartFrame = m_StartFrame;
    m_lMaxNrMarks = 16;
    m_bStoreUV = false;
    m_bLoadedDecalsRestored = false;
    m_lMaxNrMarksTypes = 1;
    m_lMaxPersistentMarks = 8;
    m_PrimsArray = m_PreCalcPrims;
    for (int i = 0; i < 16; i++) {
        vset(m_vTrailMarkPosition[i], 0.0f, 0.0f, 0.0f);
        m_fTrailMarkAngle[i] = 0.0f;
        m_fTrailMarkSize[i] = 0.0f;
    }
}

// 0x00190570: ZBloodTrails::~ZBloodTrails (36 bytes)
ZBloodTrails::~ZBloodTrails() {}

// 0x00190594: ZBloodTrails::~ZBloodTrails (52 bytes)

// 0x001905c8: ZBloodTrails::ClassInit (184 bytes)
void ZBloodTrails::ClassInit() {
    REF rPrevious = CComRead(g_pEngineData->GetSceneCom(), "rBloodTrails");
    char szDebugText[128];
    g_pEngineData->GetSceneCom()->SetVal("rBloodTrails", GetRef(), CCOM_TYPE_GEOMREF);
    ZProjectMarks::ClassInit();
    m_MaterialProperty_BloodTrails = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("BloodTrails");
}

// 0x00190680: ZBloodTrails::CreateBloodTrail (432 bytes)
uint32 ZBloodTrails::CreateBloodTrail(const COLI *pColi, float fSize, float fRot) {
    uint32 oldWriteCount = m_lWriteCount;
    TMaterialDescID MaterialDescID(pColi->m_iColiMaterialDescId ? pColi->m_iColiMaterialDescId : 1);
    REF rGeom = BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResourceProperty(MaterialDescID, m_MaterialProperty_BloodTrails);
    if (rGeom) {
        ZGEOM *geom = g_pEngineData->GeomRefToPtr(rGeom);
        if (!geom)
            return 0;
        float fExtraTextureSize[4] = { 0.0f, -0.5f, -0.5f, 0.0f };
        uint32 lIndex = CreateMark(pColi, geom->m_pBaseGeom->GetPrimHandle(), fSize, fSize, fExtraTextureSize, fRot);
        if (m_lWriteCount != oldWriteCount)
            m_fRunFrameTime[m_pActivePrims[oldWriteCount]] = 15.0f;
#if !defined(OPENBLOOD_TARGET_PS2)
        if (lIndex >= m_lMaxNrMarks)
            return lIndex;
#endif
        vcopy(m_vTrailMarkPosition[lIndex], pColi->lp);
        m_fTrailMarkAngle[lIndex] = fRot;
        m_fTrailMarkSize[lIndex] = fSize;
        return lIndex;
    }
    return 0;
}

// 0x00190830: ZBloodTrails::MakeBloodTrailColiCheck (132 bytes)
bool ZBloodTrails::MakeBloodTrailColiCheck(const float *pos, COLI &coli) const {
    vcopy(coli.lp, pos);
    float *pDir = coli.ln;
    zmath::vset(pDir, 0.0f, -200.0f, 0.0f);
#if defined(OPENBLOOD_TARGET_PS2)
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background, -1, true, false);
#else
    return FindBloodMarkSurface(coli, COLIMASK_All | COLIMASK_Background);
#endif
}

// 0x001908b4: ZBloodTrails::RestoreLoadedMarks (312 bytes)
void ZBloodTrails::RestoreLoadedMarks() {
    V3 vTrailMarkPosition[16];
    float fTrailMarkAngle[16];
    float fTrailMarkSize[16];
    for (int i = 0; i < 16; i++) {
        vcopy(vTrailMarkPosition[i], m_vTrailMarkPosition[i]);
        fTrailMarkAngle[i] = m_fTrailMarkAngle[i];
        fTrailMarkSize[i] = m_fTrailMarkSize[i];
        vset(m_vTrailMarkPosition[i], 0.0f, 0.0f, 0.0f);
        m_fTrailMarkAngle[i] = 0.0f;
        m_fTrailMarkSize[i] = 0.0f;
    }
    for (int i = 0; i < 16; i++) {
        if (fTrailMarkSize[i] > 0.0f) {
            COLI coli;
            if (MakeBloodTrailColiCheck(vTrailMarkPosition[i], coli)) {
                CreateBloodTrail(&coli, fTrailMarkSize[i], fTrailMarkAngle[i]);
            }
        }
    }
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate)->ActivateFrameUpdate(false);
    m_bLoadedDecalsRestored = true;
}

// 0x001909ec: ZBloodTrails::RemoveMark (124 bytes)
void ZBloodTrails::RemoveMark(uint32 lIndex) {
    g_pGameData->OnDecalRemoval(lIndex);
    ZProjectMarks::RemoveMark(lIndex);
    vset(m_vTrailMarkPosition[lIndex], 0.0f, 0.0f, 0.0f);
    m_fTrailMarkAngle[lIndex] = 0.0f;
    m_fTrailMarkSize[lIndex] = 0.0f;
}

// 0x00190a68: ZBloodTrails::ClassFrameUpdate (64 bytes)
void ZBloodTrails::ClassFrameUpdate() {
    ZProjectMarks::ClassFrameUpdate();
    if (!m_bLoadedDecalsRestored) {
        RestoreLoadedMarks();
    }
}

// 0x00190aa8: ZBloodTrails::RunMark (72 bytes)
void ZBloodTrails::RunMark(int lIndex) {
    if (!g_pEngineData->m_bPause) {
        float fZero = 0.0f;
        float fFrameTime = m_fRunFrameTime[lIndex];
        if (fFrameTime > fZero)
            m_fRunFrameTime[lIndex] = ZMAX(fZero, fFrameTime - g_pSysInterface->DeltaFrameTime);
    }
}

// 0x00190af0: ZBloodTrails::LoadSave (204 bytes)
void ZBloodTrails::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGEOM::LoadSave(stream, isSaving);
    for (int i = 0; i < 16; i++) {
        stream.Exchange("m_vTrailMarkPosition[i]", m_vTrailMarkPosition[i]);
        stream.Exchange("m_fTrailMarkAngle[i]", m_fTrailMarkAngle[i]);
        stream.Exchange("m_fTrailMarkSize[i]", m_fTrailMarkSize[i]);
    }
    if (!isSaving) {
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    }
}

// 0x00190bbc: __static_initialization_and_destruction_0 (1096 bytes)

// 0x00191004: global constructors keyed to g_fBloodSlideSpeed (28 bytes)

// 0x00191020: global destructors keyed to g_fBloodSlideSpeed (28 bytes)

// 0x00441a40: ZProjectMarks::CallBack (8 bytes)
void ZProjectMarks::CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex) {}

// 0x00441a48: ZProjectMarks::RunMark (8 bytes)
void ZProjectMarks::RunMark(int lIndex) {}

// 0x00441a50: ZBulletMarks::GetProperties (12 bytes)
const ZPropertyInfo &ZBulletMarks::GetProperties() const {
    return Info;
}

// 0x00441a5c: ZBulletMarks::GetObjectId (12 bytes)
TypeID ZBulletMarks::GetObjectId() const {
    return m_Id;
}

// 0x00441a68: ZBulletMarks::GetObjectIdAndMask (28 bytes)
void ZBulletMarks::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441a84: ZBulletMarks::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBulletMarks::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441a90: ZBloodSplatters::GetProperties (12 bytes)
const ZPropertyInfo &ZBloodSplatters::GetProperties() const {
    return Info;
}

// 0x00441a9c: ZBloodSplatters::GetObjectId (12 bytes)
TypeID ZBloodSplatters::GetObjectId() const {
    return m_Id;
}

// 0x00441aa8: ZBloodSplatters::GetObjectIdAndMask (28 bytes)
void ZBloodSplatters::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441ac4: ZBloodSplatters::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBloodSplatters::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441ad0: ZBloodStains::GetProperties (12 bytes)
const ZPropertyInfo &ZBloodStains::GetProperties() const {
    return Info;
}

// 0x00441adc: ZBloodStains::GetObjectId (12 bytes)
TypeID ZBloodStains::GetObjectId() const {
    return m_Id;
}

// 0x00441ae8: ZBloodStains::GetObjectIdAndMask (28 bytes)
void ZBloodStains::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441b04: ZBloodStains::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBloodStains::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441b10: ZBloodTrails::GetProperties (12 bytes)
const ZPropertyInfo &ZBloodTrails::GetProperties() const {
    return Info;
}

// 0x00441b1c: ZBloodTrails::GetObjectId (12 bytes)
TypeID ZBloodTrails::GetObjectId() const {
    return m_Id;
}

// 0x00441b28: ZBloodTrails::GetObjectIdAndMask (28 bytes)
void ZBloodTrails::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441b44: ZBloodTrails::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBloodTrails::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441b50: ZGeomValidator<ZBulletMarks>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBulletMarks>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441b64: ZGeomValidator<ZBloodSplatters>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBloodSplatters>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441b78: ZGeomValidator<ZBloodStains>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBloodStains>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441b8c: ZGeomValidator<ZBloodTrails>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBloodTrails>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441ba0: ZFactoryProducer<ZBulletMarks>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBulletMarks>::Create(ZGEOMCLASSINFO &);

// 0x00441be8: ZFactoryProducer<ZBloodSplatters>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBloodSplatters>::Create(ZGEOMCLASSINFO &);

// 0x00441c30: ZFactoryProducer<ZBloodStains>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBloodStains>::Create(ZGEOMCLASSINFO &);

// 0x00441c78: ZFactoryProducer<ZBloodTrails>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBloodTrails>::Create(ZGEOMCLASSINFO &);

template ZBulletMarks *znew_placement<ZBulletMarks, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZBloodSplatters *znew_placement<ZBloodSplatters, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZBloodStains *znew_placement<ZBloodStains, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZBloodTrails *znew_placement<ZBloodTrails, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

