#include "engine/system/debugbreak.h"
#include "engine/system/_ps2/mmi.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/ztreftab.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/zpostfilters.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"

extern "C" void BlendZPaletteAsm(uint16 *pTempPalette, const uint8 *pPalette, uint16 lAmount);
extern "C" void BlendZPaletteFinish(uint8 *pTmpPalette, const uint16 *pTempPalette);
extern "C" void MergePalette(uint8 *pPalettes, uint32 *pOut);
extern "C" void CopyPalette(uint8 *pDest, const uint8 *pSource);
extern "C" void MixPaletteDepth(uint8 *pDest, const uint8 *pSource, uint32 lAmount);

uint32 Link_PostFilter;
uint16 ZPostFilterEvent::m_lLowestPriority = 0;

uint8 *ZPostFilterEvent::m_pRevLookup = 0;
uint16 *ZPostFilterEvent::m_pPostFilterPalettes = 0;

struct PaletteCache {
    float m_fAmount;
    uint16 m_UsageCount;
    uint16 m_PaletteIndex;
};

static const uint32 POSTFILTER_PALETTE_CACHE_SIZE = 37;
static const uint32 PALETTE_ENTRIES = 256;
static const uint8 PALETTE_NOT_CACHED = 0xff;
static const uint16 PALETTE_MAX_USAGE = 0xffff;
static const int PALETTE_BLEND_BITS = 8;
static const int PALETTE_BLEND_SCALE = 1 << PALETTE_BLEND_BITS;

static uint8 m_CachedPalettes[POSTFILTER_PALETTE_CACHE_SIZE][PALETTE_ENTRIES];
static PaletteCache m_PaletteCache[POSTFILTER_PALETTE_CACHE_SIZE];

#define ZMaxFrames(value, frames) ((value) <= (frames) ? (frames) : (value))

static ZMessageResolver g_msgUpdatePostFilter("UpdatePostFilter");
static ZMessageResolver g_msgPause("Pause");
static ZMessageResolver g_msgSetBlendValue("SetBlendValue");
static ZMessageResolver g_msgSetPriorityBlendValue("SetPriorityBlendValue");
static ZMessageResolver g_msgStopPostFilterAnim("StopPostFilterAnim");
static ZMessageResolver g_msgForceUpdatePostFilter("ForceUpdatePostFilter");

ZROUTCLASSINFO ZCAMERA_PostFilter_ClassInfo("ZCAMERA_PostFilter", sizeof(ZPostFilterEvent), 0, "PostFilter", "ZCAMERA", 50000, ZEventBase::ROUTCASE_Command | 0x200, 0);
ZFactoryProducer<ZPostFilterEvent> ZPostFilterEvent_Producer("ZCAMERA_PostFilter",
    ZCAMERA_PostFilter_ClassInfo);
ZFactoryProducer<ZPostFilterEvent> ZPostFilterEvent_Producer2("PostFilter",
    ZCAMERA_PostFilter_ClassInfo);
ZROUTCLASSINFO ZGEOM_PostFilterSet_ClassInfo("ZGEOM_PostFilterSet", sizeof(ZPostFilterSetEvent), 0, "PostFilterSet", "ZGEOM", 49999, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZPostFilterSetEvent> ZPostFilterSetEvent_Producer("ZGEOM_PostFilterSet",
    ZGEOM_PostFilterSet_ClassInfo);
ZFactoryProducer<ZPostFilterSetEvent> ZPostFilterSetEvent_Producer2("PostFilterSet",
    ZGEOM_PostFilterSet_ClassInfo);
ZROUTCLASSINFO ZGEOM_PostFilterBox_ClassInfo("ZGEOM_PostFilterBox", sizeof(ZPostFilterBoxEvent), 0, "PostFilterBox", "ZGEOM", 49999, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZPostFilterBoxEvent> ZPostFilterBoxEvent_Producer("ZGEOM_PostFilterBox",
    ZGEOM_PostFilterBox_ClassInfo);
ZFactoryProducer<ZPostFilterBoxEvent> ZPostFilterBoxEvent_Producer2("PostFilterBox",
    ZGEOM_PostFilterBox_ClassInfo);
ZROUTCLASSINFO ZGEOM_PostFilterAnim_ClassInfo("ZGEOM_PostFilterAnim", sizeof(ZPostFilterAnimEvent), 0, "PostFilterAnim", "ZGEOM", 49999, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZPostFilterAnimEvent> ZPostFilterAnimEvent_Producer("ZGEOM_PostFilterAnim",
    ZGEOM_PostFilterAnim_ClassInfo);
ZFactoryProducer<ZPostFilterAnimEvent> ZPostFilterAnimEvent_Producer2("PostFilterAnim",
    ZGEOM_PostFilterAnim_ClassInfo);
ZROUTCLASSINFO ZGEOM_PostFilterCollection_ClassInfo("ZGEOM_PostFilterCollection", sizeof(ZPostFilterCollectionEvent), 0, "PostFilterCollection", "ZGEOM", 50000, 0, 0);
ZFactoryProducer<ZPostFilterCollectionEvent> ZPostFilterCollectionEvent_Producer("ZGEOM_PostFilterCollection",
    ZGEOM_PostFilterCollection_ClassInfo);
ZFactoryProducer<ZPostFilterCollectionEvent> ZPostFilterCollectionEvent_Producer2("PostFilterCollection",
    ZGEOM_PostFilterCollection_ClassInfo);
ZROUTCLASSINFO ZCAMERA_CutSequencePostFilterCollection_ClassInfo("ZCAMERA_CutSequencePostFilterCollection", sizeof(ZCutSequencePostFilterCollectionEvent), 0, "CutSequencePostFilterCollection", "ZCAMERA", 50000, 0, 0);
ZFactoryProducer<ZCutSequencePostFilterCollectionEvent> ZCutSequencePostFilterCollectionEvent_Producer("ZCAMERA_CutSequencePostFilterCollection",
    ZCAMERA_CutSequencePostFilterCollection_ClassInfo);
ZFactoryProducer<ZCutSequencePostFilterCollectionEvent> ZCutSequencePostFilterCollectionEvent_Producer2("CutSequencePostFilterCollection",
    ZCAMERA_CutSequencePostFilterCollection_ClassInfo);

// 0x001dfcd0: ZPostFilterEvent::GetiPrim (12 bytes)
void ZPostFilterEvent::GetiPrim(uint32 &default_palette) {
    ZDebugBreak();
}

// 0x001dfcdc: ZPostFilterEvent::SetiPrim (84 bytes)
void ZPostFilterEvent::SetiPrim(const uint32 &default_palette) {
    m_pPostFilterData = default_palette ? static_cast<ZPostFilterData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(default_palette))) : 0;
}

// 0x001dfd34: ZPostFilterEvent::PostLoad (344 bytes)
bool ZPostFilterEvent::PostLoad(ISerializerStream &stream) {
    const bool ret = ZEventBase::PostLoad(stream);
    memset(m_CachedPalettes, 0, sizeof(m_CachedPalettes));
    int32 lPalettes = CComRead(g_pEngineData->GetSceneCom(), "PostFilterPalettes");
    m_pPostFilterPalettes = lPalettes ? static_cast<uint16 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPalettes))) : 0;
    if (!m_pRevLookup) {
        m_pRevLookup = new uint8[m_pPostFilterPalettes[0] / 2];
    }
    for (uint32 i = 0; i < m_pPostFilterPalettes[0] / 2; i++) {
        m_pRevLookup[i] = PALETTE_NOT_CACHED;
    }
    for (uint32 i = 0; i < POSTFILTER_PALETTE_CACHE_SIZE; i++) {
        PaletteCache *pCache = &m_PaletteCache[i];
        pCache->m_UsageCount = 0;
        pCache->m_PaletteIndex = 0;
    }
    m_pPostFilter = 0;
    return ret;
}

// 0x001dfe8c: ZPostFilterEvent::Init (76 bytes)
void ZPostFilterEvent::Init() {
    if (g_pRenderDll->m_fPostFilterLOD == 0.0f) {
        Remove();
    } else {
        ActivateFrameUpdate(false);
    }
}

// 0x001dfedc: ZPostFilterEvent::ZPostFilterEvent (52 bytes)
ZPostFilterEvent::ZPostFilterEvent() {
    m_PostFiltersToMix.m_lNrEntries = 0;
}

// 0x001dff10: ZPostFilterEvent::End (56 bytes)
void ZPostFilterEvent::End() {
    if (m_pRevLookup) {
        delete[] m_pRevLookup;
        m_pRevLookup = 0;
    }
}

// 0x001dff48: ZPostFilterEvent::FrameUpdate (204 bytes)
void ZPostFilterEvent::FrameUpdate() {
    if (!g_pSysInterface->m_bPostFiltersAvailable) {
        return;
    }
    if (!m_pPostFilter && GetBaseGeom()) {
        m_pPostFilter = IDraw::Instance().FindPostFilterForCamera(GetBaseGeom()->m_pBaseGeom);
    }
    if (!static_cast<ZCAMERA *>(GetBaseGeom())->IsActive()) {
        return;
    }
    if (!m_pPostFilter) {
        return;
    }
    if (m_pPostFilter->m_bCurveMenuOverride) {
        return;
    }
    if (!m_pPostFilterData) {
        return;
    }
    if (!m_pPostFilterPalettes) {
        return;
    }
    MixPalettes();
}

// 0x001e0014: ZPostFilterEvent::Command (296 bytes)
int32 ZPostFilterEvent::Command(ZMSG Msg, void *pData) {
    if (Msg == g_msgUpdatePostFilter) {
        ZPostFilterInfo *pPfi = static_cast<ZPostFilterInfo *>(pData);
        int32 lIndex = m_PostFiltersToMix.Find(pPfi);
        if (lIndex != -1) {
            if (pPfi->m_fValue) {
                return 0;
            }
            m_PostFiltersToMix.RemoveAt(lIndex);
        } else if (pPfi->m_fValue) {
            if (!pPfi->m_pData) {
                ZDebugBreak();
            }
            m_PostFiltersToMix.Add(pPfi);
        }
    } else if (Msg == g_msgForceUpdatePostFilter) {
        FrameUpdate();
    }
    return 0;
}

// 0x001e013c: ZPostFilterEvent::GetCachePalette (296 bytes)
uint16 ZPostFilterEvent::GetCachePalette(uint32 no) {
    uint8 lId = m_pRevLookup[no];
    uint16 iUsageCount;
    uint16 iIndex;
    int32 i;
    if (lId != PALETTE_NOT_CACHED) {
        if (m_PaletteCache[lId].m_UsageCount != PALETTE_MAX_USAGE) {
            m_PaletteCache[lId].m_UsageCount++;
        }
        return lId;
    }
    iUsageCount = PALETTE_MAX_USAGE;
    iIndex = 0;
    for (i = 0; i < static_cast<int32>(POSTFILTER_PALETTE_CACHE_SIZE); i++) {
        if (m_PaletteCache[i].m_UsageCount < iUsageCount) {
            if (m_PaletteCache[i].m_fAmount == 0.0f) {
                iUsageCount = m_PaletteCache[i].m_UsageCount;
                iIndex = i;
                if (!iUsageCount) {
                    break;
                }
            }
        }
    }
    if (iUsageCount) {
        m_pRevLookup[m_PaletteCache[iIndex].m_PaletteIndex] = PALETTE_NOT_CACHED;
    }
    m_pRevLookup[no] = iIndex;
    m_PaletteCache[iIndex].m_UsageCount = 1;
    m_PaletteCache[iIndex].m_PaletteIndex = no;
    UnpackPalette(no, m_CachedPalettes[iIndex]);
    return iIndex;
}

// 0x001e0264: ZPostFilterEvent::UnpackPalette (196 bytes)
void ZPostFilterEvent::UnpackPalette(uint32 no, uint8 *pPalette) {
    int8 *iCompressStream = reinterpret_cast<int8 *>(m_pPostFilterPalettes) + m_pPostFilterPalettes[no];
    pPalette[0] = 0;
    int iPosition = 0;
    uint32 p = 0;
    int iAmount;
    for (;;) {
        iAmount = iCompressStream[iPosition];
        iPosition++;
        if (iAmount > 0) {
            do {
                pPalette[p++] = iCompressStream[iPosition++];
            } while (--iAmount);
        } else {
            if (iAmount == 0) {
                break;
            }
            uint8 lOffset = iCompressStream[iPosition++];
            do {
                pPalette[p] = pPalette[p - lOffset];
                p++;
            } while (++iAmount);
        }
    }
    for (p = 1; p < PALETTE_ENTRIES; p++) {
        pPalette[p] = pPalette[p] + pPalette[p - 1];
    }
}

// 0x001e0328: ZPostFilterEvent::BlendPalettes (868 bytes)
const float ZPostFilterEvent::BlendPalettes(ZPostFilterPriority prio, uint32 lStart, uint8 *pBlendPalettes, uint32 lBlendWeightOffset) {
    uint32 a;
    uint32 b;
    float fTotalValue = 0.0f;
    uint16 TempPalette[PALETTE_ENTRIES];
    const uint32 lPaletteCount = m_PostFiltersToMix.Count();
    uint32 lPtrsReady = 0;
    ZPostFilterInfo *PtrsReady[32];
    float fStageValue = 0.0f;

    for (b = 0; b < lPaletteCount; b++) {
        ZPostFilterInfo *pPostFilterInfo = m_PostFiltersToMix[b];
        if (pPostFilterInfo->m_pData->m_PalettesUsed[lStart] == POSTFILTER_NO_PALETTE) {
            continue;
        }
        if (pPostFilterInfo->m_Priority != prio) {
            continue;
        }
        PtrsReady[lPtrsReady++] = pPostFilterInfo;
        fTotalValue += pPostFilterInfo->m_fValue;
        fStageValue += *reinterpret_cast<const float *>(reinterpret_cast<const uint8 *>(pPostFilterInfo) + lBlendWeightOffset);
    }
    if (lPtrsReady != 0 && fTotalValue != 0.0f) {
        for (a = 0; a < POSTFILTER_PALETTES_PER_STAGE; a++) {
            for (b = 0; b < POSTFILTER_PALETTE_CACHE_SIZE; b++) {
                m_PaletteCache[b].m_fAmount = 0.0f;
            }
            for (b = 0; b < lPtrsReady; b++) {
                ZPostFilterInfo *pPostFilterInfo = PtrsReady[b];
                m_PaletteCache[GetCachePalette(pPostFilterInfo->m_pData->m_PalettesUsed[lStart + a])].m_fAmount +=
                    *reinterpret_cast<const float *>(reinterpret_cast<const uint8 *>(pPostFilterInfo) + lBlendWeightOffset);
            }
            for (int k = 0; k < sizeof(TempPalette) / (4 * sizeof(uint128)); k++) {
                reinterpret_cast<uint128 *>(TempPalette)[k * 4 + 0] = 0;
                reinterpret_cast<uint128 *>(TempPalette)[k * 4 + 1] = 0;
                reinterpret_cast<uint128 *>(TempPalette)[k * 4 + 2] = 0;
                reinterpret_cast<uint128 *>(TempPalette)[k * 4 + 3] = 0;
            }
            for (b = 0; b < POSTFILTER_PALETTE_CACHE_SIZE; b++) {
                if (m_PaletteCache[b].m_fAmount == 0.0f) {
                    continue;
                }
                uint16 lAmount = static_cast<uint16>((m_PaletteCache[b].m_fAmount * PALETTE_BLEND_SCALE) / fStageValue);
                uint8 *pPalette = m_CachedPalettes[b];
#if defined(OPENBLOOD_TARGET_PS2)
                __asm__ __volatile__(
                    ".set noreorder\n\t"
                    "addiu $15, %[pPalette], 0x100\n\t"
                    "pcpyld $24, %[lAmount], %[lAmount]\n\t"
                    "pcpyh $24, $24\n\t"
                    "ld $8, 0x0(%[pPalette])\n\t"
                    "addiu $3, %[pTempPalette], -0x20\n\t"
                    "ld $9, 0x8(%[pPalette])\n\t"
                    "addiu $2, %[pPalette], 0x10\n\t"
                    "pextlb $10, $0, $8\n\t"
                    "lq $13, 0x20($3)\n\t"
                    "pmulth $10, $10, $24\n\t"
                    "lq $14, 0x30($3)\n\t"
                    "pmfhl.lh $10\n\t"
                    "pextlb $11, $0, $9\n\t"
                    "ld $8, 0x0($2)\n\t"
                    "pmulth $11, $11, $24\n\t"
                    "mfc1 $0, $f0\n\t"
                    "paddh $25, $10, $13\n\t"
                    "ld $9, 0x8($2)\n\t"
                    "pmfhl.lh $11\n\t"
                    "paddh $12, $11, $14\n\t"
                    "mfc1 $0, $f0\n\t"
                    "nop\n\t"
                    "1:\n\t"
                    "pextlb $10, $0, $8\n\t"
                    "lq $13, 0x40($3)\n\t"
                    "pmulth $10, $10, $24\n\t"
                    "lq $14, 0x50($3)\n\t"
                    "pextlb $11, $0, $9\n\t"
                    "ld $8, 0x10($2)\n\t"
                    "pmfhl.lh $10\n\t"
                    "mfc1 $0, $f0\n\t"
                    "pmulth $11, $11, $24\n\t"
                    "sq $25, 0x20($3)\n\t"
                    "addiu $2, $2, 0x10\n\t"
                    "addiu $3, $3, 0x20\n\t"
                    "sq $12, 0x10($3)\n\t"
                    "nop\n\t"
                    "paddh $25, $10, $13\n\t"
                    "ld $9, 0x8($2)\n\t"
                    "pmfhl.lh $11\n\t"
                    "mfc1 $0, $f0\n\t"
                    "bne $2, $15, 1b\n\t"
                    "paddh $12, $11, $14\n\t"
                    "sq $25, 0x20($3)\n\t"
                    "sq $12, 0x30($3)\n\t"
                    ".set reorder"
                    :
                    : [pPalette] "r"(pPalette), [lAmount] "r"(lAmount), [pTempPalette] "r"(TempPalette)
                    : "$2", "$3", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "memory");
#else
                for (int k = 0; k < PALETTE_ENTRIES; k++) {
                    TempPalette[k] = static_cast<uint16>(TempPalette[k] + pPalette[k] * lAmount);
                }
#endif
            }
#if defined(OPENBLOOD_TARGET_PS2)
            __asm__ __volatile__(
                ".set noreorder\n\t"
                "move $8, %[pTempPalette]\n\t"
                "move $9, %[pTmpPalette]\n\t"
                "addiu $10, %[pTempPalette], 0x200\n\t"
                "lq $2, 0x0($8)\n\t"
                "lq $3, 0x10($8)\n\t"
                "nop\n\t"
                "1:\n\t"
                "psrlh $4, $2, 8\n\t"
                "lq $2, 0x20($8)\n\t"
                "psrlh $5, $3, 8\n\t"
                "lq $3, 0x30($8)\n\t"
                "ppacb $4, $5, $4\n\t"
                "mfc1 $0, $f0\n\t"
                "addiu $8, $8, 0x20\n\t"
                "sq $4, 0x0($9)\n\t"
                "bne $8, $10, 1b\n\t"
                "addiu $9, $9, 0x10\n\t"
                ".set reorder"
                :
                : [pTempPalette] "r"(TempPalette), [pTmpPalette] "r"(pBlendPalettes + a * PALETTE_ENTRIES)
                : "$2", "$3", "$4", "$5", "$8", "$9", "$10", "memory");
#else
            for (int k = 0; k < PALETTE_ENTRIES; k++) {
                pBlendPalettes[a * PALETTE_ENTRIES + k] = static_cast<uint8>(TempPalette[k] >> PALETTE_BLEND_BITS);
            }
#endif
        }
    }
    return fTotalValue > 1.0f ? 1.0f : fTotalValue;
}

// 0x001e068c: ZPostFilterEvent::BlendZPalette (672 bytes)
const float ZPostFilterEvent::BlendZPalette(ZPostFilterPriority prio, uint8 *TmpPalette, float &fPrioBlend) {
    uint16 TempPalette[PALETTE_ENTRIES];
    ZPostFilterInfo *PtrsReady[32];
    uint32 lPtrsReady = 0;
    const uint32 lPaletteCount = m_PostFiltersToMix.Count();
    uint32 b;
    uint32 c;
    float fDepthBlurriness = 0.0f;
    float fDivVal = 0.0f;
    float fTotalValue = 0.0f;
    bool bFirst;

    fPrioBlend = 0.0f;
    for (b = 0; b < lPaletteCount; b++) {
        ZPostFilterInfo *pPostFilterInfo = m_PostFiltersToMix[b];
        ZPostFilterData *pData = pPostFilterInfo->m_pData;
        if (pData->m_PalettesUsed[POSTFILTER_DEPTH_PALETTE] == POSTFILTER_NO_PALETTE) {
            continue;
        }
        if (pPostFilterInfo->m_Priority != prio) {
            continue;
        }
        PtrsReady[lPtrsReady] = pPostFilterInfo;
        lPtrsReady++;
        fTotalValue += pPostFilterInfo->m_fValue;
        float fBlend = pPostFilterInfo->m_fValue * pPostFilterInfo->m_fDepthBlend;
        fDivVal += fBlend;
        fDepthBlurriness += pData->m_fDepthBlurriness * fBlend;
    }
    if (fDivVal == 0.0f || !lPtrsReady) {
        return -1.0f;
    }
    for (b = 0; b < POSTFILTER_PALETTE_CACHE_SIZE; b++) {
        m_PaletteCache[b].m_fAmount = 0.0f;
    }
    for (b = 0; b < lPtrsReady; b++) {
        ZPostFilterInfo *pPostFilterInfo = PtrsReady[b];
        PaletteCache *pCache = &m_PaletteCache[GetCachePalette(pPostFilterInfo->m_pData->m_PalettesUsed[POSTFILTER_DEPTH_PALETTE])];
        float fBlend = pPostFilterInfo->m_fDepthBlend * pPostFilterInfo->m_fValue;
        pCache->m_fAmount += fBlend;
    }
    bFirst = true;
    for (b = 0; b < POSTFILTER_PALETTE_CACHE_SIZE; b++) {
        if (m_PaletteCache[b].m_fAmount == 0.0f) {
            continue;
        }
        uint16 lAmount = static_cast<uint16>(static_cast<int32>((m_PaletteCache[b].m_fAmount / fDivVal) * PALETTE_BLEND_SCALE));
        uint8 *pPalette = m_CachedPalettes[b];
        if (bFirst) {
            bFirst = false;
            BlendZPaletteAsm(TempPalette, pPalette, lAmount);
        } else {
            for (c = 0; c < PALETTE_ENTRIES; c++) {
                TempPalette[c] = TempPalette[c] + pPalette[c] * lAmount;
            }
        }
    }
    BlendZPaletteFinish(TmpPalette, TempPalette);
    fPrioBlend = fTotalValue > 1.0f ? 1.0f : fTotalValue;
    return fDepthBlurriness / fDivVal;
}

// 0x001e092c: ZPostFilterEvent::MixPalettes (3712 bytes)
void ZPostFilterEvent::MixPalettes() {
    uint8 *TmpPalettes = reinterpret_cast<uint8 *>(SPR_POSTFILTER_PALETTES);
    uint8 *apStagePalettes[POSTFILTER_COLOR_STAGE_COUNT] = {
        reinterpret_cast<uint8 *>(SPR_POSTFILTER_PALETTE_0),
        reinterpret_cast<uint8 *>(SPR_POSTFILTER_PALETTE_1),
        reinterpret_cast<uint8 *>(SPR_POSTFILTER_PALETTE_2),
        reinterpret_cast<uint8 *>(SPR_POSTFILTER_PALETTE_3)
    };
    const uint32 lPaletteCount = m_PostFiltersToMix.Count();
    uint32 a;
    uint32 b;
    uint32 c;
    uint32 i;
    uint16 iPaletteNum;
    uint32 p;
    float fDepthBlurriness;
    float fLastBlendAngleX;
    float fLastBlendAngleY;
    float fLastBlendZoomX;
    float fLastBlendZoomY;
    V2 fOffsets[3];
    float fNoiseScale;
    float fNoiseMin;
    float fNoiseMax;
    V3 vNoiseColor;
    float fAmountLast;
    float fAmountOffset;
    float fAmountNoise;
    float fLastBlendAmountLastBuffer;
    float fLastBlendAmountFrameBuffer;
    float fLastBlurriness;
    float fFinishBlendAmount;
    float fFinishBlurriness;
    float fFinishSelectAmount;
    float fBloomBlendAmount;
    float fBloomBlurriness;
    uint8 *pZBufferPalette;

    for (i = 0; i < POSTFILTER_COLOR_STAGE_COUNT; i++) {
        const int lPalIndex = i * (POSTFILTER_PALETTES_PER_STAGE - 1) + i;
        uint32 lBlendWeightOffset;
        float fBlendLeft;

        for (b = 0; b < POSTFILTER_PALETTE_CACHE_SIZE; b++)
            m_PaletteCache[b].m_fAmount = 0.0f;

        switch (i) {
        case POSTFILTER_BUFFER_1_STAGE:
            lBlendWeightOffset = (POSTFILTER_BUFFER_1_STAGE + 1) * sizeof(float);
            break;
        case POSTFILTER_BUFFER_2_STAGE:
            lBlendWeightOffset = (POSTFILTER_BUFFER_2_STAGE + 1) * sizeof(float);
            break;
        case POSTFILTER_LAST_BUFFER_STAGE:
            lBlendWeightOffset = (POSTFILTER_LAST_BUFFER_STAGE + 1) * sizeof(float);
            break;
        case POSTFILTER_FINISH_STAGE:
            lBlendWeightOffset = (POSTFILTER_FINISH_STAGE + 1) * sizeof(float);
            break;
        default:
            ZDebugBreak();
            break;
        }

        fBlendLeft = 1.0f;
        for (int32 p = 3; p >= m_lLowestPriority; p--) {
            const float fBlendValue = BlendPalettes((ZPostFilterPriority)p, lPalIndex, TmpPalettes, lBlendWeightOffset);
            if (fBlendValue != 0.0f) {
                const float fLeftBlendValue = fBlendLeft * fBlendValue;
                const uint32 uBlend = static_cast<int32>(fLeftBlendValue * PALETTE_BLEND_SCALE);
                if (fBlendLeft == 1.0f) {
                    if (fLeftBlendValue == 1.0f) {
                        for (b = 0; b < POSTFILTER_PALETTES_PER_STAGE; b++)
                            for (a = b, c = b * PALETTE_ENTRIES; c < (b + 1) * PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                                apStagePalettes[i][a] = TmpPalettes[c];
                    } else {
                        for (b = 0; b < POSTFILTER_PALETTES_PER_STAGE; b++)
                            for (a = b, c = b * PALETTE_ENTRIES; c < (b + 1) * PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                                apStagePalettes[i][a] = (TmpPalettes[c] * uBlend) >> PALETTE_BLEND_BITS;
                    }
                } else {
                    for (b = 0; b < POSTFILTER_PALETTES_PER_STAGE; b++)
                        for (a = b, c = b * PALETTE_ENTRIES; c < (b + 1) * PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                            apStagePalettes[i][a] += (TmpPalettes[c] * uBlend) >> PALETTE_BLEND_BITS;
                }
                fBlendLeft -= fLeftBlendValue;
                if (fBlendLeft < 0.0001220703125f) {
                    break;
                }
            }
        }

        if (fBlendLeft >= 0.0001220703125f) {
            const uint32 uBlend = static_cast<int32>(fBlendLeft * PALETTE_BLEND_SCALE);
            for (b = 0; b < POSTFILTER_PALETTES_PER_STAGE; b++) {
                if (m_pPostFilterData->m_PalettesUsed[lPalIndex + b] == POSTFILTER_NO_PALETTE) {
                    if (fBlendLeft == 1.0f) {
                        for (a = b, c = 0; c < PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                            apStagePalettes[i][a] = c;
                    } else {
                        for (a = b, c = 0; c < PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                            apStagePalettes[i][a] += (c * uBlend) >> PALETTE_BLEND_BITS;
                    }
                } else {
                    iPaletteNum = GetCachePalette(m_pPostFilterData->m_PalettesUsed[lPalIndex + b]);
                    if (fBlendLeft == 1.0f) {
                        for (a = b, c = 0; c < PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                            apStagePalettes[i][a] = m_CachedPalettes[iPaletteNum][c];
                    } else {
                        for (a = b, c = 0; c < PALETTE_ENTRIES; c++, a += POSTFILTER_PALETTES_PER_STAGE)
                            apStagePalettes[i][a] += (m_CachedPalettes[iPaletteNum][c] * uBlend) >> PALETTE_BLEND_BITS;
                    }
                }
            }
        }
    }

    if (m_pPostFilterData->m_PalettesUsed[POSTFILTER_DEPTH_PALETTE] != POSTFILTER_NO_PALETTE) {
        iPaletteNum = GetCachePalette(m_pPostFilterData->m_PalettesUsed[POSTFILTER_DEPTH_PALETTE]);
        memcpy(reinterpret_cast<uint8 *>(SPR_POSTFILTER_DEPTH_PALETTE), m_CachedPalettes[iPaletteNum], sizeof(m_CachedPalettes[iPaletteNum]));
    } else {
        memset(reinterpret_cast<uint8 *>(SPR_POSTFILTER_DEPTH_PALETTE), 0, PALETTE_ENTRIES);
    }

    fDepthBlurriness = m_pPostFilterData->m_fDepthBlurriness;
    for (p = m_lLowestPriority; p < 4; p++) {
        float fPrioBlend;
        float fStageDepthBlurriness = BlendZPalette((ZPostFilterPriority)p, TmpPalettes, fPrioBlend);
        if (fStageDepthBlurriness >= 0.0f) {
            fStageDepthBlurriness *= fPrioBlend;
            fDepthBlurriness = fStageDepthBlurriness > fDepthBlurriness ? fStageDepthBlurriness : fDepthBlurriness;
            {
                int32 lValue = static_cast<int32>(fPrioBlend * 32767.0f);
                MixPaletteDepth(reinterpret_cast<uint8 *>(SPR_POSTFILTER_DEPTH_PALETTE), TmpPalettes, lValue);
            }
        }
    }

    fLastBlendAngleY = 0.0f;
    fLastBlendAngleX = 0.0f;
    fLastBlendZoomY = 0.0f;
    fLastBlendZoomX = 0.0f;
    memset(fOffsets, 0, sizeof(fOffsets));
    fNoiseMin = 0.0f;
    fNoiseScale = 0.0f;
    fNoiseMax = 0.0f;
    zmath::vset(vNoiseColor, 0.0f, 0.0f, 0.0f);
    fAmountLast = 0.0f;
    fAmountOffset = 0.0f;
    fAmountNoise = 0.0f;
    for (b = 0; b < lPaletteCount; b++) {
        ZPostFilterInfo *pPostFilterInfo = m_PostFiltersToMix[b];
        const float fBlendValue = pPostFilterInfo->m_fValue;
        if (fBlendValue == 0.0f) {
            continue;
        }
        {
            ZPostFilterData *pPostFilterData = pPostFilterInfo->m_pData;
            if (!pPostFilterData) {
                continue;
            }
            if (pPostFilterData->m_PalettesUsed[POSTFILTER_LAST_BUFFER_STAGE * POSTFILTER_PALETTES_PER_STAGE] != POSTFILTER_NO_PALETTE) {
                const float fLastBlend = pPostFilterInfo->m_fLastBlend * fBlendValue;
                if (fLastBlend != 0.0f) {
                    fLastBlendAngleX += fLastBlend * pPostFilterData->m_fLastBlendAngleX;
                    fLastBlendAngleY += fLastBlend * pPostFilterData->m_fLastBlendAngleY;
                    fLastBlendZoomX += fLastBlend * pPostFilterData->m_fLastBlendZoomX;
                    fLastBlendZoomY += fLastBlend * pPostFilterData->m_fLastBlendZoomY;
                    fAmountLast += fLastBlend;
                }
            }
            const float fOffsetBlend = pPostFilterInfo->m_fColorOffsetsBlend * fBlendValue;
            if (fOffsetBlend != 0.0f) {
                if (pPostFilterData->m_fColorOffsets[0][0] != -1.0f) {
                    for (c = 0; c < 3; c++) {
                        fOffsets[c][0] += fOffsetBlend * pPostFilterData->m_fColorOffsets[c][0];
                        fOffsets[c][1] += fOffsetBlend * pPostFilterData->m_fColorOffsets[c][1];
                    }
                    fAmountOffset += fOffsetBlend;
                }
            }
            const float fNoiseBlend = pPostFilterInfo->m_fNoiseBlend * fBlendValue;
            if (fNoiseBlend == 0.0f) {
                continue;
            }
            if (pPostFilterData->m_fNoiseScale == -1.0f) {
                continue;
            }
            fNoiseScale += fNoiseBlend * pPostFilterData->m_fNoiseScale;
            fNoiseMin += fNoiseBlend * pPostFilterData->m_fNoiseMin;
            fNoiseMax += fNoiseBlend * pPostFilterData->m_fNoiseMax;
            vaddscalar(vNoiseColor, pPostFilterData->m_fNoiseColor, fNoiseBlend);
            fAmountNoise += fNoiseBlend;
        }
    }

    if (fAmountLast != 0.0f) {
        const float fInvAmountLast = 1.0f / fAmountLast;
        fLastBlendAngleX *= fInvAmountLast;
        fLastBlendAngleY *= fInvAmountLast;
        fLastBlendZoomX *= fInvAmountLast;
        fLastBlendZoomY *= fInvAmountLast;
    } else {
        fLastBlendAngleX = m_pPostFilterData->m_fLastBlendAngleX;
        fLastBlendAngleY = m_pPostFilterData->m_fLastBlendAngleY;
        fLastBlendZoomX = m_pPostFilterData->m_fLastBlendZoomX;
        fLastBlendZoomY = m_pPostFilterData->m_fLastBlendZoomY;
    }

    if (fAmountOffset != 0.0f) {
        const float fInvAmountOffset = 1.0f / fAmountOffset;
        for (c = 0; c < 3; c++) {
            fOffsets[c][0] *= fInvAmountOffset;
            fOffsets[c][1] *= fInvAmountOffset;
        }
    }

    if (fAmountNoise != 0.0f) {
        const float fInvAmountNoise = 1.0f / fAmountNoise;
        fNoiseScale *= fInvAmountNoise;
        fNoiseMin *= fInvAmountNoise;
        fNoiseMax *= fInvAmountNoise;
        vscalar(vNoiseColor, fInvAmountNoise);
    } else {
        fNoiseScale = m_pPostFilterData->m_fNoiseScale;
        if (fNoiseScale == -1.0f) {
            fNoiseScale = 1.0f;
            fNoiseMax = 0.0f;
            fNoiseMin = 0.0f;
            zmath::vset(vNoiseColor, 0.0f, 0.0f, 0.0f);
        } else {
            fNoiseMin = m_pPostFilterData->m_fNoiseMin;
            fNoiseMax = m_pPostFilterData->m_fNoiseMax;
            v3copy(vNoiseColor, m_pPostFilterData->m_fNoiseColor);
        }
    }

    fLastBlendAmountLastBuffer = m_pPostFilterData->m_fLastBlendAmountLastBuffer;
    fLastBlendAmountFrameBuffer = m_pPostFilterData->m_fLastBlendAmountFrameBuffer;
    fLastBlurriness = m_pPostFilterData->m_fLastBlurriness;
    fFinishBlendAmount = m_pPostFilterData->m_fFinishBlendAmount;
    fFinishBlurriness = m_pPostFilterData->m_fFinishBlurriness;
    fFinishSelectAmount = m_pPostFilterData->m_fFinishSelectAmount;
    fBloomBlendAmount = m_pPostFilterData->m_fBloomAmount;
    fBloomBlurriness = m_pPostFilterData->m_fBloomBlurriness;
    for (p = m_lLowestPriority; p < 4; p++) {
        float fStageAmountLast = 0.0f;
        float fStageLastBlendAmountLastBuffer = 0.0f;
        float fStageLastBlendAmountFrameBuffer = 0.0f;
        float fStageLastBlurriness = 0.0f;
        float fStageLastBlendValue = 0.0f;

        float fStageAmountFinish = 0.0f;
        float fStageFinishBlendAmount = 0.0f;
        float fStageFinishBlurriness = 0.0f;
        float fStageFinishSelectAmount = 0.0f;
        float fStageFinishBlendValue = 0.0f;

        float fStageAmountBloom = 0.0f;
        float fStageBloomBlendAmount = 0.0f;
        float fStageBloomBlurriness = 0.0f;
        float fStageBloomBlendValue = 0.0f;

        for (b = 0; b < lPaletteCount; b++) {
            ZPostFilterInfo *pPostFilterInfo = m_PostFiltersToMix[b];
            if (pPostFilterInfo->m_Priority == p) {
                ZPostFilterData *pPostFilterData = pPostFilterInfo->m_pData;
                if (!pPostFilterData) {
                    continue;
                }
                const float fLastBlend = pPostFilterInfo->m_fLastBlend;
                if (fLastBlend != 0.0f) {
                    if (pPostFilterData->m_PalettesUsed[POSTFILTER_LAST_BUFFER_STAGE * POSTFILTER_PALETTES_PER_STAGE] != POSTFILTER_NO_PALETTE) {
                        fStageLastBlendAmountLastBuffer += fLastBlend * pPostFilterData->m_fLastBlendAmountLastBuffer;
                        fStageLastBlendAmountFrameBuffer += fLastBlend * pPostFilterData->m_fLastBlendAmountFrameBuffer;
                        fStageLastBlurriness += fLastBlend * pPostFilterData->m_fLastBlurriness;
                        fStageAmountLast += fLastBlend;
                        fStageLastBlendValue += pPostFilterInfo->m_fValue;
                    }
                }
                const float fFinishBlend = pPostFilterInfo->m_fFinishBlend;
                if (fFinishBlend != 0.0f) {
                    if (pPostFilterData->m_PalettesUsed[POSTFILTER_FINISH_STAGE * POSTFILTER_PALETTES_PER_STAGE] != POSTFILTER_NO_PALETTE) {
                        fStageFinishBlendAmount += fFinishBlend * pPostFilterData->m_fFinishBlendAmount;
                        fStageFinishBlurriness += fFinishBlend * pPostFilterData->m_fFinishBlurriness;
                        fStageFinishSelectAmount += fFinishBlend * pPostFilterData->m_fFinishSelectAmount;
                        fStageAmountFinish += fFinishBlend;
                        fStageFinishBlendValue += pPostFilterInfo->m_fValue;
                    }
                }
                const float fBloomBlend = pPostFilterInfo->m_fBloomBlend;
                if (fBloomBlend != 0.0f) {
                    if (pPostFilterData->m_fBloomAmount != -1.0f) {
                        fStageBloomBlendAmount += fBloomBlend * pPostFilterData->m_fBloomAmount;
                        fStageBloomBlurriness += fBloomBlend * pPostFilterData->m_fBloomBlurriness;
                        fStageAmountBloom += fBloomBlend;
                        fStageBloomBlendValue += pPostFilterInfo->m_fValue;
                    }
                }
            }
        }

        if (fStageAmountLast != 0.0f) {
            float fInvAmount = 1.0f / fStageAmountLast;
            fStageLastBlendAmountLastBuffer *= fInvAmount;
            fStageLastBlendAmountFrameBuffer *= fInvAmount;
            fStageLastBlurriness *= fInvAmount;
        }

        if (fStageLastBlendValue > 1.0f)
            fStageLastBlendValue = 1.0f;
        if (fStageFinishBlendValue > 1.0f)
            fStageFinishBlendValue = 1.0f;
        if (fStageBloomBlendValue > 1.0f)
            fStageBloomBlendValue = 1.0f;

        fStageLastBlendAmountFrameBuffer *= fStageLastBlendValue;
        fStageLastBlendAmountLastBuffer *= fStageLastBlendValue;
        fStageLastBlurriness *= fStageLastBlendValue;
        fLastBlendAmountFrameBuffer = fStageLastBlendAmountFrameBuffer + fLastBlendAmountFrameBuffer * (1.0f - fStageLastBlendValue);
        fLastBlendAmountLastBuffer = fStageLastBlendAmountLastBuffer + fLastBlendAmountLastBuffer * (1.0f - fStageLastBlendValue);
        fLastBlurriness = fStageLastBlurriness + fLastBlurriness * (1.0f - fStageLastBlendValue);

        if (fStageAmountFinish != 0.0f) {
            float fInvAmount = 1.0f / fStageAmountFinish;
            fStageFinishBlendAmount *= fInvAmount;
            fStageFinishBlurriness *= fInvAmount;
            fStageFinishSelectAmount *= fInvAmount;
            fStageFinishBlendAmount *= fStageFinishBlendValue;
            fStageFinishBlurriness *= fStageFinishBlendValue;
            fStageFinishSelectAmount *= fStageFinishBlendValue;
            fFinishBlendAmount = fStageFinishBlendAmount + fFinishBlendAmount * (1.0f - fStageFinishBlendValue);
            fFinishBlurriness = fStageFinishBlurriness + fFinishBlurriness * (1.0f - fStageFinishBlendValue);
            fFinishSelectAmount = fStageFinishSelectAmount + fFinishSelectAmount * (1.0f - fStageFinishBlendValue);
        }

        if (fStageAmountBloom != 0.0f) {
            float fInvAmount = 1.0f / fStageAmountBloom;
            fStageBloomBlendAmount *= fInvAmount;
            fStageBloomBlurriness *= fInvAmount;
            fStageBloomBlendAmount *= fStageBloomBlendValue;
            fStageBloomBlurriness *= fStageBloomBlendValue;
            fBloomBlendAmount = fStageBloomBlendAmount + fBloomBlendAmount * (1.0f - fStageBloomBlendValue);
            fBloomBlurriness = fStageBloomBlurriness + fBloomBlurriness * (1.0f - fStageBloomBlendValue);
        }
    }

    m_pPostFilter->SetLastBlendAmountLastBuffer(fLastBlendAmountLastBuffer);
    m_pPostFilter->SetLastBlendAmountFrameBuffer(fLastBlendAmountFrameBuffer);
    m_pPostFilter->SetLastBlurriness(fLastBlurriness);
    m_pPostFilter->SetDepthBlurriness(fDepthBlurriness);
    m_pPostFilter->SetLastBlendAngle(fLastBlendAngleX, fLastBlendAngleY);
    m_pPostFilter->SetLastBlendZoom(fLastBlendZoomX, fLastBlendZoomY);
    m_pPostFilter->SetFinishBlendAmount(fFinishBlendAmount);
    m_pPostFilter->SetFinishBlurriness(fFinishBlurriness);
    m_pPostFilter->SetFinishSelectAmount(fFinishSelectAmount);
    m_pPostFilter->SetColorOffsets(fOffsets[0], fOffsets[1], fOffsets[2]);
    m_pPostFilter->SetNoise(fNoiseScale, fNoiseMin, fNoiseMax, vNoiseColor);
    m_pPostFilter->SetBloom(fBloomBlendAmount, fBloomBlurriness);

    for (a = 0; a < 4; a++) {
        uint32 *pRedPalette = m_pPostFilter->GetRedPalette(a);
        if (pRedPalette) {
            MergePalette(apStagePalettes[a], pRedPalette);
            m_pPostFilter->UnlockRedPalette(a);
        }
    }
    for (a = 0; a < 4; a++) {
        uint32 *pGreenPalette = m_pPostFilter->GetGreenPalette(a);
        if (pGreenPalette) {
            MergePalette(apStagePalettes[a] + 1, pGreenPalette);
            m_pPostFilter->UnlockGreenPalette(a);
        }
    }
    for (a = 0; a < 4; a++) {
        uint32 *pBluePalette = m_pPostFilter->GetBluePalette(a);
        if (pBluePalette) {
            MergePalette(apStagePalettes[a] + 2, pBluePalette);
            m_pPostFilter->UnlockBluePalette(a);
        }
    }
    pZBufferPalette = m_pPostFilter->GetZBufferPalette();
    if (pZBufferPalette) {
        CopyPalette(pZBufferPalette, reinterpret_cast<uint8 *>(SPR_POSTFILTER_DEPTH_PALETTE));
    }
    m_pPostFilter->UnlockZBufferPalette();
    m_pPostFilter->UpdateCurvePalettes();
}

// 0x001e17ac: ZPostFilterSetEvent::ZPostFilterSetEvent (56 bytes)
ZPostFilterSetEvent::ZPostFilterSetEvent() : m_iPrim(0), m_rPostFilter(0) {}

// 0x001e17e4: ZPostFilterSetEvent::Init (64 bytes)
void ZPostFilterSetEvent::Init() {
    if (g_pRenderDll->m_fPostFilterLOD == 0.0f) {
        Remove();
    }
}

// 0x001e1824: ZPostFilterSetEvent::GetPriority (12 bytes)
void ZPostFilterSetEvent::GetPriority(ZPostFilterPriority &p) {
    ZDebugBreak();
}

// 0x001e1830: ZPostFilterSetEvent::SetPriority (12 bytes)
void ZPostFilterSetEvent::SetPriority(const ZPostFilterPriority &p) {
    m_PostFilterInfo.m_Priority = p;
}

// 0x001e183c: ZPostFilterSetEvent::GetfBlend (12 bytes)
void ZPostFilterSetEvent::GetfBlend(float &p) {
    ZDebugBreak();
}

// 0x001e1848: ZPostFilterSetEvent::SetfBlend (116 bytes)
void ZPostFilterSetEvent::SetfBlend(const float &p) {
    ZPostFilterInfo *pInfo = &m_PostFilterInfo;
    float fBlend = p;
    pInfo->m_fBuf1Blend = fBlend;
    pInfo->m_fBuf2Blend = fBlend;
    pInfo->m_fLastBlend = fBlend;
    pInfo->m_fFinishBlend = fBlend;
    pInfo->m_fDepthBlend = fBlend;
    pInfo->m_fColorOffsetsBlend = fBlend;
    pInfo->m_fNoiseBlend = fBlend;
    pInfo->m_fBloomBlend = fBlend;
    ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (pPostFilter) {
        pPostFilter->SendCommand(g_msgUpdatePostFilter, pInfo, 0);
    }
}

// 0x001e18bc: ZPostFilterSetEvent::GetfPriorityBlend (12 bytes)
void ZPostFilterSetEvent::GetfPriorityBlend(float &p) {
    ZDebugBreak();
}

// 0x001e18c8: ZPostFilterSetEvent::SetfPriorityBlend (92 bytes)
void ZPostFilterSetEvent::SetfPriorityBlend(const float &p) {
    m_PostFilterInfo.m_fValue = p;
    ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (pPostFilter) {
        pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo, 0);
    }
}

// 0x001e1924: ZPostFilterSetEvent::GetiPrim (12 bytes)
void ZPostFilterSetEvent::GetiPrim(int &p) {
    p = m_iPrim;
}

// 0x001e1930: ZPostFilterSetEvent::SetiPrim (108 bytes)
void ZPostFilterSetEvent::SetiPrim(const int &p) {
    m_iPrim = p;
    if (p) {
        m_PostFilterInfo.m_pData = static_cast<ZPostFilterData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(p)));
        if (!m_PostFilterInfo.m_pData) {
            Remove();
        }
    }
}

// 0x001e199c: ZPostFilterSetEvent::PostLoad (260 bytes)
bool ZPostFilterSetEvent::PostLoad(ISerializerStream &stream) {
    const bool b = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange("fValue", m_PostFilterInfo.m_fValue);
        float fBlend;
        stream.Exchange("fBlend", fBlend);
        m_PostFilterInfo.SetBlend(fBlend);
    } else if (!m_rPostFilter) {
        m_rPostFilter = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCamera");
    }
    return b;
}

// 0x001e1aa0: ZPostFilterSetEvent::PostSave (84 bytes)
void ZPostFilterSetEvent::PostSave(ISerializerStream &stream) {
    stream.Exchange("fValue", m_PostFilterInfo.m_fValue);
    stream.Exchange("fBlend", m_PostFilterInfo.m_fBuf1Blend);
}

// 0x001e1af4: ZPostFilterSetEvent::End (84 bytes)
void ZPostFilterSetEvent::End() {
    ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (pPostFilter) {
        m_PostFilterInfo.m_fValue = 0.0f;
        pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo, 0);
    }
}

// 0x001e1b48: ZPostFilterSetEvent::Command (192 bytes)
int32 ZPostFilterSetEvent::Command(ZMSG Msg, void *pData) {
    if (Msg == g_msgSetBlendValue) {
        ZPostFilterInfo *pInfo = &m_PostFilterInfo;
        float fValue = *static_cast<const float *>(pData);
        pInfo->m_fBuf1Blend = fValue;
        pInfo->m_fBuf2Blend = fValue;
        pInfo->m_fLastBlend = fValue;
        pInfo->m_fFinishBlend = fValue;
        pInfo->m_fDepthBlend = fValue;
        pInfo->m_fColorOffsetsBlend = fValue;
        pInfo->m_fNoiseBlend = fValue;
        pInfo->m_fBloomBlend = fValue;
        ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
        if (pPostFilter) {
            pPostFilter->SendCommand(g_msgUpdatePostFilter, pInfo, 0);
        }
    } else if (Msg == g_msgSetPriorityBlendValue) {
        float fValue = *static_cast<const float *>(pData);
        m_PostFilterInfo.m_fValue = fValue;
        ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
        if (pPostFilter) {
            pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo, 0);
        }
    }
    return 0;
}

// 0x001e1c08: ZPostFilterBoxEvent::ZPostFilterBoxEvent (56 bytes)
ZPostFilterBoxEvent::ZPostFilterBoxEvent() {
    m_rPostfilterName.m_StringObject = 0;
    Reset();
}

// 0x001e1c40: ZPostFilterBoxEvent::Reset (96 bytes)
void ZPostFilterBoxEvent::Reset() {
    for (int i = 0; i < 4; i++) {
        m_pActiveBoxes[i] = 0;
        ZPostFilterInfo *pInfo = &m_PostFilterInfo[i];
        pInfo->m_fBuf1Blend = 1.0f;
        pInfo->m_fBuf2Blend = 1.0f;
        pInfo->m_fLastBlend = 1.0f;
        pInfo->m_fFinishBlend = 1.0f;
        pInfo->m_fDepthBlend = 1.0f;
        pInfo->m_fColorOffsetsBlend = 1.0f;
        pInfo->m_fNoiseBlend = 1.0f;
        pInfo->m_fBloomBlend = 1.0f;
    }
}

#if !defined(OPENBLOOD_TARGET_PS2)
static const SPostFilterBoxFileRecord *s_pSharedBoxRecords;
static ZPostFilterBoxEntry *s_pSharedBoxes;
#endif

// 0x001e1ca0: ZPostFilterBoxEvent::Init (128 bytes)
void ZPostFilterBoxEvent::Init() {
#if !defined(OPENBLOOD_TARGET_PS2)
    s_pSharedBoxRecords = 0;
    s_pSharedBoxes = 0;
#endif
    if (g_pRenderDll->m_fPostFilterLOD == 0.0f || m_lDefaultPalette || !m_pPostFilterBoxes) {
        Remove();
    } else {
        FixBoxes();
        ActivateFrameUpdate(false);
    }
}

// 0x001e1d20: ZPostFilterBoxEvent::FixBoxes (340 bytes)
void ZPostFilterBoxEvent::FixBoxes() {
    ZPostFilterBoxEntry *pBox = m_pPostFilterBoxes;
    do {
        if (!pBox->m_rPostFilter) {
            pBox->m_rPostFilter = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCamera");
        }
        if (!pBox->m_rReference) {
            pBox->m_rReference = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterReference");
            if (!pBox->m_rReference) {
                pBox->m_rReference = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCamera");
            }
        }
        pBox->m_pData = pBox->m_rPrim ? static_cast<ZPostFilterData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBox->m_rPrim))) : 0;
        if (!pBox->m_pData) {
            ZDebugBreak();
        }
        pBox++;
    } while (m_pPostFilterBoxes == pBox || !pBox[-1].m_bEndMarker);
}

// 0x001e1e74: ZPostFilterBoxEvent::PostSave (20 bytes)
void ZPostFilterBoxEvent::PostSave(ISerializerStream &stream) {
    SaveLoadBoxes(stream);
}

// 0x001e1e88: ZPostFilterBoxEvent::SaveLoadBoxes (164 bytes)
void ZPostFilterBoxEvent::SaveLoadBoxes(ISerializerStream &stream) {
    ZPostFilterBoxEntry *pPostFilterBoxes = m_pPostFilterBoxes;
    do {
        stream.Exchange("m_rGeom", pPostFilterBoxes->m_rGeom);
        stream.Exchange("m_vSize", pPostFilterBoxes->m_vSize);
        stream.Exchange("m_vInnerSize", pPostFilterBoxes->m_vInnerSize);
        stream.Exchange("m_vOuterSize", pPostFilterBoxes->m_vOuterSize);
        pPostFilterBoxes++;
    } while (m_pPostFilterBoxes == pPostFilterBoxes || !pPostFilterBoxes[-1].m_bEndMarker);
}

#if !defined(OPENBLOOD_TARGET_PS2)
static ZPostFilterBoxEntry *WidenPostFilterBoxes(const SPostFilterBoxFileRecord *pRecords) {
    if (!pRecords) {
        return 0;
    }
    uint32 lCount = 1;
    while (!pRecords[lCount - 1].m_bEndMarker) {
        lCount++;
    }
    ZPostFilterBoxEntry *pBoxes = new ZPostFilterBoxEntry[lCount];
    for (uint32 i = 0; i != lCount; i++) {
        const SPostFilterBoxFileRecord *pRecord = &pRecords[i];
        ZPostFilterBoxEntry *pBox = &pBoxes[i];
        pBox->m_rPostFilter = pRecord->m_rPostFilter;
        pBox->m_rReference = pRecord->m_rReference;
        pBox->m_rGeom = pRecord->m_rGeom;
        v3copy(pBox->m_vSize, pRecord->m_vSize);
        v3copy(pBox->m_vInnerSize, pRecord->m_vInnerSize);
        v3copy(pBox->m_vOuterSize, pRecord->m_vOuterSize);
        pBox->m_rPrim = pRecord->m_rPrim;
        pBox->m_pData = 0;
        pBox->m_Priority = pRecord->m_Priority;
        pBox->m_bEndMarker = pRecord->m_bEndMarker;
        pBox->m_bActive = pRecord->m_bActive;
        pBox->m_bDeleted = pRecord->m_bDeleted;
        v3copy(pBox->m_vOldReference, pRecord->m_vOldReference);
    }
    return pBoxes;
}

static ZPostFilterBoxEntry *SharedPostFilterBoxes(const SPostFilterBoxFileRecord *pRecords) {
    if (pRecords != s_pSharedBoxRecords) {
        s_pSharedBoxRecords = pRecords;
        s_pSharedBoxes = WidenPostFilterBoxes(pRecords);
    }
    return s_pSharedBoxes;
}
#endif

// 0x001e1f2c: ZPostFilterBoxEvent::PostLoad (688 bytes)
bool ZPostFilterBoxEvent::PostLoad(ISerializerStream &stream) {
    char szDebugText[128];
    bool bReturn = ZEventBase::PostLoad(stream);
    if (stream.IsSavedGame()) {
        FixBoxes();
        SaveLoadBoxes(stream);
    } else {
        if (m_lDefaultPalette == -1) {
            Remove();
            return bReturn;
        }
        Reset();
        uint32 lPrim = CComRead(g_pEngineData->GetSceneCom(), "PostFilterBoxes");
#if defined(OPENBLOOD_TARGET_PS2)
        m_pPostFilterBoxes = lPrim ? static_cast<ZPostFilterBoxEntry *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrim))) : 0;
#else
        m_pPostFilterBoxes = lPrim ? SharedPostFilterBoxes(static_cast<const SPostFilterBoxFileRecord *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrim))) : 0;
#endif
        if (!m_pPostFilterBoxes) {
            return false;
        }
        m_rCutSeqReference = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCutSeqReference");
        m_rPostFilter = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCamera");
        m_rReferenceObject = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterReference");
        if (IsGeomType<ZBoxPrimitive>(m_pBaseGeom)) {
            m_pBaseGeom->CalcCenSize();
        }
        V3 vSize;
        m_pBaseGeom->GetSize(vSize);
        ZPostFilterBoxEntry *pBox = &m_pPostFilterBoxes[m_lDefaultPalette];
        v3copy(pBox->m_vSize, vSize);
        vsub(pBox->m_vInnerSize, pBox->m_vSize, pBox->m_vOuterSize);
        pBox->m_rGeom = m_pBaseGeom->GetRef();
        m_pPostFilterBoxes[m_lDefaultPalette].m_rPostFilter = m_rPostFilter;
        m_pPostFilterBoxes[m_lDefaultPalette].m_rReference = m_rReferenceObject;
    }
    return bReturn;
}

// 0x001e21dc: ZPostFilterBoxEvent::End (148 bytes)
void ZPostFilterBoxEvent::End() {
    for (int i = 0; i < 4; i++) {
        if (m_pActiveBoxes[i]) {
            ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_pActiveBoxes[i]->m_rPostFilter);
            if (pPostFilter) {
                m_PostFilterInfo[i].m_fValue = 0.0f;
                pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[i], 0);
            }
            m_pActiveBoxes[i] = 0;
        }
    }
}

// 0x001e2270: ZPostFilterBoxEvent::FrameUpdate (736 bytes)
void ZPostFilterBoxEvent::FrameUpdate() {
    V3 p0;
    uint32 lNumFree = 0;
    uint32 FreeBoxes[4];
    ZPostFilterBoxEntry *pPostFilterBoxes;

    for (uint32 i = 0; i < 4; i++) {
        if (m_pActiveBoxes[i]) {
            ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_pActiveBoxes[i]->m_rPostFilter);
            if (!pPostFilter) {
                m_pActiveBoxes[i]->m_bActive = false;
                m_pActiveBoxes[i] = 0;
                FreeBoxes[lNumFree++] = i;
                continue;
            }
            ZGEOM *pReference = ZGEOM::RefToPtr(m_pActiveBoxes[i]->m_rReference);
            if (g_pSysInterface->WindowFirst->GetInCutSequence()) {
                if (m_rCutSeqReference) {
                    pReference = ZGEOM::RefToPtr(m_rCutSeqReference);
                } else {
                    pReference = pPostFilter;
                }
            }
            ZGEOM *pGeom;
            if (pReference) {
                pGeom = ZGEOM::RefToPtr(m_pActiveBoxes[i]->m_rGeom);
                if (pGeom) {
                    vsetzero(p0);
                    pReference->GetRootPoint(p0);
                    pGeom->GetLocalPoint(p0);
                    vabs(p0);
                    if (p0[0] > m_pActiveBoxes[i]->m_vSize[0] || p0[1] > m_pActiveBoxes[i]->m_vSize[1] || p0[2] > m_pActiveBoxes[i]->m_vSize[2]) {
                        m_pActiveBoxes[i]->m_bDeleted = true;
                    } else {
                        m_pActiveBoxes[i]->m_bDeleted = false;
                    }
                    if (!RunBox(pPostFilter, i, p0, m_pActiveBoxes[i])) {
                        continue;
                    }
                }
            }
            m_pActiveBoxes[i]->m_bActive = false;
            m_pActiveBoxes[i] = 0;
            FreeBoxes[lNumFree++] = i;
        } else {
            FreeBoxes[lNumFree++] = i;
        }
    }

    pPostFilterBoxes = m_pPostFilterBoxes;
    while ((m_pPostFilterBoxes == pPostFilterBoxes || !pPostFilterBoxes[-1].m_bEndMarker) && lNumFree) {
        if (pPostFilterBoxes->m_bActive) {
            pPostFilterBoxes++;
            continue;
        }
        ZGEOM *pPostFilter = ZGEOM::RefToPtr(pPostFilterBoxes->m_rPostFilter);
        if (!pPostFilter) {
            pPostFilterBoxes++;
            continue;
        }
        ZGEOM *pReference = ZGEOM::RefToPtr(pPostFilterBoxes->m_rReference);
        if (!pReference) {
            pPostFilterBoxes++;
            continue;
        }
        ZGEOM *pGeom = ZGEOM::RefToPtr(pPostFilterBoxes->m_rGeom);
        if (!pGeom) {
            pPostFilterBoxes++;
            continue;
        }
        vsetzero(p0);
        pReference->GetRootPoint(p0);
        pGeom->GetLocalPoint(p0);
        vabs(p0);
        if (p0[0] > pPostFilterBoxes->m_vSize[0] || p0[1] > pPostFilterBoxes->m_vSize[1] || p0[2] > pPostFilterBoxes->m_vSize[2]) {
            pPostFilterBoxes++;
            continue;
        }
        pPostFilterBoxes->m_bActive = true;
        const uint32 lFreeBox = FreeBoxes[--lNumFree];
        m_pActiveBoxes[lFreeBox] = pPostFilterBoxes;
        m_PostFilterInfo[lFreeBox].m_pData = pPostFilterBoxes->m_pData;
        vneg(pPostFilterBoxes->m_vOldReference, p0);
        RunBox(pPostFilter, lFreeBox, p0, pPostFilterBoxes);
    }
}

// 0x001e2550: ZPostFilterBoxEvent::RunBox (608 bytes)
bool ZPostFilterBoxEvent::RunBox(ZGEOM *pPostFilter, const uint32 lBox, V3 &p0, ZPostFilterBoxEntry *pPostFilterBox) {
    float fDist = vdist2(p0, pPostFilterBox->m_vOldReference);
    if (fDist < 0.0001220703125f) {
        return false;
    }
    v3copy(pPostFilterBox->m_vOldReference, p0);
    vsub(p0, pPostFilterBox->m_vInnerSize);
    if (p0[0] < 0.0f)
        p0[0] = 0.0f;
    if (p0[1] < 0.0f)
        p0[1] = 0.0f;
    if (p0[2] < 0.0f)
        p0[2] = 0.0f;
    V3 res;
    if (pPostFilterBox->m_vOuterSize[0] != 0.0f) {
        res[0] = p0[0] / pPostFilterBox->m_vOuterSize[0];
    } else {
        res[0] = p0[0];
    }
    if (pPostFilterBox->m_vOuterSize[1] != 0.0f) {
        res[1] = p0[1] / pPostFilterBox->m_vOuterSize[1];
    } else {
        res[1] = p0[1];
    }
    if (pPostFilterBox->m_vOuterSize[2] != 0.0f) {
        res[2] = p0[2] / pPostFilterBox->m_vOuterSize[2];
    } else {
        res[2] = p0[2];
    }
    float fValue = (1.0f - res[0]) * (1.0f - res[1]) * (1.0f - res[2]);
    fValue = fclamp(fValue, 0.0f, 1.0f);
    float fWantedValue = m_PostFilterInfo[lBox].m_fBuf1Blend;
    float fDiff = fValue - fWantedValue;
    if (fDiff > 0.11f) {
        fDiff = 0.11f;
    } else if (fDiff < -0.1f) {
        fDiff = -0.1f;
    }
    fWantedValue += fDiff;
    m_PostFilterInfo[lBox].m_fValue = fWantedValue;
    m_PostFilterInfo[lBox].SetBlend(fWantedValue);
    m_PostFilterInfo[lBox].m_Priority = static_cast<ZPostFilterPriority>(pPostFilterBox->m_Priority);
    pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[lBox], 0);
    if (pPostFilterBox->m_bDeleted) {
        return m_PostFilterInfo[lBox].m_fBuf1Blend == 0.0f;
    }
    return false;
}

// 0x001e27b0: ZPostFilterAnimEvent::Init (236 bytes)
void ZPostFilterAnimEvent::Init() {
    memset(&m_Buf1, 0, sizeof(m_Buf1));
    memset(&m_Buf2, 0, sizeof(m_Buf2));
    memset(&m_Last, 0, sizeof(m_Last));
    memset(&m_Finish, 0, sizeof(m_Finish));
    memset(&m_Depth, 0, sizeof(m_Depth));
    memset(&m_ColorOffsets, 0, sizeof(m_ColorOffsets));
    memset(&m_Noise, 0, sizeof(m_Noise));
    memset(&m_Bloom, 0, sizeof(m_Bloom));
    if (g_pRenderDll->m_fPostFilterLOD == 0.0f) {
        Remove();
    } else if (m_bAutoStart) {
        ActivateAnim();
    }
}

// 0x001e289c: ZPostFilterAnimEvent::PostLoad (512 bytes)
bool ZPostFilterAnimEvent::PostLoad(ISerializerStream &stream) {
    const bool bReturn = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (!bSavedGame) {
        if (!m_rPostFilter) {
            m_rPostFilter = CComRead(g_pEngineData->GetSceneCom(), "DefaultPostFilterCamera");
        }
        m_ePriority = static_cast<ZPostFilterPriority>(m_ePriorityEd);
        PostFilterAnim_FilterFrames *pFilterFrames;
        if (m_lFilterFrames) {
            pFilterFrames = static_cast<PostFilterAnim_FilterFrames *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_lFilterFrames)));
        } else {
            pFilterFrames = 0;
        }
        if (!pFilterFrames) {
            Remove();
        } else {
            m_PostFilterFrames.pBuffer1 = static_cast<PostFilterAnim_BufferData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimBuffer1)));
            m_PostFilterFrames.pBuffer2 = static_cast<PostFilterAnim_BufferData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimBuffer2)));
            m_PostFilterFrames.pDepth = static_cast<PostFilterAnim_DepthData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimDepth)));
            m_PostFilterFrames.pLast = static_cast<PostFilterAnim_LastData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimLast)));
            m_PostFilterFrames.pFinish = static_cast<PostFilterAnim_FinishData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimFinish)));
            m_PostFilterFrames.pColorOffsets = static_cast<PostFilterAnim_ColorOffsetData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimColorOffsets)));
            m_PostFilterFrames.pNoise = static_cast<PostFilterAnim_NoiseData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimNoise)));
            m_PostFilterFrames.pBloom = static_cast<PostFilterAnim_BloomData *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pFilterFrames->lPrimBloom)));
            memset(m_PostFilterInfo, 0, sizeof(m_PostFilterInfo));
            m_PostFilterInfo[0].m_pData = &m_PostFilterData[0];
            m_PostFilterInfo[1].m_pData = &m_PostFilterData[1];
        }
    }
    return bReturn;
}

// 0x001e2a9c: ZPostFilterAnimEvent::End (8 bytes)
void ZPostFilterAnimEvent::End() {}

inline void ZPostFilterAnimEvent::FrameInfo::Seek(float fTime) {
    m_tStartFrame.secs = g_pSysInterface->FrameTime.secs;
    m_tStartFrame -= fTime;
    m_iFrame = 0;
    m_iLastFrame = 0xffff;
    m_fCurFrame = 0.0f;
    m_bLooped = false;
}

// 0x001e2aa4: ZPostFilterAnimEvent::Seek (452 bytes)
void ZPostFilterAnimEvent::Seek(float fTime) {
    m_Buf1.Seek(fTime);
    m_Buf2.Seek(fTime);
    m_Last.Seek(fTime);
    m_Finish.Seek(fTime);
    m_Depth.Seek(fTime);
    m_ColorOffsets.Seek(fTime);
    m_Noise.Seek(fTime);
    m_Bloom.Seek(fTime);
}

// 0x001e2c68: ZPostFilterAnimEvent::FindLength (416 bytes)
float ZPostFilterAnimEvent::FindLength() {
    float fFrames = FindLength(m_PostFilterFrames.pBuffer1, sizeof(PostFilterAnim_BufferData));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pBuffer2, sizeof(PostFilterAnim_BufferData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pLast, sizeof(PostFilterAnim_LastData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pFinish, sizeof(PostFilterAnim_FinishData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pDepth, sizeof(PostFilterAnim_DepthData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pColorOffsets, sizeof(PostFilterAnim_ColorOffsetData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pNoise, sizeof(PostFilterAnim_NoiseData)));
    fFrames = ZMaxFrames(fFrames, FindLength(m_PostFilterFrames.pBloom, sizeof(PostFilterAnim_BloomData)));
    return fFrames;
}

// 0x001e2e08: ZPostFilterAnimEvent::FindLength (84 bytes)
float ZPostFilterAnimEvent::FindLength(const PostFilterAnim_Data *data, const uint32 lStepValue) {
    uint32 lLength = 0;
    for (;;) {
        uint32 lFrames = data->m_lFrames;
        if (lFrames > 0x7ffffffe) {
            break;
        }
        if (lLength < lFrames) {
            lLength = lFrames;
        }
        data = reinterpret_cast<const PostFilterAnim_Data *>(reinterpret_cast<const uint8 *>(data) + lStepValue);
    }
    return lLength;
}

static inline const PostFilterAnim_Data *PostFilterAnimFrame(const PostFilterAnim_Data *pData, uint16 iFrame, uint32 lStepValue) {
    return reinterpret_cast<const PostFilterAnim_Data *>(reinterpret_cast<const uint8 *>(pData) + iFrame * lStepValue);
}

// 0x001e2e5c: ZPostFilterAnimEvent::MoveForward (320 bytes)
bool ZPostFilterAnimEvent::MoveForward(FrameInfo &fi, const PostFilterAnim_Data *data, const uint32 lStepValue) {
    if (!fi.m_bLooped && data->m_lFrames == 0xffffffff) {
        fi.m_bLooped = true;
    }
    fi.m_fCurFrame = (g_pSysInterface->FrameTime - fi.m_tStartFrame) * m_fFPS;
    for (;;) {
        const uint32 lFrames = PostFilterAnimFrame(data, fi.m_iFrame, lStepValue)->m_lFrames;
        if (static_cast<float>(lFrames) < fi.m_fCurFrame) {
            fi.m_iLastFrame = fi.m_iFrame;
            fi.m_iFrame++;
            if (PostFilterAnimFrame(data, fi.m_iFrame, lStepValue)->m_lFrames != 0xffffffff) {
                continue;
            }
            fi.m_fCurFrame = 0.0f;
            fi.m_iFrame = 0;
            fi.m_tStartFrame = g_pSysInterface->FrameTime;
            fi.m_bLooped = true;
        }
        break;
    }
    return fi.m_bLooped;
}

// 0x001e2f9c: ZPostFilterAnimEvent::SetFramesPerSecond (8 bytes)
void ZPostFilterAnimEvent::SetFramesPerSecond(float fFramePerSecond) {
    m_fFPS = fFramePerSecond;
}

// 0x001e2fa4: PostFilterAnim_BufferData::CopyToPostFilter (56 bytes)
void PostFilterAnim_BufferData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    for (int i = 0; i < POSTFILTER_PALETTES_PER_STAGE; i++) {
        pPostFilter->m_PalettesUsed[lOffset + i] = m_PalettesUsed[i];
    }
}

// 0x001e2fdc: PostFilterAnim_DepthData::CopyToPostFilter (28 bytes)
void PostFilterAnim_DepthData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    pPostFilter->m_PalettesUsed[lOffset] = m_PaletteUsed;
    pPostFilter->m_fDepthBlurriness = m_fDepthBlurriness;
}

// 0x001e2ff8: PostFilterAnim_LastData::CopyToPostFilter (108 bytes)
void PostFilterAnim_LastData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    for (int i = 0; i < POSTFILTER_PALETTES_PER_STAGE; i++) {
        pPostFilter->m_PalettesUsed[lOffset + i] = m_PalettesUsed[i];
    }
    pPostFilter->m_fLastBlendAmountFrameBuffer = m_fLastBlendAmountFrameBuffer;
    pPostFilter->m_fLastBlendAmountLastBuffer = m_fLastBlendAmountLastBuffer;
    pPostFilter->m_fLastBlurriness = m_fLastBlurriness;
    pPostFilter->m_fLastBlendAngleX = m_fLastBlendAngleX;
    pPostFilter->m_fLastBlendAngleY = m_fLastBlendAngleY;
    pPostFilter->m_fLastBlendZoomX = m_fLastBlendZoomX;
    pPostFilter->m_fLastBlendZoomY = m_fLastBlendZoomY;
}

// 0x001e3064: PostFilterAnim_FinishData::CopyToPostFilter (80 bytes)
void PostFilterAnim_FinishData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    pPostFilter->m_fFinishBlendAmount = m_fFinishBlendAmount;
    pPostFilter->m_fFinishBlurriness = m_fFinishBlurriness;
    pPostFilter->m_fFinishSelectAmount = m_fFinishSelectAmount;
    for (int i = 0; i < POSTFILTER_PALETTES_PER_STAGE; i++) {
        pPostFilter->m_PalettesUsed[lOffset + i] = m_PalettesUsed[i];
    }
}

// 0x001e30b4: PostFilterAnim_ColorOffsetData::CopyToPostFilter (52 bytes)
void PostFilterAnim_ColorOffsetData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    for (int i = 0; i < 3; i++) {
        pPostFilter->m_fColorOffsets[i][0] = m_fColorOffsets[i][0];
        pPostFilter->m_fColorOffsets[i][1] = m_fColorOffsets[i][1];
    }
}

// 0x001e30e8: PostFilterAnim_NoiseData::CopyToPostFilter (60 bytes)
void PostFilterAnim_NoiseData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    pPostFilter->m_fNoiseScale = m_fNoiseScale;
    pPostFilter->m_fNoiseMin = m_fNoiseMin;
    pPostFilter->m_fNoiseMax = m_fNoiseMax;
    float *dst = pPostFilter->m_fNoiseColor;
    const float *src = m_fNoiseColor;
    float x = src[0];
    float y = src[1];
    float z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

// 0x001e3124: PostFilterAnim_BloomData::CopyToPostFilter (20 bytes)
void PostFilterAnim_BloomData::CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset) {
    pPostFilter->m_fBloomAmount = m_fBloomAmount;
    pPostFilter->m_fBloomBlurriness = m_fBloomBlurriness;
}

#define ZPOSTFILTER_BLEND_FRAME(Frame, pFrames, DataType, lPaletteOffset, fBlend) \
    { \
        if ((pFrames + (Frame).m_iFrame)->m_lFrames != 0xffffffff) { \
            (pFrames + (Frame).m_iFrame)->CopyToPostFilter(&m_PostFilterData[0], lPaletteOffset); \
            if ((Frame).m_iLastFrame == 0xffff) { \
                m_PostFilterInfo[1].fBlend = 0.0f; \
                m_PostFilterInfo[0].fBlend = 1.0f; \
            } else { \
                const float fTimeDiff = static_cast<float>((pFrames + (Frame).m_iFrame)->m_lFrames - (pFrames + (Frame).m_iLastFrame)->m_lFrames); \
                const float fTimeLength = static_cast<float>((pFrames + (Frame).m_iLastFrame)->m_lFrames); \
                const float fFrameTime = (Frame).m_fCurFrame - fTimeLength; \
                const float fBlendValue = fTimeDiff == 0.0f ? 0.0f : fFrameTime * 2.0f / fTimeDiff; \
                m_PostFilterInfo[0].fBlend = fBlendValue; \
                m_PostFilterInfo[1].fBlend = 2.0f - fBlendValue; \
                (pFrames + (Frame).m_iLastFrame)->CopyToPostFilter(&m_PostFilterData[1], lPaletteOffset); \
            } \
        } \
    }

// 0x001e3138: ZPostFilterAnimEvent::FrameUpdate (3120 bytes)
void ZPostFilterAnimEvent::FrameUpdate() {
    ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (!pPostFilter) {
        DeactivateFrameUpdate();
        return;
    }
    bool bMoved = MoveForward(m_Buf1, m_PostFilterFrames.pBuffer1, sizeof(PostFilterAnim_BufferData));
    bMoved &= MoveForward(m_Buf2, m_PostFilterFrames.pBuffer2, sizeof(PostFilterAnim_BufferData));
    bMoved &= MoveForward(m_Last, m_PostFilterFrames.pLast, sizeof(PostFilterAnim_LastData));
    bMoved &= MoveForward(m_Finish, m_PostFilterFrames.pFinish, sizeof(PostFilterAnim_FinishData));
    bMoved &= MoveForward(m_Depth, m_PostFilterFrames.pDepth, sizeof(PostFilterAnim_DepthData));
    bMoved &= MoveForward(m_ColorOffsets, m_PostFilterFrames.pColorOffsets, sizeof(PostFilterAnim_ColorOffsetData));
    bMoved &= MoveForward(m_Noise, m_PostFilterFrames.pNoise, sizeof(PostFilterAnim_NoiseData));
    bMoved &= MoveForward(m_Bloom, m_PostFilterFrames.pBloom, sizeof(PostFilterAnim_BloomData));
    if (!m_bLoop && bMoved) {
        m_PostFilterInfo[0].m_fValue = 0.0f;
        m_PostFilterInfo[1].m_fValue = 0.0f;
        pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[0], 0);
        pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[1], 0);
        DeactivateFrameUpdate();
        if (m_bDelete) {
            Remove();
        }
        return;
    }
    ZPOSTFILTER_BLEND_FRAME(m_Buf1, m_PostFilterFrames.pBuffer1, PostFilterAnim_BufferData, 0, m_fBuf1Blend);
    ZPOSTFILTER_BLEND_FRAME(m_Buf2, m_PostFilterFrames.pBuffer2, PostFilterAnim_BufferData, 9, m_fBuf2Blend);
    ZPOSTFILTER_BLEND_FRAME(m_Last, m_PostFilterFrames.pLast, PostFilterAnim_LastData, 18, m_fLastBlend);
    ZPOSTFILTER_BLEND_FRAME(m_Finish, m_PostFilterFrames.pFinish, PostFilterAnim_FinishData, 27, m_fFinishBlend);
    ZPOSTFILTER_BLEND_FRAME(m_Depth, m_PostFilterFrames.pDepth, PostFilterAnim_DepthData, 36, m_fDepthBlend);
    ZPOSTFILTER_BLEND_FRAME(m_ColorOffsets, m_PostFilterFrames.pColorOffsets, PostFilterAnim_ColorOffsetData, 0, m_fColorOffsetsBlend);
    ZPOSTFILTER_BLEND_FRAME(m_Noise, m_PostFilterFrames.pNoise, PostFilterAnim_NoiseData, 0, m_fNoiseBlend);
    ZPOSTFILTER_BLEND_FRAME(m_Bloom, m_PostFilterFrames.pBloom, PostFilterAnim_BloomData, 0, m_fBloomBlend);
    float fValue = m_Buf1.m_fCurFrame * 0.02f;
    if (fValue > 1.0f) {
        fValue = 1.0f;
    }
    if (m_Buf1.m_iLastFrame == 0xffff) {
        m_PostFilterInfo[0].m_fValue = fValue;
        m_PostFilterInfo[1].m_fValue = 0.0f;
    } else {
        m_PostFilterInfo[0].m_fValue = fValue;
        m_PostFilterInfo[1].m_fValue = fValue;
    }
    m_PostFilterInfo[0].m_Priority = m_ePriority;
    m_PostFilterInfo[1].m_Priority = m_ePriority;
    pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[0], 0);
    pPostFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[1], 0);
}

// 0x001e3d68: ZPostFilterAnimEvent::ActivateAnim (244 bytes)
void ZPostFilterAnimEvent::ActivateAnim() {
    m_Buf1.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Buf2.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Last.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Finish.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Depth.m_tStartFrame = g_pSysInterface->FrameTime;
    m_ColorOffsets.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Noise.m_tStartFrame = g_pSysInterface->FrameTime;
    m_Bloom.m_tStartFrame = g_pSysInterface->FrameTime;
    ActivateFrameUpdate(false);
}

// 0x001e3e5c: ZPostFilterAnimEvent::Command (132 bytes)
int32 ZPostFilterAnimEvent::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivate) {
        ActivatePostFilterAnim();
    } else if (Msg == g_msgPause) {
        PausePostFilterAnim();
    } else if (Msg == g_msgStopPostFilterAnim) {
        StopPostFilterAnim();
    } else if (Msg == g_msgForceUpdatePostFilter) {
        ForceUpdatePostFilter(Msg);
    }
    return 0;
}

// 0x001e3ee0: ZPostFilterAnimEvent::ActivatePostFilterAnim (52 bytes)
void ZPostFilterAnimEvent::ActivatePostFilterAnim() {
    ActivateAnim();
    FrameUpdate();
}

// 0x001e3f14: ZPostFilterAnimEvent::PausePostFilterAnim (20 bytes)
void ZPostFilterAnimEvent::PausePostFilterAnim() {
    DeactivateFrameUpdate();
}

// 0x001e3f28: ZPostFilterAnimEvent::StopPostFilterAnim (140 bytes)
void ZPostFilterAnimEvent::StopPostFilterAnim() {
    ZGEOM *postFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (postFilter) {
        m_PostFilterInfo[0].m_fValue = 0;
        m_PostFilterInfo[1].m_fValue = 0;
        postFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[0], 0);
        postFilter->SendCommand(g_msgUpdatePostFilter, &m_PostFilterInfo[1], 0);
    }
    DeactivateFrameUpdate();
}

// 0x001e3fb4: ZPostFilterAnimEvent::ForceUpdatePostFilter (76 bytes)
void ZPostFilterAnimEvent::ForceUpdatePostFilter(ZMSG Msg) {
    ZGEOM *pPostFilter = ZGEOM::RefToPtr(m_rPostFilter);
    if (pPostFilter) {
        pPostFilter->SendCommand(Msg, 0, 0);
    }
}

// 0x001e4000: ZPostFilterCollectionEvent::PostLoad (136 bytes)
bool ZPostFilterCollectionEvent::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    if (m_PrimIndex) {
        const ZPostFilterCollectionData *pData = static_cast<const ZPostFilterCollectionData *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PrimIndex));
        int32 lNrIndices = pData->m_lNrIndices;
        for (int32 i = 0; i < lNrIndices; i++) {
            m_PostfilterIndices.Add(pData->m_Indices[i]);
        }
    }
    return true;
}

// 0x001e4088: ZPostFilterCollectionEvent::GetPostfilterIndex (24 bytes)
uint32 ZPostFilterCollectionEvent::GetPostfilterIndex(int index) {
    return m_PostfilterIndices.GetRefNr(index);
}

// 0x001e40a0: ZCutSequencePostFilterCollectionEvent::PostLoad (136 bytes)
bool ZCutSequencePostFilterCollectionEvent::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    if (m_PrimIndex) {
        const ZPostFilterCollectionData *pData = static_cast<const ZPostFilterCollectionData *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PrimIndex));
        int32 lNrIndices = pData->m_lNrIndices;
        for (int32 i = 0; i < lNrIndices; i++) {
            m_PostfilterIndices.Add(pData->m_Indices[i]);
        }
    }
    return true;
}

// 0x001e4128: ZCutSequencePostFilterCollectionEvent::GetPostfilterIndex (24 bytes)
uint32 ZCutSequencePostFilterCollectionEvent::GetPostfilterIndex(int index) {
    return m_PostfilterIndices.GetRefNr(index);
}

// 0x00447ab8: ZPostFilterEvent::~ZPostFilterEvent (36 bytes)
ZPostFilterEvent::~ZPostFilterEvent() {}

// 0x00447adc: ZPostFilterEvent::~ZPostFilterEvent (64 bytes)

// 0x00447b1c: ZPostFilterSetEvent::~ZPostFilterSetEvent (36 bytes)
ZPostFilterSetEvent::~ZPostFilterSetEvent() {}

// 0x00447b40: ZPostFilterSetEvent::~ZPostFilterSetEvent (64 bytes)

// 0x00447b80: ZPostFilterBoxEvent::~ZPostFilterBoxEvent (148 bytes)
ZPostFilterBoxEvent::~ZPostFilterBoxEvent() {}

// 0x00447c14: ZPostFilterBoxEvent::~ZPostFilterBoxEvent (164 bytes)

// 0x00447cb8: ZPostFilterAnimEvent::~ZPostFilterAnimEvent (148 bytes)
ZPostFilterAnimEvent::~ZPostFilterAnimEvent() {}

// 0x00447d4c: ZPostFilterAnimEvent::~ZPostFilterAnimEvent (164 bytes)

// 0x00447df0: ZPostFilterCollectionEvent::~ZPostFilterCollectionEvent (156 bytes)
ZPostFilterCollectionEvent::~ZPostFilterCollectionEvent() {}

// 0x00447e8c: ZPostFilterCollectionEvent::~ZPostFilterCollectionEvent (172 bytes)

// 0x00447f38: ZCutSequencePostFilterCollectionEvent::~ZCutSequencePostFilterCollectionEvent (72 bytes)
ZCutSequencePostFilterCollectionEvent::~ZCutSequencePostFilterCollectionEvent() {}

// 0x00447f80: ZCutSequencePostFilterCollectionEvent::~ZCutSequencePostFilterCollectionEvent (88 bytes)

// 0x00447fd8: ZPostFilterEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZPostFilterEvent::GetProperties() const {
    return Info;
}

// 0x00447fe4: ZPostFilterEvent::GetEventPriority (8 bytes)
EEventPriority ZPostFilterEvent::GetEventPriority() const {
    return PRIORITY_PostFilterHigh;
}

// 0x00447fec: ZPostFilterSetEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZPostFilterSetEvent::GetProperties() const {
    return Info;
}

// 0x00447ff8: ZPostFilterSetEvent::GetEventPriority (8 bytes)
EEventPriority ZPostFilterSetEvent::GetEventPriority() const {
    return PRIORITY_PostFilter;
}

// 0x00448000: ZPostFilterBoxEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZPostFilterBoxEvent::GetProperties() const {
    return Info;
}

// 0x0044800c: ZPostFilterBoxEvent::GetEventPriority (8 bytes)
EEventPriority ZPostFilterBoxEvent::GetEventPriority() const {
    return PRIORITY_PostFilter;
}

// 0x00448014: ZPostFilterBoxEvent::CopyData (8 bytes)
void ZPostFilterBoxEvent::CopyData(ZEventBase *pSource) {}

// 0x0044801c: ZPostFilterAnimEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZPostFilterAnimEvent::GetProperties() const {
    return Info;
}

// 0x00448028: ZPostFilterAnimEvent::GetEventPriority (8 bytes)
EEventPriority ZPostFilterAnimEvent::GetEventPriority() const {
    return PRIORITY_PostFilter;
}

// 0x00448030: ZPostFilterCollectionEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZPostFilterCollectionEvent::GetProperties() const {
    return Info;
}

// 0x0044803c: ZPostFilterCollectionEvent::GetEventPriority (8 bytes)
EEventPriority ZPostFilterCollectionEvent::GetEventPriority() const {
    return PRIORITY_PostFilterHigh;
}

// 0x00448044: ZCutSequencePostFilterCollectionEvent::GetProperties (12 bytes)
const ZPropertyInfo &ZCutSequencePostFilterCollectionEvent::GetProperties() const {
    return Info;
}

// 0x00448050: ZFactoryProducer<ZPostFilterEvent>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostFilterEvent>::Create(ZROUTCLASSINFO &);

// 0x004480ac: ZFactoryProducer<ZPostFilterSetEvent>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostFilterSetEvent>::Create(ZROUTCLASSINFO &);

// 0x00448108: ZFactoryProducer<ZPostFilterBoxEvent>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostFilterBoxEvent>::Create(ZROUTCLASSINFO &);

// 0x00448164: ZFactoryProducer<ZPostFilterAnimEvent>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostFilterAnimEvent>::Create(ZROUTCLASSINFO &);

// 0x004481c0: ZFactoryProducer<ZPostFilterCollectionEvent>::Create (116 bytes)
template ZBaseConRout *ZFactoryProducer<ZPostFilterCollectionEvent>::Create(ZROUTCLASSINFO &);

// 0x00448234: ZFactoryProducer<ZCutSequencePostFilterCollectionEvent>::Create (112 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutSequencePostFilterCollectionEvent>::Create(ZROUTCLASSINFO &);

// 0x004482a4: ZPostFilterAnimEvent::ZPostFilterAnimEvent (216 bytes)
ZPostFilterAnimEvent::ZPostFilterAnimEvent() {}

