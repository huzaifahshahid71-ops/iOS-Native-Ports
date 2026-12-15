#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/old/_ps2/z2dfunctions.h"
#include "engine/drawing/old/_ps2/zpostfiltersps2.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sync.h"
#include "engine/system/sqrt.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/watermanager.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/geomsbase/zparticlebox.h"
#include "engine/zstdlib/Mat44.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/geomsbase/ztrianglelist.h"
#include "engine/zstdlib/quicksort.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/extpolymath.h"
#include "openblood/crt.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/_ps2/ps2registers.h"

extern "C" int FlushCache(int lMode);

// The low nibble of a sort value is the material type (an EPrimType 0..11 or
// one of the four always-drawn sentinel materials 12..15) and bits 15-19 hold
// the layer the entry was sorted into.
enum {
    MATERIAL_ARRAYS = PRIMTYPE_BONE_STRIPS,
    MATERIAL_SPRITES = PRIMTYPE_SPRITES_ARRAY,
    MATERIAL_NORMAL_MAP = PRIMTYPE_STRIPS_DOT3,
    MATERIAL_WATER = PRIMTYPE_WATER_PATCH,
    MATERIAL_SEAMS_FIXUP = 0xc,
    MATERIAL_POST_EFFECT_FIXUP = 0xd,
    MATERIAL_RAIN_SPLASH = 0xe,
    MATERIAL_NONE = 0xf,
    MATERIAL_SHADOW_BREAK = 0xf,
    LAYER_DOT3 = 0x4,
    LAYER_STATIC_SHADOWS = 0x6,
    LAYER_DEST_ALPHA = 0x10
};

static const uint32 MIRROR_SORTENTRY_MASK = 0xfff07ff0;
static const uint32 MIRROR_SORTENTRY_DOT3 = 0x18000;
static const uint64 MIRROR_TEST_1_ZDEPTH = 0xc000;
static const uint64 MIRROR_ALPHA_1_VALUE = static_cast<uint64>(1) << 7 << 32 | 0x2a;
static const uint32 ZBUF_REG_Z24 = 0x1000000;

struct ZMirrorTransferSetup {
    V4 m_Position; // 0x0
    uint32 m_lClipCode; // 0x10
    float m_fFogAdd; // 0x14
    float m_fFogScale; // 0x18
    float m_fFogMul; // 0x1c
    M44 m_RootToCamera44; // 0x20
};

// The microcode blobs live in .vutext and keep only the assembler's labels.
// VColClip has a wired variant whose vertex format the clip pass reads
// directly; the plain variant is used for the normal strip program.
extern const uint8 VColClip_Begin_Wired[];
extern const uint8 VColClip_End_Wired[];
extern const uint8 VColClip_Begin[];
extern const uint8 VColClip_End[];

// MSCAL 0 starts the uploaded VU1 microprogram at entry point 0.
static const uint64 VIF_MSCAL_ZERO = 0x1400000000000000;

static const uint64 MIRROR_VIF_UNPACK_BIAS = 0x6c01801701000101;
static const uint64 PARTICLE_VIF_UNPACK_SETUP = 0x6c03800401000101;
static const uint64 PARTICLE_VIF_UNPACK_COLORS = 0x6c08800a01000101;
static const uint64 PARTICLE_VIF_UNPACK_MATRIX = 0x6c04801d01000101;
static const uint64 MIRROR_VIF_UNPACK_STRIPS_BONE = 0x6804800201000101;
static const uint64 MIRROR_VIF_UNPACK_SETUP_BONE = 0x6c02802a01000101;
static const uint64 MIRROR_VIF_UNPACK_PLANES_BONE = 0x6c0a800601000101;
static const uint64 MIRROR_VIF_UNPACK_STRIPS = 0x6804800301000101;
static const uint64 MIRROR_VIF_UNPACK_SETUP = 0x6c06802b01000101;
static const uint64 MIRROR_VIF_UNPACK_PLANES = 0x6c0a800704000000;
static const uint32 MIRROR_VIF_UNPACK_REGS_BONE = 0x6c00801f;
static const uint32 MIRROR_VIF_UNPACK_REGS = 0x6c00801a;
static const float MIRROR_FOG_SCALE_BASE = -255.0f;
static const uint32 VIF_STCYCL_1_3 = 0x01000103;
static const uint32 VIF_STCYCL_2_3 = 0x01000203;

static const uint64 GIFTAG_ONE_REG_EOP = 0x1000000000008000;
static const uint64 GIFTAG_ONE_AD = GIFTAG_ONE_REG_EOP | 1;

static const uint64 DOT3_TEST_1 = 0x50000;
static const uint64 DOT3_ALPHA_MAKE_DOTS = 0x44;
static const uint64 DOT3_ALPHA_SCALE_BASE = static_cast<uint64>(1) << 7 << 32;
static const uint64 DOT3_ALPHA_SCALED = 0xa8;
static const uint64 DOT3_ALPHA_PLAIN = 0x98;
static const uint32 DOT3_TYPE_DIFFUSE = 0x100;
static const uint32 DOT3_TYPE_NORMAL_MAP = 0x20000;
static const uint64 DOT3_VIF_UNPACK_SETUP = 0x6e01c01a;
static const uint64 DOT3_VIF_UNPACK_COLORS = 0x6e01c01b;
static const uint32 FRAME_MASK_ALPHA = 0xff000000;

static const uint64 GS_TEST_CLEAR_ALPHA = 0x5002d;
static const uint64 GS_TEST_CLEAR_COLOR = 0x32001;
static const uint64 GS_TEST_NO_ALPHA = 0x30000;
static const uint64 GS_TEX0_DECAL_ALPHA = static_cast<uint64>(3) << 34;

enum ECameraType {
    CAMERA_TYPE_PERSPECTIVE = 0,
    CAMERA_TYPE_LETTERBOX = 4,
    CAMERA_TYPE_ORTHO_2D = 5
};

static const uint32 INVALID_SORT_KEY = 0xffffffff;
static const uint8 PRIMINST_CONTROL_LOCAL_TRANSFER = 0x4;

union ZQuadFloats {
    float f[4];
    uint128 lQuad;
};

static inline uint32 FloatWord(const float &fValue) {
    return reinterpret_cast<const uint32 &>(fValue);
}

static const uint64 WATER_MIRROR_VIF_DIRECT_CLEAR = 0x5000000a13000000;
static const uint64 WATER_MIRROR_GIFTAG_CLEAR = 0x1003400000008009;
static const uint64 WATER_MIRROR_RGBAQ_CLEAR = 0x3f80000000000000;
static const uint64 VIF_FLUSH_TAG = 0x1100000000000000;
static const uint64 WATER_MIRROR_VIF_BASE_OFFSET = 0x020001d903000000;
static const uint64 VIF_MSCAL_TAG = 0x1400000000000000;
static const uint64 WATER_MIRROR_VIF_UNPACK_CAMERA = 0x6c08800001000101;
static const uint64 WATER_MIRROR_VIF_UNPACK_GIFTAGS = 0x6c04800901000101;
static const uint64 WATER_MIRROR_VIF_UNPACK_SETUP = 0x6c03800f01000101;
static const uint64 WATER_MIRROR_VIF_MSCAL_DRAW = 0x1400000400000000;
static const uint64 WATER_MIRROR_VIF_DIRECT_RESTORE = 0x5000000913000000;
static const uint64 WATER_MIRROR_GIFTAG_RESTORE = 0x1003400000008008;
static const uint64 WATER_MIRROR_RGBAQ_RESTORE = 0x3f800000ffffffff;
static const uint64 ARRAY_VIF_UNPACK_MATRIX = 0x6804800201000101;
static const uint64 ARRAY_VIF_UNPACK_SETUP = 0x6c02802a01000101;
static const uint64 ARRAY_VIF_UNPACK_PLANES = 0x6c0a800601000101;
static const uint64 ARRAY_VIF_UNPACK_LIGHTS = 0x6c07801501000101;
static const uint64 ARRAY_VIF_UNPACK_BOUNDS = 0x6c02801c01000101;
static const uint64 ARRAY_VIF_MSCAL_BONES = 0x1400000a11000000;
static const uint32 VIFCODE_UNPACK_ARRAY_BONES = 0x68000388;
static const uint8 PRIMINST_CONTROL_ARRAY = 0x40;
static const uint64 TEMP_BUFFER_VIF_DIRECT = 0x5000000e13000000;
static const uint64 TEMP_BUFFER_GIFTAG = 0x100f40000000800d;
static const uint64 TEMP_BUFFER_RGBAQ = 0x3f80000080808080;
static const uint64 DOT3_VIF_UNPACK_PALETTE_REGS = 0x6406800300000000;
static const uint64 DOT3_VIF_UNPACK_TEXTURE_REGS = 0x6c06800900000000;
static const uint64 DOT3_VIF_SWITCH_TEXTURE = 0x1400000604000001;
static const uint64 TEXTURE_VIF_UNTEXTURED = 0x1400000604000000;
static const uint64 TEXTURE_VIF_TEXTURED = 0x1400000604000001;
static const uint64 TEXTURE_VIF_UNPACK_ATTRIBS = 0x6c07801800000000;
static const uint64 TEXTURE_VIF_UNPACK_REGS = 0x6c06801e00000000;
static const uint64 TEXTURE_VIF_UNPACK_REGS_BASE = 0x6c06000000000000;
static const uint64 TEXTURE_VIF_UNPACK_REGS_TOPS = 0x6c06800000000000;

static const uint64 SPRITE_VIF_UNPACK_MATRIX = 0x6804000001000101;
static const uint64 SPRITE_VIF_UNPACK_PLANES = 0x6c04000401000101;
static const uint64 SPRITE_VIF_UNPACK_CAMERA = 0x6804000901000101;
static const uint64 SPRITE_VIF_UNPACK_CLIP_GENERAL = 0x6c01001411000000;
static const uint64 SPRITE_VIF_BASE_GENERAL = 0x0300000002000200;
static const uint64 SPRITE_VIF_UNPACK_CLIP_BOX = 0x6c01001401000101;
static const uint64 SPRITE_VIF_BASE_BOX = 0x0300000002000138;

static const uint32 PARTICLE_MIN_FREE_QUADS = 0x140;
static const uint32 PARTICLES_PER_PACKET = 41;
static const uint64 PARTICLE_VIF_UNPACK_PLANES = 0x6c04800001000101;
static const uint64 PARTICLE_VIF_UNPACK_CLIP = 0x6c02800701000101;
static const uint32 VIF_UNPACK_PARTICLE_SPRITES = 0x6c008002;
static const uint32 VIF_UNPACK_PARTICLE_EXTRA = 0x61008004;
static const uint64 VIF_PARTICLE_FLUSH = 0x6e01800001000101;

static const uint64 PRIM_VIF_UNPACK_STRIPS_OVERRIDE = 0x6c0303e801000101;
static const uint64 PRIM_VIF_UNPACK_CLIP_PLANES = 0x6c0403eb11000000;
static const uint64 PRIM_VIF_UNPACK_CLIP_PLANES_ROOT = 0x6c0603ef01000101;
static const uint64 PRIM_VIF_UNPACK_SCATTER_LIGHT = 0x6c0b03f501000101;
static const uint64 PRIM_VIF_UNPACK_SHADOW_REGS = 0x6c06800001000101;
static const uint64 PRIM_VIF_UNPACK_EYE_POS = 0x6c08800001000101;
static const uint64 PRIM_VIF_UNPACK_GIF_TAGS = 0x6c04800901000101;
static const uint64 PRIM_VIF_MSCALL_GIF_TAGS = 0x1400000411000000;
static const uint64 PRIM_VIF_UNPACK_DOT3_REGS = 0x6c07800701000101;
static const uint64 PRIM_VIF_UNPACK_DOT3_EYE = 0x6c01801901000101;
static const uint64 PRIM_VIF_UNPACK_DOT3_PLANES = 0x6c02800e01000101;
static const uint64 PRIM_VIF_MSCALL_PLANES = 0x17001801a;
enum { PRIM_VIF_MSCALL_NO_PLANES = 0x7001801a };
static const uint64 PRIM_AD_TEXCLUT = 0x6401801c;
static const uint64 PRIM_AD_TEX0_1 = 0x64018006;
static const uint64 PRIM_AD_FBA_1 = 0x6e01c00b;

enum EShadowType {
    SHADOW_TYPE_TEXTURED = 0x1,
    SHADOW_TYPE_COLORED = 0x2,
    SHADOW_TYPE_FLAGS = SHADOW_TYPE_TEXTURED | SHADOW_TYPE_COLORED,
    SHADOW_COLOR_INDEX_SHIFT = 2
};

enum { SHADOW_FADE_GREY = 0x808080 };
static const uint64 SHADOW_MERGE_ALPHA = 0x4000000054;
static const uint64 SHADOW_VIF_BASE_OFFSET = 0x0200020003000000;
static const uint64 SHADOW_VIF_ALPHA_ON = 0x1100000004000001;
static const uint64 SHADOW_VIF_ALPHA_OFF = 0x1100000004000000;
static const uint32 SHADOW_PROGRAM_DRAW = 4;

static const uint64 DOT3_INDEX_ALPHA = 0x8000000029;
static const uint64 DOT3_RGBAQ_GREY = 0x3f80000080808080;
static const uint64 DOT3_VIF_STMASK = 0x3f3f3f3f20000000;
static const uint64 DOT3_VIF_UNPACK_REGISTERS = 0x6403800301000101;
static const uint64 DOT3_VIF_UNPACK_GIFTAGS = 0x402320de60018006;
static const uint64 DOT3_VIF_UNPACK_GIFTAGS_HIGH = 0x6c06800701000101;
static const uint64 DOT3_GIFTAG_PASS_0 = static_cast<uint64>(0xc039) << 46;
static const uint64 DOT3_GIFTAG_PASS_1 = static_cast<uint64>(0xc03b) << 46;
static const uint64 DOT3_GIFTAG_PASS_2 = static_cast<uint64>(0xc0b9) << 46;
static const uint64 DOT3_GIFTAG_PASS_3 = static_cast<uint64>(0xc0bb) << 46;
static const uint64 DOT3_GIFTAG_PASS_4 = static_cast<uint64>(0xc0f9) << 46;
static const uint64 DOT3_GIFTAG_PASS_5 = static_cast<uint64>(0xc0fb) << 46;
static const uint64 DOT3_GIF_REGS = 0x412;

extern uint32 uTexSync[108];
extern const uint8 VUWaterRender_Begin[];
extern const uint8 VUWaterRender_End[];
extern unsigned char sphmap[16384];
extern unsigned char spectable[4096];
extern uint32 g_DummyTextureChain[64];
extern ZWaterManager *g_pWaterManager;

void DisplayTempBuffers(ZVifChain1 *pChain, uint32 lDesiredMask, const ZPS2Setup *pSetup, uint8 lActiveMirrorGroup);
extern "C" const SSpriteArrayElementParticle *ParticleCalc(const SSpriteArrayElementParticle *pSprites, void *pDest, uint32 lNrSprites, uint64 lExtraUnpack);

extern const uint8 SnowDraw_Begin[];
extern const uint8 SnowDraw_End[];
extern const uint8 DropDraw_Begin[];
extern const uint8 PartDraw_Begin[];
extern const uint8 XPartDraw_Begin[];
extern const uint8 GeneralSpriteDraw[];
extern const uint8 GeneralSpriteDraw2[];
extern const uint8 InitDrop[];
extern const uint8 InitSnow[];
extern const uint8 InitGeneralSprite2[];
extern const uint8 InitGeneralSprite[];
extern const uint8 Particle_init[];
extern const uint8 VU_SplashDraw_CodeStart[];
extern const uint8 VU_SplashDraw_Start[];
extern const uint8 VU_SplashDraw_Init[];
extern const uint8 VProjClip_Begin[];
extern const uint8 InitProjProgram[];
extern const uint8 VU_dot3render_start[];
extern const uint8 VU_dot3render_end[];

int g_bDisplayMirrorTextures = 0;
unsigned long ZOldViewPS2::m_uSphTex0 = 0;
unsigned long ZOldViewPS2::m_uSphTex1 = 0;
unsigned long ZOldViewPS2::m_uSpecTex0 = 0;
unsigned long ZOldViewPS2::m_uArraySpecTex0[2];
void *ZOldViewPS2::uSpecTableChainPtr[2];
bool ZOldViewPS2::g_bStaticShadowDisableAdd = false;
uint32 ZOldViewPS2::g_uShadowDialationFadePalette[256];
bool ZOldViewPS2::g_bStaticShadowDialationEnabled = false;
float g_BoundingBox[8];
uint128 uSpecTableChain[30];
uint128 uSphereMapChain[8];

uint32 iInitDropExecute = (reinterpret_cast<uint32>(&InitDrop[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iGeneralInit = (reinterpret_cast<uint32>(&InitGeneralSprite[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iGeneralExecute = (reinterpret_cast<uint32>(&GeneralSpriteDraw[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iGeneralInitRaw = (reinterpret_cast<uint32>(&InitGeneralSprite2[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iGeneralExecuteRaw = (reinterpret_cast<uint32>(&GeneralSpriteDraw2[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iDrawDrop = (reinterpret_cast<uint32>(&DropDraw_Begin[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iInitExecute = (reinterpret_cast<uint32>(&InitSnow[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iInitParticleExecute = (reinterpret_cast<uint32>(&Particle_init[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iDrawParticleExecute = (reinterpret_cast<uint32>(&PartDraw_Begin[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iXDrawParticleExecute = (reinterpret_cast<uint32>(&XPartDraw_Begin[0]) - reinterpret_cast<uint32>(&SnowDraw_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iInitSplash = (reinterpret_cast<uint32>(&VU_SplashDraw_Init[0]) - reinterpret_cast<uint32>(&VU_SplashDraw_CodeStart[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
uint32 iDrawSplash = (reinterpret_cast<uint32>(&VU_SplashDraw_Start[0]) - reinterpret_cast<uint32>(&VU_SplashDraw_CodeStart[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;

static const uint32 lInitProgram = (reinterpret_cast<uint32>(&InitProjProgram[0]) - reinterpret_cast<uint32>(&VProjClip_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;

extern uint32 g_WhiteChunkMirrors[64];
extern const uint128 VUStaticShadowDraw_Begin[];
extern const uint128 VUStaticShadowDraw_End[];
extern const uint128 VUStaticShadowDrawTex_Begin[];
extern const uint128 VUStaticShadowDrawTex_End[];
extern const uint8 VLineClip_Begin[];
extern const uint8 VLineClip_End[];
extern const uint8 VColClipBone_Begin[];
extern const uint8 VColClipBone_End[];
extern const uint8 VU_GrassDraw_CodeStart[];
extern const uint8 VU_GrassDraw_CodeEnd[];
extern int g_bUseTrueReflections;
extern const uint8 GetClipPlane_End[];
extern uint8 g_PalSwizzle[256];
extern const uint8 VU_SplashDraw_CodeEnd[];

static inline uint32 FloatBits(const float &fValue) {
    return *reinterpret_cast<const uint32 *>(&fValue);
}

// 0x002a4c00: ZOldViewPS2::ZOldViewPS2 (232 bytes)
ZOldViewPS2::ZOldViewPS2(ZRender *pRender, ZOldDrawBase *pDrawBase, uint32 lViewNumber, uint32 lViewId)
    : ZOldViewBase(pRender, pDrawBase, lViewNumber, lViewId) {
    m_pRenderDraw = static_cast<ZRenderPS2 *>(pRender);
    m_lRGBAMask = 0xff000000;
    m_bDrawAlphaZero = false;
    m_bFirstPersonZClear = false;
    m_lCurSplashBuffer = 0;
    m_bDrawTempBuffer = false;
    m_bViewRainAlpha = false;
}

// 0x002a4ce8: ZOldViewPS2::CreatePostfilter (100 bytes)
void ZOldViewPS2::CreatePostfilter() {
    if (m_bPostfilterEnabled) {
        m_bFirstPersonZClear = false;
        ZPostFilterPS2 *pPostFilter = new ZPostFilterPS2;
        m_pPostFilter = pPostFilter;
        pPostFilter->Init();
    }
}

// 0x002a4d4c: ZOldViewPS2::Init (368 bytes)
void ZOldViewPS2::Init() {
    m_bFirstPersonZClear = false;
    ZOldViewBase::Init();
    UpdateRainLevel();
    for (int p = 0; p < 256; p++) {
        const float fValue = (p - 1) / 69.0f;
        float fFade;
        if (fValue <= 1.0f) {
            fFade = fValue < 0.0f ? 0.0f : fValue;
        } else {
            fFade = 1.0f;
        }
        fFade = ZSqrt(fFade);
        int value = static_cast<int>(fFade * 128.0f);
        g_uShadowDialationFadePalette[(p & 0xe7) + ((p & 0x08) << 1) + ((p & 0x10) >> 1)] = (value << 24) | SHADOW_FADE_GREY;
    }
    g_bStaticShadowDialationEnabled = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "PS2_EnableStaticShadowSeamsFixup")) != 0;
    g_bStaticShadowDisableAdd = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "PS2_DisableStaticShadowAdditive")) != 0;
}

// 0x002a4ebc: ZOldViewPS2::CreateTables (368 bytes)
void ZOldViewPS2::CreateTables() {
    uint8 lArrayIndex = m_lViewNumber + 1;
    if (!m_pPrimInsts) {
        m_pPrimInsts = new ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pGeoms) {
        m_pGeoms = new ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pCameras) {
        m_pCameras = new ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pPrims) {
        m_pPrims = new ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pTextures) {
        m_pTextures = new ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    ZOldViewBase::CreateTables();
}

// 0x002a502c: ZOldViewPS2::Flush (44 bytes)
void ZOldViewPS2::Flush() {
    m_pCurrentTextureSetup = 0;
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    m_lTextureCount = 0;
    ZOldViewBase::Flush();
}

// The always drawn materials (shadow break, seams fixup, rain splashes and the
// post effect fixup) each own a prim instance view entry that is activated and
// sorted into the draw list with a fixed material, layer and user priority.
enum {
    SORT_TEXTURE_NONE = 0x7ff,
    SORT_SUBLIST_LAST = 0xf
};

// 0x002a5058: ZOldViewPS2::AddAlwaysDrawMaterials (684 bytes)
void ZOldViewPS2::AddAlwaysDrawMaterials() {
    if (!m_DefaultGeomViewEntry.m_pCameraViewEntry || !g_CancelMaterialBreak) {
        m_ShadowBreakPrimInstViewEntry.UserActivate();
        m_ShadowBreakPrimInstViewEntry.m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pEntry = m_DrawSortList.Add();
        pEntry->m_pPrimInstViewEntry = &m_ShadowBreakPrimInstViewEntry;
        m_ShadowBreakPrimInstViewEntry.m_lActiveIdLists |= 0x8000;
        uint8 lCameraPrioity = 1;
        if (m_DefaultGeomViewEntry.m_pCameraViewEntry) {
            lCameraPrioity = m_ShadowBreakPrimInstViewEntry.GetCameraPriority();
        }
        pEntry->Set(MATERIAL_SHADOW_BREAK, SORT_TEXTURE_NONE, 7, 7, SORT_SUBLIST_LAST, lCameraPrioity);
    }
    if (m_DefaultGeomViewEntry.m_pCameraViewEntry) {
        ZPrimInstViewEntry *pSeamsFixupEntry = &m_SeamsFixupPrimInstViewEntry;
        pSeamsFixupEntry->UserActivate();
        m_SeamsFixupPrimInstViewEntry.m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pEntry = m_DrawSortList.Add();
        pEntry->m_pPrimInstViewEntry = pSeamsFixupEntry;
        pSeamsFixupEntry->m_lActiveIdLists = 0x8000;
        pEntry->Set(MATERIAL_SEAMS_FIXUP, SORT_TEXTURE_NONE, 8, 7, SORT_SUBLIST_LAST, pSeamsFixupEntry->GetCameraPriority());
        m_RainSplashPrimInstViewEntry.UserActivate();
        m_RainSplashPrimInstViewEntry.m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pRainEntry = m_DrawSortList.Add();
        pRainEntry->m_pPrimInstViewEntry = &m_RainSplashPrimInstViewEntry;
        m_RainSplashPrimInstViewEntry.m_lActiveIdLists |= 0x8000;
        pRainEntry->Set(MATERIAL_RAIN_SPLASH, SORT_TEXTURE_NONE, 18, 7, SORT_SUBLIST_LAST, m_RainSplashPrimInstViewEntry.GetCameraPriority());
        ZPrimInstViewEntry *pPostEffectEntry = &m_PostEffectFixupPrimInstViewEntry;
        pPostEffectEntry->UserActivate();
        m_PostEffectFixupPrimInstViewEntry.m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pSortEntry = m_DrawSortList.Add();
        pSortEntry->m_pPrimInstViewEntry = pPostEffectEntry;
        pPostEffectEntry->m_lActiveIdLists = 0x8000;
        pSortEntry->Set(MATERIAL_POST_EFFECT_FIXUP, SORT_TEXTURE_NONE, 23, 9, SORT_SUBLIST_LAST, pPostEffectEntry->GetCameraPriority());
    }
    m_DrawSortList.Validate();
}

static inline bool IsCameraActive(const ZCAMERA *pCamera) {
    if (pCamera && pCamera->IsActive())
        return true;
    return false;
}

// 0x002a5304: ZOldViewPS2::UpdateDynamic (484 bytes)
void ZOldViewPS2::UpdateDynamic() {
    ZOldViewBase::UpdateDynamic();
    for (uint32 i = 0; i != m_Cameras.TotalNrEntries();) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[i++];
        if (IsCameraActive(pCameraViewEntry->DrawEntry()->m_pCamera)) {
            pCameraViewEntry->Update(this);
        }
    }
    ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::iterator it;
    for (it = m_UpdateViewDrawEntries.begin(); it != m_UpdateViewDrawEntries.end(); ++it) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *it;
        ZOverrideMatrix *pMatrix = static_cast<ZOverrideMatrix *>(pPrimInstViewEntry->m_pOverrideMatrix);
        if (pMatrix) {
            memcpy(&pMatrix->m_TransferMatrix, pMatrix, sizeof(ZMatrix));
        }
    }
}

// 0x002a54e8: ZOldViewPS2::BeginCamera (64 bytes)
void ZOldViewPS2::BeginCamera(ZCameraViewEntry *pCameraViewEntry) {
    static_cast<ZCameraViewEntryPS2 *>(pCameraViewEntry)->Init(this);
    ZOldViewBase::BeginCamera(pCameraViewEntry);
}

inline ZOldDrawPS2 *ZOldViewPS2::DrawPS2() {
    return static_cast<ZOldDrawPS2 *>(m_pDrawBase);
}

// 0x002a5528: ZOldViewPS2::Draw (952 bytes)
bool ZOldViewPS2::Draw() {
    if (m_pCurrentDrawSortList->Count() == 0) {
        return false;
    }
    ZSortEntry *pDrawEntries = m_pCurrentDrawEntry;
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    m_lTextureCount = DrawPS2()->m_lCurrentTextureCount & 1;
    m_pCurrentTextureSetup = 0;
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    ZSortEntry *pDrawEntriesEnd = m_pCurrentDrawSortList->EntriesEnd();
    uint32 a = 0;
    uint32 lNrEntries = pDrawEntriesEnd - pDrawEntries;
    bool bInMainCamera = GetDefaultCamera() != 0;
    for (; a != lNrEntries; a++) {
        const ZSortEntry *pDrawEntry = &pDrawEntries[a];
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2;
        if (m_LastSortEntry.m_lValue != pDrawEntry->m_lValue) {
            if (m_LastSortEntry.Layer() != pDrawEntry->Layer()) {
                if (pDrawEntry->Layer() == LAYER_STATIC_SHADOWS) {
                    a += DrawStaticShadows(pChain, pDrawEntry, lNrEntries - a);
                    continue;
                }
                if (pDrawEntry->Layer() == LAYER_DEST_ALPHA) {
                    a += DrawDestAlpha(pChain, pDrawEntry, lNrEntries - a);
                    continue;
                }
                if (pDrawEntry->MaterialType() == MATERIAL_NORMAL_MAP) {
                    a += DrawNormalMapped(pChain, pDrawEntry, lNrEntries - a);
                    continue;
                }
                if (pDrawEntry->MaterialType() == MATERIAL_WATER) {
                    a += DrawWater(pChain, pDrawEntry, lNrEntries - a);
                    continue;
                }
            }
            bool bRes = SetupMaterial(pChain, pDrawEntry);
            uint32 lSubListId = pDrawEntry->SubListId();
            if (lSubListId != ZSortEntry::SUBLIST_NONE) {
                ZOldDrawIdListMirror *pMirror = static_cast<ZOldDrawIdListMirror *>(FindDrawIdList(lSubListId));
                if (pMirror->m_lType == ZOldDrawIdList::MIRROR) {
                    ZGeomViewEntry *pGeomViewEntry = pDrawEntry->m_pPrimInstViewEntry->m_pGeomViewEntry;
                    ZCameraViewEntry *pCameraViewEntry = pGeomViewEntry->m_pCameraViewEntry;
                    a += DrawMirrors(pChain, pCameraViewEntry, pDrawEntry, lNrEntries - a);
                    continue;
                }
                if (pMirror->m_lType == ZOldDrawIdList::MIRRORGROUP) {
                    g_pWaterManager->m_pMirrorStartIndices.Add(a);
                    uint32 b = a;
                    for (; b != lNrEntries; b++) {
                        if (pDrawEntries[b].SubListId() == ZSortEntry::SUBLIST_NONE) {
                            break;
                        }
                        if (lSubListId != pDrawEntries[b].SubListId()) {
                            break;
                        }
                    }
                    a = b - 1;
                    continue;
                }
            }
            if (!bRes) {
                if (pDrawEntry->MaterialType() == MATERIAL_SHADOW_BREAK) {
                    a++;
                    break;
                }
                pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry);
                if (pPrimInstViewEntryPS2->m_lControl & ZOldDrawResource::CONTROL_DRAWUPDATE) {
                    if (pDrawEntry->MaterialType() == MATERIAL_SPRITES) {
                        a += DrawSprites(pChain, pDrawEntry, lNrEntries - a, false, 0, 0);
                        continue;
                    }
                    if (pDrawEntry->MaterialType() == MATERIAL_ARRAYS) {
                        a += DrawArrays(pChain, pDrawEntry, lNrEntries - a);
                        continue;
                    }
                }
                continue;
            }
        }
        pChain->AddTransferTag(DMATAG_CALL, static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry)->m_Chain, 0);
    }
    m_pCurrentDrawEntry = &pDrawEntries[a];
    DrawPS2()->m_lCurrentTextureCount = m_lTextureCount;
    if (m_pCurrentDrawEntry != pDrawEntriesEnd) {
        if (m_pStackedDrawEntry) {
            ZDebugBreak();
        }
        return true;
    }
    if (bInMainCamera && g_CancelMaterialBreak) {
        TextureSync(pChain);
    }
    return false;
}

// 0x002a58e0: ZOldViewPS2::AddDrawStripsProgram (188 bytes)
void ZOldViewPS2::AddDrawStripsProgram(ZVifChain1 *pChain, bool bCheckWire) {
    if (bCheckWire && m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_WIREFRAME) {
        pChain->AddMicroProgram(VColClip_Begin_Wired, VColClip_End_Wired, 0);
    } else {
        pChain->AddMicroProgram(VColClip_Begin, VColClip_End, 0);
    }
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_OFFSET_BASE);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_MSCAL_ZERO);
}

// 0x002a599c: ZOldViewPS2::DrawShadowsOfType (520 bytes)
void ZOldViewPS2::DrawShadowsOfType(ZVifChain1 *pChain, const tmp_entry *pEntries, const int lNrEntries, const uint128 *vuLabelStart, const uint128 *vuLabelEnd, const bool bAlphaEnabled) {
    if (lNrEntries == 0) {
        return;
    }
    if (m_vuPrevShadowStart != vuLabelStart) {
        pChain->AddMicroProgram(vuLabelStart, vuLabelEnd, 0);
        m_bPrevAA = !bAlphaEnabled;
        m_vuPrevShadowStart = vuLabelStart;
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(SHADOW_VIF_BASE_OFFSET);
    }
    if (m_bPrevAA != bAlphaEnabled) {
        uint64 lAlphaCodes = bAlphaEnabled ? SHADOW_VIF_ALPHA_ON : SHADOW_VIF_ALPHA_OFF;
        m_bPrevAA = bAlphaEnabled;
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(lAlphaCodes);
        pChain->Add64(VIFCODE_MSCAL);
        pChain->Add64(0);
        pChain->EndPacket();
    }
    for (int a = 0; a < lNrEntries; a++) {
        if (m_LastSortEntry.m_lValue != pEntries[a].pDrawEntry->m_lValue) {
            if (!SetupMaterial(pChain, pEntries[a].pDrawEntry)) {
                ZDebugBreak();
            }
        }
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pEntries[a].pDrawEntry->m_pPrimInstViewEntry);
        pChain->AddTransferTag(DMATAG_CALL, pPrimInstViewEntryPS2->m_Chain, 0);
    }
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIFCODE_MSCAL | SHADOW_PROGRAM_DRAW);
}

// 0x002a5ba4: ZOldViewPS2::ChooseShadowColors (488 bytes)
int32 ZOldViewPS2::ChooseShadowColors(tmp_entry *pEntries, const int lNrShadows, uint32 *pColors, const int lMaxColors) {
    float fRedSum = 0.0f;
    float fGreenSum = 0.0f;
    float fBlueSum = 0.0f;
    int lNrColors = 0;
    int lNrColorsToAverage = 0;
    for (int k = 0; k < lNrShadows; k++) {
        if (pEntries[k].lType & SHADOW_TYPE_COLORED) {
            const uint32 uColor = pEntries[k].lRed | (pEntries[k].lGreen << 8) | (pEntries[k].lBlue << 16);
            bool bFound = false;
            int i = 0;
            while (i < lNrColors && !bFound) {
                bFound = uColor == pColors[i];
                if (!bFound) {
                    i++;
                }
            }
            if (!bFound) {
                if (lNrColors < lMaxColors - 1) {
                    pColors[i] = uColor;
                    lNrColors++;
                } else {
                    lNrColorsToAverage++;
                    fRedSum += uColor & 0xff;
                    fGreenSum += (uColor >> 8) & 0xff;
                    fBlueSum += (uColor >> 16) & 0xff;
                }
            }
            pEntries[k].lType = (pEntries[k].lType & SHADOW_TYPE_FLAGS) | (i << SHADOW_COLOR_INDEX_SHIFT);
        }
    }
    if (lNrColorsToAverage > 0) {
        const int iR = static_cast<int>(fRedSum / lNrColorsToAverage);
        const int iG = static_cast<int>(fGreenSum / lNrColorsToAverage);
        const int iB = static_cast<int>(fBlueSum / lNrColorsToAverage);
        pColors[lMaxColors - 1] = ((iB & 0xff) << 16) | ((iG & 0xff) << 8) | (iR & 0xff);
        lNrColors++;
    }
    return lNrColors;
}

static const uint64 GIFTAG_ONE_REG = static_cast<uint64>(1) << 60;
static const uint64 VIF_FLUSH_DIRECT_6 = 0x5000000611000000;
static const uint64 VIF_FLUSH_DIRECT_8 = 0x5000000811000000;
static const uint64 ZBUF_MASK_WRITES = static_cast<uint64>(1) << 32;

enum EShadowScratchpad {
    SPR_SHADOW_ENTRIES = 0x70000000
};

enum {
    SHADOW_MAX_ENTRIES = 768,
    SHADOW_MAX_COLORS = 3,
    SHADOW_TYPES_PER_COLOR = 2,
    SHADOW_UNCOLORED_TYPE = SHADOW_MAX_COLORS * SHADOW_TYPES_PER_COLOR,
    SHADOW_NUM_TYPES = (SHADOW_MAX_COLORS + 1) * SHADOW_TYPES_PER_COLOR,
    SHADOW_BUFFER_STRIP_PIXELS = 64,
    SHADOW_CLAMP_INDEX_LOW = 0xf73,
    SHADOW_CLAMP_INDEX_HIGH = 0x20f73
};

static const uint64 SHADOW_VIF_STMASK = 0xc0c0c0c020000000;
static const uint64 SHADOW_ALPHA_1 = 0x8000000029;
static const uint64 SHADOW_ALPHA_1_TEXTURED = 0x8000000021;
static const uint64 SHADOW_ALPHA_2_DILATE = 0x89;
static const uint64 SHADOW_ALPHA_2_MERGE = 0x44;
static const uint64 SHADOW_RGBAQ_CLEAR = 0x3f80000080000000;
static const uint64 SHADOW_RGBAQ_GREY = 0x3f80000080808080;
static const uint64 SHADOW_RGBAQ_MERGE = 0x3f80000040000000;
static const uint64 SHADOW_TEST_1 = 0x50000;
static const uint64 SHADOW_TEST_2_DILATE = 0x3c80f;
static const uint64 SHADOW_TEST_2_INDEX = 0x5c000;
static const uint64 SHADOW_TEX0_2_DILATE = 0xea8000000;
static const uint64 SHADOW_CLAMP_REGION = 0xa;
static const uint64 GS_CLAMP_WMT_CLAMP = 4;
static const uint64 GS_CLAMP_WMS_CLAMP = 1;
static const uint64 SHADOW_PRIM_SPRITE = 0x206;
static const uint64 SHADOW_GIFTAG_XYZ2_LIST = 0x1400000000008000;

// 0x002a5d8c: ZOldViewPS2::DrawStaticShadows (4888 bytes)
uint32 ZOldViewPS2::DrawStaticShadows(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries) {
    int lNrShadows = 0;
    tmp_entry *pEntries = reinterpret_cast<tmp_entry *>(SPR_SHADOW_ENTRIES);
    while (lNrShadows < lNrEntries && pDrawEntries[lNrShadows].Layer() == LAYER_STATIC_SHADOWS) {
        if (lNrShadows >= SHADOW_MAX_ENTRIES) {
            ZDebugBreak();
        }
        pEntries[lNrShadows].pDrawEntry = &pDrawEntries[lNrShadows];
        pEntries[lNrShadows].lType = pDrawEntries[lNrShadows].Texture() != 0;
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pDrawEntries[lNrShadows].m_pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimShadowMesh *pPrimShadow = static_cast<const SPrimShadowMesh *>(pPrimDrawEntryPS2->m_pPrim);
        pEntries[lNrShadows].lType |= pPrimShadow->bIsLerp ? SHADOW_TYPE_COLORED : 0;
        if (pPrimShadow->bIsLerp) {
            pEntries[lNrShadows].lRed = pPrimShadow->lDiffuseColor;
            pEntries[lNrShadows].lGreen = pPrimShadow->lDiffuseColor >> 8;
            pEntries[lNrShadows].lBlue = pPrimShadow->lDiffuseColor >> 16;
        }
        lNrShadows++;
    }
    uint32 pColors[SHADOW_MAX_COLORS];
    const int lNrColors = ChooseShadowColors(pEntries, lNrShadows, pColors, SHADOW_MAX_COLORS);
    uint32 aColorOrder[SHADOW_MAX_COLORS];
    for (int i = 0; i < lNrColors; i++) {
        aColorOrder[i] = i;
    }
    if (lNrColors > 1) {
        QuickSort(pColors, aColorOrder, 0, lNrColors - 1);
    }
    int aTypeCounts[SHADOW_NUM_TYPES];
    memset(aTypeCounts, 0, sizeof(aTypeCounts));
    for (int i = 0; i < lNrShadows; i++) {
        const bool bColored = (pEntries[i].lType & SHADOW_TYPE_COLORED) != 0;
        const int iHasTexture = pEntries[i].lType & SHADOW_TYPE_TEXTURED;
        const int iColor = bColored ? pEntries[i].lType >> SHADOW_COLOR_INDEX_SHIFT : SHADOW_MAX_COLORS;
        pEntries[i].lType = iColor * SHADOW_TYPES_PER_COLOR + iHasTexture;
        aTypeCounts[pEntries[i].lType]++;
    }
    tmp_entry *pSortedEntries = reinterpret_cast<tmp_entry *>(SPR_SHADOW_ENTRIES) + lNrShadows;
    int aTypeOffsets[SHADOW_NUM_TYPES];
    aTypeOffsets[0] = 0;
    for (int k = 1; k < SHADOW_NUM_TYPES; k++) {
        aTypeOffsets[k] = aTypeOffsets[k - 1] + aTypeCounts[k - 1];
    }
    for (int k = 0; k < lNrShadows; k++) {
        pSortedEntries[aTypeOffsets[pEntries[k].lType]++] = pEntries[k];
    }
    aTypeOffsets[0] = 0;
    for (int k = 1; k < SHADOW_NUM_TYPES; k++) {
        aTypeOffsets[k] = aTypeOffsets[k - 1] + aTypeCounts[k - 1];
    }
    const int lNrColoredShadows = aTypeOffsets[SHADOW_UNCOLORED_TYPE];
    const bool bIsBloom = m_pCurrentDrawSortList == &m_pPostFilter->m_BloomSortList;
    if (lNrColoredShadows > 0 && bIsBloom) {
        lNrShadows -= lNrColoredShadows;
    }
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    const uint32 uZBufPage = pSetup->GetZBufferPage();
    const uint32 uZbufMode = pSetup->CalcZDepthMode();
    if (lNrShadows > 0) {
        m_vuPrevShadowStart = 0;
        pChain->BeginCntPacket(SHADOW_VIF_BASE_OFFSET);
        pChain->Add64(SHADOW_VIF_STMASK);
        pChain->Add64(VIF_FLUSH_DIRECT_4);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 3);
        pChain->AddReg(GS_REG_ZBUF_1, (static_cast<uint64>(uZbufMode) << 24) | uZBufPage | ZBUF_MASK_WRITES);
        pChain->AddReg(GS_REG_ALPHA_1, SHADOW_ALPHA_1);
        pChain->AddReg(GS_REG_COLCLAMP, 1);
        pChain->EndPacket();
    }
    if (lNrColoredShadows > 0 && !bIsBloom) {
        m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
        const uint32 lDrawPage = pSetup->GetDrawBufferPage();
        const int lBufferWidthPages = (pSetup->GetDrawBufferX() + SHADOW_BUFFER_STRIP_PIXELS - 1) / SHADOW_BUFFER_STRIP_PIXELS;
        const uint32 lTmpDrawPage = pSetup->GetTempBufferPage();
        const int lNrBufferStrips = pSetup->GetDrawBufferX() / SHADOW_BUFFER_STRIP_PIXELS;
        const int lDirectQuadCount = lNrBufferStrips + 10;
        pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | lDirectQuadCount) << 32) | VIFCODE_FLUSH);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG | 8);
        pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lBufferWidthPages) << 16) | lTmpDrawPage);
        pChain->AddReg(GS_REG_XYOFFSET_2, 0);
        pChain->AddReg(GS_REG_TEST_2, GS_TEST_NO_ALPHA);
        pChain->AddReg(GS_REG_ZBUF_2, (static_cast<uint64>(uZbufMode) << 24) | uZBufPage | ZBUF_MASK_WRITES);
        pChain->AddReg(GS_REG_SCISSOR_2, (static_cast<uint64>(pSetup->GetDrawBufferY() - 1) << 48) | (static_cast<uint64>(pSetup->GetDrawBufferX() - 1) << 16));
        pChain->AddReg(GS_REG_RGBAQ, SHADOW_RGBAQ_CLEAR);
        pChain->AddReg(GS_REG_TEST_1, SHADOW_TEST_1);
        pChain->AddReg(GS_REG_PRIM, SHADOW_PRIM_SPRITE);
        pChain->Add64(SHADOW_GIFTAG_XYZ2_LIST | (lNrBufferStrips * 2));
        pChain->Add64(GS_REG_XYZ2);
        for (int x = 0; x < lNrBufferStrips; x++) {
            pChain->Add64((x * SHADOW_BUFFER_STRIP_PIXELS) << 4);
            pChain->Add64((((x + 1) * SHADOW_BUFFER_STRIP_PIXELS) << 4) | (static_cast<uint64>(pSetup->GetDrawBufferY() << 4) << 16));
        }
        pChain->EndPacket();
        const bool bOrgDrawTempSetting = m_bDrawTempBuffer;
        m_bDrawTempBuffer = true;
        int iNumNotTextured = 0;
        for (int c = 0; c < lNrColors; c++) {
            const int lColorType = aColorOrder[c] * SHADOW_TYPES_PER_COLOR;
            const int lNrUntexturedColored = aTypeCounts[lColorType];
            if (lNrUntexturedColored > 0) {
                m_lRGBAMask = ~(0xff << (c * 8)) & 0xffffff;
                pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
                pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
                pChain->AddReg(GS_REG_FRAME_1, (static_cast<uint64>(m_lRGBAMask) << 32) | (static_cast<uint64>(lBufferWidthPages) << 16) | lTmpDrawPage);
                pChain->EndPacket();
                DrawShadowsOfType(pChain, &pSortedEntries[aTypeOffsets[lColorType]], lNrUntexturedColored, VUStaticShadowDraw_Begin, VUStaticShadowDraw_End, !g_bStaticShadowDisableAdd);
            }
            iNumNotTextured += lNrUntexturedColored;
        }
        const bool bDoSeamsFixup = iNumNotTextured > 0 && g_bStaticShadowDialationEnabled;
        if (bDoSeamsFixup) {
            pChain->BeginCntPacket(VIF_FLUSH_DIRECT_8);
            pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 7);
            pChain->AddReg(GS_REG_TEX1_2, ZDMAChain::RegisterField(1, 0));
            pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(lBufferWidthPages) << 14) | static_cast<uint64>(lTmpDrawPage << 5) | SHADOW_TEX0_2_DILATE);
            pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lBufferWidthPages) << 16) | lTmpDrawPage | (static_cast<uint64>(FRAME_MASK_ALPHA) << 32));
            pChain->AddReg(GS_REG_TEST_2, SHADOW_TEST_2_DILATE);
            pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(pSetup->GetDrawBufferY() - 1) << 34) | (static_cast<uint64>(pSetup->GetDrawBufferX() - 1) << 14) | SHADOW_CLAMP_REGION);
            pChain->AddReg(GS_REG_RGBAQ, SHADOW_RGBAQ_GREY);
            pChain->AddReg(GS_REG_TEXFLUSH, 0);
            pChain->EndPacket();
            g_2DFunctions.TransferProgram(pChain);
            int32 lSpriteSizeX = 32;
            int32 lSpriteSizeY = 32;
            const uint32 lNrSpritesX = (pSetup->GetDrawBufferX() + lSpriteSizeX - 1) / lSpriteSizeX;
            const uint32 lNrSpritesY = (pSetup->GetDrawBufferY() + lSpriteSizeY - 1) / lSpriteSizeY;
            g_2DFunctions.CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, 0, 0, lSpriteSizeX * 16, lSpriteSizeY * 16, 16.0f, 16.0f, 512.0f, 512.0f, false);
            g_2DFunctions.CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, pSetup->GetDrawBufferX() * 16, pSetup->GetDrawBufferY() * 16, -lSpriteSizeX * 16, -lSpriteSizeY * 16, static_cast<int32>(pSetup->GetDrawBufferX() * 16 - 16), static_cast<int32>(pSetup->GetDrawBufferY() * 16 - 16), -512.0f, -512.0f, false);
            g_2DFunctions.InitIndex(pChain);
            g_2DFunctions.AddPaletteTransfer(pChain, g_uShadowDialationFadePalette, 0xffffffff);
            const uint32 lNrPages = (pSetup->GetDrawBufferX() / SHADOW_BUFFER_STRIP_PIXELS) * (pSetup->GetDrawBufferY() / 32);
            pChain->BeginCntPacket(VIF_FLUSH_DIRECT_6);
            pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 5);
            pChain->AddReg(GS_REG_CLAMP_2, g_2DFunctions.GetIndexerClampValue(1));
            pChain->AddReg(GS_REG_RGBAQ, SHADOW_RGBAQ_GREY);
            pChain->AddReg(GS_REG_ALPHA_2, SHADOW_ALPHA_2_DILATE);
            pChain->AddReg(GS_REG_TEST_2, SHADOW_TEST_2_INDEX);
            pChain->AddReg(GS_REG_TEXFLUSH, 0);
            pChain->EndPacket();
            g_2DFunctions.BuildIndexChain(pChain, uZBufPage, lTmpDrawPage, uZBufPage, pSetup->GetDrawBufferX(), lNrPages, 1, 1, FRAME_MASK_ALPHA, true, true);
        }
        int iNumTextured = 0;
        for (int c = 0; c < lNrColors; c++) {
            const int lColorType = aColorOrder[c] * SHADOW_TYPES_PER_COLOR;
            const int lNrTexturedColored = aTypeCounts[lColorType + 1];
            if (lNrTexturedColored > 0) {
                m_lRGBAMask = ~(0xff << (c * 8));
                pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
                pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
                pChain->AddReg(GS_REG_FRAME_1, (static_cast<uint64>(m_lRGBAMask) << 32) | (static_cast<uint64>(lBufferWidthPages) << 16) | lTmpDrawPage);
                pChain->EndPacket();
                for (int q = 0; q < lNrTexturedColored; q++) {
                    for (int i = 0; i < 2; i++) {
                        pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | (3 - i)) << 32) | VIFCODE_FLUSH);
                        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | (2 - i));
                        pChain->AddReg(GS_REG_ALPHA_1, SHADOW_ALPHA_1_TEXTURED | ((2 - i * 2) << 6) | (i * 8));
                        if (i == 0) {
                            const uint32 uDrawMode = static_cast<const SPrimDrawSetup *>(pSortedEntries[aTypeOffsets[lColorType + 1] + q].pDrawEntry->m_pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim)->lDrawMode;
                            pChain->AddReg(GS_REG_CLAMP_1, ((uDrawMode & PRIMDRAWMODE_CLAMP_V) ? GS_CLAMP_WMT_CLAMP : 0) | ((uDrawMode & PRIMDRAWMODE_CLAMP_U) ? GS_CLAMP_WMS_CLAMP : 0));
                        }
                        pChain->EndPacket();
                        DrawShadowsOfType(pChain, &pSortedEntries[aTypeOffsets[lColorType + 1] + q], 1, VUStaticShadowDrawTex_Begin, VUStaticShadowDrawTex_End, true);
                    }
                }
            }
            iNumTextured += lNrTexturedColored;
        }
        if (iNumTextured > 0 || !bDoSeamsFixup) {
            g_2DFunctions.TransferProgram(pChain);
        }
        g_2DFunctions.InitIndex(pChain);
        g_2DFunctions.AddPaletteTransfer(pChain, g_2DFunctions.m_LinearAPalette, 0xffffffff);
        m_lRGBAMask = FRAME_MASK_ALPHA;
        pChain->BeginCntPacket(VIF_FLUSH_DIRECT_6);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 5);
        pChain->AddReg(GS_REG_FRAME_1, (static_cast<uint64>(lBufferWidthPages) << 16) | lDrawPage | (static_cast<uint64>(FRAME_MASK_ALPHA) << 32));
        pChain->AddReg(GS_REG_TEX1_2, 1);
        pChain->AddReg(GS_REG_ALPHA_2, SHADOW_ALPHA_2_MERGE);
        pChain->AddReg(GS_REG_TEST_2, GS_TEST_NO_ALPHA);
        pChain->AddReg(GS_REG_TEXFLUSH, 0);
        pChain->EndPacket();
        m_bDrawTempBuffer = bOrgDrawTempSetting;
        const uint32 lNrPages = (pSetup->GetDrawBufferX() / SHADOW_BUFFER_STRIP_PIXELS) * (pSetup->GetDrawBufferY() / 32);
        for (int c = 0; c < lNrColors; c++) {
            const uint32 uR = pColors[c] & 0xff;
            const uint32 uG = (pColors[c] >> 8) & 0xff;
            const uint32 uB = (pColors[c] >> 16) & 0xff;
            pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 3) << 32);
            pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 2);
            pChain->AddReg(GS_REG_CLAMP_2, c >= 2 ? SHADOW_CLAMP_INDEX_HIGH : SHADOW_CLAMP_INDEX_LOW);
            pChain->AddReg(GS_REG_RGBAQ, SHADOW_RGBAQ_MERGE | (static_cast<uint64>(uB) << 16) | (static_cast<uint64>(uG) << 8) | uR);
            pChain->EndPacket();
            g_2DFunctions.BuildIndexChain(pChain, lTmpDrawPage, lDrawPage, uZBufPage, pSetup->GetDrawBufferX(), lNrPages, 1, c, FRAME_MASK_ALPHA, true, false);
        }
        m_vuPrevShadowStart = 0;
    }
    const int lNrUntexturedAdditive = aTypeCounts[SHADOW_UNCOLORED_TYPE];
    const int lNrTexturedAdditive = aTypeCounts[SHADOW_UNCOLORED_TYPE + 1];
    if (lNrUntexturedAdditive + lNrTexturedAdditive > 0) {
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 2) << 32);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
        pChain->AddReg(GS_REG_CLAMP_1, 0);
        pChain->EndPacket();
        DrawShadowsOfType(pChain, &pSortedEntries[aTypeOffsets[SHADOW_UNCOLORED_TYPE]], lNrUntexturedAdditive, VUStaticShadowDraw_Begin, VUStaticShadowDraw_End, true);
        DrawShadowsOfType(pChain, &pSortedEntries[aTypeOffsets[SHADOW_UNCOLORED_TYPE + 1]], lNrTexturedAdditive, VUStaticShadowDrawTex_Begin, VUStaticShadowDrawTex_End, true);
    }
    if (lNrShadows > 0) {
        pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
        pChain->AddReg(GS_REG_ZBUF_1, (static_cast<uint64>(uZbufMode) << 24) | uZBufPage);
        pChain->EndPacket();
    }
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    return lNrShadows - 1;
}

// 0x002a70a4: ZOldViewPS2::PrepareDot3IndexPass (296 bytes)
void ZOldViewPS2::PrepareDot3IndexPass(ZVifChain1 *pChain, const int iNrChannelNum, const bool bAlphaSet) {
    const int nloop = bAlphaSet ? 3 : 2;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64((static_cast<uint64>(VIFCODE_DIRECT | (nloop + 1)) << 32) | VIFCODE_FLUSH);
    pChain->Add64(GIFTAG_ONE_REG_EOP | nloop);
    pChain->Add64(GIF_REG_AD);
    if (bAlphaSet) {
        pChain->Add64(DOT3_INDEX_ALPHA);
        pChain->Add64(GS_REG_ALPHA_2);
    }
    pChain->Add64(g_2DFunctions.GetIndexerClampValue(iNrChannelNum));
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
}

// 0x002a71cc: ZOldViewPS2::TextureSwitchInDot3Pass (636 bytes)
void ZOldViewPS2::TextureSwitchInDot3Pass(ZVifChain1 *pChain, const uint16 uTexID, const bool bIsNormalMap) {
    ZTextureBase *pTexture = g_pRenderDll->GetTexture(uTexID);
    ZTextureViewEntry *pTextureViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(pTexture->m_lDrawEntryId));
    m_pCurrentTextureSetup = &static_cast<ZTextureDrawEntryPS2 *>(pTextureViewEntry->DrawEntry())->m_Setup[m_lTextureCount++ & 1];
    pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
    m_pRenderDraw->m_pGifTextureChain->AddCallPacket(m_pCurrentTextureSetup, 0);
    if (bIsNormalMap) {
        const uint64 uTex0_Org = m_pCurrentTextureSetup->m_GifSetRegs[2];
        const uint64 uTex1_Org = m_pCurrentTextureSetup->m_GifSetRegs[4];
        const uint64 uTex0_Masked = uTex0_Org & 0xfff80003ffffffff;
        const uint32 uPalPtr = static_cast<uint32>(uTex0_Org >> 37) & 0x3fff;
        const bool bIs256Color = ((uTex0_Org >> 20) & 0x3f) == 0x13;
        const uint8 blocks_for_4bit[5] = { 0, 1, 4, 5, 16 };
        pChain->BeginCntPacket(DOT3_VIF_UNPACK_PALETTE_REGS);
        for (int i = 0; i < 5; i++) {
            pChain->Add64(uTex0_Masked | ((static_cast<uint64>(bIs256Color ? uPalPtr + i * 4 : uPalPtr + blocks_for_4bit[i]) << 37) | (static_cast<uint64>(i < 3 ? 3 : 7) << 34)));
        }
        pChain->Add64(uTex1_Org);
        pChain->EndPacket();
    }
    pChain->AddRefPacket(m_pCurrentTextureSetup->m_GifSetRegs, 6, DOT3_VIF_UNPACK_TEXTURE_REGS);
    pChain->AddRefPacket(0, 0, DOT3_VIF_SWITCH_TEXTURE);
}

// 0x002a7448: ZOldViewPS2::Dot3InitProgram (412 bytes)
void ZOldViewPS2::Dot3InitProgram(ZVifChain1 *pChain, const unsigned long uFrameReg) {
    pChain->AddMicroProgram(VU_dot3render_start, VU_dot3render_end, 0);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_OFFSET_BASE);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(DOT3_VIF_STMASK);
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(DOT3_VIF_UNPACK_REGISTERS);
    pChain->Add64(uFrameReg);
    pChain->Add64(m_uSphTex0);
    pChain->Add64(m_uSphTex1);
    pChain->Add64(0);
    pChain->Add64(DOT3_VIF_UNPACK_GIFTAGS);
    pChain->Add64(DOT3_VIF_UNPACK_GIFTAGS_HIGH);
    pChain->Add64(DOT3_GIFTAG_PASS_0);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->Add64(DOT3_GIFTAG_PASS_1);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->Add64(DOT3_GIFTAG_PASS_2);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->Add64(DOT3_GIFTAG_PASS_3);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->Add64(DOT3_GIFTAG_PASS_4);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->Add64(DOT3_GIFTAG_PASS_5);
    pChain->Add64(DOT3_GIF_REGS);
    pChain->EndPacket();
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_MSCAL_ZERO);
}

// 0x002a75e4: ZOldViewPS2::DrawDot3Pass (1556 bytes)
void ZOldViewPS2::DrawDot3Pass(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 *pIndices,
    const uint32 *pTexIDs, const int32 iNrEntries, const int iPassMode,
    const bool bIsDiffuse, const unsigned long uFrameRegister,
    const bool bForceCodeUpload, const bool bForceAlphaScale) {
    if (iNrEntries == 0) {
        return;
    }
    const bool bIsMakeDotsPass = iPassMode == 1;
    if (bForceCodeUpload) {
        Dot3InitProgram(pChain, uFrameRegister);
    }
    const bool bIsSpecX = iPassMode == 4;
    const uint32 uNLoop = bIsSpecX ? 8 : 5;
    pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | (uNLoop + 1)) << 32) | VIFCODE_FLUSH);
    const uint64 uAlpha = bIsMakeDotsPass ? DOT3_ALPHA_MAKE_DOTS : (bForceAlphaScale ? DOT3_ALPHA_SCALE_BASE | DOT3_ALPHA_PLAIN : DOT3_ALPHA_SCALE_BASE | DOT3_ALPHA_SCALED);
    pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | uNLoop);
    pChain->AddReg(GS_REG_ALPHA_1, uAlpha);
    pChain->AddReg(GS_REG_COLCLAMP, bIsMakeDotsPass ? 0u : 1u);
    pChain->AddReg(GS_REG_TEST_1, DOT3_TEST_1);
    pChain->AddReg(GS_REG_FRAME_1, uFrameRegister);
    pChain->AddReg(GS_REG_CLAMP_1, bIsSpecX ? 5 : 0);
    if (bIsSpecX) {
        pChain->AddReg(GS_REG_TEX1_1, m_uSphTex1);
        pChain->AddReg(GS_REG_TEX0_1, m_uSpecTex0);
        pChain->AddReg(GS_REG_TEXFLUSH, 0);
    }
    pChain->EndPacket();
    if (bForceCodeUpload) {
        TextureSync(pChain);
    }
    const bool bIsDotsDisabledPass = iPassMode == 0 && !bForceAlphaScale;
    int iPrevTexID = -1;
    for (int e = 0; e < iNrEntries; e++) {
        const int32 iCurTexID = pTexIDs[e];
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[pIndices[e]].m_pPrimInstViewEntry);
        const ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<const ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry());
        const SPrimStripsDot3PS2 *pPrimDot3 = static_cast<const SPrimStripsDot3PS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry->m_pPrim);
        if (iPrevTexID != iCurTexID && !bIsSpecX) {
            TextureSwitchInDot3Pass(pChain, iCurTexID, bIsMakeDotsPass);
        }
        const int dot3_method = bIsSpecX ? 0 : iPassMode + bIsMakeDotsPass;
        const int is_diffuse = bIsDiffuse ? 0 : DOT3_TYPE_DIFFUSE;
        const int is_specx = bIsSpecX << 16;
        const int is_scaledown = bIsDotsDisabledPass && pPrimDot3->lNormalMapId ? DOT3_TYPE_NORMAL_MAP : 0;
        const uint32 uType = (dot3_method | is_diffuse) | (is_specx | is_scaledown);
        const uint64 uTTE = (static_cast<uint64>(uType) << 32) | DOT3_VIF_UNPACK_SETUP;
        pChain->AddTransferTag(DMATAG_CALL, pPrimInstViewEntryPS2->m_Chain, uTTE);
        uint64 uColTTE = 0;
        if (!bIsMakeDotsPass) {
            uColTTE = (static_cast<uint64>(bIsDiffuse ? pPrimDot3->lDiffuseColor : pPrimDot3->lSpecularColor) << 32) | DOT3_VIF_UNPACK_COLORS;
        }
        const SDot3ChainHeader *pDot3 = reinterpret_cast<const SDot3ChainHeader *>(pPrimInstDrawEntryPS2->m_pDMAChain);
        const void *pChainForDots = reinterpret_cast<const void *>(pDot3->lDotsAddress);
        const void *pChainForColors = reinterpret_cast<const void *>(pDot3->lColorsAddress);
        pChain->AddTransferTag(DMATAG_CALL, bIsMakeDotsPass || bIsSpecX ? pChainForDots : pChainForColors, uColTTE);
        iPrevTexID = iCurTexID;
    }
    if (!bIsMakeDotsPass) {
        return;
    }
    const uint32 uPage = uFrameRegister & 0x1ff;
    const uint32 lSizeX = m_pRenderDraw->GetSetup()->GetDrawBufferX();
    const uint32 uNrPagesHorz = lSizeX >> 6;
    const uint32 uNrPagesVert = m_pRenderDraw->GetSetup()->GetDrawBufferY() >> 5;
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.InitIndex(pChain);
    pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
    pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
    pChain->AddReg(GS_REG_RGBAQ, DOT3_RGBAQ_GREY);
    pChain->EndPacket();
    g_2DFunctions.AddPaletteTransfer(pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
    PrepareDot3IndexPass(pChain, 0, true);
    g_2DFunctions.BuildIndexChain(pChain, uPage, uPage, 0, lSizeX, uNrPagesHorz, uNrPagesVert, 0, 0xff00ffff, true, false);
    PrepareDot3IndexPass(pChain, 1, false);
    g_2DFunctions.BuildIndexChain(pChain, uPage, uPage, 0, lSizeX, uNrPagesHorz, uNrPagesVert, 1, 0xff00ffff, true, false);
    g_2DFunctions.AddPaletteTransfer(pChain, bIsDiffuse ? g_2DFunctions.m_ILP_Palette : g_2DFunctions.m_ILP_Palette_pow, 0xffffffff);
    PrepareDot3IndexPass(pChain, 2, false);
    const uint32 uPageDst = bIsDiffuse ? m_pRenderDraw->GetSetup()->GetDrawBufferPage() : uPage;
    g_2DFunctions.BuildIndexChain(pChain, uPage, uPageDst, 0, lSizeX, uNrPagesHorz, uNrPagesVert, 2, 0x00ffffff, false, false);
}

// 0x002a7bf8: ZOldViewPS2::InitializeLookupTables (1188 bytes)
void ZOldViewPS2::InitializeLookupTables() {
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    const uint32 uTmpNrPagesDrawBuf = (pSetup->GetDrawBufferX() * pSetup->GetDrawBufferY() * 4) >> 13;
    const uint32 uDelAddr = ((pSetup->GetDrawBufferStart() >> 11) + uTmpNrPagesDrawBuf - 2) << 5;
    m_uSphTex0 = static_cast<uint64>(uDelAddr) | 0x1198004000;
    m_uSphTex1 = 0x60;
    ZGifChain sphmap_chain(uSphereMapChain, 8);
    sphmap_chain.BeginCntPacket(0);
    sphmap_chain.AddReg(GS_REG_BITBLTBUF, (static_cast<uint64>(uDelAddr) << 32) | (static_cast<uint64>(1) << 48));
    sphmap_chain.AddReg(GS_REG_TRXREG, (static_cast<uint64>(64) << 32) | 64);
    sphmap_chain.AddReg(GS_REG_TRXDIR, 0);
    sphmap_chain.Add64((static_cast<uint64>(2) << 58) | 0x8000 | 0x400);
    sphmap_chain.Add64(0);
    sphmap_chain.EndPacket();
    sphmap_chain.AddRefPacket(sphmap, 0x400, 0);
    sphmap_chain.BeginRetPacket(0);
    sphmap_chain.Add64((static_cast<uint64>(1) << 60) | 3);
    sphmap_chain.Add64(GIF_REG_AD);
    sphmap_chain.EndPacket();
    const uint32 lLargestTexture = pSetup->GetLargestAllowedTexture() >> 8;
    const uint32 lTextureMemStart = pSetup->GetTextureStart() >> 6;
    ZGifChain spectab_chain(uSpecTableChain, 30);
    for (int i = 0; i < 2; i++) {
        const uint32 uAddr = i ? lTextureMemStart + lLargestTexture : lTextureMemStart;
        uSpecTableChainPtr[i] = spectab_chain.Current();
        m_uArraySpecTex0[i] = (static_cast<uint64>(uAddr + 16) << 37) | static_cast<uint64>(uAddr) | 0x2000000599308000;
        spectab_chain.BeginCntPacket(0);
        spectab_chain.AddReg(GS_REG_BITBLTBUF, (static_cast<uint64>(uAddr + 16) << 32) | (static_cast<uint64>(1) << 48));
        spectab_chain.AddReg(GS_REG_TRXREG, (static_cast<uint64>(16) << 32) | 16);
        spectab_chain.AddReg(GS_REG_TRXDIR, 0);
        spectab_chain.Add64((static_cast<uint64>(2) << 58) | 0x40);
        spectab_chain.Add64(0);
        spectab_chain.EndPacket();
        spectab_chain.AddRefPacket(g_2DFunctions.m_LinearAPalette, 0x40, 0);
        spectab_chain.BeginCntPacket(0);
        spectab_chain.Add64((static_cast<uint64>(1) << 60) | 3);
        spectab_chain.Add64(GIF_REG_AD);
        spectab_chain.AddReg(GS_REG_BITBLTBUF, (static_cast<uint64>(uAddr) << 32) | (static_cast<uint64>(1) << 48));
        spectab_chain.AddReg(GS_REG_TRXREG, (static_cast<uint64>(32) << 32) | 32);
        spectab_chain.AddReg(GS_REG_TRXDIR, 0);
        spectab_chain.Add64((static_cast<uint64>(2) << 58) | 0x8000 | 0x100);
        spectab_chain.Add64(0);
        spectab_chain.EndPacket();
        spectab_chain.AddRefPacket(spectable, 0x100, 0);
        spectab_chain.BeginRetPacket(0);
        spectab_chain.Add64((static_cast<uint64>(1) << 60) | 3);
        spectab_chain.Add64(GIF_REG_AD);
        spectab_chain.EndPacket();
    }
}

static const uint64 DOT3_VIF_DIRECT_BLEND = 0x5000000500000000;
static const uint64 DOT3_RGBAQ_HALF = 0x3f80000000808080;
static const uint64 DOT3_FRAME_ALPHA_MASK = static_cast<uint64>(0xff) << 56;

// 0x002a809c: ZOldViewPS2::DrawNormalMapped (3292 bytes)
uint32 ZOldViewPS2::DrawNormalMapped(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntriesLeft) {
    InitializeLookupTables();
    int iNrNormalMappedEntries = 0;
    while (iNrNormalMappedEntries < lNrEntriesLeft && pDrawEntries[iNrNormalMappedEntries].MaterialType() == MATERIAL_NORMAL_MAP) {
        iNrNormalMappedEntries++;
    }
    if (m_LastSortEntry.m_lValue != pDrawEntries[0].m_lValue) {
        if (!SetupMaterial(pChain, pDrawEntries)) {
            ZDebugBreak();
        }
        m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    }
    const uint32 lSizeX = m_pRenderDraw->GetSetup()->GetDrawBufferX();
    const uint32 lSizeY = m_pRenderDraw->GetSetup()->GetDrawBufferY();
    const uint32 lDrawPage = m_pRenderDraw->GetSetup()->GetDrawBufferPage();
    const uint32 lZBufPage = m_pRenderDraw->GetSetup()->GetZBufferPage();
    const uint32 lDisplayPage = m_pRenderDraw->GetSetup()->GetDisplayBufferPage();
    const uint32 lTmpDrawPage = m_pRenderDraw->GetSetup()->GetTempBufferPage();
    const uint32 uDisplayNrPages = (lSizeX * lSizeY * 4) >> 13;
    const uint32 uTmpAlphaPageDst = lDisplayPage + uDisplayNrPages - 6;
    const uint32 uDrawBackupSrc = lDrawPage + uDisplayNrPages - 2;
    pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
    pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
    pChain->AddReg(GS_REG_ZBUF_1, lZBufPage | ZBUF_REG_Z24);
    pChain->EndPacket();
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.InitIndex(pChain);
    g_2DFunctions.SetDefaultRegs(pChain, 0x80808080, false);
    g_2DFunctions.SetDefaultIndexCopyRegs(pChain, 0);
    g_2DFunctions.AddPaletteTransfer(pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
    PrepareDot3IndexPass(pChain, 0, false);
    g_2DFunctions.BuildIndexChain(pChain, uDrawBackupSrc, uTmpAlphaPageDst, 0, 64, 1, 2, 0, 0x00ffffff, false, false);
    PrepareDot3IndexPass(pChain, 1, false);
    g_2DFunctions.BuildIndexChain(pChain, uDrawBackupSrc, uTmpAlphaPageDst + 2, 0, 64, 1, 2, 1, 0x00ffffff, false, false);
    PrepareDot3IndexPass(pChain, 2, false);
    g_2DFunctions.BuildIndexChain(pChain, uDrawBackupSrc, uTmpAlphaPageDst + 4, 0, 64, 1, 2, 2, 0x00ffffff, false, false);
    TextureSync(pChain);
    pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
    m_pRenderDraw->m_pGifTextureChain->AddCallPacket(uSphereMapChain, 0);
    int iNrSpecNoDot3 = 0;
    int iNrDiffNoDot3 = 0;
    int iNrSpecAndDot3 = 0;
    int iNrDiffAndDot3 = 0;
    enum EDot3Scratchpad {
        SPR_DOT3_PRIMS = 0x70000000
    };
    enum EDot3PrimFlags {
        DOT3_FLAG_SPECULAR = 1,
        DOT3_FLAG_NORMAL = 2,
        DOT3_FLAG_MASK = DOT3_FLAG_SPECULAR | DOT3_FLAG_NORMAL
    };
    uint32 *pPrimArray = reinterpret_cast<uint32 *>(SPR_DOT3_PRIMS);
    for (int e = 0; e < iNrNormalMappedEntries; e++) {
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[e].m_pPrimInstViewEntry);
        const ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<const ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry());
        const SPrimStripsDot3PS2 *pPrimDot3 = static_cast<const SPrimStripsDot3PS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry->m_pPrim);
        pPrimArray[e] = reinterpret_cast<uint32>(pPrimDot3);
        const float *pEyePos = reinterpret_cast<const float *>(pPrimInstViewEntryPS2->m_Chain[9]);
        const float *pPos = pPrimInstViewEntryPS2->DrawEntry()->m_pGeomDrawEntry->m_RootMatrix.p0;
        const float dx = pEyePos[0] - pPos[0];
        const float dy = pEyePos[1] - pPos[1];
        const float dz = pEyePos[2] - pPos[2];
        const float fLengthSquared = dx * dx + dy * dy + dz * dz;
        const float fDotDisableDistSq = pPrimDot3->fDisableDot3AtDistSq;
        const float fSpecDisableDistSq = pPrimDot3->fDisableSpecularAtDistSq;
        const bool bDisableDot3 = fDotDisableDistSq < fLengthSquared;
        const bool bDisableSpecular = fSpecDisableDistSq < fLengthSquared;
        int iBitField = 0;
        if (pPrimDot3->lNormalMapId == 0 || bDisableDot3) {
            iNrDiffNoDot3++;
            if (pPrimDot3->lSpecularMapId != 0 && !bDisableSpecular) {
                iNrSpecNoDot3++;
                iBitField = DOT3_FLAG_SPECULAR;
            }
        } else {
            iBitField = DOT3_FLAG_NORMAL;
            iNrDiffAndDot3++;
            if (pPrimDot3->lSpecularMapId != 0 && !bDisableSpecular) {
                iNrSpecAndDot3++;
                iBitField = DOT3_FLAG_MASK;
            }
        }
        pPrimArray[e] |= iBitField;
    }
    uint32 *pDiffN_Dot3IDs = pPrimArray + iNrNormalMappedEntries;
    uint32 *pDiffT_Dot3IDs = pDiffN_Dot3IDs + iNrDiffAndDot3;
    uint32 *pIndicesDiffN_Dot3 = pDiffT_Dot3IDs + iNrDiffAndDot3;
    uint32 *pIndicesDiffT_Dot3 = pIndicesDiffN_Dot3 + iNrDiffAndDot3;
    uint32 *pSpecN_Dot3IDs = pIndicesDiffT_Dot3 + iNrDiffAndDot3;
    uint32 *pSpecT_Dot3IDs = pSpecN_Dot3IDs + iNrSpecAndDot3;
    uint32 *pIndicesSpecN_Dot3 = pSpecT_Dot3IDs + iNrSpecAndDot3;
    uint32 *pIndicesSpecT_Dot3 = pIndicesSpecN_Dot3 + iNrSpecAndDot3;
    uint32 *pSpec_NoDot3IDs = pIndicesSpecT_Dot3 + iNrSpecAndDot3;
    uint32 *pIndicesS_NoDot3 = pSpec_NoDot3IDs + iNrSpecNoDot3;
    uint32 *pDiff_NoDot3IDs = pIndicesS_NoDot3 + iNrSpecNoDot3;
    uint32 *pIndicesD_NoDot3 = pDiff_NoDot3IDs + iNrDiffNoDot3;
    int iDiffAndDot3 = 0;
    int iSpecAndDot3 = 0;
    int iDiffNoDot3 = 0;
    int iSpecNoDot3 = 0;
    for (int e = 0; e < iNrNormalMappedEntries; e++) {
        const uint32 uMyWord = pPrimArray[e];
        const SPrimStripsDot3PS2 *pPrimDot3 = reinterpret_cast<const SPrimStripsDot3PS2 *>(uMyWord & ~DOT3_FLAG_MASK);
        if (!(uMyWord & DOT3_FLAG_NORMAL)) {
            pDiff_NoDot3IDs[iDiffNoDot3] = pPrimDot3->lTextureId;
            pIndicesD_NoDot3[iDiffNoDot3] = e;
            iDiffNoDot3++;
            if (static_cast<bool>(uMyWord & DOT3_FLAG_SPECULAR)) {
                pSpec_NoDot3IDs[iSpecNoDot3] = pPrimDot3->lSpecularMapId;
                pIndicesS_NoDot3[iSpecNoDot3] = e;
                iSpecNoDot3++;
            }
        } else {
            pDiffN_Dot3IDs[iDiffAndDot3] = pPrimDot3->lNormalMapId;
            pDiffT_Dot3IDs[iDiffAndDot3] = pPrimDot3->lTextureId;
            pIndicesDiffN_Dot3[iDiffAndDot3] = e;
            pIndicesDiffT_Dot3[iDiffAndDot3] = e;
            iDiffAndDot3++;
            if (static_cast<bool>(uMyWord & DOT3_FLAG_SPECULAR)) {
                pSpecN_Dot3IDs[iSpecAndDot3] = pPrimDot3->lNormalMapId;
                pSpecT_Dot3IDs[iSpecAndDot3] = pPrimDot3->lSpecularMapId;
                pIndicesSpecN_Dot3[iSpecAndDot3] = e;
                pIndicesSpecT_Dot3[iSpecAndDot3] = e;
                iSpecAndDot3++;
            }
        }
    }
    if (iNrDiffAndDot3 > 1) {
        QuickSort(pDiffN_Dot3IDs, pIndicesDiffN_Dot3, 0, iNrDiffAndDot3 - 1);
        QuickSort(pDiffT_Dot3IDs, pIndicesDiffT_Dot3, 0, iNrDiffAndDot3 - 1);
    }
    if (iNrSpecAndDot3 > 1) {
        QuickSort(pSpecN_Dot3IDs, pIndicesSpecN_Dot3, 0, iNrSpecAndDot3 - 1);
        QuickSort(pSpecT_Dot3IDs, pIndicesSpecT_Dot3, 0, iNrSpecAndDot3 - 1);
    }
    if (iNrSpecNoDot3 > 1) {
        QuickSort(pSpec_NoDot3IDs, pIndicesS_NoDot3, 0, iNrSpecNoDot3 - 1);
    }
    if (iNrDiffNoDot3 > 1) {
        QuickSort(pDiff_NoDot3IDs, pIndicesD_NoDot3, 0, iNrDiffNoDot3 - 1);
    }
    g_2DFunctions.FillRegion(pChain, lTmpDrawPage, lSizeX, 0, lSizeX, 0, lSizeY, 0x808080, 0, 0x20000, 0);
    const uint64 uTmpDrawPage = (static_cast<uint64>(lSizeX >> 6) << 16) | lTmpDrawPage;
    DrawDot3Pass(pChain, pDrawEntries, pIndicesDiffN_Dot3, pDiffN_Dot3IDs, iNrDiffAndDot3, 1, true, uTmpDrawPage, true, true);
    DrawDot3Pass(pChain, pDrawEntries, pIndicesSpecN_Dot3, pSpecN_Dot3IDs, iNrSpecAndDot3, 1, false, uTmpDrawPage, true, true);
    g_2DFunctions.AddPaletteTransfer(pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
    PrepareDot3IndexPass(pChain, 3, false);
    g_2DFunctions.BuildIndexChain(pChain, uTmpAlphaPageDst, uDrawBackupSrc, 0, 64, 1, 2, 3, 0xffffff00, false, false);
    PrepareDot3IndexPass(pChain, 3, false);
    g_2DFunctions.BuildIndexChain(pChain, uTmpAlphaPageDst + 2, uDrawBackupSrc, 0, 64, 1, 2, 3, 0xffff00ff, false, false);
    PrepareDot3IndexPass(pChain, 3, false);
    g_2DFunctions.BuildIndexChain(pChain, uTmpAlphaPageDst + 4, uDrawBackupSrc, 0, 64, 1, 2, 3, 0xff00ffff, false, false);
    g_2DFunctions.FillRegion(pChain, lTmpDrawPage, lSizeX, 0, lSizeX, 0, lSizeY, 0, 0xff000000, 0x20000, 0);
    const uint64 uTmpDrawPageMasked = uTmpDrawPage | DOT3_FRAME_ALPHA_MASK;
    DrawDot3Pass(pChain, pDrawEntries, pIndicesSpecT_Dot3, pSpecT_Dot3IDs, iNrSpecAndDot3, 0, false, uTmpDrawPageMasked, true, true);
    const uint64 uStdFrameReg = (static_cast<uint64>(lSizeX >> 6) << 16) | lDrawPage | DOT3_FRAME_ALPHA_MASK;
    DrawDot3Pass(pChain, pDrawEntries, pIndicesDiffT_Dot3, pDiffT_Dot3IDs, iNrDiffAndDot3, 0, true, uStdFrameReg, iNrSpecAndDot3 == 0, true);
    DrawDot3Pass(pChain, pDrawEntries, pIndicesD_NoDot3, pDiff_NoDot3IDs, iNrDiffNoDot3, 0, true, uStdFrameReg, iNrDiffAndDot3 == 0, false);
    if (iNrSpecNoDot3 > 0) {
        pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
        const int index = m_lTextureCount++ & 1;
        m_uSpecTex0 = m_uArraySpecTex0[index];
        m_pRenderDraw->m_pGifTextureChain->AddCallPacket(uSpecTableChainPtr[index], 0);
    }
    DrawDot3Pass(pChain, pDrawEntries, pIndicesS_NoDot3, pSpec_NoDot3IDs, iNrSpecNoDot3, 4, false, uTmpDrawPage | (static_cast<uint64>(0x00ffffff) << 32), false, true);
    DrawDot3Pass(pChain, pDrawEntries, pIndicesS_NoDot3, pSpec_NoDot3IDs, iNrSpecNoDot3, 0, false, uTmpDrawPageMasked, false, true);
    const int iNrSpecularEntries = iNrSpecAndDot3 + iNrSpecNoDot3;
    if (iNrSpecularEntries > 0) {
        g_2DFunctions.TransferProgram(pChain);
        g_2DFunctions.InitIndex(pChain);
        pChain->BeginCntPacket(DOT3_VIF_DIRECT_BLEND);
        pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 4);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(0x80) << 32) | 0x68);
        pChain->AddReg(GS_REG_COLCLAMP, 1);
        pChain->AddReg(GS_REG_RGBAQ, DOT3_RGBAQ_HALF);
        pChain->AddReg(GS_REG_FRAME_1, uStdFrameReg);
        pChain->EndPacket();
        g_2DFunctions.CopyRegion(pChain, lTmpDrawPage, lDrawPage, lSizeX, lSizeX, lSizeY, 0, true);
    } else {
        m_bDrawAlphaZero = false;
    }
    return iNrNormalMappedEntries - 1;
}

// 0x002a8d78: ZOldViewPS2::DrawDestAlpha (484 bytes)
uint32 ZOldViewPS2::DrawDestAlpha(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries) {
    if (m_pStackedDrawEntry) {
        uint32 lNrStacked = 0;
        for (; lNrStacked != lNrEntries; lNrStacked++) {
            if (pDrawEntries[lNrStacked].Layer() != LAYER_DEST_ALPHA) {
                break;
            }
        }
        return lNrStacked - 1;
    }
    uint32 lNrDrawn = 0;
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.InitIndex(pChain);
    g_2DFunctions.CopyDrawBToZBufA(pChain);
    g_2DFunctions.FillDraw(pChain, 0, 0xff00ffff);
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    m_lRGBAMask = 0xff00ffff;
    TextureSync(pChain);
    for (; lNrDrawn != lNrEntries; lNrDrawn++) {
        if (pDrawEntries[lNrDrawn].Layer() != LAYER_DEST_ALPHA) {
            break;
        }
        if (m_LastSortEntry.m_lValue != pDrawEntries[lNrDrawn].m_lValue) {
            if (!SetupMaterial(pChain, &pDrawEntries[lNrDrawn])) {
                ZDebugBreak();
            }
        }
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[lNrDrawn].m_pPrimInstViewEntry);
        pChain->AddTransferTag(DMATAG_CALL, pPrimInstViewEntryPS2->m_Chain, 0);
    }
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.InitIndex(pChain);
    g_2DFunctions.CopyHalfDrawBToDrawA(pChain);
    g_2DFunctions.CopyZBufAToDrawB(pChain);
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    m_lRGBAMask = 0xff000000;
    m_bDrawAlphaZero = false;
    TextureSync(pChain);
    return lNrDrawn - 1;
}

// 0x002a8f5c: ZOldViewPS2::DrawMirrors (504 bytes)
uint32 ZOldViewPS2::DrawMirrors(ZVifChain1 *pChain, ZCameraViewEntry *pCameraViewEntry, const ZSortEntry *pDrawEntries, uint32 lNrEntries) {
    uint32 a = 0;
    if (m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_WIREFRAME) {
        for (; a != lNrEntries; a++) {
            if (pDrawEntries[a].SubListId() == ZSortEntry::SUBLIST_NONE) {
                break;
            }
        }
    } else {
        uint32 lMirrorListId = 0xffffffff;
        m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
        for (; a != lNrEntries; a++) {
            const ZSortEntry *pDrawEntry = &pDrawEntries[a];
            if (pDrawEntry->SubListId() == ZSortEntry::SUBLIST_NONE) {
                break;
            }
            if (lMirrorListId != pDrawEntry->SubListId()) {
                lMirrorListId = pDrawEntry->SubListId();
                ZOldDrawIdListMirror *pMirror = static_cast<ZOldDrawIdListMirror *>(FindDrawIdList(lMirrorListId));
                a += DrawMirror(pChain, pMirror, pCameraViewEntry, pDrawEntry, lNrEntries - a);
                if (pMirror->m_lType == ZOldDrawIdList::MIRRORGROUP) {
                    a++;
                    break;
                }
            }
        }
        m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(VIF_FLUSH_DIRECT_3);
        pChain->Add64(GIFTAG_ONE_REG_EOP | 2);
        pChain->Add64(GIF_REG_AD);
        SetFrameBuffer(pChain, FRAME_MASK_ALPHA);
        pChain->EndPacket();
    }
    return a - 1;
}

// 0x002a9154: ZOldViewPS2::BeginMirror (1440 bytes)
void ZOldViewPS2::BeginMirror(ZVifChain1 *pChain, ZGeomViewEntry *pMirrorGeomViewEntry) {
    if (!pMirrorGeomViewEntry) {
        return;
    }
    uint32 lMirrorFogColor = 0;
    pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
    pChain->Add64(GIFTAG_ONE_REG_EOP | 2);
    pChain->Add64(GIF_REG_AD);
    SetFrameBuffer(pChain, 0x1000000);
    pChain->EndPacket();
    ZPrimInstViewEntry *pPrimInstViewEntry = pMirrorGeomViewEntry->m_pFirstPrim;
    if (!pPrimInstViewEntry) {
        ZDebugBreak();
    }
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry;
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(pPrimDrawEntry->m_pPrim);
    const SPrimHeaderStripMirror *pPrimHeaderStripMirror = reinterpret_cast<const SPrimHeaderStripMirror *>(ResolvePrim(pStrips->lTempHeader));
    if (pPrimHeaderStripMirror->m_fFOGFar != 0.0f) {
        lMirrorFogColor = pPrimHeaderStripMirror->m_lFOGColor;
    }
    uint32 *pFogColors = static_cast<uint32 *>(pChain->AddQuadsEnd(16));
    for (uint32 a = 0; a != 64; a++) {
        pFogColors[a] = lMirrorFogColor | 0xff000000;
    }
    while (pPrimInstViewEntry) {
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimDrawEntryPS2->m_pPrim);
        if (pStrips->lDrawMode & PRIMDRAWMODE_MIRROR_MASK) {
            pChain->AddData128(static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry)->m_Chain, 3);
            uint32 lVU1Control;
            float fBias;
            float fZOffset;
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->CalcStripChainStartValues(pStrips, &lVU1Control, &fBias, &fZOffset);
            lVU1Control &= ~0x21;
            lVU1Control |= 0x80;
            pChain->BeginCntPacket(MIRROR_VIF_UNPACK_BIAS);
            pChain->Add32(FloatBits(fBias));
            pChain->Add32(FloatBits(fZOffset));
            pChain->Add32(0);
            pChain->Add32(lVU1Control);
            pChain->EndPacket();
            pChain->BeginCntPacket((static_cast<uint64>(pStrips->lDiffuseColor) << 32) | 0x6e01c018);
            pChain->EndPacket();
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_MirrorSetAlphaRegs, 6, 0x6c06801900000000);
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_MirrorSetAlphaGifTags, 2, 0x6c02801300000000);
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->AddPrimChunksToDMAChain(pChain, pStrips, pFogColors, false, false);
        }
        pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
    }
    pPrimInstViewEntry = pMirrorGeomViewEntry->m_pFirstPrim;
    while (pPrimInstViewEntry) {
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimDrawEntryPS2->m_pPrim);
        if (pStrips->lDrawMode & PRIMDRAWMODE_MIRROR_MASK) {
            pChain->AddData128(static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry)->m_Chain, 3);
            uint32 lVU1Control;
            float fBias;
            float fZOffset;
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->CalcStripChainStartValues(pStrips, &lVU1Control, &fBias, &fZOffset);
            lVU1Control &= ~0x21;
            lVU1Control |= 0xc0;
            pChain->BeginCntPacket(MIRROR_VIF_UNPACK_BIAS);
            pChain->Add32(FloatBits(fBias));
            pChain->Add32(FloatBits(fZOffset));
            pChain->Add32(0);
            pChain->Add32(lVU1Control);
            pChain->EndPacket();
            pChain->BeginCntPacket((static_cast<uint64>(pStrips->lDiffuseColor) << 32) | 0x6e01c018);
            pChain->EndPacket();
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_MirrorClearZRegs, 6, 0x6c06801900000000);
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_MirrorClearZGifTags, 2, 0x6c02801300000000);
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->AddPrimChunksToDMAChain(pChain, pStrips, pFogColors, false, false);
        }
        pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
    }
}

// 0x002a96f4: ZOldViewPS2::EndMirror (932 bytes)
void ZOldViewPS2::EndMirror(ZVifChain1 *pChain, ZGeomViewEntry *pMirrorGeomViewEntry) {
    if (!pMirrorGeomViewEntry) {
        return;
    }
    ZSortEntry DrawEntry;
    ZPrimInstViewEntry *pPrimInstViewEntry = pMirrorGeomViewEntry->m_pFirstPrim;
    while (pPrimInstViewEntry) {
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimDrawEntryPS2->m_pPrim);
        if (pStrips->lDrawMode & PRIMDRAWMODE_MIRROR_MASK) {
            pPrimInstViewEntry->m_lActiveIdLists &= ~1;
            GetEnterEntry(&DrawEntry, pPrimInstViewEntry, 0);
            SetupMaterial(pChain, &DrawEntry);
            pChain->Add64((reinterpret_cast<uint64>(static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry)->m_Chain) << 32) | DMATAG_CALL);
            pChain->Add64(0);
        }
        pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
    }
    AddDrawStripsProgram(pChain, false);
    pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
    pChain->Add64(GIFTAG_ONE_REG_EOP | 2);
    pChain->Add64(GIF_REG_AD);
    SetFrameBuffer(pChain, 0xffffff);
    pChain->EndPacket();
    pPrimInstViewEntry = pMirrorGeomViewEntry->m_pFirstPrim;
    while (pPrimInstViewEntry) {
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimDrawEntryPS2->m_pPrim);
        if (pStrips->lDrawMode & PRIMDRAWMODE_MIRROR_MASK) {
            pChain->AddData128(static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry)->m_Chain, 3);
            float fBias;
            uint32 lVU1Control;
            float fZOffset;
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->CalcStripChainStartValues(pStrips, &lVU1Control, &fBias, &fZOffset);
            lVU1Control &= ~0x21;
            lVU1Control |= 0x80;
            pChain->BeginCntPacket(MIRROR_VIF_UNPACK_BIAS);
            pChain->Add32(FloatBits(fBias));
            pChain->Add32(FloatBits(fZOffset));
            pChain->Add32(0);
            pChain->Add32(lVU1Control);
            pChain->EndPacket();
            pChain->BeginCntPacket((static_cast<uint64>(pStrips->lDiffuseColor) << 32) | 0x6e01c018);
            pChain->EndPacket();
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_AllPassRegs, 6, 0x6c06801900000000);
            pChain->AddRefPacket(static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_AllPassGifTags, 2, 0x6c02801300000000);
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->AddPrimChunksToDMAChain(pChain, pStrips, g_WhiteChunkMirrors, false, false);
        }
        pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
    }
    AddDrawStripsProgram(pChain, false);
}

// 0x002a9a98: ZOldViewPS2::DrawMirror (2176 bytes)
uint32 ZOldViewPS2::DrawMirror(ZVifChain1 *pChain, ZOldDrawIdListMirror *pMirror, ZCameraViewEntry *pCameraViewEntry, const ZSortEntry *pDrawEntries, uint32 lNrEntries) {
    uint32 lMirrorListId = pMirror->m_lDrawIdIndex;
    uint32 a;
    ZGeomViewEntry *pMirrorGeomViewEntry = 0;
    ZPrimInstViewEntry *pPrimInstViewEntry = 0;
    ZCameraSpace CameraSpace;
    if (pMirror->m_lType != ZOldDrawIdList::MIRRORGROUP) {
        pMirrorGeomViewEntry = pMirror->GetGeomViewEntry();
        pPrimInstViewEntry = pMirrorGeomViewEntry->m_pFirstPrim;
        if (!pPrimInstViewEntry || !pPrimInstViewEntry->IsActive()) {
            for (a = 0; a != lNrEntries; a++) {
                if (pDrawEntries[a].SubListId() != lMirrorListId) {
                    break;
                }
            }
            return a - 1;
        }
    }
    CameraSpace = pCameraViewEntry->DrawEntry()->m_pCamera;
    if (!pMirror->UpdateCameraSpace(&CameraSpace)) {
        for (a = 0; a != lNrEntries; a++) {
            if (pDrawEntries[a].SubListId() != lMirrorListId) {
                break;
            }
        }
        return a - 1;
    }
    AddDrawStripsProgram(pChain, false);
    BeginMirror(pChain, pMirrorGeomViewEntry);
    pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
    pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG_EOP | 2);
    SetFrameBuffer(pChain, FRAME_MASK_ALPHA);
    pChain->EndPacket();
    ZCameraViewEntryPS2 MirrorCameraViewEntry;
    const ZMirrorTransferSetup *pMirrorSetup = reinterpret_cast<const ZMirrorTransferSetup *>(MirrorCameraViewEntry.m_Setup);
    MirrorCameraViewEntry.CalcTransferMatrixAndClipPlanes(&CameraSpace, this);
    ZMirrorTransferSetup *pTransferSetup = static_cast<ZMirrorTransferSetup *>(pChain->AddQuadsEnd(sizeof(ZMirrorTransferSetup) / 16));
    memcpy(pTransferSetup, pMirrorSetup, sizeof(ZMirrorTransferSetup));
    bool bNoCharsInMirror = false;
    bool bOverrideFOGColor = false;
    uint32 lMirrorFogColor = 0;
    if (pPrimInstViewEntry) {
        const SPrims *pPrim = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim;
        if (pPrim->lType == PRIMTYPE_BONE_VARIANT) {
            pPrim = ResolvePrim(static_cast<const SPrimBoneStripVariant *>(pPrim)->lPrim);
        }
        const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(pPrim);
        const SPrimHeaderStripMirror *pPrimHeaderStripMirror = static_cast<const SPrimHeaderStripMirror *>(g_pRenderDll->m_pPrimControl->GetPrimData(pStrips->lTempHeader));
        if (pPrimHeaderStripMirror->m_fFOGFar != 0.0f) {
            float fFogScale = MIRROR_FOG_SCALE_BASE / (pPrimHeaderStripMirror->m_fFOGFar - pPrimHeaderStripMirror->m_fFOGNear);
            float fFogAdd = -pPrimHeaderStripMirror->m_fFOGFar * fFogScale;
            pTransferSetup->m_lClipCode = 6;
            pTransferSetup->m_fFogAdd = 0.0f;
            pTransferSetup->m_fFogScale = fFogScale;
            pTransferSetup->m_fFogMul = fFogAdd;
            bOverrideFOGColor = true;
            lMirrorFogColor = pPrimHeaderStripMirror->m_lFOGColor;
        }
        if (pStrips->lDrawMode & PRIMDRAWMODE_NO_CHARS_IN_MIRROR) {
            bNoCharsInMirror = true;
        }
    }
    void *pPlanesLocal = pChain->AddQuadsEnd(sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanesLocal) / 16);
    memcpy(pPlanesLocal, MirrorCameraViewEntry.m_TransferMatrixAndPlanesLocal, sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanesLocal));
    void *pPlanes = pChain->AddQuadsEnd(sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanes) / 16);
    memcpy(pPlanes, MirrorCameraViewEntry.m_TransferMatrixAndPlanes, sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanes));
    void *pPlanesNoFar = pChain->AddQuadsEnd(sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanesNoFar) / 16);
    memcpy(pPlanesNoFar, MirrorCameraViewEntry.m_TransferMatrixAndPlanesNoFar, sizeof(MirrorCameraViewEntry.m_TransferMatrixAndPlanesNoFar));
    for (a = 0; a != lNrEntries; a++) {
        const ZSortEntry *pDrawEntry = &pDrawEntries[a];
        if (pDrawEntry->SubListId() != lMirrorListId) {
            break;
        }
        const bool bIsDot3Entry = pDrawEntry->Layer() == LAYER_DOT3;
        if (m_LastSortEntry.m_lValue != pDrawEntry->m_lValue) {
            if (pDrawEntry->Layer() == LAYER_STATIC_SHADOWS || pDrawEntry->Layer() == LAYER_DEST_ALPHA) {
                continue;
            }
            if (pDrawEntry->MaterialType() == MATERIAL_WATER) {
                continue;
            }
            bool bRes;
            if (bIsDot3Entry) {
                ZSortEntry cDrawEntry;
                cDrawEntry.m_pPrimInstViewEntry = pDrawEntry->m_pPrimInstViewEntry;
                cDrawEntry.m_lValue = (pDrawEntry->m_lValue & MIRROR_SORTENTRY_MASK) | MIRROR_SORTENTRY_DOT3;
                bRes = SetupMaterial(pChain, &cDrawEntry);
            } else {
                bRes = SetupMaterial(pChain, pDrawEntry);
            }
            if (!bRes) {
                if (pDrawEntry->MaterialType() == MATERIAL_NONE) {
                    break;
                }
                if (pDrawEntry->MaterialType() != MATERIAL_SPRITES) {
                    continue;
                }
                a += DrawSprites(pChain, pDrawEntry, lNrEntries - a, true, pPlanes, pPlanesLocal);
                continue;
            }
        }
        ZGeomViewEntry *pGeomViewEntry = pDrawEntry->m_pPrimInstViewEntry->m_pGeomViewEntry;
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry);
        const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(pPrimDrawEntryPS2->m_pPrim);
        if (pStrips->lType == PRIMTYPE_WATER_PATCH || pStrips->lType == PRIMTYPE_SCATTER) {
            continue;
        }
        ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
        if (bNoCharsInMirror) {
            if (pStrips->lType == PRIMTYPE_BONE_STRIPS) {
                continue;
            }
            if (pStrips->lType == PRIMTYPE_BONE_VARIANT) {
                continue;
            }
            if (pGeomDrawEntry->Owner()) {
                continue;
            }
        }
        pChain->AddCallPacket(&pPrimDrawEntryPS2->m_Chain[0], 0);
        ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry->DrawEntry());
        uint32 lExNrRegs = 2;
        if (bOverrideFOGColor) {
            lExNrRegs = 3;
        }
        if (pStrips->lType == PRIMTYPE_BONE_STRIPS || pStrips->lType == PRIMTYPE_BONE_VARIANT) {
            pChain->AddRefPacket(&pGeomDrawEntry->m_RootMatrix, 3, MIRROR_VIF_UNPACK_STRIPS_BONE);
            pChain->AddRefPacket(pTransferSetup, 2, MIRROR_VIF_UNPACK_SETUP_BONE);
            pChain->AddRefPacket(pPlanes, 0xa, MIRROR_VIF_UNPACK_PLANES_BONE);
            pChain->BeginCntPacket(static_cast<uint64>(MIRROR_VIF_UNPACK_REGS_BONE | (lExNrRegs << 16)) << 32);
        } else {
            pChain->AddRefPacket(&pGeomDrawEntry->m_RootMatrix, 3, MIRROR_VIF_UNPACK_STRIPS);
            pChain->AddRefPacket(pTransferSetup, 6, MIRROR_VIF_UNPACK_SETUP);
            if (pStrips->lPackType == PRIMPACK_SKY_BACKGROUND) {
                pChain->AddRefPacket(pPlanesNoFar, 0xa, MIRROR_VIF_UNPACK_PLANES);
            } else {
                pChain->AddRefPacket(pPlanes, 0xa, MIRROR_VIF_UNPACK_PLANES);
            }
            pChain->BeginCntPacket(static_cast<uint64>(MIRROR_VIF_UNPACK_REGS | (lExNrRegs << 16)) << 32);
        }
        pChain->AddReg(GS_REG_TEST_1, pPrimDrawEntryPS2->m_Regs[2] | MIRROR_TEST_1_ZDEPTH);
        if (pStrips->lDrawMode & PRIMDRAWMODE_DEST_ALPHA_BLEND) {
            pChain->AddReg(GS_REG_ALPHA_1, MIRROR_ALPHA_1_VALUE);
        } else {
            pChain->AddReg(GS_REG_ALPHA_1, pPrimDrawEntryPS2->m_Regs[4]);
        }
        if (bOverrideFOGColor) {
            pChain->AddReg(GS_REG_FOGCOL, lMirrorFogColor);
        }
        pChain->EndPacket();
        if (!bIsDot3Entry) {
            pChain->AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
        } else {
            const SDot3ChainHeader *pDot3 = reinterpret_cast<const SDot3ChainHeader *>(pPrimInstDrawEntryPS2->m_pDMAChain);
            pChain->AddCallPacket(reinterpret_cast<const void *>(pDot3->lColorsAddress), DOT3_VIF_STMASK);
        }
    }
    AddDrawStripsProgram(pChain, false);
    EndMirror(pChain, pMirrorGeomViewEntry);
    return a - 1;
}

// 0x002aa318: DisplayTempBuffers (1148 bytes)
void DisplayTempBuffers(ZVifChain1 *pChain, uint32 lDesiredMask, const ZPS2Setup *pSetup, uint8 lActiveMirrorGroup) {
    const uint32 lBufferStart = pSetup->GetDrawBufferStart();
    const uint32 lDrawX = pSetup->GetDisplayBufferX();
    const uint32 lDrawY = pSetup->GetDisplayBufferY();
    const uint32 lDepth = pSetup->GetDrawBufferDepth();
    const uint32 lHalfDrawX = lDrawX >> 1;
    const uint32 lTempPage = pSetup->GetTempBufferStart() >> 11;
    const uint32 lDrawXLog2 = Log2RoundUp(lDrawX);
    const uint32 lDrawYLog2 = Log2RoundUp(lDrawY);
    const uint32 lDrawXPow2 = 1 << lDrawXLog2;
    const uint32 lDrawYPow2 = 1 << lDrawYLog2;
    pSetup->CalcDepthMode(lDepth);
    float fU = static_cast<float>(lDrawX) / static_cast<float>(lDrawXPow2);
    float fV = static_cast<float>(lDrawY) / static_cast<float>(lDrawYPow2);
    const uint32 uLeft = (2048 - lHalfDrawX) << 4;
    const uint32 uTop = (2048 - (lDrawY >> 1)) << 4;
    const uint32 uRight = (2048 + lHalfDrawX) << 4;
    const uint32 uBottom = (2048 + (lDrawY >> 1)) << 4;
    const uint32 uWidth = (uRight - uLeft) >> 2;
    const uint32 uHeight = (uBottom - uTop) >> 2;
    const uint32 uStartX = uLeft + uWidth * (lActiveMirrorGroup & 3);
    const uint32 uStartY = uLeft + uHeight * (lActiveMirrorGroup >> 2);
    const uint32 uEndX = uStartX + uWidth;
    const uint32 uEndY = uStartY + uHeight;
    pChain->BeginCntPacket(TEMP_BUFFER_VIF_DIRECT);
    pChain->Add64(TEMP_BUFFER_GIFTAG);
    pChain->Add64(GIF_REG_AD);
    pChain->AddReg(GS_REG_FRAME_1, static_cast<uint64>((lBufferStart >> 11) | ((lDrawX >> 6) << 16) | (pSetup->CalcDepthMode(lDepth) << 24)) | (static_cast<uint64>(0xff000000) << 32));
    pChain->AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
    pChain->AddReg(GS_REG_ZBUF_1, pSetup->GetZBufferReg());
    pChain->AddReg(GS_REG_CLAMP_1, 5);
    pChain->AddReg(GS_REG_TEX0_1, ((static_cast<uint64>(lDrawYLog2) << 30) | (static_cast<uint64>(lDrawXPow2 >> 6) << 14)) | (static_cast<uint64>(lTempPage << 5) | (static_cast<uint64>(lDrawXLog2) << 26)));
    pChain->AddReg(GS_REG_ST, 0);
    pChain->AddReg(GS_REG_RGBAQ, TEMP_BUFFER_RGBAQ);
    pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uStartY) << 16) | static_cast<uint64>(uStartX) | (static_cast<uint64>(0xffffff) << 32));
    pChain->AddReg(GS_REG_ST, (static_cast<uint64>(FloatWord(fV)) << 32) | static_cast<uint64>(FloatWord(fU)));
    pChain->AddReg(GS_REG_RGBAQ, TEMP_BUFFER_RGBAQ);
    pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uEndY) << 16) | static_cast<uint64>(uEndX) | (static_cast<uint64>(0xffffff) << 32));
    pChain->AddReg(GS_REG_FRAME_1, static_cast<uint64>((lBufferStart >> 11) | ((lDrawX >> 6) << 16) | (pSetup->CalcDepthMode(lDepth) << 24)) | (static_cast<uint64>(lDesiredMask) << 32));
    pChain->AddReg(GS_REG_TEXFLUSH, 0);
    pChain->EndPacket();
}

// 0x002aa794: WaterSortCallback (40 bytes)
int WaterSortCallback(const void *a, const void *b) {
    const ZSortEntry *pEntryA = static_cast<const ZSortEntry *>(a);
    const ZSortEntry *pEntryB = static_cast<const ZSortEntry *>(b);
    uint8 lMirrorGroupA = pEntryA->m_pPrimInstViewEntry->m_pGeomViewEntry->DrawEntry()->m_lMirrorGroup;
    uint8 lMirrorGroupB = pEntryB->m_pPrimInstViewEntry->m_pGeomViewEntry->DrawEntry()->m_lMirrorGroup;
    return lMirrorGroupA - lMirrorGroupB;
}

// 0x002aa7bc: ZOldViewPS2::DrawWater (380 bytes)
uint32 ZOldViewPS2::DrawWater(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries) {
    uint32 a;
    uint8 lActiveMirrorGroup;
    bool bHaveMirrorGroups = false;
    if (m_LastSortEntry.m_lValue != pDrawEntries->m_lValue) {
        if (!SetupMaterial(pChain, pDrawEntries)) {
            ZDebugBreak();
        }
        m_LastSortEntry.m_lValue = pDrawEntries->m_lValue;
    }
    for (a = 0; a != lNrEntries; a++) {
        if (pDrawEntries[a].MaterialType() != MATERIAL_WATER) {
            break;
        }
        if (pDrawEntries[a].m_pPrimInstViewEntry->m_pGeomViewEntry->DrawEntry()->m_lMirrorGroup) {
            bHaveMirrorGroups = true;
        }
    }
    if (bHaveMirrorGroups) {
        qsort(const_cast<ZSortEntry *>(pDrawEntries), a, sizeof(ZSortEntry), WaterSortCallback);
    }
    for (a = 0; a != lNrEntries;) {
        const ZSortEntry *pDrawEntry = &pDrawEntries[a];
        if (pDrawEntry->MaterialType() != MATERIAL_WATER) {
            break;
        }
        if (bHaveMirrorGroups) {
            lActiveMirrorGroup = pDrawEntry->m_pPrimInstViewEntry->m_pGeomViewEntry->DrawEntry()->m_lMirrorGroup;
            if (lActiveMirrorGroup) {
                DrawWaterMirrors(pChain, pDrawEntry, lNrEntries - a, lActiveMirrorGroup);
            }
        } else {
            lActiveMirrorGroup = 0;
        }
        a += DrawWaterPatches(pChain, pDrawEntry, lNrEntries - a, lActiveMirrorGroup);
        a++;
    }
    return a - 1;
}

// 0x002aa938: ZOldViewPS2::BeginWaterMirrors (1452 bytes)
void ZOldViewPS2::BeginWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup) {
    uint32 a;
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    const uint32 uStartX = (2048 - (pSetup->GetDrawBufferX() >> 1)) << 4;
    const uint32 uEndX = (2048 + (pSetup->GetDrawBufferX() >> 1)) << 4;
    const uint32 uStartY = (2048 - (pSetup->GetDrawBufferY() >> 1)) << 4;
    const uint32 uEndY = (2048 + (pSetup->GetDrawBufferY() >> 1)) << 4;
    m_bDrawTempBuffer = true;
    const uint32 lMask = g_bDisplayMirrorTextures == 1 ? 0 : 0xffffff;
    bool bAlphaCleared = false;
    for (a = 0; a < lNrEntries; a++) {
        if (pDrawEntries[a].MaterialType() != MATERIAL_WATER) {
            break;
        }
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[a].m_pPrimInstViewEntry);
        ZGeomViewEntryPS2 *pGeomViewEntryPS2 = static_cast<ZGeomViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pGeomViewEntry);
        if (pGeomViewEntryPS2->DrawEntry()->m_lMirrorGroup != lActiveMirrorGroup) {
            break;
        }
        if (!bAlphaCleared) {
            pChain->BeginCntPacket(WATER_MIRROR_VIF_DIRECT_CLEAR);
            pChain->Add64(WATER_MIRROR_GIFTAG_CLEAR);
            pChain->Add64(GIF_REG_AD);
            SetFrameBuffer(pChain, lMask);
            pChain->AddReg(GS_REG_ZBUF_1, pSetup->GetGifRegZBufferDisable());
            pChain->AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
            pChain->AddReg(GS_REG_RGBAQ, WATER_MIRROR_RGBAQ_CLEAR);
            pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uStartY) << 16) | static_cast<uint64>(uStartX));
            pChain->AddReg(GS_REG_RGBAQ, WATER_MIRROR_RGBAQ_CLEAR);
            pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uEndY) << 16) | static_cast<uint64>(uEndX));
            pChain->AddReg(GS_REG_TEST_1, GS_TEST_ZTE_GEQUAL);
            pChain->EndPacket();
            pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
            pChain->AddMicroProgram(VUWaterRender_Begin, VUWaterRender_End, 0);
            pChain->AddRefPacket(0, 0, WATER_MIRROR_VIF_BASE_OFFSET);
            pChain->AddRefPacket(0, 0, VIF_MSCAL_TAG);
            bAlphaCleared = true;
        }
        ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry);
        pChain->AddRefPacket(pCameraViewEntryPS2->m_TransferEyePos, 8, WATER_MIRROR_VIF_UNPACK_CAMERA);
        pChain->AddRefPacket(g_pWaterManager->m_pMirrorGifTags, 4, WATER_MIRROR_VIF_UNPACK_GIFTAGS);
        pChain->AddCallPacket(static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry())->m_pDMAChain, 0);
        pChain->BeginCntPacket(WATER_MIRROR_VIF_UNPACK_SETUP);
        static const ZQuadFloats vScale = { { 1.0f, 1.0f, 1.0f, 1.0f } };
        pChain->Add128(vScale.lQuad);
        pChain->Add128(0);
        pChain->Add32(0x20);
        pChain->Add32(0);
        pChain->Add32(0);
        pChain->Add32(0);
        pChain->EndPacket();
        pChain->AddRefPacket(0, 0, WATER_MIRROR_VIF_MSCAL_DRAW);
    }
    if (bAlphaCleared) {
        pChain->BeginCntPacket(WATER_MIRROR_VIF_DIRECT_RESTORE);
        pChain->Add64(WATER_MIRROR_GIFTAG_RESTORE);
        pChain->Add64(GIF_REG_AD);
        pChain->AddReg(GS_REG_ZBUF_1, pSetup->GetGifRegZBufferEnable());
        pChain->AddReg(GS_REG_TEST_1, 0x3c000);
        pChain->AddReg(GS_REG_RGBAQ, WATER_MIRROR_RGBAQ_RESTORE);
        pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uStartY) << 16) | static_cast<uint64>(uStartX));
        pChain->AddReg(GS_REG_RGBAQ, WATER_MIRROR_RGBAQ_RESTORE);
        pChain->AddReg(GS_REG_XYZ2, (static_cast<uint64>(uEndY) << 16) | static_cast<uint64>(uEndX));
        SetFrameBuffer(pChain, 0xff000000);
        pChain->EndPacket();
    }
}

// 0x002aaee4: ZOldViewPS2::EndWaterMirrors (16 bytes)
void ZOldViewPS2::EndWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup) {
    m_bDrawTempBuffer = false;
}

// 0x002aaef4: ZOldViewPS2::DrawWaterMirrors (520 bytes)
void ZOldViewPS2::DrawWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup) {
    const uint32 lCount = g_pWaterManager->m_pMirrorStartIndices.TotalNrEntries();
    if (lCount == 0) {
        return;
    }
    const ZSortEntry *pSortEntries = m_pCurrentDrawSortList->Entries();
    uint32 lNrSortEntries = m_pCurrentDrawSortList->EntriesEnd() - pSortEntries;
    for (uint32 a = 0; a < lCount; a++) {
        const uint32 lMirrorStartIndex = g_pWaterManager->m_pMirrorStartIndices.m_Array[a];
        const ZSortEntry *pMirrorEntry = &pSortEntries[lMirrorStartIndex];
        ZOldDrawIdListMirrorGroup *pMirrorGroup = static_cast<ZOldDrawIdListMirrorGroup *>(FindDrawIdList(pMirrorEntry->SubListId()));
        if (pMirrorGroup->GetGroupId() == lActiveMirrorGroup) {
            m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
            g_pWaterManager->m_pMirrorStartIndices.RemoveAt(a);
            ZCameraViewEntry *pCameraViewEntry = pMirrorEntry->m_pPrimInstViewEntry->m_pGeomViewEntry->m_pCameraViewEntry;
            BeginWaterMirrors(pChain, pDrawEntries, lNrEntries, lActiveMirrorGroup);
            DrawMirrors(pChain, pCameraViewEntry, pMirrorEntry, lNrSortEntries - lMirrorStartIndex);
            EndWaterMirrors(pChain, pDrawEntries, lNrEntries, lActiveMirrorGroup);
            break;
        }
    }
    if (g_bDisplayMirrorTextures) {
        DisplayTempBuffers(pChain, m_lRGBAMask, &m_pRenderDraw->m_Setup, lActiveMirrorGroup - 1);
    }
}

// 0x002ab0fc: ZOldViewPS2::DrawWaterPatches (204 bytes)
uint32 ZOldViewPS2::DrawWaterPatches(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup) {
    uint32 lNrDrawn = 0;
    m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    SetupMaterial(pChain, pDrawEntries);
    for (; lNrDrawn != lNrEntries; lNrDrawn++) {
        if (pDrawEntries[lNrDrawn].MaterialType() != MATERIAL_WATER) {
            break;
        }
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[lNrDrawn].m_pPrimInstViewEntry);
        if (pPrimInstViewEntryPS2->m_pGeomViewEntry->DrawEntry()->m_lMirrorGroup != lActiveMirrorGroup) {
            break;
        }
        pChain->AddTransferTag(DMATAG_CALL, pPrimInstViewEntryPS2->m_Chain, 0);
    }
    return lNrDrawn - 1;
}

static const uint64 VIF_OFFSET_BASE_BONE = 0x03000000020001c0;
static const uint64 WATER_VIF_BASE_OFFSET = 0x020001d903000000;
static const uint64 WATER_COPY_GIFTAG = 0x110f40000000800e;
static const uint64 WATER_SETUP_GIFTAG = 0x110b400000008011;
static const uint64 WATER_COPY_RGBAQ = 0x3f80000080808080;

// 0x002ab1c8: ZOldViewPS2::SetupMaterial (3412 bytes)
bool ZOldViewPS2::SetupMaterial(ZVifChain1 *pChain, const ZSortEntry *pDrawEntry) {
    if (m_LastSortEntry.m_lValue == pDrawEntry->m_lValue) {
        return true;
    }
    if (pDrawEntry->MaterialType() == MATERIAL_NONE || pDrawEntry->CameraPriority() == MATERIAL_NONE) {
        return false;
    }
    ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry);
    if (m_LastSortEntry.CameraPriority() != pDrawEntry->CameraPriority()) {
        Clear(pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry);
        m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
    }
    if (m_LastSortEntry.MaterialType() != pDrawEntry->MaterialType()) {
        switch (pDrawEntry->MaterialType()) {
        case PRIMTYPE_WIRE_STRIPS:
        case PRIMTYPE_SPLINES:
            pChain->AddMicroProgram(VLineClip_Begin, VLineClip_End, 0);
            pChain->AddRefPacket(0, 0, VIF_OFFSET_BASE);
            pChain->AddRefPacket(0, 0, VIF_MSCAL_ZERO);
            break;
        case PRIMTYPE_STRIPS:
            AddDrawStripsProgram(pChain, true);
            break;
        case MATERIAL_NORMAL_MAP:
            return true;
        case MATERIAL_ARRAYS:
        case PRIMTYPE_BONE_VARIANT:
            pChain->AddMicroProgram(VColClipBone_Begin, VColClipBone_End, 0);
            pChain->AddRefPacket(0, 0, VIF_OFFSET_BASE_BONE);
            pChain->AddRefPacket(0, 0, VIF_MSCAL_ZERO);
            break;
        case PRIMTYPE_SHADOW_MESH:
            break;
        case MATERIAL_POST_EFFECT_FIXUP: {
            if (!m_pPostFilter) {
                return false;
            }
            ZCameraViewEntry *pCameraViewEntry = pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry;
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_lCurrentTextureCount = m_lTextureCount;
            static_cast<ZPostFilterPS2 *>(m_pPostFilter)->m_pChain = pChain;
            m_pPostFilter->Update(this);
            TextureSync(pChain);
            if (pCameraViewEntry->Camera()->CameraCon & CAMERA_FULL_VIEWPORT) {
                FillCameraViewBorder(pCameraViewEntry);
            }
            m_bDrawAlphaZero = false;
            m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
            static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_lCurrentTextureCount = m_lTextureCount;
            return false;
        }
        case MATERIAL_RAIN_SPLASH:
            if (CountRainSplashesRooms()) {
                DrawRainSplashes();
                DrawRainSplashesFinalize();
                m_bDrawAlphaZero = false;
                TextureSync(pChain);
                m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
                static_cast<ZOldDrawPS2 *>(m_pDrawBase)->m_lCurrentTextureCount = m_lTextureCount;
            } else {
                m_lNrTotalVisiSplashTriangles = 0;
                m_lNrTotalSplashTriChecked = 0;
            }
        case MATERIAL_SPRITES:
            return false;
        case MATERIAL_SEAMS_FIXUP:
            DrawSeamsLayerFixup(pChain);
            TextureSync(pChain);
            m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
            return false;
        case PRIMTYPE_SCATTER:
            pChain->AddMicroProgram(VU_GrassDraw_CodeStart, VU_GrassDraw_CodeEnd, 0);
            break;
        case MATERIAL_WATER: {
            const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
            pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
            ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry);
            uint32 lDrawPage = pSetup->GetDrawBufferPage();
            uint32 lTmpPage = pSetup->GetTempBufferPage();
            const uint32 uDispOffsX = (2048 - (pSetup->GetDisplayBufferX() >> 1)) << 4;
            const uint32 uDispOffsY = (2048 - (pSetup->GetDisplayBufferY() >> 1)) << 4;
            const uint32 lDisplayX = pSetup->GetDisplayBufferX();
            const uint32 lDisplayY = pSetup->GetDisplayBufferY();
            const uint32 lDrawXLog2 = Log2RoundUp(lDisplayX);
            const uint32 lDrawYLog2 = Log2RoundUp(lDisplayY);
            const uint32 lDrawXPow2 = 1 << lDrawXLog2;
            const uint32 lDrawYPow2 = 1 << lDrawYLog2;
            const uint32 lDrawPSM = pSetup->CalcDepthMode(pSetup->GetDrawBufferDepth());
            float fMaxS = static_cast<float>(lDisplayX) / static_cast<float>(lDrawXPow2);
            float fMaxT = static_cast<float>(lDisplayY) / static_cast<float>(lDrawYPow2);
            uint64 u64SCREEN = (static_cast<uint64>(lDrawYLog2) << 30) | (static_cast<uint64>(lDrawXLog2) << 26) | (static_cast<uint64>(lDrawXPow2 >> 6) << 14) | static_cast<uint64>(lDrawPage << 5);
            uint64 u64TMPBUF = (static_cast<uint64>(lDrawYLog2) << 30) | (static_cast<uint64>(lDrawXLog2) << 26) | (static_cast<uint64>(lDrawXPow2 >> 6) << 14) | static_cast<uint64>(lTmpPage << 5);
            const uint32 lWidth = lDisplayX;
            const uint32 lHeight = lDisplayY;
            const uint32 uOffsX = (2048 - (lWidth >> 1)) << 4;
            const uint32 uOffsY = (2048 - (lHeight >> 1)) << 4;
            {
                uint32 uMirrorEndX = (2048 + (lWidth >> 1)) << 4;
                uint32 uMirrorEndY = 2048 << 4;
                pChain->BeginCntPacket(0);
                pChain->Add64(0);
                pChain->Add64(ZDMAChain::RegisterField(VIFCODE_DIRECT | 15, 32) | VIFCODE_FLUSHA);
                pChain->Add64(WATER_COPY_GIFTAG);
                pChain->Add64(GIF_REG_AD);
                pChain->Add64(GS_TEST_ZTE_ALWAYS);
                pChain->Add64(GS_REG_TEST_2);
                pChain->Add64((static_cast<uint64>(lDrawXPow2 >> 6) << 16) | lTmpPage);
                pChain->Add64(GS_REG_FRAME_2);
                pChain->Add64((static_cast<uint64>(uOffsY) << 32) | uOffsX);
                pChain->Add64(GS_REG_XYOFFSET_2);
                pChain->Add64((static_cast<uint64>((lHeight >> 1) - 1) << 48) | (static_cast<uint64>(lWidth - 1) << 16));
                pChain->Add64(GS_REG_SCISSOR_2);
                pChain->Add64(pSetup->GetGifRegZBufferDisable());
                pChain->Add64(GS_REG_ZBUF_2);
                pChain->Add64(5);
                pChain->Add64(GS_REG_CLAMP_2);
                pChain->Add64(u64TMPBUF);
                pChain->Add64(GS_REG_TEX0_2);
                pChain->Add64(0);
                pChain->Add64(GS_REG_ST);
                pChain->Add64(WATER_COPY_RGBAQ);
                pChain->Add64(GS_REG_RGBAQ);
                pChain->Add64((static_cast<uint64>(uOffsY) << 16) | uOffsX);
                pChain->Add64(GS_REG_XYZ2);
                pChain->Add64((static_cast<uint64>(FloatWord(fMaxT)) << 32) | FloatWord(fMaxS));
                pChain->Add64(GS_REG_ST);
                pChain->Add64(WATER_COPY_RGBAQ);
                pChain->Add64(GS_REG_RGBAQ);
                pChain->Add64((static_cast<uint64>(uMirrorEndY) << 16) | uMirrorEndX);
                pChain->Add64(GS_REG_XYZ2);
                pChain->Add64(0);
                pChain->Add64(GS_REG_TEXFLUSH);
                pChain->EndPacket();
            }
            {
                uint32 uRefrEndX = (2048 + (lWidth >> 1)) << 4;
                uint32 uRefrEndY = (2048 + (lHeight >> 1)) << 4;
                pChain->BeginCntPacket(0);
                pChain->Add64(0);
                pChain->Add64(ZDMAChain::RegisterField(VIFCODE_DIRECT | 15, 32) | VIFCODE_FLUSHA);
                pChain->Add64(WATER_COPY_GIFTAG);
                pChain->Add64(GIF_REG_AD);
                pChain->Add64(GS_TEST_ZTE_ALWAYS);
                pChain->Add64(GS_REG_TEST_2);
                pChain->Add64((static_cast<uint64>(lDrawXPow2 >> 6) << 16) | lTmpPage);
                pChain->Add64(GS_REG_FRAME_2);
                pChain->Add64((static_cast<uint64>(uOffsY) << 32) | uOffsX);
                pChain->Add64(GS_REG_XYOFFSET_2);
                pChain->Add64((static_cast<uint64>(lHeight - 1) << 48) | (static_cast<uint64>((lHeight >> 1) + 1) << 32) | (static_cast<uint64>(lWidth - 1) << 16));
                pChain->Add64(GS_REG_SCISSOR_2);
                pChain->Add64(pSetup->GetGifRegZBufferDisable());
                pChain->Add64(GS_REG_ZBUF_2);
                pChain->Add64(5);
                pChain->Add64(GS_REG_CLAMP_2);
                pChain->Add64(u64SCREEN);
                pChain->Add64(GS_REG_TEX0_2);
                pChain->Add64(0);
                pChain->Add64(GS_REG_ST);
                pChain->Add64(WATER_COPY_RGBAQ);
                pChain->Add64(GS_REG_RGBAQ);
                pChain->Add64(ZDMAChain::RegisterField(2048 << 4, 16) | uOffsX);
                pChain->Add64(GS_REG_XYZ2);
                pChain->Add64((static_cast<uint64>(FloatWord(fMaxT)) << 32) | FloatWord(fMaxS));
                pChain->Add64(GS_REG_ST);
                pChain->Add64(WATER_COPY_RGBAQ);
                pChain->Add64(GS_REG_RGBAQ);
                pChain->Add64((static_cast<uint64>(uRefrEndY) << 16) | uRefrEndX);
                pChain->Add64(GS_REG_XYZ2);
                pChain->Add64(0);
                pChain->Add64(GS_REG_TEXFLUSH);
                pChain->EndPacket();
            }
            pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
            pChain->AddMicroProgram(VUWaterRender_Begin, VUWaterRender_End, 0);
            pChain->AddRefPacket(0, 0, WATER_VIF_BASE_OFFSET);
            pChain->AddRefPacket(0, 0, VIF_MSCAL_ZERO);
            pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
            pChain->BeginCntPacket(0);
            pChain->Add64(0);
            pChain->Add64(ZDMAChain::RegisterField(VIFCODE_DIRECT | 18, 32) | VIFCODE_FLUSHA);
            pChain->Add64(WATER_SETUP_GIFTAG);
            pChain->Add64(GIF_REG_AD);
            SetFrameBuffer(pChain, m_lRGBAMask);
            pChain->Add64((static_cast<uint64>(lDrawPSM) << 24) | (static_cast<uint64>(lDrawXPow2 >> 6) << 16) | lDrawPage);
            pChain->Add64(GS_REG_FRAME_2);
            pChain->Add64((static_cast<uint64>(uDispOffsY) << 32) | uDispOffsX);
            pChain->Add64(GS_REG_XYOFFSET_2);
            pChain->Add64((static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[3]) << 48) | (static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[2]) << 32) | (static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[1]) << 16) | static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[0]));
            pChain->Add64(GS_REG_SCISSOR_2);
            pChain->Add64(pSetup->GetGifRegZBufferDisable());
            pChain->Add64(GS_REG_ZBUF_2);
            pChain->Add64(pSetup->GetGifRegZBufferEnable());
            pChain->Add64(GS_REG_ZBUF_1);
            pChain->Add64(GS_TEST_ZTE_GEQUAL);
            pChain->Add64(GS_REG_TEST_1);
            pChain->Add64(u64TMPBUF);
            pChain->Add64(GS_REG_TEX0_2);
            pChain->Add64(u64TMPBUF);
            pChain->Add64(GS_REG_TEX0_1);
            pChain->Add64(0x60);
            pChain->Add64(GS_REG_TEX1_2);
            pChain->Add64(1);
            pChain->Add64(GS_REG_ALPHA_2);
            pChain->Add64(0xa);
            pChain->Add64(GS_REG_ALPHA_1);
            pChain->Add64(GS_TEST_ZTE_GEQUAL);
            pChain->Add64(GS_REG_TEST_2);
            pChain->Add64(GS_TEST_ZTE_GEQUAL);
            pChain->Add64(GS_REG_TEST_1);
            if (g_bUseTrueReflections) {
                pChain->Add64((static_cast<uint64>((lHeight >> 1) - 1) << 34) | (static_cast<uint64>(lWidth - 1) << 14) | (2 << 2) | 2);
            } else {
                pChain->Add64(0);
            }
            pChain->Add64(GS_REG_CLAMP_1);
            pChain->Add64((static_cast<uint64>(lHeight - 1) << 34) | (static_cast<uint64>((lHeight >> 1) + 1) << 24) | (static_cast<uint64>(lWidth - 1) << 14) | (2 << 2) | 2);
            pChain->Add64(GS_REG_CLAMP_2);
            pChain->EndPacket();
            break;
        }
        default:
            ZDebugBreak();
            break;
        }
    }
    if (pDrawEntry->MaterialType() == MATERIAL_SPRITES) {
        return false;
    }
    SetTexture(pChain, pDrawEntry);
    m_LastSortEntry.m_lValue = pDrawEntry->m_lValue;
    return !pPrimInstViewEntryPS2->HasDrawUpdate();
}

// 0x002abf1c: ZOldViewPS2::SetTexture (592 bytes)
void ZOldViewPS2::SetTexture(ZVifChain1 *pChain, const ZSortEntry *pDrawEntry) {
    if (m_LastSortEntry.Texture() == pDrawEntry->Texture()) {
        return;
    }
    ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry);
    ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntryPS2->m_pDrawEntry)->TextureDrawEntry());
    if (!pTextureDrawEntryPS2) {
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(TEXTURE_VIF_UNTEXTURED);
        m_pCurrentTextureSetup = 0;
        return;
    }
    m_pCurrentTextureSetup = &pTextureDrawEntryPS2->m_Setup[m_lTextureCount++ & 1];
    pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
    m_pRenderDraw->m_pGifTextureChain->AddCallPacket(m_pCurrentTextureSetup, 0);
    switch (pDrawEntry->MaterialType()) {
    case PRIMTYPE_STRIPS:
    case PRIMTYPE_STRIPS_DOT3:
        pChain->AddRefPacket(m_pCurrentTextureSetup->m_Attrips, 7, TEXTURE_VIF_UNPACK_ATTRIBS);
        break;
    case PRIMTYPE_BONE_STRIPS:
    case PRIMTYPE_BONE_VARIANT:
        pChain->AddRefPacket(m_pCurrentTextureSetup->m_GifSetRegs, 6, TEXTURE_VIF_UNPACK_REGS);
        break;
    case PRIMTYPE_SCATTER:
        pChain->AddRefPacket(m_pCurrentTextureSetup->m_GifSetRegs, 6, TEXTURE_VIF_UNPACK_REGS_BASE);
        break;
    case PRIMTYPE_SHADOW_MESH:
    case PRIMTYPE_WATER_PATCH:
        pChain->AddRefPacket(m_pCurrentTextureSetup->m_GifSetRegs, 6, TEXTURE_VIF_UNPACK_REGS_TOPS);
        break;
    default:
        ZDebugBreak();
        break;
    }
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(TEXTURE_VIF_TEXTURED);
}

// 0x002ac16c: ZOldViewPS2::TextureSync (236 bytes)
void ZOldViewPS2::TextureSync(ZVifChain1 *pChain) {
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(VIF_FLUSH_DIRECT_2);
    pChain->Add64(GIFTAG_ONE_AD);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
    pChain->AddMicroProgramTag(DMATAG_REF | TEXTURE_SYNC_QWORDS, &uTexSync[4], VIF_STCYCL_1_1);
    m_pRenderDraw->m_pGifTextureChain->AddMicroProgramTag(DMATAG_CALL, g_DummyTextureChain, 0);
}

// 0x002ac258: ZOldViewPS2::DrawArrays (688 bytes)
uint32 ZOldViewPS2::DrawArrays(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries) {
    uint32 a;
    zmath::vset(g_BoundingBox, 0.0f, 0.0f, 0.0f);
    zmath::vset(g_BoundingBox + 4, 200.0f, 200.0f, 200.0f);
    for (a = 0; a != lNrEntries; a++) {
        if (!(pDrawEntries[a].m_pPrimInstViewEntry->m_lControl & PRIMINST_CONTROL_ARRAY)) {
            break;
        }
        if (pDrawEntries[a].MaterialType() == MATERIAL_SPRITES) {
            break;
        }
        SetupMaterial(pChain, &pDrawEntries[a]);
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntries[a].m_pPrimInstViewEntry);
        const SBonesArray *pBonesArray = pPrimInstViewEntryPS2->m_pBonesArray;
        const SBonesArray::SInstance *pInstances = pBonesArray->pInstances;
        ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry);
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry()->m_pPrimDrawEntry);
        const SPrimBoneStripsPS2 *pStrips = static_cast<const SPrimBoneStripsPS2 *>(pPrimDrawEntryPS2->m_pPrim);
        const uint32 *pCopyBones = reinterpret_cast<const uint32 *>(ResolvePrim(pStrips->lCopyBones));
        uint32 lNrBones = pCopyBones[0];
        uint32 lCopyOffset = pCopyBones[1];
        for (uint32 b = 0; b != pBonesArray->lNumInstances; b++) {
            pChain->AddRefPacket(pInstances, 3, ARRAY_VIF_UNPACK_MATRIX);
            pChain->AddRefPacket(pCameraViewEntryPS2->m_Setup, 2, ARRAY_VIF_UNPACK_SETUP);
            pChain->AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanes, 10, ARRAY_VIF_UNPACK_PLANES);
            pChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
            pChain->AddRefPacket(pInstances->pLightInfo, sizeof(*pInstances->pLightInfo) / sizeof(uint128), ARRAY_VIF_UNPACK_LIGHTS);
            pChain->AddRefPacket(g_BoundingBox, 2, ARRAY_VIF_UNPACK_BOUNDS);
            pChain->AddRefPacket(0, 0, ARRAY_VIF_MSCAL_BONES);
            pChain->AddRefPacket(pInstances->pBones + ((lCopyOffset * 3) >> 2), (lNrBones * 3) >> 2, (static_cast<uint64>((lNrBones << 16) | VIFCODE_UNPACK_ARRAY_BONES) << 32) | VIF_STCYCL_1_1);
            pChain->AddCallPacket(static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry())->m_pDMAChain + 16, 0);
            pInstances++;
        }
    }
    return a - 1;
}

static const uint32 SPRITE_MIN_FREE_QUADS = 0x140;
static const uint64 SPRITE_VIF_BASE_OFFSET_PARTICLE = 0x020001ef03000000;
static const uint64 SPRITE_VIF_UNPACK_REGS_PARTICLE = 0x6c05801801000101;
static const uint64 SPRITE_VIF_UNPACK_REGS = 0x6c05001b01000101;
static const uint64 SPRITE_VIF_UNPACK_TEST_PARTICLE = 0x6c01801300000000;
static const uint64 SPRITE_VIF_UNPACK_TEST = 0x6c01001600000000;
static const uint64 SPRITE_VIF_UNPACK_GIFTAG = 0x6c01000801000101;
static const uint64 SPRITE_VIF_UNPACK_CHILD_REGS = 0x6c05001600000000;
static const uint64 SPRITE_VIF_UNPACK_CHILD_TEXTURE_REGS = 0x6c0a001600000000;
static const uint64 GIFTAG_TWO_AD = GIFTAG_ONE_REG_EOP | 2;
static const uint64 SPRITE_TEST_DEST_ALPHA = 0xc000;
static const uint64 SPRITE_CHILD_TEST = 0x30003;
static const uint64 SPRITE_CHILD_ALPHA = static_cast<uint64>(0x80) << 32 | 0xa8;
static const uint64 SPRITE_CHILD_TEXTURE_ALPHA = static_cast<uint64>(0x80) << 32 | 0x54;
static const uint64 SPRITE_CHILD_ZBUF_MASKED = static_cast<uint64>(1) << 32;
static const uint64 SPRITE_CHILD_TEX0 = static_cast<uint64>(1) << 34 | static_cast<uint64>(8) << 14;
static const uint32 SPRITE_CHILD_FRAME_MASK = 0xffffff;
static const uint64 SPRITE_CHILD_TEX1_LINEAR_MAG = 0x20;

// 0x002ac508: ZOldViewPS2::DrawSprites (3764 bytes)
uint32 ZOldViewPS2::DrawSprites(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries, bool bDestinationAlphaTest, void *pTransferMatrixAndPlanes, void *pTransferMatrixAndPlanesLocal) {
    if (pChain->GetAvailSize() < SPRITE_MIN_FREE_QUADS) {
        return 0;
    }
    ZGifChain *pGifTextureChain = m_pRenderDraw->m_pGifTextureChain;
    TextureSync(pChain);
    pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
    pChain->AddMicroProgram(SnowDraw_Begin, SnowDraw_End, 0);
    uint32 lIdListIndex = pDrawEntries->SubListId();
    uint32 a;
    for (a = 0; a != lNrEntries; a++) {
        const ZSortEntry *pDrawEntry = &pDrawEntries[a];
        if (pDrawEntry->MaterialType() != MATERIAL_SPRITES) {
            break;
        }
        ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry);
        ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry()->m_pPrimDrawEntry);
        const SPrimSpritesArray *pPrimSprites = static_cast<const SPrimSpritesArray *>(pPrimDrawEntryPS2->m_pPrim);
        ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry()->TextureDrawEntry());
        ZOldViewBase *pChildViewBase = 0;
        if (pPrimDrawEntryPS2->m_lChildViewId) {
            if (bDestinationAlphaTest) {
                ZDebugBreak();
            }
            if (pPrimSprites->lSpriteType == SPRITETYPE_ARRAY_PARTICLE) {
                ZDebugBreak();
            }
            pChildViewBase = static_cast<ZOldViewBase *>(m_pDrawBase->FindView(pPrimDrawEntryPS2->m_lChildViewId));
            pChildViewBase->Draw();
            pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
            pChain->AddMicroProgram(SnowDraw_Begin, SnowDraw_End, 0);
            m_LastSortEntry.m_lValue = INVALID_SORT_KEY;
        }
        if (m_LastSortEntry.m_lValue != pDrawEntry->m_lValue) {
            if (pDrawEntry->SubListId() != lIdListIndex) {
                break;
            }
            if (pDrawEntry->MaterialType() != MATERIAL_SPRITES) {
                break;
            }
            if (pDrawEntry->CameraPriority() == MATERIAL_NONE) {
                continue;
            }
            if (m_LastSortEntry.CameraPriority() != pDrawEntry->CameraPriority()) {
                Clear(pPrimInstViewEntryPS2->m_pGeomViewEntry->m_pCameraViewEntry);
            }
            m_LastSortEntry.m_lValue = pDrawEntry->m_lValue;
            if (!pTextureDrawEntryPS2) {
                m_pCurrentTextureSetup = 0;
            } else {
                pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
                pChain->Add64(GIFTAG_ONE_AD);
                pChain->Add64(GIF_REG_AD);
                pChain->AddReg(GS_REG_TEXFLUSH, 0);
                pChain->EndPacket();
                m_pCurrentTextureSetup = &pTextureDrawEntryPS2->m_Setup[m_lTextureCount++ & 1];
                pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
                pGifTextureChain->AddCallPacket(m_pCurrentTextureSetup, 0);
            }
        }
        pChain->AddRefPacket(0, 0, VIF_FLUSH_TAG);
        if (pPrimSprites->lSpriteType == SPRITETYPE_ARRAY_PARTICLE) {
            pChain->AddRefPacket(0, 0, SPRITE_VIF_BASE_OFFSET_PARTICLE);
            pChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
            pChain->AddRefPacket(&m_pCurrentTextureSetup->m_GifSetRegs[2], 5, SPRITE_VIF_UNPACK_REGS_PARTICLE);
            if (bDestinationAlphaTest) {
                pChain->BeginCntPacket(SPRITE_VIF_UNPACK_TEST_PARTICLE);
                pChain->AddReg(GS_REG_TEST_1, pPrimDrawEntryPS2->m_Regs[2] | SPRITE_TEST_DEST_ALPHA);
                pChain->EndPacket();
            }
        } else {
            pChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
            pChain->AddRefPacket(&m_pCurrentTextureSetup->m_GifSetRegs[2], 5, SPRITE_VIF_UNPACK_REGS);
            if (bDestinationAlphaTest) {
                pChain->BeginCntPacket(SPRITE_VIF_UNPACK_TEST);
                pChain->AddReg(GS_REG_TEST_1, pPrimDrawEntryPS2->m_Regs[2] | SPRITE_TEST_DEST_ALPHA);
                pChain->EndPacket();
            }
        }
        if (pChildViewBase) {
            if (pPrimSprites->lSpriteType != SPRITETYPE_ARRAY_RAW) {
                ZDebugBreak();
            }
            uint64 GifTags[4];
            const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
            pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
            pChain->Add64(GIFTAG_TWO_AD);
            pChain->Add64(GIF_REG_AD);
            SetFrameBuffer(pChain, SPRITE_CHILD_FRAME_MASK);
            pChain->EndPacket();
            pChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
            memcpy(GifTags, pSetup->m_GifTagStrip, sizeof(pSetup->m_GifTagStrip));
            pChain->BeginCntPacket(SPRITE_VIF_UNPACK_GIFTAG);
            pChain->AddData128(GifTags, 1);
            pChain->EndPacket();
            pChain->BeginCntPacket(SPRITE_VIF_UNPACK_CHILD_REGS);
            pChain->AddReg(GS_REG_TEST_1, SPRITE_CHILD_TEST);
            pChain->AddReg(GS_REG_ALPHA_1, SPRITE_CHILD_ALPHA);
            pChain->AddReg(GS_REG_FOGCOL, 0);
            pChain->AddReg(GS_REG_ZBUF_1, SPRITE_CHILD_ZBUF_MASKED);
            pChain->AddReg(GS_REG_CLAMP_1, 0);
            pChain->EndPacket();
            pChain->AddCallPacket(pPrimInstViewEntryPS2->m_Chain, 0);
            DrawSpritesArrayRaw(pChain, pPrimInstViewEntryPS2->m_pSpriteArray);
            pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
            pChain->Add64(GIFTAG_TWO_AD);
            pChain->Add64(GIF_REG_AD);
            SetFrameBuffer(pChain, m_lRGBAMask);
            pChain->EndPacket();
            const uint32 lTempBufferStart = pSetup->GetTempBufferStart();
            pChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
            const uint32 *pViewPort = pChildViewBase->Viewport();
            uint32 lSizeX = pViewPort[2] - pViewPort[0];
            uint32 lSizeY = pViewPort[3] - pViewPort[1];
            uint32 lShiftX = Log2Ceil(lSizeX);
            uint32 lShiftY = Log2Ceil(lSizeY);
            pChain->BeginCntPacket(SPRITE_VIF_UNPACK_CHILD_TEXTURE_REGS);
            pChain->AddReg(GS_REG_TEST_1, GS_TEST_NO_ALPHA);
            pChain->AddReg(GS_REG_ALPHA_1, SPRITE_CHILD_TEXTURE_ALPHA);
            pChain->AddReg(GS_REG_FOGCOL, 0);
            pChain->AddReg(GS_REG_ZBUF_1, SPRITE_CHILD_ZBUF_MASKED);
            pChain->AddReg(GS_REG_CLAMP_1, 0);
            pChain->AddReg(GS_REG_TEX0_1, ZDMAChain::RegisterField(lShiftY, 30) | ZDMAChain::RegisterField(lShiftX, 26) | SPRITE_CHILD_TEX0 | ZDMAChain::RegisterField(lTempBufferStart >> 6, 0));
            pChain->AddReg(GS_REG_TEX1_1, SPRITE_CHILD_TEX1_LINEAR_MAG);
            pChain->AddReg(GS_REG_MIPTBP1_1, 0);
            pChain->AddReg(GS_REG_MIPTBP2_1, 0);
            pChain->AddReg(GS_REG_TEXFLUSH, 0);
            pChain->EndPacket();
            memcpy(GifTags, pSetup->m_GifTagStripAlpha, sizeof(pSetup->m_GifTagStripAlpha));
            pChain->BeginCntPacket(SPRITE_VIF_UNPACK_GIFTAG);
            pChain->AddData128(GifTags, 1);
            pChain->EndPacket();
            pChain->AddCallPacket(pPrimInstViewEntryPS2->m_Chain, 0);
            DrawSpritesArrayRaw(pChain, pPrimInstViewEntryPS2->m_pSpriteArray);
        } else {
            if (bDestinationAlphaTest) {
                ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pDrawEntry->m_pPrimInstViewEntry->m_pGeomViewEntry->m_pCameraViewEntry);
                uint32 lMSCallInit = CreateSpriteCameraChain(pChain, pPrimInstViewEntryPS2, pCameraViewEntryPS2, pTransferMatrixAndPlanes, pTransferMatrixAndPlanesLocal);
                if (lMSCallInit) {
                    pChain->BeginCntPacket((static_cast<uint64>(lMSCallInit | VIFCODE_MSCAL) << 32) | VIFCODE_FLUSH);
                    pChain->EndPacket();
                }
            } else {
                pChain->AddCallPacket(pPrimInstViewEntryPS2->m_Chain, 0);
            }
            uint32 lRequestedMask = pPrimInstViewEntryPS2->m_pSpriteArray->lDrawMask;
            const bool bMaskSwitch = lRequestedMask != m_lRGBAMask && lRequestedMask != 0;
            if (bMaskSwitch) {
                const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
                pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
                pChain->Add64(GIFTAG_ONE_AD);
                pChain->Add64(GIF_REG_AD);
                pChain->AddReg(GS_REG_FRAME_1, pSetup->GetDrawFrameReg(ZDMAChain::RegisterField(lRequestedMask, 32)));
                pChain->EndPacket();
            }
            switch (pPrimSprites->lSpriteType) {
            case SPRITETYPE_ARRAY:
                DrawSpritesArray(pChain, pPrimInstViewEntryPS2->m_pSpriteArray, pPrimSprites->lTextureId != 0);
                break;
            case SPRITETYPE_ARRAY_UV:
                DrawSpritesArrayUV(pChain, pPrimInstViewEntryPS2->m_pSpriteArray);
                break;
            case SPRITETYPE_ARRAY_RAW:
                DrawSpritesArrayRaw(pChain, pPrimInstViewEntryPS2->m_pSpriteArray);
                break;
            case SPRITETYPE_ARRAY_BOX:
                DrawSpritesBox(pChain, static_cast<const SSpriteArrayBox *>(pPrimInstViewEntryPS2->m_pSpriteArray));
                break;
            case SPRITETYPE_ARRAY_BOX_SCALE:
                DrawSpritesBoxScale(pChain, static_cast<const SSpriteArrayBox *>(pPrimInstViewEntryPS2->m_pSpriteArray));
                break;
            case SPRITETYPE_ARRAY_PARTICLE:
                DrawSpritesParticles(pChain, pPrimInstViewEntryPS2);
                break;
            default:
                ZDebugBreak();
                break;
            }
            if (bMaskSwitch) {
                const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
                pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
                pChain->Add64(GIFTAG_ONE_AD);
                pChain->Add64(GIF_REG_AD);
                pChain->AddReg(GS_REG_FRAME_1, pSetup->GetDrawFrameReg(ZDMAChain::RegisterField(m_lRGBAMask, 32)));
                pChain->EndPacket();
            }
        }
    }
    return a - 1;
}

// 0x002ad3bc: ZOldViewPS2::CreateSpriteCameraChain (676 bytes)
uint32 ZOldViewPS2::CreateSpriteCameraChain(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2, ZCameraViewEntryPS2 *pCameraViewEntryPS2, void *pTransferMatrixAndPlanes, void *pTransferMatrixAndPlanesLocal) {
    ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntryPS2->m_pDrawEntry)->m_pPrimDrawEntry);
    ZOverrideMatrix *pMatrix = static_cast<ZOverrideMatrix *>(pPrimInstViewEntryPS2->m_pOverrideMatrix);
    const SPrimSpritesArray *pSprites = static_cast<const SPrimSpritesArray *>(pPrimDrawEntryPS2->m_pPrim);
    uint32 lMSCallInit = 0;
    pChain->AddMicroProgramTag(DMATAG_REF | 3, &pMatrix->m_TransferMatrix, SPRITE_VIF_UNPACK_MATRIX);
    if (pSprites->lSpriteType == SPRITETYPE_ARRAY_PARTICLE) {
        if (pPrimInstViewEntryPS2->m_lControl & PRIMINST_CONTROL_LOCAL_TRANSFER) {
            pChain->AddMicroProgramTag(DMATAG_REF | 4, pTransferMatrixAndPlanesLocal, PARTICLE_VIF_UNPACK_PLANES);
        } else {
            pChain->AddMicroProgramTag(DMATAG_REF | 4, pTransferMatrixAndPlanes, PARTICLE_VIF_UNPACK_PLANES);
        }
    } else {
        if (pPrimInstViewEntryPS2->m_lControl & PRIMINST_CONTROL_LOCAL_TRANSFER) {
            pChain->AddMicroProgramTag(DMATAG_REF | 4, pTransferMatrixAndPlanesLocal, SPRITE_VIF_UNPACK_PLANES);
            pChain->AddMicroProgramTag(DMATAG_REF | 3, &pCameraViewEntryPS2->m_Reset, SPRITE_VIF_UNPACK_CAMERA);
        } else {
            pChain->AddMicroProgramTag(DMATAG_REF | 4, pTransferMatrixAndPlanes, SPRITE_VIF_UNPACK_PLANES);
            pChain->AddMicroProgramTag(DMATAG_REF | 3, &pCameraViewEntryPS2->m_RootToCamera, SPRITE_VIF_UNPACK_CAMERA);
        }
    }
    switch (pSprites->lSpriteType) {
    case SPRITETYPE_ARRAY:
    case SPRITETYPE_ARRAY_UV:
        pChain->AddMicroProgramTag(DMATAG_REF | 1, &pCameraViewEntryPS2->m_SpriteClipSetup[0], SPRITE_VIF_UNPACK_CLIP_GENERAL);
        pChain->AddMicroProgramTag(DMATAG_REF, 0, SPRITE_VIF_BASE_GENERAL);
        lMSCallInit = iGeneralInit;
        break;
    case SPRITETYPE_ARRAY_BOX:
        pChain->AddMicroProgramTag(DMATAG_REF | 1, &pCameraViewEntryPS2->m_SpriteClipSetup[0], SPRITE_VIF_UNPACK_CLIP_BOX);
        pChain->AddMicroProgramTag(DMATAG_REF, 0, SPRITE_VIF_BASE_BOX);
        lMSCallInit = iInitExecute;
        break;
    case SPRITETYPE_ARRAY_BOX_SCALE:
        pChain->AddMicroProgramTag(DMATAG_REF | 1, &pCameraViewEntryPS2->m_SpriteClipSetup[4], SPRITE_VIF_UNPACK_CLIP_BOX);
        pChain->AddMicroProgramTag(DMATAG_REF, 0, SPRITE_VIF_BASE_BOX);
        lMSCallInit = iInitDropExecute;
        break;
    case SPRITETYPE_ARRAY_RAW:
        pChain->AddMicroProgramTag(DMATAG_REF | 1, &pCameraViewEntryPS2->m_SpriteClipSetup[0], SPRITE_VIF_UNPACK_CLIP_GENERAL);
        pChain->AddMicroProgramTag(DMATAG_REF, 0, SPRITE_VIF_BASE_GENERAL);
        lMSCallInit = iGeneralInitRaw;
        break;
    case SPRITETYPE_ARRAY_PARTICLE:
        pChain->AddMicroProgramTag(DMATAG_REF | 2, &pCameraViewEntryPS2->m_SpriteClipSetup[4], PARTICLE_VIF_UNPACK_CLIP);
        return 0;
    default:
        ZDebugBreak();
        break;
    }
    if (!lMSCallInit) {
        ZDebugBreak();
    }
    return lMSCallInit;
}

static inline uint32 FloatAsBits(float fValue) {
    union {
        float f;
        uint32 l;
    } Bits;
    Bits.f = fValue;
    return Bits.l;
}

inline const ZOldDrawPS2 *ZOldViewPS2::GetDrawPS2() const {
    return static_cast<const ZOldDrawPS2 *>(m_pDrawBase);
}

inline const float *ZOldViewPS2::GetNormalPlanes(const SPrimStrips *pStrips) const {
    return GetDrawPS2()->GetNormalPlanes(pStrips);
}

// 0x002ad660: ZOldViewPS2::PrimInstanceCreate (2268 bytes)
bool ZOldViewPS2::PrimInstanceCreate(ZPrimInstViewEntry *pPrimInstViewEntry) {
    if (!ZOldViewBase::PrimInstanceCreate(pPrimInstViewEntry)) {
        return false;
    }
    ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntry->DrawEntry());
    ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry);
    ZVifChain1 VifChain(static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry)->m_Chain, 6);
    ZGeomViewEntryPS2 *pGeomViewEntryPS2 = static_cast<ZGeomViewEntryPS2 *>(pPrimInstViewEntry->m_pGeomViewEntry);
    ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pGeomViewEntryPS2->m_pCameraViewEntry);
    const SPrims *pPrim = pPrimDrawEntryPS2->m_pPrim;
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntryPS2->DrawEntry();
    ZMatrix *pMatrix = 0;
    if (pGeomDrawEntry) {
        pMatrix = pGeomDrawEntry->m_pOverrideMatrix ? pGeomDrawEntry->m_pOverrideMatrix : &pGeomDrawEntry->m_RootMatrix;
    }
    switch (pPrim->lType) {
    case PRIMTYPE_BONE_VARIANT:
        pPrim = ResolvePrim(static_cast<const SPrimBoneStripVariant *>(pPrim)->lPrim);
        break;
    case PRIMTYPE_WATER_PATCH: {
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferEyePos, 8, PRIM_VIF_UNPACK_EYE_POS);
        if (m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_WIREFRAME) {
            VifChain.AddRefPacket(g_pWaterManager->m_pWireGifTags, 4, PRIM_VIF_UNPACK_GIF_TAGS);
        } else {
            VifChain.AddRefPacket(g_pWaterManager->m_pNormalGifTags, 4, PRIM_VIF_UNPACK_GIF_TAGS);
        }
        VifChain.AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
        VifChain.AddRefPacket(0, 0, PRIM_VIF_MSCALL_GIF_TAGS);
        VifChain.BeginRetPacket(0);
        VifChain.EndPacket();
        return true;
    }
    case PRIMTYPE_SCATTER:
        VifChain.AddRefPacket(&pGeomDrawEntry->m_RootMatrix, 3, PRIM_VIF_UNPACK_STRIPS_OVERRIDE);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanes, 4, PRIM_VIF_UNPACK_CLIP_PLANES);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_CameraPlanesRoot, 6, PRIM_VIF_UNPACK_CLIP_PLANES_ROOT);
        VifChain.AddRefPacket(&pCameraViewEntryPS2->m_ScatterLightPS2, 11, PRIM_VIF_UNPACK_SCATTER_LIGHT);
        VifChain.AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
        VifChain.BeginRetPacket(0);
        VifChain.EndPacket();
        return true;
    case PRIMTYPE_SHADOW_MESH: {
        const uint32 uCol = static_cast<const SPrimShadowMesh *>(pPrim)->bIsLerp ? SHADOW_FADE_GREY : static_cast<const SPrimDrawSetup *>(pPrim)->lDiffuseColor;
        const uint32 lFogAdd = FloatAsBits(pCameraViewEntryPS2->m_fFogAdd);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixHomogeneousScaleBias, 6, PRIM_VIF_UNPACK_SHADOW_REGS);
        VifChain.BeginCntPacket(ZDMAChain::RegisterField(FloatAsBits(pCameraViewEntryPS2->m_fFogScale), 32) | PRIM_AD_TEX0_1);
        VifChain.Add64(ZDMAChain::RegisterField(PRIM_AD_FBA_1, 32) | lFogAdd);
        VifChain.Add64(uCol);
        VifChain.EndPacket();
        VifChain.AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
        VifChain.BeginRetPacket(0);
        VifChain.EndPacket();
        return true;
    }
    case PRIMTYPE_STRIPS_DOT3: {
        VifChain.AddRefPacket(pMatrix, 3, MIRROR_VIF_UNPACK_STRIPS);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixHomogeneousScaleBias, 7, PRIM_VIF_UNPACK_DOT3_REGS);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferEyePos, 1, PRIM_VIF_UNPACK_DOT3_EYE);
        const float *pPlanes = GetNormalPlanes(static_cast<const SPrimStrips *>(pPrim));
        if (pPlanes) {
            VifChain.AddRefPacket(pPlanes, 2, PRIM_VIF_UNPACK_DOT3_PLANES);
        }
        const uint64 uVifCode = pPlanes ? PRIM_VIF_MSCALL_PLANES : PRIM_VIF_MSCALL_NO_PLANES;
        const uint32 uDrawCon = static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode;
        VifChain.BeginRetPacket(ZDMAChain::RegisterField(pPrimDrawEntryPS2->m_Chain[7], 32) | PRIM_AD_TEXCLUT);
        uint32 lFlags = (uDrawCon & PRIMDRAWMODE_CLAMP_U) ? 1 : 0;
        if (uDrawCon & PRIMDRAWMODE_CLAMP_V) {
            lFlags |= 4;
        }
        VifChain.Add64(lFlags);
        VifChain.Add64(uVifCode);
        VifChain.EndPacket();
        return true;
    }
    case PRIMTYPE_SPRITES_ARRAY: {
        uint32 lMSCallInit = CreateSpriteCameraChain(&VifChain, static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntry), pCameraViewEntryPS2,
            pCameraViewEntryPS2->m_TransferMatrixAndPlanes, pCameraViewEntryPS2->m_TransferMatrixAndPlanesLocal);
        if (lMSCallInit) {
            VifChain.BeginRetPacket((static_cast<uint64>(lMSCallInit | VIFCODE_MSCAL) << 32) | VIFCODE_FLUSH);
        } else {
            VifChain.BeginRetPacket(0);
        }
        VifChain.EndPacket();
        return true;
    }
    default:
        break;
    }
    if (!pPrimInstDrawEntryPS2->m_pDMAChain) {
        VifChain.BeginRetPacket(0);
        VifChain.EndPacket();
        return true;
    }
    if (pPrim->lType == PRIMTYPE_BONE_VARIANT) {
        pPrim = ResolvePrim(static_cast<const SPrimBoneStripVariant *>(pPrim)->lPrim);
    }
    if (pPrim->lType == PRIMTYPE_BONE_STRIPS) {
        VifChain.AddRefPacket(pMatrix, 3, MIRROR_VIF_UNPACK_STRIPS_BONE);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_Setup, 2, MIRROR_VIF_UNPACK_SETUP_BONE);
        if (pGeomViewEntryPS2->IsLocal()) {
            VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanesLocal, 10, MIRROR_VIF_UNPACK_PLANES_BONE);
        } else {
            VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanes, 10, MIRROR_VIF_UNPACK_PLANES_BONE);
        }
    } else {
        VifChain.AddRefPacket(pMatrix, 3, MIRROR_VIF_UNPACK_STRIPS);
        VifChain.AddRefPacket(pCameraViewEntryPS2->m_Setup, 6, MIRROR_VIF_UNPACK_SETUP);
        if (pGeomViewEntryPS2->IsLocal()) {
            VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanesLocal, 10, MIRROR_VIF_UNPACK_PLANES);
        } else if (pPrim->lPackType == PRIMPACK_SKY_BACKGROUND) {
            VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanesNoFar, 10, MIRROR_VIF_UNPACK_PLANES);
        } else {
            VifChain.AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanes, 10, MIRROR_VIF_UNPACK_PLANES);
        }
    }
    VifChain.AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
    VifChain.AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
    VifChain.BeginRetPacket(0);
    VifChain.EndPacket();
    return true;
}

// 0x002adf3c: ZOldViewPS2::SetFrameBuffer (276 bytes)
void ZOldViewPS2::SetFrameBuffer(ZVifChain1 *pChain, uint32 lMask) {
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    uint32 lBufferStart = pSetup->GetDrawBufferStart();
    if (m_bDrawTempBuffer || m_pDrawSurface->m_lTarget == ZDrawSurface::TEXTURE) {
        lBufferStart = pSetup->GetTempBufferStart();
    }
    const uint32 lDrawX = pSetup->GetDrawBufferX();
    const uint32 lDrawY = pSetup->GetDrawBufferY();
    pChain->AddReg(GS_REG_FRAME_1, static_cast<uint64>((lBufferStart >> 11) | ((lDrawX >> 6) << 16) | (pSetup->CalcDepthMode(pSetup->GetDrawBufferDepth()) << 24)) | (static_cast<uint64>(lMask) << 32));
    uint64 lOffsetX = 0x8000 - ((lDrawX >> 1) << 4);
    uint64 lOffsetY = 0x8000 - ((lDrawY >> 1) << 4);
    pChain->AddReg(GS_REG_XYOFFSET_1, lOffsetX | (lOffsetY << 32));
}

static const uint64 ZBUF_REG_Z24_MASKED = 0x101;
static const uint64 FRAME_REG_FBMSK = static_cast<uint64>(0xffffff) << 32;

// The border fill clears with a full alpha mask and the GS alpha test enabled.
static const uint32 FILL_MASK = 0xff000000;
static const unsigned long FILL_TEST_SET = 0x20000;

static const uint32 FILL_ALPHA_COLOR_TEST = 0x1ffffff;
static const uint64 FILL_ALPHA_TEST = 0x50000;
static const uint32 FILL_SOLID_COLOR_TEST = 0xffffff;
static const uint64 FILL_SOLID_TEST = 0x34000;

// 0x002ae050: ZOldViewPS2::Setup (1448 bytes)
void ZOldViewPS2::Setup(ZCameraViewEntry *pCameraViewEntry) {
    ZVifChain1 *pVifDrawChain = m_pRenderDraw->m_pVifDrawChain;
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    int32 lScissor[4];
    pVifDrawChain->BeginCntPacket(0);
    pVifDrawChain->Add32(VIFCODE_NOP);
    pVifDrawChain->Add32(VIFCODE_NOP);
    pVifDrawChain->Add32(VIFCODE_FLUSH);
    pVifDrawChain->BeginDirectPacket();
    pVifDrawChain->BeginGifPacket(&g_GifTagRegsAD);
    SetFrameBuffer(pVifDrawChain, m_lRGBAMask);
    static_cast<ZCameraViewEntryPS2 *>(pCameraViewEntry)->GetScissor(lScissor);
    pVifDrawChain->AddReg(GS_REG_SCISSOR_1,
        (static_cast<uint64>(lScissor[3]) << 48) | (static_cast<uint64>(lScissor[2]) << 32) | (static_cast<uint64>(lScissor[1]) << 16) | static_cast<uint64>(lScissor[0]));
    if (m_pStackedDrawEntry && m_pPostFilter) {
        if (m_pCurrentDrawSortList == &m_pPostFilter->m_BloomSortList) {
            const uint32 lTempDrawPage = pSetup->GetTempBufferPage();
            pVifDrawChain->AddReg(GS_REG_FRAME_1, ZDMAChain::RegisterField(pSetup->GetDrawBufferX() >> 6, 16) | lTempDrawPage | (static_cast<uint64>(GS_PSMCT16S) << 24));
        } else if (m_pCurrentDrawSortList == &m_pPostFilter->m_ZBlurSortList) {
            const uint32 lDrawPage = pSetup->GetDrawBufferPage();
            pVifDrawChain->AddReg(GS_REG_FRAME_1, ZDMAChain::RegisterField(pSetup->GetDrawBufferX() >> 6, 16) | lDrawPage | FRAME_REG_FBMSK);
        }
    }
    pVifDrawChain->EndGifPacket();
    pVifDrawChain->EndDirectPacket();
    pVifDrawChain->EndPacket();
    if (m_bFirstPersonZClear) {
        const uint32 lSizeX = pSetup->GetDrawBufferX();
        const uint32 lDrawPage = pSetup->GetDrawBufferPage();
        const uint32 lZBufPage = pSetup->GetZBufferPage();
        pVifDrawChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        pVifDrawChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
        pVifDrawChain->AddReg(GS_REG_ZBUF_2, static_cast<uint64>(lZBufPage) | (ZBUF_REG_Z24_MASKED << 24));
        pVifDrawChain->EndPacket();
        const int iLeft = lScissor[0];
        const int iRight = lScissor[1] + 1;
        const int iTop = lScissor[2];
        const int iBottom = lScissor[3] + 1;
        if (!m_bDrawAlphaZero) {
            g_2DFunctions.FillRegion(pVifDrawChain, lDrawPage, lSizeX, iLeft, iRight, iTop, iBottom, 0, FILL_SOLID_COLOR_TEST, FILL_TEST_SET, 0);
        }
        g_2DFunctions.FillRegion(pVifDrawChain, lDrawPage, lSizeX, iLeft, iRight, iTop, iBottom, FILL_MASK, FILL_ALPHA_COLOR_TEST, FILL_ALPHA_TEST, 0xffff);
        pVifDrawChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        pVifDrawChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
        pVifDrawChain->AddReg(GS_REG_ZBUF_2, lZBufPage | ZBUF_REG_Z24);
        pVifDrawChain->EndPacket();
        g_2DFunctions.FillRegion(pVifDrawChain, lDrawPage, lSizeX, iLeft, iRight, iTop, iBottom, 0, FILL_SOLID_COLOR_TEST, FILL_SOLID_TEST, 0xffff);
        pVifDrawChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        pVifDrawChain->AddReg(GIF_REG_AD, GIFTAG_ONE_AD);
        pVifDrawChain->AddReg(GS_REG_ZBUF_2, static_cast<uint64>(lZBufPage) | (ZBUF_REG_Z24_MASKED << 24));
        pVifDrawChain->EndPacket();
        m_bFirstPersonZClear = false;
    }
}

// 0x002ae5f8: ZOldViewPS2::FillCameraViewBorder (584 bytes)
void ZOldViewPS2::FillCameraViewBorder(ZCameraViewEntry *pCameraViewEntry) {
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    float View[4];
    int32 Scissor[4];
    static_cast<ZCameraDrawEntry *>(pCameraViewEntry->m_pDrawEntry)->m_pCamera->GetViewport(View);
    if (View[0] == 0.0f && View[1] == 0.0f && View[2] == 1.0f && View[3] == 1.0f) {
        return;
    }
    static_cast<ZCameraViewEntryPS2 *>(pCameraViewEntry)->CalcScissor(Scissor, View, reinterpret_cast<const int32 *>(Viewport()));
    const ZPS2Setup *pSetup = &m_pRenderDraw->m_Setup;
    uint32 lDrawPage = pSetup->m_lDrawBufferStart >> 11;
    int32 lSizeX = pSetup->m_lDrawBufferX;
    int32 lSizeY = pSetup->m_lDrawBufferY;
    if (View[1] != 0.0f) {
        g_2DFunctions.FillRegion(pChain, lDrawPage, lSizeX, 0, lSizeX, 0, Scissor[2], 0, FILL_MASK, FILL_TEST_SET, 0);
    }
    if (View[3] != 1.0f) {
        g_2DFunctions.FillRegion(pChain, lDrawPage, lSizeX, 0, lSizeX, Scissor[3], lSizeY, 0, FILL_MASK, FILL_TEST_SET, 0);
    }
    if (View[0] != 0.0f) {
        g_2DFunctions.FillRegion(pChain, lDrawPage, lSizeX, 0, Scissor[0], Scissor[2], Scissor[3], 0, FILL_MASK, FILL_TEST_SET, 0);
    }
    if (View[2] != 1.0f) {
        g_2DFunctions.FillRegion(pChain, lDrawPage, lSizeX, Scissor[1], lSizeX, Scissor[2], Scissor[3], 0, FILL_MASK, FILL_TEST_SET, 0);
    }
}

// 0x002ae840: ZOldViewPS2::Clear (1240 bytes)
void ZOldViewPS2::Clear(ZCameraViewEntry *pCameraViewEntry) {
    if (!pCameraViewEntry) {
        return;
    }
    if (pCameraViewEntry->m_lLastClearFrame == g_pSysInterface->m_lFrameCount) {
        Setup(pCameraViewEntry);
        return;
    }
    if (m_pCurrentDrawSortList == &m_pPostFilter->m_ZBlurSortList) {
        Setup(pCameraViewEntry);
        return;
    }
    {
        ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
        ZCAMERA *pCamera = pCameraViewEntry->Camera();
        int32 lScissor[4];
        pCameraViewEntry->m_lLastClearFrame = g_pSysInterface->m_lFrameCount;
        static_cast<ZCameraViewEntryPS2 *>(pCameraViewEntry)->GetScissor(lScissor);
        pChain->BeginCntPacket(0);
        pChain->Add32(VIFCODE_NOP);
        pChain->Add32(VIFCODE_NOP);
        pChain->Add32(VIFCODE_FLUSH);
        pChain->BeginDirectPacket();
        pChain->BeginGifPacket(&g_GifTagRegsAD);
        pChain->AddReg(GS_REG_SCISSOR_1,
            static_cast<uint64>(m_lViewPort[0] | (m_lViewPort[2] << 16))
                | (static_cast<uint64>(m_lViewPort[1]) << 32)
                | (static_cast<uint64>(m_lViewPort[3]) << 48));
        pChain->AddReg(GS_REG_TEXCLUT, 4);
        pChain->AddReg(GS_REG_TEST_1, GS_TEST_CLEAR_ALPHA);
        pChain->AddReg(GS_REG_ALPHA_1, 0);
        pChain->AddReg(GS_REG_ZBUF_1, m_pRenderDraw->m_Setup.GetZBufferReg());
        pChain->AddReg(GS_REG_TEX1_1, 0);
        pChain->AddReg(GS_REG_TEX0_1, GS_TEX0_DECAL_ALPHA);
        pChain->AddReg(GS_REG_FOGCOL, 0);
        pChain->AddReg(GS_REG_CLAMP_1, 0);
        if (m_pStackedDrawEntry) {
            ZDebugBreak();
        }
        if (pCamera->CameraCon & CAMERA_NO_CLEAR) {
            SetFrameBuffer(pChain, m_lRGBAMask);
            pChain->AddReg(GS_REG_SCISSOR_1,
                (static_cast<uint64>(lScissor[3]) << 48) | (static_cast<uint64>(lScissor[2]) << 32) | (static_cast<uint64>(lScissor[1]) << 16) | static_cast<uint64>(lScissor[0]));
            pChain->EndGifPacket();
        } else {
            m_bDrawAlphaZero = true;
            uint32 lColor = pCamera->BackCol;
            if (lColor == 1) {
                lColor = 0;
            }
            lColor &= 0xffffff;
            SetFrameBuffer(pChain, 0);
            switch (pCamera->CameraType) {
            case CAMERA_TYPE_LETTERBOX: {
                pChain->AddReg(GS_REG_TEST_1, GS_TEST_NO_ALPHA);
                pChain->EndGifPacket();
                uint32 lBorderTop = lScissor[2];
                uint32 lBorderBot = lScissor[3];
                AddClearBufferSprite(pChain, 0, 0, lScissor[1] + 1, lBorderTop, 0);
                AddClearBufferSprite(pChain, 0, lBorderTop, lScissor[1] + 1, lBorderBot, lColor);
                AddClearBufferSprite(pChain, 0, lBorderBot, lScissor[1] + 1, m_lViewPort[3], 0);
                break;
            }
            case CAMERA_TYPE_ORTHO_2D:
                pChain->AddReg(GS_REG_TEST_1, GS_TEST_CLEAR_COLOR);
                pChain->EndGifPacket();
                AddClearBufferSprite(pChain, lScissor[0], lScissor[2], lScissor[1] + 1, lScissor[3] + 1, lColor);
                break;
            case CAMERA_TYPE_PERSPECTIVE:
                pChain->AddReg(GS_REG_TEST_1, GS_TEST_NO_ALPHA);
                pChain->EndGifPacket();
                AddClearBufferSprite(pChain, lScissor[0], lScissor[2], lScissor[1] + 1, lScissor[3] + 1, lColor);
                break;
            }
            pChain->BeginGifPacket(&g_GifTagRegsAD);
            pChain->AddReg(GS_REG_SCISSOR_1,
                (static_cast<uint64>(lScissor[3]) << 48) | (static_cast<uint64>(lScissor[2]) << 32) | (static_cast<uint64>(lScissor[1]) << 16) | static_cast<uint64>(lScissor[0]));
            SetFrameBuffer(pChain, m_lRGBAMask);
            pChain->EndGifPacket();
        }
        pChain->EndDirectPacket();
        pChain->EndPacket();
    }
}
// 0x002aed18: ZOldViewPS2::AddParticlesHeader (1204 bytes)
void ZOldViewPS2::AddParticlesHeader(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2) {
    SSpriteArrayParticle *pHeader = static_cast<SSpriteArrayParticle *>(const_cast<SSpriteArray *>(pPrimInstViewEntryPS2->m_pSpriteArray));
    pChain->BeginCntPacket(PARTICLE_VIF_UNPACK_SETUP);
    const float fFriction = pHeader->fFriction;
    pChain->AddFloat(pHeader->vScaledGravity[0]);
    pChain->AddFloat(pHeader->vScaledGravity[1]);
    pChain->AddFloat(pHeader->vScaledGravity[2]);
    pChain->AddFloat(fFriction);
    const float fAngleSpeed = pHeader->fAngleSpeed * 651.8986f;
    const float fAngleSpeedVel = pHeader->fAngleSpeedVel * 651.8986f;
    const float fAngleSpeedAcc = pHeader->fAngleSpeedAcc * 325.9493f;
    const float fFrameTime = g_pSysInterface->FrameTime;
    pChain->AddFloat(fAngleSpeed);
    pChain->AddFloat(fAngleSpeedVel);
    pChain->AddFloat(fAngleSpeedAcc);
    pChain->AddFloat(fFrameTime);
    const float fScaleVel = pHeader->fScaleVel;
    const float fScaleAcc = pHeader->fScaleAcc * 0.5f;
    const float fMotionStretch = pHeader->fMotionStretch;
    pChain->AddFloat(pHeader->fScale);
    pChain->AddFloat(fScaleVel);
    pChain->AddFloat(fScaleAcc);
    pChain->AddFloat(fMotionStretch);
    pChain->EndPacket();
    pChain->BeginCntPacket(PARTICLE_VIF_UNPACK_COLORS);
    for (int i = 0; i < 8; i++) {
        pChain->AddFloat(pHeader->pfColorTable[i * 4]);
        pChain->AddFloat(pHeader->pfColorTable[i * 4 + 1]);
        pChain->AddFloat(pHeader->pfColorTable[i * 4 + 2]);
        pChain->AddFloat(pHeader->pfColorTable[i * 4 + 3]);
    }
    pChain->EndPacket();
    if (fMotionStretch > 0.0f) {
        ZGeomViewEntryPS2 *pGeomViewEntryPS2 = static_cast<ZGeomViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pGeomViewEntry);
        ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pGeomViewEntryPS2->m_pCameraViewEntry);
        ZMatrix *pMatrix = &pGeomViewEntryPS2->DrawEntry()->m_RootMatrix;
        if (pPrimInstViewEntryPS2->m_pOverrideMatrix) {
            pMatrix = pPrimInstViewEntryPS2->m_pOverrideMatrix;
        }
        M44 LocalToRoot;
        M44 ObjectMatrix;
        M44 RootToCamera44;
        M44 mRootToCamera;
        pCameraViewEntryPS2->CreateRootToCamera(RootToCamera44);
        mcpy44(mRootToCamera, RootToCamera44);
        mload44(LocalToRoot, pMatrix->m0[0], pMatrix->p0);
        *reinterpret_cast<Vec4 *>(&mRootToCamera[12]) = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
        *reinterpret_cast<Vec4 *>(&LocalToRoot[12]) = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
        if (!pPrimInstViewEntryPS2->IsLocal()) {
            mmmul44(ObjectMatrix, LocalToRoot, mRootToCamera);
        } else {
            mcpy44(ObjectMatrix, LocalToRoot);
        }
        Vec4 _mc1 = *reinterpret_cast<Vec4 *>(&ObjectMatrix[0]);
        pChain->BeginCntPacket(PARTICLE_VIF_UNPACK_MATRIX);
        Vec4 _mc2 = *reinterpret_cast<Vec4 *>(&ObjectMatrix[4]);
        Vec4 _mc3 = *reinterpret_cast<Vec4 *>(&ObjectMatrix[8]);
        Vec4 _mc4 = *reinterpret_cast<Vec4 *>(&ObjectMatrix[12]);
        pChain->Add128(*reinterpret_cast<const uint128 *>(&_mc1));
        pChain->Add128(*reinterpret_cast<const uint128 *>(&_mc2));
        pChain->Add128(*reinterpret_cast<const uint128 *>(&_mc3));
        pChain->Add128(*reinterpret_cast<const uint128 *>(&_mc4));
        pChain->EndPacket();
    }
    pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_FLUSH) << 32) | (iInitParticleExecute | VIFCODE_MSCAL));
    pChain->EndPacket();
}

// 0x002af1cc: ZOldViewPS2::BeginShadows (56 bytes)
void ZOldViewPS2::BeginShadows() {
    m_lNrShadowReceiversDrawn = 0;
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    g_2DFunctions.AddPaletteTransfer(pChain, m_pRenderDraw->m_ReceiverPalette, -1);
}

// 0x002af204: ZOldViewPS2::EndShadows (44 bytes)
void ZOldViewPS2::EndShadows() {
    if (m_lNrShadowReceiversDrawn) {
        MergeShadowsAlphaDest();
    }
}

// 0x002af230: ZOldViewPS2::MergeShadowsAlphaDest (320 bytes)
void ZOldViewPS2::MergeShadowsAlphaDest() {
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    const ZPS2Setup *pSetup = &m_pRenderDraw->m_Setup;
    uint32 lDrawPage = pSetup->m_lDrawBufferStart >> 11;
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.SetDefaultRegs(pChain, 0, true);
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(VIF_FLUSH_DIRECT_2);
    pChain->Add64(GIFTAG_ONE_AD);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64(SHADOW_MERGE_ALPHA);
    pChain->Add64(GS_REG_ALPHA_2);
    pChain->EndPacket();
    int32 lSizeX = pSetup->m_lDrawBufferX;
    int32 lSizeY = pSetup->m_lDrawBufferY;
    g_2DFunctions.CopyRegion(pChain, lDrawPage, lDrawPage, lSizeX, lSizeX, lSizeY, 0, true);
}

inline bool ZDMAChain::CheckChainRoomDebug(unsigned int lqSize, char *pFile, unsigned int lLine) {
    if (GetAvailSize() < lqSize) {
        static float fTime;
        if (fTime < g_pSysInterface->FrameTime) {
            fTime = g_pSysInterface->FrameTime + 1.0f;
        }
        return false;
    }
    return true;
}

static inline void AddData8(ZVifChain1 *pChain, const void *pData, unsigned int lByteSize) {
    memcpy(pChain->Current(), pData, lByteSize);
    pChain->SetCurrent(pChain->Current(), lByteSize);
}

static const uint64 RECEIVER_TEX0_SHADOW = 0x620010000;
static const uint64 RECEIVER_TEX1_BILINEAR = 0x60;
static const uint32 RECEIVER_FRAME_MASK = 0xffffff;
static const uint64 RECEIVER_VIF_UNPACK_GS_SETUP = 0x6c06801801000101;
static const uint64 RECEIVER_VIF_MSCAL_SETUP = 0x1400000600000000;
static const uint64 RECEIVER_VIF_UNPACK_OBJECT_MATRIX = 0x6804800301000101;
static const uint64 RECEIVER_VIF_UNPACK_CAMERA_SETUP = 0x6c01801501000101;
static const uint64 RECEIVER_VIF_UNPACK_TRANSFER_MATRIX = 0x6c0a800704000000;
static const uint64 RECEIVER_VIF_UNPACK_SETUP = 0x6c02801601000101;
static const uint64 RECEIVER_VIF_UNPACK_GIF_TAGS = 0x6c02801300000000;
static const uint64 RECEIVER_VIF_UNPACK_GS_REGS = 0x6c06801900000000;
static const uint64 RECEIVER_VIF_UNPACK_PROJECTION = 0x6c04802100000000;
static const uint32 RECEIVER_VIFCODE_UNPACK_LIGHT = 0x6c008025;
static const uint64 RECEIVER_VIF_UNPACK_CLIP_PLANE = 0x6c01801101000101;
static const uint32 RECEIVER_CHAIN_ROOM = 500;

enum EReceiverLightMode {
    RECEIVER_LIGHT_FLAT = 0,
    RECEIVER_LIGHT_RANGE = 1,
    RECEIVER_LIGHT_CONE = 2,
    RECEIVER_LIGHT_SQUARE = 3
};

// 0x002af370: ZOldViewPS2::DrawShadowReceivers (4112 bytes)
void ZOldViewPS2::DrawShadowReceivers(const ZBaseGeom **pReceivers, uint32 lNrReceivers, const ZBaseGeom *pCaster, const ZBaseGeom *pLight, float *mLight, float *vLight, float *vAspects, float *vShear, float *pLightClipPlanes) {
    if (!IsViewEntryValid(pCaster->m_lDrawId)) {
        return;
    }
    ZGeomViewEntry *pCasterViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pCaster->m_lDrawId));
    float fDistance = vdist(static_cast<ZGeomDrawEntry *>(m_pDrawBase->GetDrawEntry(pCaster->m_lDrawId))->m_RootMatrix.p0,
        pCasterViewEntry->m_pCameraViewEntry->m_CameraToRoot.p0);
    if (fDistance > 1000.0f) {
        return;
    }
    float fInsensitivity = 64.0f;
    if (fDistance > 700.0f) {
        fInsensitivity = (1000.0f - fDistance) * 64.0f / 300.0f;
    }
    ZCameraViewEntryPS2 *pCameraViewEntryPS2 = static_cast<ZCameraViewEntryPS2 *>(pCasterViewEntry->m_pCameraViewEntry);
    m_lNrShadowReceiversDrawn += lNrReceivers;
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    if (!m_bDrawAlphaZero || g_CancelMaterialBreak) {
        m_bDrawAlphaZero = true;
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(VIFCODE_FLUSH);
        g_2DFunctions.TransferProgram(pChain);
        g_2DFunctions.InitIndex(pChain);
        g_2DFunctions.FillDraw(pChain, 0, RECEIVER_FRAME_MASK);
        pChain->AddMicroProgram(&VProjClip_Begin[0], &GetClipPlane_End[0], 0);
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(VIF_OFFSET_BASE);
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(VIF_MSCAL_ZERO);
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(VIF_FLUSH_TAG);
    }
    const uint32 lZBufferStart = m_pRenderDraw->GetSetup()->GetZBufferStart();
    pChain->BeginCntPacket(RECEIVER_VIF_UNPACK_GS_SETUP);
    pChain->BeginGifPacket(&g_GifTagRegsAD);
    SetFrameBuffer(pChain, RECEIVER_FRAME_MASK);
    pChain->AddReg(GS_REG_TEX0_1, (lZBufferStart >> 6) | RECEIVER_TEX0_SHADOW);
    pChain->AddReg(GS_REG_TEX1_1, RECEIVER_TEX1_BILINEAR);
    pChain->AddReg(GS_REG_SCISSOR_1, (static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[3]) << 48) | (static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[2]) << 32) | (static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[1]) << 16) | static_cast<uint64>(pCameraViewEntryPS2->m_lScissor[0]));
    pChain->EndGifPacket();
    pChain->EndPacket();
    const SPrimLight *pPrimLight = static_cast<const SPrimLight *>(ResolvePrim(pLight->GetPrimHandle()));
    if (pPrimLight->lLightType != LIGHTTYPE_SPOT && pPrimLight->lLightType != LIGHTTYPE_ENVIRONMENT && pPrimLight->lLightType != LIGHTTYPE_ENVIRONMENT_DIRECTIONAL && pPrimLight->lLightType != LIGHTTYPE_OMNI && pPrimLight->lLightType != LIGHTTYPE_SPOTSQUARE) {
        return;
    }
    pChain->AddRefPacket(0, 0, RECEIVER_VIF_MSCAL_SETUP);
    pChain->AddRefPacket(0, 0, VIFCODE_FLUSH);
    pChain->AddRefPacket(0, 0, VIF_OFFSET_BASE);
    pChain->AddRefPacket(0, 0, static_cast<uint64>(VIFCODE_MSCAL | lInitProgram) << 32);
    pChain->AddRefPacket(0, 0, VIFCODE_FLUSH);
    float LightProjMat44[16];
    ioiFpuViewScreenMatrix(LightProjMat44, 1.0f, vAspects[0], vAspects[1], 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f);
    LightProjMat44[8] += vShear[0] * LightProjMat44[0];
    LightProjMat44[9] += vShear[1] * LightProjMat44[5];
    float Setup[8];
    reinterpret_cast<int32 *>(Setup)[0] = 6;
    Setup[1] = 0.0f;
    Setup[2] = 0.0f;
    Setup[3] = 0.0f;
    Setup[4] = 1.0f;
    Setup[5] = 0.0f;
    Setup[6] = 0.0f;
    Setup[7] = 0.0f;
    float LightData[20];
    int32 delivery_size = 2;
    if (pPrimLight->lLightType == LIGHTTYPE_SPOT) {
        const SPrimLightOmni *pOmni = static_cast<const SPrimLightOmni *>(pPrimLight);
        const float K1 = pOmni->fFarRange / (pOmni->fFarRange - pOmni->fNearRange);
        const float K2 = -1.0f / (pOmni->fFarRange - pOmni->fNearRange);
        reinterpret_cast<int32 *>(LightData)[3] = RECEIVER_LIGHT_RANGE;
        LightData[4] = 0.0f;
        LightData[5] = K2;
        LightData[6] = K1;
        LightData[7] = -1.0f / fInsensitivity;
    } else if (pPrimLight->lLightType == LIGHTTYPE_OMNI) {
        const SPrimLightSpot *pSpot = static_cast<const SPrimLightSpot *>(pPrimLight);
        M33 mRootLight;
        V3 temp;
        pLight->GetRootTM(mRootLight, temp);
        const float K1 = pSpot->fFarRange / (pSpot->fFarRange - pSpot->fNearRange);
        const float K2 = -1.0f / (pSpot->fFarRange - pSpot->fNearRange);
        const float sK1 = -pSpot->fCosFallOff / (pSpot->fCosHotSpot - pSpot->fCosFallOff);
        const float sK2 = 1.0f / (pSpot->fCosHotSpot - pSpot->fCosFallOff);
        reinterpret_cast<int32 *>(LightData)[3] = RECEIVER_LIGHT_CONE;
        vneg(&LightData[4], mRootLight);
        LightData[7] = fInsensitivity * 2.0f;
        LightData[8] = K2;
        LightData[9] = K1;
        LightData[10] = sK2;
        LightData[11] = sK1;
        delivery_size = 3;
    } else if (pPrimLight->lLightType == LIGHTTYPE_SPOTSQUARE) {
        const SPrimLightSpotSquare *pSquare = static_cast<const SPrimLightSpotSquare *>(pPrimLight);
        M33 mToRoot;
        M33 mRootToLight;
        V3 temp;
        pLight->GetRootTM(mToRoot, temp);
        tmat(mRootToLight, mToRoot);
        const float twocol = fInsensitivity * 2.0f;
        const float K1 = twocol * pSquare->fFarRange / (pSquare->fFarRange - pSquare->fNearRange);
        const float K2 = -twocol / (pSquare->fFarRange - pSquare->fNearRange);
        float fAsp = pSquare->fAspect;
        fAsp = fAsp >= 1.0f ? fAsp * 8.0f : -(1.0f / fAsp) * 8.0f;
        fAsp = static_cast<int32>(fAsp);
        fAsp = fAsp < 0.0f ? -8.0f / fAsp : fAsp / 8.0f;
        const float fHalfFov = pSquare->fFallOff;
        const float fHalfHotFov = pSquare->fHotSpot;
        const float fTanFall = tanf(fHalfFov);
        const float hotpct = tanf(fHalfHotFov) / fTanFall;
        const float ihotpct = 1.0f - hotpct;
        const float fTanNewFallOff = fTanFall * ZSqrt(fAsp);
        const float fScaleX = 1.0f / (fTanNewFallOff * ihotpct);
        const float fScaleY = fScaleX * fAsp;
        const float hotval = -hotpct / ihotpct - 1.0f;
        mRootToLight[6] *= fScaleX;
        mRootToLight[3] *= fScaleX;
        mRootToLight[0] *= fScaleX;
        mRootToLight[7] *= fScaleY;
        mRootToLight[4] *= fScaleY;
        mRootToLight[1] *= fScaleY;
        reinterpret_cast<int32 *>(LightData)[3] = RECEIVER_LIGHT_SQUARE;
        LightData[4] = mRootToLight[6];
        LightData[5] = mRootToLight[7];
        LightData[6] = mRootToLight[8];
        LightData[8] = mRootToLight[3];
        LightData[9] = mRootToLight[4];
        LightData[10] = mRootToLight[5];
        LightData[12] = mRootToLight[0];
        LightData[13] = mRootToLight[1];
        LightData[14] = mRootToLight[2];
        LightData[16] = K2;
        LightData[17] = K1;
        LightData[18] = hotval;
        LightData[19] = twocol;
        delivery_size = 5;
    } else {
        reinterpret_cast<int32 *>(LightData)[3] = RECEIVER_LIGHT_FLAT;
        LightData[4] = 0.0f;
        LightData[5] = 0.0f;
        LightData[6] = 0.0f;
        reinterpret_cast<int32 *>(LightData)[7] = static_cast<int32>(fInsensitivity / 4.0f);
    }
    v3copy(LightData, vLight);
    float LightClipPlanes[4];
    ZMatrix RootToLight;
    tmat(RootToLight.m0[0], mLight);
    vmmul(RootToLight.p0, vLight, RootToLight.m0[0]);
    vneg(RootToLight.p0);
    v4copy(LightClipPlanes, pLightClipPlanes);
    LightClipPlanes[3] = ZDot(RootToLight.p0, LightClipPlanes) + LightClipPlanes[3];
    vmtmul(LightClipPlanes, RootToLight.m0[0]);
    for (uint32 a = 0; a != lNrReceivers; a++) {
        if (!pChain->CheckChainRoomDebug(RECEIVER_CHAIN_ROOM, __FILE__, __LINE__)) {
            return;
        }
        const ZBaseGeom *pReceiver = pReceivers[a];
        if (pReceiver->Control() & BASEGEOM_NoDraw) {
            ZDebugBreak();
        }
        if (HasBeenUpdatedThisFrame(pReceiver->m_lDrawId)) {
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pReceiver->m_lDrawId));
            ZMatrix *pMatrix = &pGeomViewEntry->DrawEntry()->m_RootMatrix;
            M33 mReceiverToLight;
            V3 vReceiverToLight;
            ZMatrixTransform<5>(mReceiverToLight, vReceiverToLight, pMatrix->m0[0], pMatrix->p0, mLight, vLight);
            Mat44 mLight44;
            SetColumn(&mLight44, 0, Vec4(mReceiverToLight[6], mReceiverToLight[7], mReceiverToLight[8], 0.0f));
            SetColumn(&mLight44, 1, Vec4(mReceiverToLight[3], mReceiverToLight[4], mReceiverToLight[5], 0.0f));
            SetColumn(&mLight44, 2, Vec4(mReceiverToLight[0], mReceiverToLight[1], mReceiverToLight[2], 0.0f));
            SetColumn(&mLight44, 3, Vec4(vReceiverToLight[0], vReceiverToLight[1], vReceiverToLight[2], 1.0f));
            Mat44 mVU1Mat = Transpose(mLight44) * *reinterpret_cast<const Mat44 *>(LightProjMat44);
            ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pGeomViewEntry->m_pFirstPrim);
            while (pPrimInstViewEntryPS2) {
                ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstViewEntryPS2->DrawEntry());
                const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry->m_pPrim);
                bool bIsValidType = pStrips->lType == PRIMTYPE_STRIPS_DOT3 || pStrips->lType == PRIMTYPE_STRIPS;
                if ((pStrips->lDrawMode & PRIMDRAWMODE_RECEIVE_SHADOWS) && !pStrips->lKeys && !(pStrips->lDrawMode & PRIMDRAWMODE_SHARED_VERTICES) && bIsValidType && pPrimInstDrawEntryPS2->IsActive()) {
                    pChain->AddRefPacket(pMatrix, 3, RECEIVER_VIF_UNPACK_OBJECT_MATRIX);
                    pChain->AddRefPacket(pCameraViewEntryPS2->m_Setup, 1, RECEIVER_VIF_UNPACK_CAMERA_SETUP);
                    pChain->AddRefPacket(pCameraViewEntryPS2->m_TransferMatrixAndPlanes, 10, RECEIVER_VIF_UNPACK_TRANSFER_MATRIX);
                    pChain->BeginCntPacket(RECEIVER_VIF_UNPACK_SETUP);
                    pChain->AddData128(Setup, 2);
                    pChain->EndPacket();
                    pChain->AddRefPacket(GetDrawPS2()->m_ShadowReceiverGifTags, 2, RECEIVER_VIF_UNPACK_GIF_TAGS);
                    pChain->AddRefPacket(GetDrawPS2()->m_ShadowReceiverRegs, 6, RECEIVER_VIF_UNPACK_GS_REGS);
                    pChain->BeginCntPacket(RECEIVER_VIF_UNPACK_PROJECTION);
                    pChain->AddData128(&mVU1Mat, 4);
                    pChain->EndPacket();
                    pChain->BeginCntPacket(static_cast<uint64>(RECEIVER_VIFCODE_UNPACK_LIGHT | (delivery_size << 16)) << 32);
                    pChain->AddData128(LightData, delivery_size);
                    pChain->EndPacket();
                    pChain->BeginCntPacket(RECEIVER_VIF_UNPACK_CLIP_PLANE);
                    AddData8(pChain, LightClipPlanes, sizeof(LightClipPlanes));
                    pChain->EndPacket();
                    if (pStrips->lType != PRIMTYPE_STRIPS_DOT3) {
                        pChain->AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
                    } else {
                        const SDot3ChainHeader *pDot3 = reinterpret_cast<const SDot3ChainHeader *>(pPrimInstDrawEntryPS2->m_pDMAChain);
                        pChain->AddCallPacket(reinterpret_cast<const void *>(pDot3->lColorsAddress), 0);
                    }
                }
                pPrimInstViewEntryPS2 = static_cast<ZPrimInstViewEntryPS2 *>(pPrimInstViewEntryPS2->m_pNextGeomPrim);
            }
        }
    }
}

// 0x002b0380: ZOldViewPS2::DrawSpritesParticles (504 bytes)
void ZOldViewPS2::DrawSpritesParticles(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2) {
    const SSpriteArrayParticle *pHeader = static_cast<const SSpriteArrayParticle *>(pPrimInstViewEntryPS2->m_pSpriteArray);
    if (pHeader->lNumSprites == 0) {
        return;
    }
    if (pChain->GetAvailSize() < PARTICLE_MIN_FREE_QUADS) {
        return;
    }
    AddParticlesHeader(pChain, pPrimInstViewEntryPS2);
    uint32 lNrSprites = pHeader->lNumSprites;
    const SSpriteArrayElementParticle *pSprite = reinterpret_cast<const SSpriteArrayElementParticle *>(pHeader->pSprites);
    uint32 cmd = (pHeader->fMotionStretch == 0.0f) ? iDrawParticleExecute : iXDrawParticleExecute;
    while (lNrSprites != 0) {
        uint32 lPacketNrSprites = PARTICLES_PER_PACKET;
        if (lNrSprites < PARTICLES_PER_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64((static_cast<uint64>(VIF_UNPACK_PARTICLE_SPRITES | ((lPacketNrSprites * 2) << 16)) << 32) | VIF_STCYCL_2_3);
        uint64 lExtraUnpack = (static_cast<uint64>(VIF_UNPACK_PARTICLE_EXTRA | (lPacketNrSprites << 16)) << 32) | VIF_STCYCL_1_3;
        pSprite = ParticleCalc(pSprite, pChain->Current(), lPacketNrSprites, lExtraUnpack);
        uint32 uBytesAdded = lPacketNrSprites * 2 + 8;
        uBytesAdded += (16 - (uBytesAdded & 15)) & 15;
        pChain->SetCurrent(pChain->Current() + (lPacketNrSprites * 32 + uBytesAdded));
        pChain->EndPacket();
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(VIF_PARTICLE_FLUSH);
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64((static_cast<uint64>(cmd | VIFCODE_MSCAL) << 32) | lPacketNrSprites);
        lNrSprites -= lPacketNrSprites;
    }
}

// A plain sprite array has no texture coordinates, so every element carries the
// full texture and the colour registers come either from the packed 7-bit
// texture colours or from the plain 8-bit ones.
static const uint64 SPRITE_VIF_UNPACK_HEADER = 0x6c01800001000101;
static const uint32 SPRITE_VIF_UNPACK_VERTICES = 0x6c008007;
static const uint32 SPRITE_NEAR_PLANE = 0x409fff00;
static const uint32 SPRITE_FAR_PLANE = 0x49742400;
static const float SPRITE_SCALE = 0.5f;
static const float SPRITE_UV_EDGE = 1.0f;
static const uint32 SPRITES_PER_SPRITE_PACKET = 0x32;
static const uint32 SPRITE_PACKET_MIN_FREE_QUADS = 0x140;

// 0x002b0578: ZOldViewPS2::DrawSpritesArray (672 bytes)
void ZOldViewPS2::DrawSpritesArray(ZVifChain1 *pChain, const SSpriteArray *pArray, bool bIsTextured) {
    SSpriteArrayElement *pSprite;
    uint32 lNrSprites;
    if (pChain->GetAvailSize() < SPRITE_PACKET_MIN_FREE_QUADS) {
        return;
    }
    lNrSprites = pArray->lNumSprites;
    pSprite = pArray->pSprites;
    if (!lNrSprites) {
        return;
    }
    while (lNrSprites) {
        uint32 lPacketNrSprites = SPRITES_PER_SPRITE_PACKET;
        if (lNrSprites < SPRITES_PER_SPRITE_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(SPRITE_VIF_UNPACK_HEADER);
        pChain->Add32(lPacketNrSprites);
        pChain->Add32(0xb);
        pChain->Add32(SPRITE_NEAR_PLANE);
        pChain->Add32(SPRITE_FAR_PLANE);
        pChain->EndPacket();
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64((static_cast<uint64>(SPRITE_VIF_UNPACK_VERTICES | lPacketNrSprites * 3 << 16) << 32) | VIF_STCYCL_1_1);
        VU1GenSprite *pElement = reinterpret_cast<VU1GenSprite *>(pChain->Current());
        for (uint32 i = 0; i != lPacketNrSprites; i++) {
            v3copy(pElement->Position, pSprite->p);
            pElement->fScale = pSprite->fScale * SPRITE_SCALE;
            pElement->fScale1 = pSprite->fScale * SPRITE_SCALE;
            pElement->UVLowerLeft[0] = 0.0f;
            pElement->UVLowerLeft[1] = 0.0f;
            pElement->UVUpperRight[0] = SPRITE_UV_EDGE;
            pElement->UVUpperRight[1] = SPRITE_UV_EDGE;
            uint32 lColor = pSprite->lColor;
            if (bIsTextured) {
                pElement->Color[0] = (lColor >> 17) & 0x7f;
                pElement->Color[1] = (lColor >> 9) & 0x7f;
                pElement->Color[2] = ((lColor >> 26) << 12) | ((lColor >> 1) & 0x7f);
            } else {
                pElement->Color[0] = (lColor >> 16) & 0xff;
                pElement->Color[1] = (lColor >> 8) & 0xff;
                pElement->Color[2] = ((lColor >> 25) << 12) | (lColor & 0xff);
            }
            pElement++;
            pSprite++;
        }
        pChain->SetCurrent(pChain->Current() + lPacketNrSprites * sizeof(VU1GenSprite));
        pChain->EndPacket();
        uint64 llExecute = static_cast<uint64>(iGeneralExecute | VIFCODE_MSCAL) << 32;
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(llExecute);
        lNrSprites -= lPacketNrSprites;
    }
}

// A textured sprite array unpacks the sprite description once per packet and
// then converts each element into the general sprite vertex format.
static const uint64 SPRITE_UV_VIF_UNPACK_HEADER = 0x6c01800001000101;
static const uint32 SPRITE_UV_VIF_UNPACK_VERTICES = 0x6c008007;
static const uint32 SPRITE_UV_NEAR_PLANE = 0x409fff00;
static const uint32 SPRITE_UV_FAR_PLANE = 0x49742400;
static const float SPRITE_UV_SCALE = 0.5f;
static const uint32 SPRITES_PER_UV_PACKET = 0x32;
static const uint32 UV_PACKET_MIN_FREE_QUADS = 0x140;

// 0x002b0818: ZOldViewPS2::DrawSpritesArrayUV (624 bytes)
void ZOldViewPS2::DrawSpritesArrayUV(ZVifChain1 *pChain, const SSpriteArray *pArray) {
    if (pChain->GetAvailSize() < UV_PACKET_MIN_FREE_QUADS) {
        return;
    }
    uint32 lNrSprites = pArray->lNumSprites;
    SSpriteArrayElementUV *pSprite = pArray->pSpritesUV;
    while (lNrSprites) {
        uint32 lPacketNrSprites = SPRITES_PER_UV_PACKET;
        if (lNrSprites < SPRITES_PER_UV_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
        pChain->BeginCntPacket(SPRITE_UV_VIF_UNPACK_HEADER);
        pChain->Add32(lPacketNrSprites);
        pChain->Add32(0xb);
        pChain->Add32(SPRITE_UV_NEAR_PLANE);
        pChain->Add32(SPRITE_UV_FAR_PLANE);
        pChain->EndPacket();
        pChain->BeginCntPacket((static_cast<uint64>(SPRITE_UV_VIF_UNPACK_VERTICES | lPacketNrSprites * 3 << 16) << 32) | VIF_STCYCL_1_1);
        VU1GenSprite *pElement = reinterpret_cast<VU1GenSprite *>(pChain->Current());
        for (uint32 i = 0; i != lPacketNrSprites; i++) {
            v3copy(pElement->Position, pSprite->p);
            pElement->UVLowerLeft[0] = pSprite->u[0];
            pElement->UVLowerLeft[1] = pSprite->v[0];
            pElement->UVUpperRight[0] = pSprite->u[1];
            pElement->UVUpperRight[1] = pSprite->v[1];
            uint32 lColor = pSprite->lColor;
            uint32 lAlpha = lColor >> 26;
            pElement->Color[0] = (lColor >> 17) & 0x7f;
            pElement->Color[1] = (lColor >> 9) & 0x7f;
            uint32 lBlue = (lColor >> 1) & 0x7f;
            pElement->Color[2] = (lAlpha << 12) | lBlue;
            pElement->fScale = pSprite->fScale[1] * SPRITE_UV_SCALE;
            pElement->fScale1 = pSprite->fScale[0] * SPRITE_UV_SCALE;
            pSprite++;
            pElement++;
        }
        pChain->SetCurrent(pChain->Current() + lPacketNrSprites * sizeof(VU1GenSprite));
        pChain->EndPacket();
        uint64 llExecute = static_cast<uint64>(iGeneralExecute | VIFCODE_MSCAL) << 32;
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(llExecute);
        lNrSprites -= lPacketNrSprites;
    }
}

static const uint32 SPRITES_PER_RAW_PACKET = 0x14;
static const uint32 RAW_PACKET_MIN_FREE_QUADS = 0x140;
static const uint32 SPRITE_RAW_UNPACK_PARAMS = 0x9;
static const uint32 SPRITE_RAW_QUADWORDS_PER_SPRITE = 0xc;
static const uint64 SPRITE_RAW_VIF_UNPACK_HEADER = 0x6c01800001000101;

// 0x002b0a88: ZOldViewPS2::DrawSpritesArrayRaw (760 bytes)
void ZOldViewPS2::DrawSpritesArrayRaw(ZVifChain1 *pChain, const SSpriteArray *pArray) {
    if (pChain->GetAvailSize() < RAW_PACKET_MIN_FREE_QUADS) {
        return;
    }
    uint32 lNrSprites = pArray->lNumSprites;
    const SSpriteArrayElementRaw *pSprite = pArray->pSpritesRaw;
    while (lNrSprites) {
        uint32 lPacketNrSprites = SPRITES_PER_RAW_PACKET;
        if (lNrSprites < SPRITES_PER_RAW_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(SPRITE_RAW_VIF_UNPACK_HEADER);
        pChain->Add32(lPacketNrSprites);
        pChain->Add32(SPRITE_RAW_UNPACK_PARAMS);
        pChain->Add32(SPRITE_NEAR_PLANE);
        pChain->Add32(SPRITE_FAR_PLANE);
        pChain->EndPacket();
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64((static_cast<uint64>(SPRITE_VIF_UNPACK_VERTICES | lPacketNrSprites * SPRITE_RAW_QUADWORDS_PER_SPRITE << 16) << 32) | VIF_STCYCL_1_1);
        VU1RawSprite *pRaw = reinterpret_cast<VU1RawSprite *>(pChain->Current());
        const uint32 lCornerOrder[4] = { 0, 1, 3, 2 };
        for (uint32 i = 0; i != lPacketNrSprites; i++, pSprite++) {
            VU1RawCorner *pCorner = pRaw->Corners;
            pRaw->Corners[0].UV[0] = pSprite->uv[0];
            pRaw->Corners[0].UV[1] = pSprite->uv[1];
            pRaw->Corners[1].UV[0] = pSprite->uv[2];
            pRaw->Corners[1].UV[1] = pSprite->uv[3];
            pRaw->Corners[2].UV[0] = pSprite->uv[6];
            pRaw->Corners[2].UV[1] = pSprite->uv[7];
            pRaw->Corners[3].UV[0] = pSprite->uv[4];
            pRaw->Corners[3].UV[1] = pSprite->uv[5];
            for (uint32 j = 0; j < 4; j++, pCorner++) {
                pCorner->Position[0] = pSprite->p[0] + pSprite->vertex[lCornerOrder[j]][0] * pSprite->fScale[0];
                pCorner->Position[1] = pSprite->p[1] + pSprite->vertex[lCornerOrder[j]][1] * pSprite->fScale[1];
                pCorner->Position[2] = pSprite->p[2] + pSprite->vertex[lCornerOrder[j]][2];
                uint32 lColor = pSprite->lColor[j];
                pCorner->Color[3] = lColor >> 26;
                pCorner->Color[0] = (lColor >> 17) & 0x7f;
                pCorner->Color[1] = (lColor >> 9) & 0x7f;
                pCorner->Color[2] = (lColor >> 1) & 0x7f;
            }
            pRaw++;
        }
        pChain->SetCurrent(pChain->Current() + lPacketNrSprites * sizeof(VU1RawSprite));
        pChain->EndPacket();
        uint64 llExecute = static_cast<uint64>(iGeneralExecuteRaw | VIFCODE_MSCAL) << 32;
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(llExecute);
        lNrSprites -= lPacketNrSprites;
    }
}

// A box array above 100 sprites travels as one reference of 200 quads and a
// second reference for the remainder; the vertex data unpack banks differ too.
static const uint64 SPRITE_ARRAY_VIF_UNPACK_ALL = 0x6cc8027001000101;
static const uint64 SPRITE_ARRAY_VIF_UNPACK_PARAMS = 0x6c01800001000101;
static const uint64 SPRITE_ARRAY_VIF_UNPACK_CORNERS = 0x6808800101000101;
static const uint64 SPRITE_ARRAY_VIF_UNPACK_VERTICES = 0x6c01800901000101;
static const uint32 SPRITE_ARRAY_VIF_UNPACK_BASE = 0x6c000270;
static const uint32 SPRITE_ARRAY_VU_VERTICES = 0x270;
static const uint32 SPRITES_PER_ARRAY_PACKET = 0xc8;
static const uint32 SPRITE_ARRAY_SPLIT_COUNT = 0x64;
static const uint32 SPRITE_BOX_CORNER_QUADS = 6;

// 0x002b0d80: ZOldViewPS2::DrawSpritesBox (648 bytes)
void ZOldViewPS2::DrawSpritesBox(ZVifChain1 *pChain, const SSpriteArrayBox *pArrayBox) {
    const SSpriteArrayElementBox *pSprite = reinterpret_cast<const SSpriteArrayElementBox *>(pArrayBox->pSprites);
    uint32 lNrSprites = pArrayBox->lNumSprites;
    while (lNrSprites) {
        pChain->AddRefPacket(0, 0, static_cast<uint64>(VIFCODE_FLUSH) << 32);
        uint32 lPacketNrSprites = SPRITES_PER_ARRAY_PACKET;
        if (lNrSprites < SPRITES_PER_ARRAY_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        if (lPacketNrSprites > SPRITE_ARRAY_SPLIT_COUNT) {
            uint32 lQuatSize = (lPacketNrSprites - SPRITE_ARRAY_SPLIT_COUNT) << 1;
            pChain->AddRefPacket(pSprite, SPRITES_PER_ARRAY_PACKET, SPRITE_ARRAY_VIF_UNPACK_ALL);
            pChain->AddRefPacket(pSprite + SPRITE_ARRAY_SPLIT_COUNT, lQuatSize, (static_cast<uint64>(VIFCODE_UNPACK_V4_32 | lQuatSize << 16 | (SPRITE_ARRAY_VU_VERTICES + lQuatSize)) << 32) | VIF_STCYCL_1_1);
        } else {
            pChain->AddRefPacket(pSprite, lPacketNrSprites * 2, (static_cast<uint64>(SPRITE_ARRAY_VIF_UNPACK_BASE | lPacketNrSprites * 2 << 16) << 32) | VIF_STCYCL_1_1);
        }
        pSprite += lPacketNrSprites;
        for (uint32 i = 0; i != pArrayBox->lNrBoxes; i++) {
            SSpriteBox *pBox = pArrayBox->pBoxes[i];
            pChain->BeginCntPacket(SPRITE_ARRAY_VIF_UNPACK_PARAMS);
            pChain->Add32(lPacketNrSprites);
            pChain->Add32(pBox->lMask);
            pChain->Add32(reinterpret_cast<const uint32 &>(pArrayBox->fNear));
            pChain->Add32(reinterpret_cast<const uint32 &>(pArrayBox->fFar));
            pChain->EndPacket();
            pChain->AddRefPacket(pBox, SPRITE_BOX_CORNER_QUADS, SPRITE_ARRAY_VIF_UNPACK_CORNERS);
            uint32 lColor = pArrayBox->lColor;
            pChain->BeginCntPacket(SPRITE_ARRAY_VIF_UNPACK_VERTICES);
            pChain->Add32((lColor >> 17) & 0x7f);
            pChain->Add32((lColor >> 9) & 0x7f);
            pChain->Add32((lColor >> 1) & 0x7f);
            pChain->Add32(lColor >> 26);
            pChain->EndPacket();
            pChain->AddRefPacket(0, 0, VIF_MSCAL_ZERO);
        }
        lNrSprites -= lPacketNrSprites;
    }
}

// One sprite box is unpacked from six quads of corner and direction vectors,
// its scale parameters, and the vertex colour registers.
static const uint64 SPRITE_BOX_VIF_UNPACK_PARAMS = 0x6c01800001000101;
static const uint64 SPRITE_BOX_VIF_UNPACK_CORNERS = 0x6808800101000101;
static const uint64 SPRITE_BOX_VIF_UNPACK_VERTICES = 0x6c01800901000101;
static const uint32 SPRITE_BOX_VIF_UNPACK_VERTEX_BASE = 0x6c000270;
static const uint32 SPRITE_BOX_SCALE_RADIUS = 0x42c80000;
static const uint32 SPRITES_PER_BOX_PACKET = 0x55;

// 0x002b1008: ZOldViewPS2::DrawSpritesBoxScale (552 bytes)
void ZOldViewPS2::DrawSpritesBoxScale(ZVifChain1 *pChain, const SSpriteArrayBox *pArrayBox) {
    const SSpriteArrayElementBoxDirection *pSprite = reinterpret_cast<const SSpriteArrayElementBoxDirection *>(pArrayBox->pSprites);
    uint32 lNrSprites = pArrayBox->lNumSprites;
    if (!lNrSprites) {
        return;
    }
    while (lNrSprites) {
        uint32 lPacketNrSprites = SPRITES_PER_BOX_PACKET;
        if (lNrSprites < SPRITES_PER_BOX_PACKET) {
            lPacketNrSprites = lNrSprites;
        }
        pChain->Add32(DMATAG_REF);
        pChain->Add32(0);
        pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
        pChain->Add32(DMATAG_REF | lPacketNrSprites * 3);
        pChain->Add32(reinterpret_cast<uint32>(pSprite));
        pChain->Add64((static_cast<uint64>(SPRITE_BOX_VIF_UNPACK_VERTEX_BASE | lPacketNrSprites * 3 << 16) << 32) | VIF_STCYCL_1_1);
        pSprite += lPacketNrSprites;
        for (uint32 i = 0; i != pArrayBox->lNrBoxes; i++) {
            SSpriteBox *pBox = pArrayBox->pBoxes[i];
            pChain->BeginPacket();
            pChain->Add32(DMATAG_CNT);
            pChain->Add32(0);
            pChain->Add64(SPRITE_BOX_VIF_UNPACK_PARAMS);
            pChain->Add32(lPacketNrSprites);
            pChain->Add32(pBox->lMask);
            pChain->Add32(SPRITE_BOX_SCALE_RADIUS);
            pChain->Add32(reinterpret_cast<const uint32 &>(pArrayBox->fFar));
            pChain->EndPacket();
            pChain->Add32(DMATAG_REF | SPRITE_BOX_CORNER_QUADS);
            pChain->Add32(reinterpret_cast<uint32>(pBox));
            pChain->Add64(SPRITE_BOX_VIF_UNPACK_CORNERS);
            uint32 lColor = pArrayBox->lColor;
            pChain->BeginPacket();
            pChain->Add32(DMATAG_CNT);
            pChain->Add32(0);
            pChain->Add64(SPRITE_BOX_VIF_UNPACK_VERTICES);
            pChain->Add32((lColor >> 17) & 0x7f);
            pChain->Add32((lColor >> 9) & 0x7f);
            pChain->Add32((lColor >> 1) & 0x7f);
            pChain->Add32(lColor >> 26);
            pChain->EndPacket();
            uint64 llExecute = static_cast<uint64>(iDrawDrop | VIFCODE_MSCAL) << 32;
            pChain->Add32(DMATAG_REF);
            pChain->Add32(0);
            pChain->Add64(llExecute);
        }
        lNrSprites -= lPacketNrSprites;
    }
}

static const uint32 CLEAR_BUFFER_Q = 0x3f800000;
static const uint64 CLEAR_BUFFER_PRIM_SPRITE = 6;
static const uint64 CLEAR_BUFFER_BATCH_TAG = static_cast<uint64>(9) << 58;
static const uint64 CLEAR_BUFFER_REGS = 0x55;

// 0x002b1230: ZOldViewPS2::AddClearBufferSprite (560 bytes)
void ZOldViewPS2::AddClearBufferSprite(ZVifChain1 *pChain, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, uint32 lColor) {
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    int lRemain = lEndX - lStartX;
    int lStartWidth = 0;
    int lSegments;
    int lLastWidth;
    uint64 lOffsetY;
    int Color[4];
    int nLoop;
    SPackedSpriteVertexPair vertexPair;
    uint32 lCurX;
    if (lStartX & 31) {
        lStartWidth = 32 - (lStartX & 31);
        lRemain -= lStartWidth;
    }
    lSegments = lRemain / 32;
    lLastWidth = lRemain - lSegments * 32;
    lStartX <<= 4;
    lStartY <<= 4;
    lEndY <<= 4;
    uint32 lOffsetX = 0x8000 - ((pSetup->GetDrawBufferX() >> 1) << 4);
    lOffsetY = 0x8000 - ((pSetup->GetDrawBufferY() >> 1) << 4);
    Color[0] = (lColor >> 16) & 0xff;
    Color[1] = (lColor >> 8) & 0xff;
    Color[2] = lColor & 0xff;
    Color[3] = lColor >> 24;
    pChain->AddReg(GIF_REG_AD, GIFTAG_ONE_REG | 2);
    pChain->AddReg(GS_REG_RGBAQ, ZDMAChain::RegisterField(Color[3], 24) | ZDMAChain::RegisterField(Color[2], 16) | ZDMAChain::RegisterField(CLEAR_BUFFER_Q, 32) | ZDMAChain::RegisterField(Color[1], 8) | ZDMAChain::RegisterField(Color[0], 0));
    pChain->AddReg(GS_REG_PRIM, CLEAR_BUFFER_PRIM_SPRITE);
    nLoop = lStartWidth > 0;
    nLoop += lLastWidth > 0;
    pChain->AddReg(CLEAR_BUFFER_REGS, CLEAR_BUFFER_BATCH_TAG | 0x8000 | (nLoop + lSegments));
    vertexPair.vertices[0].y = lOffsetY + lStartY;
    vertexPair.vertices[0].z = 0;
    vertexPair.vertices[1].y = lOffsetY + lEndY;
    vertexPair.vertices[1].z = 0;
    lCurX = lStartX + lOffsetX;
    if (lStartWidth > 0) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += lStartWidth << 4;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
    for (int lSeg = 0; lSeg < lSegments; lSeg++) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += 0x200;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
    if (lLastWidth > 0) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += lLastWidth << 4;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
}

// 0x002b1460: ZOldViewPS2::DrawSeamsLayerFixup (200 bytes)
void ZOldViewPS2::DrawSeamsLayerFixup(ZVifChain1 *pVifDrawChain) {
    if (m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_WIREFRAME) {
        return;
    }
    ZPS2Setup *pSetup = &m_pRenderDraw->m_Setup;
    uint32 lZPage = pSetup->m_lDrawZBufferStart >> 11;
    uint32 lPage = pSetup->m_lDrawBufferStart >> 11;
    uint32 lSizeX = pSetup->m_lDrawBufferX;
    uint32 lSizeY = pSetup->m_lDrawBufferY;
    g_2DFunctions.TransferProgram(pVifDrawChain);
    g_2DFunctions.OffsetFrame(pVifDrawChain, lPage, lPage, lZPage, lSizeX, lSizeX, lSizeY, 0x18, 0x18, 0xFF000000, false);
}

// 0x002b1528: ZOldViewPS2::ExitVsExitChck (1504 bytes)
// The original body is IOI's hand-written VU0 macro-mode clip test: it keeps
// the four corners and the four input planes in the COP1 registers, builds one
// flag word per corner with the sign bit of each plane dot product, and rebuilds
// the four side planes of the quad with rsqrt. Nothing here is compiler output,
// so the sequence is kept verbatim with the C++ operands bound to their
// argument registers.
bool ZOldViewPS2::ExitVsExitChck(SRenderExit *pCommView, const float *pCorners, const SRenderExit &Exitin) const {
    register SRenderExit *pView __asm__("$5") = pCommView;
    register const float *pCorner __asm__("$6") = pCorners;
    register const SRenderExit *pExit __asm__("$7") = &Exitin;
    register uint32 uRes __asm__("$2");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "mtc1 $0, $f31\n\t"
        "daddu $2, $0, $0\n\t"
        "lwc1 $f0, 0x0($7)\n\t"
        "daddu $8, $0, $0\n\t"
        "lwc1 $f1, 0x4($7)\n\t"
        "daddu $9, $0, $0\n\t"
        "lwc1 $f2, 0x8($7)\n\t"
        "daddu $10, $0, $0\n\t"
        "mtc1 $0, $f3\n\t"
        "daddu $11, $0, $0\n\t"
        "lwc1 $f16, 0x0($6)\n\t"
        "lwc1 $f17, 0x4($6)\n\t"
        "lwc1 $f18, 0x8($6)\n\t"
        "lwc1 $f19, 0xc($6)\n\t"
        "lwc1 $f20, 0x10($6)\n\t"
        "lwc1 $f21, 0x14($6)\n\t"
        "lwc1 $f22, 0x18($6)\n\t"
        "lwc1 $f23, 0x1c($6)\n\t"
        "lwc1 $f24, 0x20($6)\n\t"
        "lwc1 $f25, 0x24($6)\n\t"
        "lwc1 $f26, 0x28($6)\n\t"
        "lwc1 $f27, 0x2c($6)\n\t"
        "adda.s $f31, $f3\n\t"
        "madda.s $f16, $f0\n\t"
        "madda.s $f17, $f1\n\t"
        "madd.s $f29, $f18, $f2\n\t"
        "adda.s $f31, $f3\n\t"
        "ori $12, $8, 0x1\n\t"
        "madda.s $f19, $f0\n\t"
        "ori $13, $9, 0x1\n\t"
        "madda.s $f20, $f1\n\t"
        "ori $14, $10, 0x1\n\t"
        "madd.s $f30, $f21, $f2\n\t"
        "ori $15, $11, 0x1\n\t"
        "mfc1 $24, $f29\n\t"
        "adda.s $f31, $f3\n\t"
        "madda.s $f22, $f0\n\t"
        "madda.s $f23, $f1\n\t"
        "madd.s $f29, $f24, $f2\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $8, $12, $25\n\t"
        "adda.s $f31, $f3\n\t"
        "madda.s $f25, $f0\n\t"
        "madda.s $f26, $f1\n\t"
        "madd.s $f30, $f27, $f2\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f29\n\t"
        "movz $9, $13, $25\n\t"
        "mtc1 $0, $f7\n\t"
        "lwc1 $f4, 0xc($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $10, $14, $25\n\t"
        "lwc1 $f5, 0x10($7)\n\t"
        "and $12, $9, $8\n\t"
        "lwc1 $f6, 0x14($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "adda.s $f31, $f7\n\t"
        "and $12, $10, $12\n\t"
        "madda.s $f16, $f4\n\t"
        "movz $11, $15, $25\n\t"
        "madda.s $f17, $f5\n\t"
        "and $12, $11, $12\n\t"
        "bnez $12, L32\n\t"
        "madd.s $f29, $f18, $f6\n\t"
        "adda.s $f31, $f7\n\t"
        "ori $12, $8, 0x2\n\t"
        "madda.s $f19, $f4\n\t"
        "ori $13, $9, 0x2\n\t"
        "madda.s $f20, $f5\n\t"
        "ori $14, $10, 0x2\n\t"
        "madd.s $f30, $f21, $f6\n\t"
        "ori $15, $11, 0x2\n\t"
        "mfc1 $24, $f29\n\t"
        "adda.s $f31, $f7\n\t"
        "madda.s $f22, $f4\n\t"
        "madda.s $f23, $f5\n\t"
        "madd.s $f29, $f24, $f6\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $8, $12, $25\n\t"
        "adda.s $f31, $f7\n\t"
        "madda.s $f25, $f4\n\t"
        "madda.s $f26, $f5\n\t"
        "madd.s $f30, $f27, $f6\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f29\n\t"
        "movz $9, $13, $25\n\t"
        "mtc1 $0, $f11\n\t"
        "lwc1 $f8, 0x18($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $10, $14, $25\n\t"
        "lwc1 $f9, 0x1c($7)\n\t"
        "and $12, $9, $8\n\t"
        "lwc1 $f10, 0x20($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "adda.s $f31, $f11\n\t"
        "and $12, $10, $12\n\t"
        "madda.s $f16, $f8\n\t"
        "movz $11, $15, $25\n\t"
        "madda.s $f17, $f9\n\t"
        "and $12, $11, $12\n\t"
        "bnez $12, L32\n\t"
        "madd.s $f29, $f18, $f10\n\t"
        "adda.s $f31, $f11\n\t"
        "ori $12, $8, 0x4\n\t"
        "madda.s $f19, $f8\n\t"
        "ori $13, $9, 0x4\n\t"
        "madda.s $f20, $f9\n\t"
        "ori $14, $10, 0x4\n\t"
        "madd.s $f30, $f21, $f10\n\t"
        "ori $15, $11, 0x4\n\t"
        "mfc1 $24, $f29\n\t"
        "adda.s $f31, $f11\n\t"
        "madda.s $f22, $f8\n\t"
        "madda.s $f23, $f9\n\t"
        "madd.s $f29, $f24, $f10\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $8, $12, $25\n\t"
        "adda.s $f31, $f11\n\t"
        "madda.s $f25, $f8\n\t"
        "madda.s $f26, $f9\n\t"
        "madd.s $f30, $f27, $f10\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f29\n\t"
        "movz $9, $13, $25\n\t"
        "mtc1 $0, $f15\n\t"
        "lwc1 $f12, 0x24($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $10, $14, $25\n\t"
        "lwc1 $f13, 0x28($7)\n\t"
        "and $12, $9, $8\n\t"
        "lwc1 $f14, 0x2c($7)\n\t"
        "dsrl $25, $24, 31\n\t"
        "adda.s $f31, $f15\n\t"
        "and $12, $10, $12\n\t"
        "madda.s $f16, $f12\n\t"
        "movz $11, $15, $25\n\t"
        "madda.s $f17, $f13\n\t"
        "and $12, $11, $12\n\t"
        "bnez $12, L32\n\t"
        "madd.s $f29, $f18, $f14\n\t"
        "adda.s $f31, $f15\n\t"
        "ori $12, $8, 0x8\n\t"
        "madda.s $f19, $f12\n\t"
        "ori $13, $9, 0x8\n\t"
        "madda.s $f20, $f13\n\t"
        "ori $14, $10, 0x8\n\t"
        "madd.s $f30, $f21, $f14\n\t"
        "ori $15, $11, 0x8\n\t"
        "mfc1 $24, $f29\n\t"
        "adda.s $f31, $f15\n\t"
        "madda.s $f22, $f12\n\t"
        "madda.s $f23, $f13\n\t"
        "madd.s $f29, $f24, $f14\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $8, $12, $25\n\t"
        "adda.s $f31, $f15\n\t"
        "madda.s $f25, $f12\n\t"
        "madda.s $f26, $f13\n\t"
        "madd.s $f30, $f27, $f14\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f29\n\t"
        "movz $9, $13, $25\n\t"
        "dsrl $25, $24, 31\n\t"
        "mfc1 $24, $f30\n\t"
        "movz $10, $14, $25\n\t"
        "and $12, $9, $8\n\t"
        "dsrl $25, $24, 31\n\t"
        "and $12, $10, $12\n\t"
        "movz $11, $15, $25\n\t"
        "and $12, $11, $12\n\t"
        "lui $24, 0x3f80\n\t"
        "bnez $12, L32\n\t"
        "mtc1 $24, $f30\n\t"
        "mula.s $f17, $f21\n\t"
        "msub.s $f0, $f18, $f20\n\t"
        "mula.s $f18, $f19\n\t"
        "msub.s $f1, $f16, $f21\n\t"
        "mula.s $f16, $f20\n\t"
        "msub.s $f2, $f19, $f17\n\t"
        "mula.s $f0, $f0\n\t"
        "madda.s $f1, $f1\n\t"
        "madd.s $f28, $f2, $f2\n\t"
        "rsqrt.s $f28, $f30, $f28\n\t"
        "mula.s $f20, $f24\n\t"
        "msub.s $f4, $f21, $f23\n\t"
        "mula.s $f21, $f22\n\t"
        "msub.s $f5, $f19, $f24\n\t"
        "mula.s $f19, $f23\n\t"
        "msub.s $f6, $f22, $f20\n\t"
        "mula.s $f4, $f4\n\t"
        "madda.s $f5, $f5\n\t"
        "madd.s $f29, $f6, $f6\n\t"
        "rsqrt.s $f29, $f30, $f29\n\t"
        "mul.s $f0, $f0, $f28\n\t"
        "mul.s $f1, $f1, $f28\n\t"
        "mul.s $f2, $f2, $f28\n\t"
        "mula.s $f23, $f27\n\t"
        "msub.s $f8, $f24, $f26\n\t"
        "mula.s $f24, $f25\n\t"
        "msub.s $f9, $f22, $f27\n\t"
        "mula.s $f22, $f26\n\t"
        "msub.s $f10, $f23, $f25\n\t"
        "mula.s $f8, $f8\n\t"
        "madda.s $f9, $f9\n\t"
        "madd.s $f28, $f10, $f10\n\t"
        "rsqrt.s $f28, $f30, $f28\n\t"
        "mul.s $f4, $f4, $f29\n\t"
        "mul.s $f5, $f5, $f29\n\t"
        "mul.s $f6, $f6, $f29\n\t"
        "mula.s $f26, $f18\n\t"
        "daddu $12, $8, $0\n\t"
        "msub.s $f12, $f27, $f17\n\t"
        "and $8, $9, $8\n\t"
        "mula.s $f27, $f16\n\t"
        "and $9, $10, $9\n\t"
        "msub.s $f13, $f25, $f18\n\t"
        "and $10, $11, $10\n\t"
        "mula.s $f25, $f17\n\t"
        "and $11, $12, $11\n\t"
        "msub.s $f14, $f26, $f16\n\t"
        "andi $12, $8, 0x1\n\t"
        "mula.s $f12, $f12\n\t"
        "andi $13, $9, 0x1\n\t"
        "madda.s $f13, $f13\n\t"
        "andi $14, $10, 0x1\n\t"
        "madd.s $f29, $f14, $f14\n\t"
        "andi $15, $11, 0x1\n\t"
        "rsqrt.s $f29, $f30, $f29\n\t"
        "bnez $12, L16\n\t"
        "mul.s $f8, $f8, $f28\n\t"
        "L0:\n\t"
        "bnez $13, L17\n\t"
        "mul.s $f9, $f9, $f28\n\t"
        "L1:\n\t"
        "bnez $14, L18\n\t"
        "mul.s $f10, $f10, $f28\n\t"
        "L2:\n\t"
        "mul.s $f12, $f12, $f29\n\t"
        "andi $12, $8, 0x2\n\t"
        "mul.s $f13, $f13, $f29\n\t"
        "bnez $15, L19\n\t"
        "mul.s $f14, $f14, $f29\n\t"
        "L3:\n\t"
        "bnez $12, L20\n\t"
        "andi $13, $9, 0x2\n\t"
        "L4:\n\t"
        "bnez $13, L21\n\t"
        "andi $14, $10, 0x2\n\t"
        "L5:\n\t"
        "bnez $14, L22\n\t"
        "andi $15, $11, 0x2\n\t"
        "L6:\n\t"
        "bnez $15, L23\n\t"
        "andi $12, $8, 0x4\n\t"
        "L7:\n\t"
        "bnez $12, L24\n\t"
        "andi $13, $9, 0x4\n\t"
        "L8:\n\t"
        "bnez $13, L25\n\t"
        "andi $14, $10, 0x4\n\t"
        "L9:\n\t"
        "bnez $14, L26\n\t"
        "andi $15, $11, 0x4\n\t"
        "L10:\n\t"
        "bnez $15, L27\n\t"
        "andi $12, $8, 0x8\n\t"
        "L11:\n\t"
        "bnez $12, L28\n\t"
        "andi $13, $9, 0x8\n\t"
        "L12:\n\t"
        "bnez $13, L29\n\t"
        "andi $14, $10, 0x8\n\t"
        "L13:\n\t"
        "bnez $14, L30\n\t"
        "andi $15, $11, 0x8\n\t"
        "L14:\n\t"
        "bnez $15, L31\n\t"
        "sll $0, $0, 0\n\t"
        "L15:\n\t"
        "swc1 $f0, 0x0($5)\n\t"
        "swc1 $f1, 0x4($5)\n\t"
        "swc1 $f2, 0x8($5)\n\t"
        "swc1 $f4, 0xc($5)\n\t"
        "swc1 $f5, 0x10($5)\n\t"
        "swc1 $f6, 0x14($5)\n\t"
        "swc1 $f8, 0x18($5)\n\t"
        "swc1 $f9, 0x1c($5)\n\t"
        "swc1 $f10, 0x20($5)\n\t"
        "swc1 $f12, 0x24($5)\n\t"
        "swc1 $f13, 0x28($5)\n\t"
        "daddiu $2, $0, 0x1\n\t"
        "b L32\n\t"
        "swc1 $f14, 0x2c($5)\n\t"
        "L16:\n\t"
        "lwc1 $f0, 0x0($7)\n\t"
        "lwc1 $f1, 0x4($7)\n\t"
        "b L0\n\t"
        "lwc1 $f2, 0x8($7)\n\t"
        "L17:\n\t"
        "lwc1 $f4, 0x0($7)\n\t"
        "lwc1 $f5, 0x4($7)\n\t"
        "b L1\n\t"
        "lwc1 $f6, 0x8($7)\n\t"
        "L18:\n\t"
        "lwc1 $f8, 0x0($7)\n\t"
        "lwc1 $f9, 0x4($7)\n\t"
        "b L2\n\t"
        "lwc1 $f10, 0x8($7)\n\t"
        "L19:\n\t"
        "lwc1 $f12, 0x0($7)\n\t"
        "lwc1 $f13, 0x4($7)\n\t"
        "b L3\n\t"
        "lwc1 $f14, 0x8($7)\n\t"
        "L20:\n\t"
        "lwc1 $f0, 0xc($7)\n\t"
        "lwc1 $f1, 0x10($7)\n\t"
        "b L4\n\t"
        "lwc1 $f2, 0x14($7)\n\t"
        "L21:\n\t"
        "lwc1 $f4, 0xc($7)\n\t"
        "lwc1 $f5, 0x10($7)\n\t"
        "b L5\n\t"
        "lwc1 $f6, 0x14($7)\n\t"
        "L22:\n\t"
        "lwc1 $f8, 0xc($7)\n\t"
        "lwc1 $f9, 0x10($7)\n\t"
        "b L6\n\t"
        "lwc1 $f10, 0x14($7)\n\t"
        "L23:\n\t"
        "lwc1 $f12, 0xc($7)\n\t"
        "lwc1 $f13, 0x10($7)\n\t"
        "b L7\n\t"
        "lwc1 $f14, 0x14($7)\n\t"
        "L24:\n\t"
        "lwc1 $f0, 0x18($7)\n\t"
        "lwc1 $f1, 0x1c($7)\n\t"
        "b L8\n\t"
        "lwc1 $f2, 0x20($7)\n\t"
        "L25:\n\t"
        "lwc1 $f4, 0x18($7)\n\t"
        "lwc1 $f5, 0x1c($7)\n\t"
        "b L9\n\t"
        "lwc1 $f6, 0x20($7)\n\t"
        "L26:\n\t"
        "lwc1 $f8, 0x18($7)\n\t"
        "lwc1 $f9, 0x1c($7)\n\t"
        "b L10\n\t"
        "lwc1 $f10, 0x20($7)\n\t"
        "L27:\n\t"
        "lwc1 $f12, 0x18($7)\n\t"
        "lwc1 $f13, 0x1c($7)\n\t"
        "b L11\n\t"
        "lwc1 $f14, 0x20($7)\n\t"
        "L28:\n\t"
        "lwc1 $f0, 0x24($7)\n\t"
        "lwc1 $f1, 0x28($7)\n\t"
        "b L12\n\t"
        "lwc1 $f2, 0x2c($7)\n\t"
        "L29:\n\t"
        "lwc1 $f4, 0x24($7)\n\t"
        "lwc1 $f5, 0x28($7)\n\t"
        "b L13\n\t"
        "lwc1 $f6, 0x2c($7)\n\t"
        "L30:\n\t"
        "lwc1 $f8, 0x24($7)\n\t"
        "lwc1 $f9, 0x28($7)\n\t"
        "b L14\n\t"
        "lwc1 $f10, 0x2c($7)\n\t"
        "L31:\n\t"
        "lwc1 $f12, 0x24($7)\n\t"
        "lwc1 $f13, 0x28($7)\n\t"
        "b L15\n\t"
        "lwc1 $f14, 0x2c($7)\n\t"
        "L32:\n\t"
        ".set reorder\n\t"
        : "=&r"(uRes)
        : "r"(pView), "r"(pCorner), "r"(pExit)
        : "memory", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
    return uRes != 0;
}

// 0x002b1b08: ZOldViewPS2::InitializeExit (752 bytes)
bool ZOldViewPS2::InitializeExit(float *pFarCorners, float *vPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const {
    register float *pFar __asm__("$5") = pFarCorners;
    register float *pPlane __asm__("$6") = vPlane;
    register float *pCorner __asm__("$7") = pCorners;
    register const float *pMatrix __asm__("$15") = m0;
    register const float *pPosition __asm__("$9") = p0;
    register const ZROOM::ZExit *pRoomExit __asm__("$10") = pExit;
    register uint32 uRes __asm__("$2");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f0, 0x0($10)\n\t"
        "daddu $2, $0, $0\n\t"
        "lwc1 $f3, 0xC($10)\n\t"
        "lwc1 $f1, 0x4($10)\n\t"
        "lwc1 $f4, 0x10($10)\n\t"
        "lwc1 $f2, 0x8($10)\n\t"
        "lwc1 $f5, 0x14($10)\n\t"
        "lwc1 $f6, 0x18($10)\n\t"
        "lwc1 $f7, 0x1C($10)\n\t"
        "lwc1 $f8, 0x20($10)\n\t"
        "lwc1 $f12, 0x18($15)\n\t"
        "lwc1 $f13, 0x1C($15)\n\t"
        "lwc1 $f14, 0x20($15)\n\t"
        "lwc1 $f15, 0xC($15)\n\t"
        "lwc1 $f16, 0x10($15)\n\t"
        "lwc1 $f17, 0x14($15)\n\t"
        "lwc1 $f18, 0x0($15)\n\t"
        "lwc1 $f19, 0x4($15)\n\t"
        "lwc1 $f20, 0x8($15)\n\t"
        "lwc1 $f21, 0x0($9)\n\t"
        "lwc1 $f22, 0x4($9)\n\t"
        "lwc1 $f23, 0x8($9)\n\t"
        "sub.s $f27, $f4, $f1\n\t"
        "sub.s $f31, $f8, $f2\n\t"
        "sub.s $f28, $f5, $f2\n\t"
        "sub.s $f30, $f7, $f1\n\t"
        "sub.s $f29, $f6, $f0\n\t"
        "sub.s $f26, $f3, $f0\n\t"
        "mula.s $f27, $f31\n\t"
        "msub.s $f9, $f30, $f28\n\t"
        "mula.s $f28, $f29\n\t"
        "msub.s $f10, $f31, $f26\n\t"
        "mula.s $f26, $f30\n\t"
        "msub.s $f11, $f29, $f27\n\t"
        "mula.s $f0, $f12\n\t"
        "madda.s $f1, $f15\n\t"
        "madd.s $f27, $f2, $f18\n\t"
        "mula.s $f0, $f13\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f28, $f2, $f19\n\t"
        "mula.s $f0, $f14\n\t"
        "madda.s $f1, $f17\n\t"
        "madd.s $f29, $f2, $f20\n\t"
        "mula.s $f9, $f12\n\t"
        "madda.s $f10, $f15\n\t"
        "madd.s $f24, $f11, $f18\n\t"
        "add.s $f0, $f21, $f27\n\t"
        "mula.s $f9, $f13\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f25, $f11, $f19\n\t"
        "add.s $f1, $f22, $f28\n\t"
        "mula.s $f9, $f14\n\t"
        "madda.s $f10, $f17\n\t"
        "madd.s $f26, $f11, $f20\n\t"
        "add.s $f2, $f23, $f29\n\t"
        "suba.s $f0, $f0\n\t"
        "msuba.s $f0, $f24\n\t"
        "msuba.s $f1, $f25\n\t"
        "msub.s $f27, $f2, $f26\n\t"
        "lwc1 $f9, 0x0($5)\n\t"
        "lwc1 $f10, 0x4($5)\n\t"
        "mtc1 $0, $f30\n\t"
        "mfc1 $8, $f27\n\t"
        "lwc1 $f11, 0x8($5)\n\t"
        "nop\n\t"
        "blez $8, IE2\n\t"
        "adda.s $f30, $f27\n\t"
        "madda.s $f9, $f24\n\t"
        "madda.s $f10, $f25\n\t"
        "madd.s $f31, $f11, $f26\n\t"
        "lwc1 $f9, 0xC($5)\n\t"
        "lwc1 $f10, 0x10($5)\n\t"
        "lwc1 $f11, 0x14($5)\n\t"
        "mfc1 $8, $f31\n\t"
        "adda.s $f30, $f27\n\t"
        "nop\n\t"
        "bltz $8, IE1\n\t"
        "madda.s $f9, $f24\n\t"
        "madda.s $f10, $f25\n\t"
        "madd.s $f31, $f11, $f26\n\t"
        "lwc1 $f9, 0x18($5)\n\t"
        "lwc1 $f10, 0x1C($5)\n\t"
        "lwc1 $f11, 0x20($5)\n\t"
        "mfc1 $8, $f31\n\t"
        "adda.s $f30, $f27\n\t"
        "nop\n\t"
        "bltz $8, IE1\n\t"
        "madda.s $f9, $f24\n\t"
        "madda.s $f10, $f25\n\t"
        "madd.s $f31, $f11, $f26\n\t"
        "lwc1 $f9, 0x24($5)\n\t"
        "lwc1 $f10, 0x28($5)\n\t"
        "lwc1 $f11, 0x2C($5)\n\t"
        "mfc1 $8, $f31\n\t"
        "adda.s $f30, $f27\n\t"
        "nop\n\t"
        "bltz $8, IE1\n\t"
        "madda.s $f9, $f24\n\t"
        "madda.s $f10, $f25\n\t"
        "madd.s $f31, $f11, $f26\n\t"
        "mfc1 $8, $f31\n\t"
        "bgez $8, IE2\n\t"
        "nop\n\t"
        "IE1:\n\t"
        "lwc1 $f9, 0x24($10)\n\t"
        "addiu $2, $0, 0x1\n\t"
        "lwc1 $f10, 0x28($10)\n\t"
        "lwc1 $f11, 0x2C($10)\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f15\n\t"
        "madd.s $f28, $f5, $f18\n\t"
        "mula.s $f3, $f13\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f29, $f5, $f19\n\t"
        "mula.s $f3, $f14\n\t"
        "madda.s $f4, $f17\n\t"
        "madd.s $f30, $f5, $f20\n\t"
        "swc1 $f0, 0x0($7)\n\t"
        "add.s $f3, $f21, $f28\n\t"
        "add.s $f4, $f22, $f29\n\t"
        "add.s $f5, $f23, $f30\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f15\n\t"
        "madd.s $f28, $f8, $f18\n\t"
        "mula.s $f6, $f13\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f29, $f8, $f19\n\t"
        "mula.s $f6, $f14\n\t"
        "madda.s $f7, $f17\n\t"
        "madd.s $f30, $f8, $f20\n\t"
        "swc1 $f1, 0x4($7)\n\t"
        "add.s $f6, $f21, $f28\n\t"
        "add.s $f7, $f22, $f29\n\t"
        "add.s $f8, $f23, $f30\n\t"
        "mula.s $f9, $f12\n\t"
        "madda.s $f10, $f15\n\t"
        "madd.s $f28, $f11, $f18\n\t"
        "mula.s $f9, $f13\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f29, $f11, $f19\n\t"
        "mula.s $f9, $f14\n\t"
        "madda.s $f10, $f17\n\t"
        "madd.s $f30, $f11, $f20\n\t"
        "swc1 $f2, 0x8($7)\n\t"
        "add.s $f9, $f21, $f28\n\t"
        "add.s $f10, $f22, $f29\n\t"
        "add.s $f11, $f23, $f30\n\t"
        "swc1 $f3, 0xC($7)\n\t"
        "swc1 $f4, 0x10($7)\n\t"
        "swc1 $f5, 0x14($7)\n\t"
        "swc1 $f6, 0x18($7)\n\t"
        "swc1 $f7, 0x1C($7)\n\t"
        "swc1 $f8, 0x20($7)\n\t"
        "swc1 $f9, 0x24($7)\n\t"
        "swc1 $f10, 0x28($7)\n\t"
        "swc1 $f11, 0x2C($7)\n\t"
        "swc1 $f24, 0x0($6)\n\t"
        "swc1 $f25, 0x4($6)\n\t"
        "swc1 $f26, 0x8($6)\n\t"
        "swc1 $f27, 0xC($6)\n\t"
        "IE2:\n\t"
        ".set reorder\n\t"
        : "=&r"(uRes)
        : "r"(pFar), "r"(pPlane), "r"(pCorner), "r"(pMatrix), "r"(pPosition), "r"(pRoomExit)
        : "memory", "$8", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
    return uRes != 0;
}

// 0x002b1df8: ZCameraViewEntryPS2::Init (152 bytes)
void ZCameraViewEntryPS2::Init(ZOldViewBase *pViewBase) {
    ZCameraSpace CameraSpace;
    V4 View;
    const uint32 *pViewPort = pViewBase->Viewport();
    const uint32 *pScissorOverride = pViewBase->GetScissorOverride();
    if (pScissorOverride[2] != pScissorOverride[0]) {
        pViewPort = pScissorOverride;
    }
    CameraSpace = DrawEntry()->m_pCamera;
    CameraSpace.GetViewport(View);
    CalcScissor(&m_lScissor[0], View, reinterpret_cast<const int32 *>(pViewPort));
}

// 0x002b1e90: ZCameraViewEntryPS2::CalcScissor (260 bytes)
void ZCameraViewEntryPS2::CalcScissor(int32 *pScissor, const float *pView, const int32 *pViewPort) const {
    int32 width = static_cast<int32>(static_cast<float>(pViewPort[2] - pViewPort[0]) - 1.0f);
    int32 height = static_cast<int32>(static_cast<float>(pViewPort[3] - pViewPort[1]) - 1.0f);
    pScissor[0] = static_cast<int32>(pView[0] * width + 0.5f);
    pScissor[1] = static_cast<int32>((pView[0] + pView[2]) * width + 0.5f);
    pScissor[2] = static_cast<int32>(pView[1] * height + 0.5f);
    pScissor[3] = static_cast<int32>((pView[1] + pView[3]) * height + 0.5f);
    pScissor[0] += pViewPort[0];
    pScissor[1] += pViewPort[0];
    pScissor[2] += pViewPort[1];
    pScissor[3] += pViewPort[1];
}

// 0x002b1f94: ZCameraViewEntryPS2::CreateRootToCamera (32 bytes)
void ZCameraViewEntryPS2::CreateRootToCamera(float *mRootToCamera44) {
    mcpy44(mRootToCamera44, m_RootToCamera44);
}

// 0x002b1fb4: ZCameraViewEntryPS2::CreateTransferMatrix (116 bytes)
void ZCameraViewEntryPS2::CreateTransferMatrix(float *mCameraToView44, float *mRootToCamera44) {
    M44 mViewToCamera44;
    M44 mRootToView44;
    M44 mCameraToRoot44;
    tmat44(mViewToCamera44, mCameraToView44);
    tmat44(mCameraToRoot44, mRootToCamera44);
    mmmul44(mRootToView44, mViewToCamera44, mCameraToRoot44);
    tmat44(mCameraToView44, mRootToView44);
}

// 0x002b2028: ZCameraViewEntryPS2::CalcTransferMatrixAndClipPlanes (3360 bytes)
void ZCameraViewEntryPS2::CalcTransferMatrixAndClipPlanes(ZCameraSpace *pCameraSpace, ZOldViewPS2 *pViewPS2) {
    float ClipPlanesList[32];
    float ClipPlanesListNoFar[32];
    const ZPS2Setup *pSetup = pViewPS2->m_pRenderDraw->GetSetup();
    uint32 lDrawX = pSetup->GetDrawBufferX();
    uint32 lDrawY = pSetup->GetDrawBufferY();
    uint32 lDisplayX = pSetup->GetDisplayBufferX();
    uint32 lDisplayY = pSetup->GetDisplayBufferY();
    uint32 lZBufferMin = static_cast<int32>(pSetup->GetZBufferMin());
    uint32 lZBufferMax = static_cast<int32>(pSetup->GetZBufferMax());
    float fAspectX = lDrawX / lDisplayX;
    float fAspectY = lDrawY / lDisplayY;
    uint32 *pViewPort = pViewPS2->m_lViewPort;

    float cx = 2048.0f - static_cast<float>(lDisplayX / 2) + static_cast<float>((pViewPort[2] + pViewPort[0]) / 2);
    float cy = 2048.0f - static_cast<float>(lDisplayY / 2) + static_cast<float>((pViewPort[3] + pViewPort[1]) / 2);

    V4 View;
    pCameraSpace->GetViewport(View);
    float fViewCenterOffsetX = View[0] + View[2] * 0.5f - 0.5f;
    float fViewCenterOffsetY = View[1] + View[3] * 0.5f - 0.5f;
    float fScreenX = static_cast<float>(pViewPort[2] - pViewPort[0]);
    float fScreenY = static_cast<float>(pViewPort[3] - pViewPort[1]);
    cx += fScreenX * fViewCenterOffsetX;
    cy += fScreenY * fViewCenterOffsetY;
    float fViewAspect = View[3] / View[2];
    fAspectX *= View[2];
    fAspectY *= View[3] / (fViewAspect * g_pSysInterface->WindowFirst->PixelAspectXY());
    int32 uWidth = static_cast<int32>(fScreenX);
    int32 uHeight = static_cast<int32>(fScreenY);
    m_SpriteClipSetup[0] = 1.0f / (cx - (uWidth >> 1));
    m_SpriteClipSetup[1] = 1.0f / (cy + (uHeight >> 1) - 1.0f);
    m_SpriteClipSetup[2] = 1.0f / (cx + (uWidth >> 1) - 1.0f);
    m_SpriteClipSetup[3] = 1.0f / (cy - (uHeight >> 1));
    m_SpriteClipSetup[4] = cx - (uWidth >> 1);
    m_SpriteClipSetup[5] = cy - (uHeight >> 1);
    m_SpriteClipSetup[6] = cx + (uWidth >> 1) - 1.0f;
    m_SpriteClipSetup[7] = cy + (uHeight >> 1) - 1.0f;

    memcpy(ClipPlanesList, pCameraSpace->GetClipPlanes(), pCameraSpace->GetNrClipPlanes() * 4 * sizeof(float));
    float *pPlanes = ClipPlanesList;
    uint32 lPlane;
    for (lPlane = 0; lPlane != pCameraSpace->GetNrClipPlanes() * 4; lPlane += 4) {
        vneg(&pPlanes[lPlane]);
        pPlanes[lPlane + 3] = -pPlanes[lPlane + 3];
        pPlanes[lPlane + 3] *= vnorm(&pPlanes[lPlane]);
    }

    V3 v0;
    V1 fResiPers = 0.9f / pCameraSpace->GetPers();
    float fResiPersL = fResiPers * (2048.0f / fScreenX);
    float fResiPersT = fResiPers * (2048.0f / fScreenY);
    V3 vUp = { 0.0f, 1.0f, 0.0f };
    V3 vSide = { 1.0f, 0.0f, 0.0f };
    zmath::vset(v0, fResiPersL * -0.5f, 0.0f, 1.0f);
    vcross(&ClipPlanesList[12], vUp, v0);
    zmath::vset(v0, fResiPersL * 0.5f, 0.0f, 1.0f);
    vcross(&ClipPlanesList[8], v0, vUp);
    zmath::vset(v0, 0.0f, fResiPersT * -0.5f / -pCameraSpace->GetScaleY(), 1.0f);
    vcross(&ClipPlanesList[16], vSide, v0);
    zmath::vset(v0, 0.0f, fResiPersT * 0.5f / -pCameraSpace->GetScaleY(), 1.0f);
    vcross(&ClipPlanesList[20], v0, vSide);
    ClipPlanesList[11] = 0.0f;
    ClipPlanesList[15] = 0.0f;
    ClipPlanesList[19] = 0.0f;
    ClipPlanesList[23] = 0.0f;

    vnorm(&ClipPlanesList[8]);
    vnorm(&ClipPlanesList[12]);
    vnorm(&ClipPlanesList[16]);
    vnorm(&ClipPlanesList[20]);
    memcpy(ClipPlanesListNoFar, ClipPlanesList, 24 * sizeof(float));
    ClipPlanesListNoFar[7] = 1000000.0f;

    M44 mCameraToView44;
    CalcCameraToView(mCameraToView44, pViewPS2->Viewport(), pCameraSpace, lDrawX, lDrawY, lDisplayX, lDisplayY, lZBufferMin, lZBufferMax);

    m_ScatterLightPS2.cammisc[0] = mCameraToView44[0];
    m_ScatterLightPS2.cammisc[1] = -mCameraToView44[5];
    m_ScatterLightPS2.cammisc[2] = 0.0f;
    m_ScatterLightPS2.cammisc[3] = 0.0f;
    m_ScatterLightPS2.campos[0] = pCameraSpace->m_CameraToRoot.p0[0];
    m_ScatterLightPS2.campos[1] = pCameraSpace->m_CameraToRoot.p0[1];
    m_ScatterLightPS2.campos[2] = pCameraSpace->m_CameraToRoot.p0[2];
    m_SpriteClipSetup[8] = 50.0f;
    m_SpriteClipSetup[9] = 10000.0f;
    m_SpriteClipSetup[10] = mCameraToView44[0];
    m_SpriteClipSetup[11] = mCameraToView44[5];
    m_Setup[0] = mCameraToView44[12];
    m_Setup[1] = mCameraToView44[13];
    m_Setup[2] = mCameraToView44[14];
    m_Setup[3] = mCameraToView44[15];
    memcpy(m_TransferMatrixAndPlanesLocal, mCameraToView44, sizeof(M44));
    memcpy(&m_TransferMatrixAndPlanesLocal[16], ClipPlanesList, 24 * sizeof(float));
    memcpy(m_TransferMatrixAndPlanesLocalNoFar, mCameraToView44, sizeof(M44));
    memcpy(&m_TransferMatrixAndPlanesLocalNoFar[16], ClipPlanesListNoFar, 24 * sizeof(float));

    ZMatrix RootToCamera;
    tmat(RootToCamera.m0[0], pCameraSpace->m_CameraToRoot.m0[0]);
    vmmul(RootToCamera.p0, pCameraSpace->m_CameraToRoot.p0, RootToCamera.m0[0]);
    vneg(RootToCamera.p0);

    for (lPlane = 0; lPlane != 6; lPlane++) {
        pPlanes[3] = ZDot(RootToCamera.p0, pPlanes) + pPlanes[3];
        vmtmul(pPlanes, RootToCamera.m0[0]);
        pPlanes += 4;
    }

    pPlanes = ClipPlanesListNoFar;
    for (lPlane = 0; lPlane != 6; lPlane++) {
        pPlanes[3] = ZDot(RootToCamera.p0, pPlanes) + pPlanes[3];
        vmtmul(pPlanes, RootToCamera.m0[0]);
        pPlanes += 4;
    }

    mload44(m_RootToCamera44, &RootToCamera);
    CreateTransferMatrix(mCameraToView44, m_RootToCamera44);

    M44 &mHProj = *reinterpret_cast<M44 *>(m_TransferMatrixHomogeneousScaleBias);
    V4 &_vOffset = *reinterpret_cast<V4 *>(&m_TransferMatrixHomogeneousScaleBias[16]);
    V4 &_vScale = *reinterpret_cast<V4 *>(&m_TransferMatrixHomogeneousScaleBias[20]);
    V4 &_vLastProjColumn = *reinterpret_cast<V4 *>(&m_TransferMatrixHomogeneousScaleBias[24]);
    M44 mtemp1;
    const float _fNear = pCameraSpace->GetNear();
    const float _fFar = pCameraSpace->GetFar();
    const float _fXFOV = pCameraSpace->CalcFieldOfViewX();
    const float _fPers = fScreenX / (_fXFOV * 512.0f);
    memset(mtemp1, 0, sizeof(M44));
    ioiFpuViewScreenMatrix(mtemp1, _fPers, fAspectX, fAspectY, 0.0f, 0.0f, 1.0f, -1.0f, _fNear, _fFar);
    mmmul44(mHProj, m_RootToCamera44, mtemp1);

    _vLastProjColumn[0] = mtemp1[12];
    _vLastProjColumn[1] = mtemp1[13];
    _vLastProjColumn[2] = mtemp1[14];
    _vLastProjColumn[3] = mtemp1[15];

    _vScale[0] = 256.0f;
    _vScale[1] = -256.0f;
    _vScale[2] = static_cast<float>(lZBufferMax - lZBufferMin) / -2.0f;
    _vScale[3] = 1.0f;

    _vOffset[0] = cx;
    _vOffset[1] = cy;
    _vOffset[2] = static_cast<float>(lZBufferMax - lZBufferMin) / 2.0f;
    _vOffset[3] = 0.0f;

    float fFogNear = pCameraSpace->GetFogNear();
    float fFogFar = pCameraSpace->GetFogFar();
    m_TransferWFog[0] = 255.0f / (fFogNear - fFogFar);
    m_TransferWFog[1] = fFogFar * -255.0f / (fFogNear - fFogFar);
    m_TransferWFog[2] = 255.0f;
    m_TransferWFog[3] = 254.0f;

    m_TransferEyePos[0] = pCameraSpace->m_CameraToRoot.p0[0];
    m_TransferEyePos[1] = pCameraSpace->m_CameraToRoot.p0[1];
    m_TransferEyePos[2] = pCameraSpace->m_CameraToRoot.p0[2];
    m_TransferEyePos[3] = 1.0f;

    m_fFogScale = -1.0f / (fFogFar - fFogNear);
    m_fFogAdd = fFogFar / (fFogFar - fFogNear);

    memcpy(m_TransferMatrixAndPlanes, mCameraToView44, sizeof(M44));
    memcpy(&m_TransferMatrixAndPlanes[16], ClipPlanesList, 24 * sizeof(float));
    memcpy(m_TransferMatrixAndPlanesNoFar, mCameraToView44, sizeof(M44));
    memcpy(&m_TransferMatrixAndPlanesNoFar[16], ClipPlanesListNoFar, 24 * sizeof(float));

    float fFogScale = -255.0f / (fFogFar - fFogNear);
    float fFogAdd = -fFogFar * fFogScale;
    *reinterpret_cast<uint32 *>(&m_Setup[4]) = 6;
    m_Setup[5] = 0.0f;
    m_Setup[6] = fFogScale;
    m_Setup[7] = fFogAdd;

    int lNumPlanes = pCameraSpace->GetNrClipPlanes();
    pPlanes = m_CameraPlanesRoot;
    const float *pInput = pCameraSpace->GetClipPlanes();
    for (int a = 0; a < lNumPlanes; a++) {
        vmmul(pPlanes, pInput, pCameraSpace->m_CameraToRoot.m0[0]);
        vneg(pPlanes);
        pPlanes[3] = pInput[3] - ZDot(pCameraSpace->m_CameraToRoot.p0, pPlanes);
        pInput += 4;
        pPlanes += 4;
    }

    int lLight;
    for (lLight = 0; lLight < m_ScatterLight.lNumLights; lLight++) {
        ZBaseGeom *pLight = m_ScatterLight.apLight[lLight];
        SPrimLightOmni PrimLight;
        vreset(m_ScatterLightPS2.pos[lLight]);
        pLight->GetRootPoint(m_ScatterLightPS2.pos[lLight]);
        g_pRenderDll->m_pPrimControl->GetOmniLightData(pLight->GetPrimHandle(), &PrimLight);
        m_ScatterLightPS2.pos[lLight][3] = PrimLight.fNearRange;
        m_ScatterLightPS2.col[lLight][0] = PrimLight.fMultiplier * static_cast<float>((PrimLight.lDiffuseColor >> 16) & 0xff);
        m_ScatterLightPS2.col[lLight][1] = PrimLight.fMultiplier * static_cast<float>((PrimLight.lDiffuseColor >> 8) & 0xff);
        m_ScatterLightPS2.col[lLight][2] = PrimLight.fMultiplier * static_cast<float>(PrimLight.lDiffuseColor & 0xff);
        m_ScatterLightPS2.col[lLight][3] = PrimLight.fInverseFarMinusNear;
    }
    for (; lLight < 4; lLight++) {
        vsetzero(m_ScatterLightPS2.col[lLight]);
    }

    m_ScatterLightPS2.fog[0] = 255.0f;
    m_ScatterLightPS2.fog[2] = m_TransferWFog[0];
    m_ScatterLightPS2.fog[3] = m_TransferWFog[1];
}

// 0x002b2d48: ZCameraViewEntryPS2::Update (80 bytes)
void ZCameraViewEntryPS2::Update(ZOldViewBase *pViewBase) {
    ZCameraViewEntry::Update(pViewBase);
    ZCameraSpace CameraSpace;
    CameraSpace = static_cast<ZCameraDrawEntry *>(m_pDrawEntry)->m_pCamera;
    CalcTransferMatrixAndClipPlanes(&CameraSpace, static_cast<ZOldViewPS2 *>(pViewBase));
}

// 0x002b2d98: ZOldViewBase::CreateBoundElement (744 bytes)
void ZOldViewBase::CreateBoundElement(ZBoundElement *pBoundElement, ZBaseGeom *pBaseGeom, ZMatrix *pRoomToRoot) {
    register ZBoundElement *pElement __asm__("$5") = pBoundElement;
    register ZBaseGeom *pGeom __asm__("$6") = pBaseGeom;
    register ZMatrix *pMatrix __asm__("$7") = pRoomToRoot;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f6, 0x0($6)\n\t"
        "lui $11, 0x4\n\t"
        "lwc1 $f7, 0x4($6)\n\t"
        "lwc1 $f8, 0x8($6)\n\t"
        "lwc1 $f3, 0xC($6)\n\t"
        "lwc1 $f4, 0x10($6)\n\t"
        "lwc1 $f5, 0x14($6)\n\t"
        "lwc1 $f0, 0x18($6)\n\t"
        "lwc1 $f1, 0x1C($6)\n\t"
        "lwc1 $f2, 0x20($6)\n\t"
        "lwc1 $f9, 0x24($6)\n\t"
        "lwc1 $f10, 0x28($6)\n\t"
        "lwc1 $f11, 0x2C($6)\n\t"
        "lw $8, 0x50($6)\n\t"
        "lw $9, 0x3C($6)\n\t"
        "mov.s $f25, $f10\n\t"
        "lw $10, 0x3C($8)\n\t"
        "mtc1 $0, $f31\n\t"
        "b CBE2\n\t"
        "and $9, $9, $11\n\t"
        "CBE1:\n\t"
        "lwc1 $f18, 0x0($8)\n\t"
        "lwc1 $f19, 0x4($8)\n\t"
        "lwc1 $f20, 0x8($8)\n\t"
        "lwc1 $f15, 0xC($8)\n\t"
        "lwc1 $f16, 0x10($8)\n\t"
        "lwc1 $f17, 0x14($8)\n\t"
        "lwc1 $f12, 0x18($8)\n\t"
        "lwc1 $f13, 0x1C($8)\n\t"
        "lwc1 $f14, 0x20($8)\n\t"
        "lwc1 $f21, 0x24($8)\n\t"
        "lwc1 $f22, 0x28($8)\n\t"
        "lwc1 $f23, 0x2C($8)\n\t"
        "mula.s $f0, $f12\n\t"
        "lw $8, 0x50($8)\n\t"
        "madda.s $f1, $f15\n\t"
        "madd.s $f24, $f2, $f18\n\t"
        "mula.s $f0, $f13\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f25, $f2, $f19\n\t"
        "mula.s $f0, $f14\n\t"
        "madda.s $f1, $f17\n\t"
        "madd.s $f2, $f2, $f20\n\t"
        "mov.s $f0, $f24\n\t"
        "mov.s $f1, $f25\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f15\n\t"
        "madd.s $f24, $f5, $f18\n\t"
        "mula.s $f3, $f13\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f25, $f5, $f19\n\t"
        "mula.s $f3, $f14\n\t"
        "madda.s $f4, $f17\n\t"
        "madd.s $f5, $f5, $f20\n\t"
        "mov.s $f3, $f24\n\t"
        "mov.s $f4, $f25\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f15\n\t"
        "madd.s $f24, $f8, $f18\n\t"
        "mula.s $f6, $f13\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f25, $f8, $f19\n\t"
        "mula.s $f6, $f14\n\t"
        "madda.s $f7, $f17\n\t"
        "madd.s $f8, $f8, $f20\n\t"
        "mov.s $f6, $f24\n\t"
        "mov.s $f7, $f25\n\t"
        "adda.s $f21, $f31\n\t"
        "madda.s $f9, $f12\n\t"
        "madda.s $f10, $f15\n\t"
        "madd.s $f24, $f11, $f18\n\t"
        "adda.s $f22, $f31\n\t"
        "madda.s $f9, $f13\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f25, $f11, $f19\n\t"
        "adda.s $f23, $f31\n\t"
        "madda.s $f9, $f14\n\t"
        "madda.s $f10, $f17\n\t"
        "and $9, $10, $11\n\t"
        "madd.s $f11, $f11, $f20\n\t"
        "lw $10, 0x3C($8)\n\t"
        "mov.s $f9, $f24\n\t"
        "CBE2:\n\t"
        "beqz $9, CBE1\n\t"
        "mov.s $f10, $f25\n\t"
        "lwc1 $f18, 0x0($7)\n\t"
        "lwc1 $f19, 0x4($7)\n\t"
        "lwc1 $f20, 0x8($7)\n\t"
        "lwc1 $f15, 0xC($7)\n\t"
        "lwc1 $f16, 0x10($7)\n\t"
        "lwc1 $f17, 0x14($7)\n\t"
        "lwc1 $f12, 0x18($7)\n\t"
        "lwc1 $f13, 0x1C($7)\n\t"
        "lwc1 $f14, 0x20($7)\n\t"
        "lwc1 $f21, 0x24($7)\n\t"
        "lwc1 $f22, 0x28($7)\n\t"
        "lwc1 $f23, 0x2C($7)\n\t"
        "sub.s $f21, $f9, $f21\n\t"
        "sub.s $f22, $f10, $f22\n\t"
        "sub.s $f23, $f11, $f23\n\t"
        "mula.s $f0, $f12\n\t"
        "madda.s $f1, $f13\n\t"
        "madd.s $f9, $f2, $f14\n\t"
        "mula.s $f0, $f15\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f10, $f2, $f17\n\t"
        "mula.s $f0, $f18\n\t"
        "madda.s $f1, $f19\n\t"
        "madd.s $f11, $f2, $f20\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f13\n\t"
        "madd.s $f0, $f5, $f14\n\t"
        "mula.s $f3, $f15\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f1, $f5, $f17\n\t"
        "mula.s $f3, $f18\n\t"
        "madda.s $f4, $f19\n\t"
        "madd.s $f2, $f5, $f20\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f13\n\t"
        "madd.s $f3, $f8, $f14\n\t"
        "mula.s $f6, $f15\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f4, $f8, $f17\n\t"
        "mula.s $f6, $f18\n\t"
        "madda.s $f7, $f19\n\t"
        "madd.s $f5, $f8, $f20\n\t"
        "mula.s $f21, $f12\n\t"
        "madda.s $f22, $f13\n\t"
        "madd.s $f6, $f23, $f14\n\t"
        "mula.s $f21, $f15\n\t"
        "madda.s $f22, $f16\n\t"
        "madd.s $f7, $f23, $f17\n\t"
        "mula.s $f21, $f18\n\t"
        "madda.s $f22, $f19\n\t"
        "madd.s $f8, $f23, $f20\n\t"
        "lwc1 $f12, 0x30($6)\n\t"
        "lwc1 $f13, 0x34($6)\n\t"
        "lwc1 $f14, 0x38($6)\n\t"
        "adda.s $f6, $f31\n\t"
        "lw $8, 0x40($6)\n\t"
        "madda.s $f12, $f9\n\t"
        "lw $9, 0x44($6)\n\t"
        "madda.s $f13, $f0\n\t"
        "lw $10, 0x48($6)\n\t"
        "madd.s $f6, $f14, $f3\n\t"
        "lw $11, 0x4C($6)\n\t"
        "adda.s $f7, $f31\n\t"
        "madda.s $f12, $f10\n\t"
        "madda.s $f13, $f1\n\t"
        "madd.s $f7, $f14, $f4\n\t"
        "adda.s $f8, $f31\n\t"
        "madda.s $f12, $f11\n\t"
        "madda.s $f13, $f2\n\t"
        "madd.s $f8, $f14, $f5\n\t"
        "swc1 $f6, 0x0($5)\n\t"
        "swc1 $f7, 0x4($5)\n\t"
        "swc1 $f8, 0x8($5)\n\t"
        "sw $11, 0xC($5)\n\t"
        "swc1 $f3, 0x10($5)\n\t"
        "swc1 $f4, 0x14($5)\n\t"
        "swc1 $f5, 0x18($5)\n\t"
        "swc1 $f0, 0x1C($5)\n\t"
        "swc1 $f1, 0x20($5)\n\t"
        "swc1 $f2, 0x24($5)\n\t"
        "swc1 $f9, 0x28($5)\n\t"
        "swc1 $f10, 0x2C($5)\n\t"
        "swc1 $f11, 0x30($5)\n\t"
        "sw $8, 0x34($5)\n\t"
        "sw $9, 0x38($5)\n\t"
        "sw $10, 0x3C($5)\n\t"
        ".set reorder\n\t"
        :
        : "r"(pElement), "r"(pGeom), "r"(pMatrix)
        : "memory", "$8", "$9", "$10", "$11", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f31");
}

static const uint64 BACK_BUFFER_TRANSFER_TAG = 0x1000000000008002;
static const uint64 BACK_BUFFER_BLOCK_TAG = 0x1000000000000002;
static const uint64 BACK_BUFFER_IMAGE_TAG = 0x0800000000008040;
static const uint64 BACK_BUFFER_TRANSFER_REGION = 0x1000000010;
static const uint32 BACK_BUFFER_BLOCK_PIXELS = 0x10;
static const uint32 BACK_BUFFER_BLOCK_BYTES = 0x400;
static const uint32 BACK_BUFFER_BLOCK_QWORDS = 0x40;
static const uint32 BACK_BUFFER_SIZE = 0x20000;

// 0x002b3080: ZOldViewPS2::UploadToBackBuffer (808 bytes)
void ZOldViewPS2::UploadToBackBuffer(void *pImageData, uint32 lImageX, uint32 lImageY) {
    uint32 temp[BACK_BUFFER_SIZE / sizeof(uint32)];
    ZGifChain Chain(temp, BACK_BUFFER_SIZE);
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    uint32 lDrawX = pSetup->GetDrawBufferX();
    uint32 lDrawY = pSetup->GetDrawBufferY();
    uint8 *pImage;
    if (lDrawX != lImageX) {
        ZDebugBreak();
    }
    uint64 llBitBltBuf = ZDMAChain::RegisterField(lDrawX >> 6, 48) | ZDMAChain::RegisterField(pSetup->GetDrawBufferStart() >> 6, 32);
    Chain.BeginCntPacket(0);
    Chain.AddReg(GIF_REG_AD, BACK_BUFFER_TRANSFER_TAG);
    Chain.AddReg(GS_REG_BITBLTBUF, llBitBltBuf);
    Chain.AddReg(GS_REG_TRXREG, BACK_BUFFER_TRANSFER_REGION);
    Chain.EndPacket();
    pImage = static_cast<uint8 *>(pImageData);
    for (uint32 i = 0; i < lImageX; i += BACK_BUFFER_BLOCK_PIXELS) {
        uint8 *pImage1 = pImage;
        for (uint32 j = 0; j < lDrawY; j += BACK_BUFFER_BLOCK_PIXELS) {
            Chain.BeginCntPacket(0);
            Chain.AddReg(GIF_REG_AD, BACK_BUFFER_BLOCK_TAG);
            Chain.AddReg(GS_REG_TRXPOS, ZDMAChain::RegisterField(j, 48) | ZDMAChain::RegisterField(i, 32));
            Chain.AddReg(GS_REG_TRXDIR, 0);
            Chain.Add64(BACK_BUFFER_IMAGE_TAG);
            Chain.Add64(0);
            Chain.EndPacket();
            Chain.AddRefPacket(pImage1, BACK_BUFFER_BLOCK_QWORDS, 0);
            pImage1 += BACK_BUFFER_BLOCK_BYTES;
        }
        pImage += (lImageY >> 4) << 10;
    }
    Chain.BeginEndPacket(0);
    Chain.EndPacket();
    FlushCache(0);
    Chain.Execute();
    Chain.Wait();
}

static uint32 uSeed2 = 0x025bd1ea;
static uint32 uSeed = 0x026065ca;

// Advances the splash seed by a rotate-left of its low five bits plus a fixed
// offset, one of the rain-splash generators.
// 0x002b33a8: RainSplash_GetRand2 (52 bytes)
uint32 RainSplash_GetRand2() {
    uint32 lSeed = uSeed2;
    uint32 lRotate = lSeed & 31;
    uint32 lWrapped = lSeed >> (32 - lRotate);
    lRotate = (lSeed << lRotate) | lWrapped;
    uSeed2 = lSeed + lRotate + 0x36ca3f71;
    return uSeed2;
}

extern "C" void CalculateRainPaletteAsm(uint32 *pPalette, const uint8 *pSwizzle, float fMin, float fMax);
extern "C" int DIntr();
extern "C" int EIntr();

enum ERainPaletteScratchpad {
    SPR_RAIN_PALETTE = 0x70000000
};

// 0x002b33dc: ZOldViewPS2::CalculateRainPalette (148 bytes)
void ZOldViewPS2::CalculateRainPalette(float fMin, float fMax) {
    CalculateRainPaletteAsm(reinterpret_cast<uint32 *>(SPR_RAIN_PALETTE), g_PalSwizzle, fMin, fMax);
    DIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = reinterpret_cast<uint32>(m_RainPalette);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = sizeof(m_RainPalette) / 16;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    EIntr();
}

// 0x002b3470: ZOldViewPS2::UpdateRainLevel (276 bytes)
void ZOldViewPS2::UpdateRainLevel() {
    uint32 lRainLevel = m_pDrawBase->GetRainLevel();
    if (lRainLevel > 2) {
        lRainLevel = 2;
    }
    switch (lRainLevel) {
    case 1:
        m_RainSettings.fRainGain = 0.55f;
        m_RainSettings.fRandomBand = 0.2f;
        m_RainSettings.fRainBlur = 0.75f;
        m_RainSettings.fRainMax = 0.5f;
        m_RainSettings.fRainMin = 0.01f;
        m_RainSettings.fFrame0 = 1.0f;
        m_RainSettings.fFrame1 = 0.7f;
        m_RainSettings.fSize = 0.35f;
        m_RainSettings.fDistFade = 0.9f;
        m_RainSettings.fNearFar = 0.38f;
        m_RainSettings.fFactor = m_RainSettings.fFrame2 = 0.4f;
        break;
    case 0:
    case 2:
        m_RainSettings.fRainGain = 0.5f;
        m_RainSettings.fRainMin = 0.01f;
        break;
    }
}

float g_rain = 1.2f;
float g_size = 6000.0f;
int g_intensity0 = 8;
int g_intensity1 = 8;
int g_intensity2 = 8;
float g_border = 750.0f;
float g_band = 75.0f;
float g_fade = 1800.0f;
float g_fadedist = 200.0f;

static const uint64 SPLASH_VIF_UNPACK_HEADER = 0x0200001f03000000;
static const uint64 SPLASH_VIF_UNPACK_CODE = 0x6c0b03ef01000101;
static const uint64 SPLASH_VIF_INIT_CODE = 0x502B400000000000;
static const uint64 SPLASH_VIF_INIT_OPERAND = 0x00052512;
static const uint64 SPLASH_VIF_NOP_DIRECT_4 = 0x5000000400000000;
static const uint64 GS_ALPHA_RAIN_SPLASH = 0x58;
static const uint64 GS_TEST_RAIN_SPLASH = 0x70000;
static const uint32 SPLASH_SCALE_MASK_ALPHA = 0xff000000;
static const uint32 SPLASH_SCALE_MASK_COLOR = 0xffffff;

// 0x002b3584: ZOldViewPS2::DrawRainSplashesInit (1564 bytes)
void ZOldViewPS2::DrawRainSplashesInit() {
    g_intensity0 = static_cast<int32>(m_RainSettings.fFrame0 * 128.0f);
    g_intensity1 = static_cast<int32>(m_RainSettings.fFrame1 * 128.0f);
    g_intensity2 = static_cast<int32>(m_RainSettings.fFrame2 * 128.0f);
    g_size = m_RainSettings.fSize * 10000.0f + 2000.0f;
    g_rain = m_RainSettings.fFactor * 5.0f + 0.2f;
    g_fade = m_RainSettings.fDistFade * 1995.0f;
    g_fadedist = 2000.0f - g_fade;
    g_border = m_RainSettings.fNearFar * 2000.0f;
    g_band = m_RainSettings.fRandomBand * 500.0f;
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    uint32 lDrawPage = pSetup->GetDrawBufferPage();
    int32 lDrawBufferX = pSetup->GetDrawBufferX();
    int32 lDrawBufferY = pSetup->GetDrawBufferY();
    CalculateRainPalette(m_RainSettings.fRainMin, m_RainSettings.fRainMax);
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.SetDefaultRegs(pChain, 0x80808080, false);
    g_2DFunctions.ScaleFrame(pChain, lDrawPage, 0, lDrawBufferX,
        static_cast<float>(lDrawBufferX), static_cast<float>(lDrawBufferY),
        0x100, 0x100, 0x80, SPLASH_SCALE_MASK_ALPHA, false);
    g_2DFunctions.BlurAndRemapToBW(pChain, 0, 0, 0x100, 0x100, 0x80,
        m_RainSettings.fRainBlur, m_RainPalette, m_RainSettings.fRainGain * 2.0f);
    g_2DFunctions.ScaleFrame(pChain, 0, lDrawPage, 0x100, 256.0f, 128.0f,
        lDrawBufferX, lDrawBufferX, lDrawBufferY, SPLASH_SCALE_MASK_COLOR, false);
    if (m_bViewRainAlpha) {
        g_2DFunctions.InitIndex(pChain);
        g_2DFunctions.CopyDrawAToDrawRGB(pChain);
    }
    TextureSync(pChain);
    m_lCurRainTexture = -1;
    pChain->AddMicroProgram(VU_SplashDraw_CodeStart, VU_SplashDraw_CodeEnd, 0);
    pChain->BeginCntPacket(0);
    pChain->Add64(SPLASH_VIF_UNPACK_HEADER);
    pChain->Add64(SPLASH_VIF_UNPACK_CODE);
    pChain->Add64(SPLASH_VIF_INIT_CODE);
    pChain->Add64(SPLASH_VIF_INIT_OPERAND);
    pChain->Add32(0);
    pChain->Add32(reinterpret_cast<const uint32 &>(g_size));
    pChain->Add32(0);
    pChain->Add32(reinterpret_cast<const uint32 &>(g_border));
    Vec4 col0;
    col0.x = static_cast<float>(g_intensity2);
    col0.y = static_cast<float>(g_intensity2);
    col0.z = static_cast<float>(g_intensity2);
    col0.w = 128.0f;
    Vec4 col1;
    col1.x = static_cast<float>(g_intensity1);
    col1.y = static_cast<float>(g_intensity1);
    col1.z = static_cast<float>(g_intensity1);
    col1.w = 128.0f;
    Vec4 col2;
    col2.x = static_cast<float>(g_intensity0);
    col2.y = static_cast<float>(g_intensity0);
    col2.z = static_cast<float>(g_intensity0);
    col2.w = 128.0f;
    pChain->Add128(*reinterpret_cast<const uint128 *>(&col0));
    pChain->Add128(*reinterpret_cast<const uint128 *>(&col1));
    pChain->Add128(*reinterpret_cast<const uint128 *>(&col2));
    pChain->Add32(FloatBits(10.0f));
    pChain->Add32(FloatBits(10000.0f));
    pChain->Add32(FloatBits(1.0f));
    pChain->Add32(FloatBits(1.0f));
    pChain->Add32(reinterpret_cast<const uint32 &>(g_band));
    pChain->Add32(0);
    pChain->Add32(reinterpret_cast<const uint32 &>(g_rain));
    pChain->Add32(reinterpret_cast<const uint32 &>(m_fSplashTick));
    pChain->Add32(reinterpret_cast<const uint32 &>(g_fade));
    pChain->Add32(FloatBits(1.0f / g_fadedist));
    pChain->Add32(FloatBits(g_border - g_band));
    pChain->Add32(FloatBits(1.0f / (g_band + g_band)));
    uint128 *pRandom = reinterpret_cast<uint128 *>(m_anRainRandom);
    if (!g_pEngineData->IsPaused()) {
        pRandom[0] = pRandom[1];
        pRandom[1] = pRandom[2];
        for (int32 i = 8; i < 12; i++) {
            m_anRainRandom[i] = RainSplash_GetRand2();
        }
    }
    pChain->Add128(pRandom[0]);
    pChain->Add128(pRandom[1]);
    pChain->Add128(pRandom[2]);
    pChain->EndPacket();
    pChain->BeginCntPacket(SPLASH_VIF_NOP_DIRECT_4);
    pChain->Add64(GIFTAG_ONE_REG_EOP | 3);
    pChain->Add64(GIF_REG_AD);
    pChain->AddReg(GS_REG_ALPHA_1, GS_ALPHA_RAIN_SPLASH);
    pChain->AddReg(GS_REG_TEST_1, GS_TEST_RAIN_SPLASH);
    uint64 llZBufferReg = m_pRenderDraw->GetSetup()->GetGifRegZBufferDisable();
    pChain->AddReg(GS_REG_ZBUF_1, llZBufferReg);
    pChain->EndPacket();
}

extern "C" int RainSplashCalcVisi(RainArgsAsm *pArgs, uint32 lNrTriangles);

enum ERainSplashScratchpad {
    SPR_SPLASH_BASE = 0x70000000,
    SPR_SPLASH_BANK_SIZE = 0x1400,
    SPR_SPLASH_PAUSED_SEED = 0x70002ff4
};

static const uint64 SPLASH_VIF_UNPACK_MATRIX = 0x6c0403eb01000101;
static const uint64 SPLASH_VIF_UNPACK_TEXTURE_REGS = 0x6c0603fa00000000;
static const uint32 SPLASH_VIFCODE_MSCAL = 0x14000000;
static const uint32 SPLASH_VIFCODE_UNPACK_COUNT = 0x6e01c000;
static const uint32 SPLASH_VIFCODE_UNPACK_TRIANGLES = 0x6c00c001;

// 0x002b3ba0: ZOldViewPS2::DrawRoomRainSplashes (2388 bytes)
void ZOldViewPS2::DrawRoomRainSplashes(ZRoomDrawEntry *pRoomDrawEntry, ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry, float *pClipPlanes, uint32 lNrClipPlanes) {
    ZPackedTriangleListHeader *pHeader = pRoomDrawEntry->m_pTriangleListHeader;
    static uint8 dmaSrcChain[2048];
    MeshVisi apVisible[64];
    int lMesh;
    if (m_lNrTotalVisiSplashTriangles == 1) {
        return;
    }
    int lMeshVisi = 0;
    if (pHeader->m_lNrTriangleMeshes > 64) {
        ZDebugBreak();
    }
    uint64 *pSpr = reinterpret_cast<uint64 *>(SPR_SPLASH_BASE);
    ZPackedTriangleMesh *pMesh = pHeader->GetFirstMesh();
    uint32 *pSeeds = pRoomDrawEntry->m_pSplashSeeds;
    for (lMesh = 0; lMesh < pHeader->m_lNrTriangleMeshes; lMesh++) {
        V3 size;
        size[0] = pMesh->m_VertexScale[0] * 32767.0f;
        size[1] = pMesh->m_VertexScale[1] * 32767.0f;
        size[2] = pMesh->m_VertexScale[2] * 32767.0f;
        float *pPlanes = pClipPlanes;
        unsigned int b;
        for (b = 0; b < lNrClipPlanes; b++) {
            V1 fDist = ZDot(pPlanes, pMesh->m_VertexCenter) + pPlanes[3];
            float fLength = ZAbs(size[0] * pPlanes[0]) + ZAbs(size[1] * pPlanes[1]) + ZAbs(size[2] * pPlanes[2]);
            if (fLength < fDist) {
                break;
            }
            pPlanes += 4;
        }
        int lSeedSize = pMesh->m_lNrTriangles * 12;
        lSeedSize = (lSeedSize + 15) >> 4;
        if (b == lNrClipPlanes) {
            uint32 lTriSize = pMesh->Size();
            *pSpr++ = (reinterpret_cast<uint64>(pMesh + 1) << 32) | (lTriSize >> 4) | DMATAG_REF;
            *pSpr++ = 0;
            *pSpr++ = (reinterpret_cast<uint64>(pSeeds) << 32) | lSeedSize;
            *pSpr++ = 0;
            apVisible[lMeshVisi].pMesh = pMesh;
            apVisible[lMeshVisi].pSeedOutput = pSeeds;
            lMeshVisi++;
            m_lNrTotalSplashTriChecked += pMesh->m_lNrTriangles;
        }
        pSeeds += lSeedSize * 4;
        pMesh = pMesh->Next();
    }
    if (lMeshVisi == 0) {
        return;
    }
    DIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = reinterpret_cast<uint32>(dmaSrcChain);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = lMeshVisi * 2;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    EIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    uint64 *pSrcChain = reinterpret_cast<uint64 *>(dmaSrcChain);
    DIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_TADR) = reinterpret_cast<uint32>(pSrcChain);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = DMA_CHCR_STR_CHAIN;
    ZSyncMemory();
    EIntr();
    pSrcChain += 4;
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
    const uint32 lNrVisiBefore = m_lNrTotalVisiSplashTriangles;
    ZSplashTriangle *pSrcTri = &m_pSplashTriangle[m_lCurSplashBuffer][m_lNrTotalVisiSplashTriangles];
    ZSplashTriangle *pVUDest = pSrcTri;
    int lBank = 0;
    int lVisiInRoom = 0;
    for (lMesh = 0; lMesh < lMeshVisi; lMesh++) {
        pMesh = apVisible[lMesh].pMesh;
        if (lMesh != lMeshVisi - 1) {
            DIntr();
            while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
            }
            *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = 0;
            *reinterpret_cast<volatile uint32 *>(DMA_SPR1_TADR) = reinterpret_cast<uint32>(pSrcChain);
            *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = SPR_SPLASH_BANK_SIZE - lBank;
            *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = DMA_CHCR_STR_CHAIN;
            ZSyncMemory();
            EIntr();
            pSrcChain += 4;
        }
        SplashSeed *pWorkSeed = reinterpret_cast<SplashSeed *>(lBank + pMesh->Size() + SPR_SPLASH_BASE);
        uint64 *pDestTag = reinterpret_cast<uint64 *>(lBank + pMesh->Size() + SPR_SPLASH_BASE - 16);
        int lAlignedSeedSize = ((pMesh->m_lNrTriangles * 3 + 3) & ~3) << 2;
        const int16 *pVertices = reinterpret_cast<const int16 *>(lBank + SPR_SPLASH_BASE);
        const uint8 *pIndices = reinterpret_cast<const uint8 *>(pVertices) + pMesh->m_lNrVertices * 6;
        ZSplashTriangle *pWorkTri = reinterpret_cast<ZSplashTriangle *>(reinterpret_cast<uint8 *>(pWorkSeed) + static_cast<uint32>(lAlignedSeedSize + 16));
        RainArgsAsm tArgs;
        tArgs.pClipPlanes = pClipPlanes;
        tArgs.pIndices = pIndices;
        tArgs.pScale = pMesh->m_VertexScale;
        tArgs.pVertices = pVertices;
        tArgs.pWorkTri = pWorkTri;
        tArgs.pWorkSeed = pWorkSeed;
        tArgs.uSeed = uSeed;
        tArgs.lTotal = m_lNrTotalVisiSplashTriangles;
        if (g_pEngineData->IsPaused()) {
            tArgs.pDestSeed = reinterpret_cast<void *>(SPR_SPLASH_PAUSED_SEED);
            tArgs.lSeedStep = 0;
        } else {
            tArgs.pDestSeed = pWorkSeed;
            tArgs.lSeedStep = 12;
        }
        int lVisiInMesh = RainSplashCalcVisi(&tArgs, pMesh->m_lNrTriangles);
        uSeed = tArgs.uSeed;
        m_lNrTotalVisiSplashTriangles += lVisiInMesh;
        lVisiInRoom += lVisiInMesh;
        pDestTag[0] = (reinterpret_cast<uint64>(apVisible[lMesh].pSeedOutput) << 32) | (lAlignedSeedSize / 16) | DMATAG_CNT;
        pDestTag[1] = 0;
        reinterpret_cast<uint64 *>(pWorkTri)[-2] = (reinterpret_cast<uint64>(pVUDest) << 32) | static_cast<uint32>((lVisiInMesh * sizeof(ZSplashTriangle)) >> 4) | DMATAG_END;
        reinterpret_cast<uint64 *>(pWorkTri)[-1] = 0;
        pVUDest += lVisiInMesh;
        DIntr();
        while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
        }
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = 0;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = reinterpret_cast<uint32>(pDestTag) & 0x3fff;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR_CHAIN;
        ZSyncMemory();
        EIntr();
        lBank = SPR_SPLASH_BANK_SIZE - lBank;
        if (m_lNrTotalVisiSplashTriangles == 1) {
            break;
        }
    }
    if (lVisiInRoom == 0) {
        return;
    }
    if (lNrVisiBefore == 0) {
        DrawRainSplashesInit();
    }
    if (m_bViewRainAlpha) {
        return;
    }
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    ZROOM *pRoom = pRoomDrawEntry->m_pRoom;
    ZTriangleList *pTriangleList = static_cast<ZTriangleList *>(ZGEOM::RefToPtr(pRoom->m_rTriangleList));
    ZPackedTriangleListHeader *pPackedTriangleListHeader = pRoomDrawEntry->m_pTriangleListHeader;
    int32 lTextureId = pTriangleList->m_MaterialIdtoTextureId[pPackedTriangleListHeader->GetFirstMesh()->m_lMaterialId];
    if (lTextureId == -1) {
        char szDebugText[128];
        ZDebugBreak();
    }
    if (m_lCurRainTexture != lTextureId) {
        m_lCurRainTexture = lTextureId;
        ZTextureBase *pTexture = g_pRenderDll->GetTexture(lTextureId);
        ZTextureViewEntry *pTextureViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(pTexture->m_lDrawEntryId));
        m_pCurrentTextureSetup = &static_cast<ZTextureDrawEntryPS2 *>(pTextureViewEntry->DrawEntry())->m_Setup[m_lTextureCount++ & 1];
        pChain->AddRefPacket(&uTexSync[4], TEXTURE_SYNC_QWORDS, VIF_STCYCL_1_1);
        m_pRenderDraw->m_pGifTextureChain->AddCallPacket(m_pCurrentTextureSetup, 0);
    }
    float *pTransferMatrixAndPlanes = static_cast<ZCameraViewEntryPS2 *>(pCameraViewEntry)->m_TransferMatrixAndPlanes;
    pChain->AddRefPacket(pTransferMatrixAndPlanes, 4, SPLASH_VIF_UNPACK_MATRIX);
    pChain->AddRefPacket(m_pCurrentTextureSetup->m_GifSetRegs, 6, SPLASH_VIF_UNPACK_TEXTURE_REGS);
    pChain->BeginCntPacket(iInitSplash | SPLASH_VIFCODE_MSCAL);
    pChain->EndPacket();
    int lTriRemain = lVisiInRoom;
    if (lTriRemain >= 2) {
        lTriRemain = 1;
    }
    int lTriDone = 0;
    while (lTriRemain > 0) {
        int lNrTri = lTriRemain < 11 ? lTriRemain : 10;
        lTriRemain -= lNrTri;
        const int lLast = lTriRemain == 0;
        pChain->BeginCntPacket(((lNrTri | (static_cast<uint64>(lLast) << 8)) << 32) | SPLASH_VIFCODE_UNPACK_COUNT);
        pChain->EndPacket();
        pChain->AddRefPacket(&pSrcTri[lTriDone], lNrTri * 3, static_cast<uint64>(((lNrTri * 3) << 16) | SPLASH_VIFCODE_UNPACK_TRIANGLES) << 32);
        pChain->BeginCntPacket(iDrawSplash | SPLASH_VIFCODE_MSCAL);
        pChain->EndPacket();
        lTriDone += lNrTri;
    }
}

// 0x002b44f4: ZOldViewPS2::DrawRainSplashesFinalize (28 bytes)
void ZOldViewPS2::DrawRainSplashesFinalize() {
    m_lCurSplashBuffer = 1 - m_lCurSplashBuffer;
}

template uint32 ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::EntrySize() const;
template ZGeomViewEntry *ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::Remove(ZGeomViewEntry *);
template uint8 ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZGeomViewEntry *);
template void ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZGeomViewEntryPS2, ZGeomViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::EntrySize() const;
template ZPrimInstViewEntry *ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::Remove(ZPrimInstViewEntry *);
template uint8 ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimInstViewEntry *);
template void ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimInstViewEntryPS2, ZPrimInstViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::EntrySize() const;
template ZPrimViewEntry *ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::Remove(ZPrimViewEntry *);
template uint8 ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimViewEntry *);
template void ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimViewEntryPS2, ZPrimViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::EntrySize() const;
template ZTextureViewEntry *ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::Remove(ZTextureViewEntry *);
template uint8 ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZTextureViewEntry *);
template void ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZTextureViewEntryPS2, ZTextureViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::EntrySize() const;
template ZCameraViewEntry *ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::Remove(ZCameraViewEntry *);
template uint8 ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZCameraViewEntry *);
template void ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZCameraViewEntryPS2, ZCameraViewEntry, ZArrayBlock>::ClearThis();
#else
#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "openblood/crt.h"

static float OffsetDot(float fOffset, const float *pVector, const float *pColumn) {
    float fSum = 0.0f;
    fSum += fOffset;
    fSum += pVector[0] * pColumn[0];
    fSum += pVector[1] * pColumn[1];
    fSum += pVector[2] * pColumn[2];
    return fSum;
}

static void TransformPoint(float *pOut, const float *pPoint, const float *pMatrix, const float *pOffset) {
    for (int32 j = 0; j < 3; j++) {
        float Column[3] = { pMatrix[6 + j], pMatrix[3 + j], pMatrix[j] };
        pOut[j] = OffsetDot(pOffset[j], pPoint, Column);
    }
}

bool ClipRenderExit(SRenderExit *pView, const float *pCorners, const SRenderExit &exit) {
    const Vec3 planes[] = { exit.pl1, exit.pl2, exit.pl3, exit.pl4 };
    unsigned outside[4] = {};
    for (int plane = 0; plane < 4; plane++) {
        for (int corner = 0; corner < 4; corner++) {
            if (!__builtin_signbit(ZDot(pCorners + 3 * corner, &planes[plane].x)))
                outside[corner] |= 1u << plane;
        }
        if (outside[0] & outside[1] & outside[2] & outside[3])
            return false;
    }

    Vec3 *edges[] = { &pView->pl1, &pView->pl2, &pView->pl3, &pView->pl4 };
    for (int edge = 0; edge < 4; edge++) {
        int next = (edge + 1) % 4;
        unsigned common = outside[edge] & outside[next];
        if (common) {
            int plane = 3;
            while (!(common & (1u << plane)))
                plane--;
            *edges[edge] = planes[plane];
        } else {
            vcross(&edges[edge]->x, pCorners + 3 * edge, pCorners + 3 * next);
            vnorm(&edges[edge]->x);
        }
    }
    return true;
}

bool TransformRenderExit(const float *pFarCorners, float *pPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) {
    V3 edge1, edge2, normal, first;
    vsub(edge1, pExit->p2, pExit->p1);
    vsub(edge2, pExit->p3, pExit->p1);
    vcross(normal, edge1, edge2);
    vmmul(normal, m0);
    vmmul(first, pExit->p1, m0);
    vadd(first, p0);
    float offset = 0.0f - first[0] * normal[0] - first[1] * normal[1] - first[2] * normal[2];
    if (offset <= 0.0f)
        return false;
    int corner = 0;
    while (corner < 4 && !__builtin_signbit(OffsetDot(offset, pFarCorners + corner * 3, normal)))
        corner++;
    if (corner == 4)
        return false;

    v3copy(pCorners, first);
    const float *points[] = { pExit->p2, pExit->p3, pExit->p4 };
    for (int i = 0; i < 3; i++) {
        float *out = pCorners + 3 * (i + 1);
        vmmul(out, points[i], m0);
        vadd(out, p0);
    }
    v3copy(pPlane, normal);
    pPlane[3] = offset;
    return true;
}

void ZOldViewBase::CreateBoundElement(ZBoundElement *pBoundElement, ZBaseGeom *pBaseGeom, ZMatrix *pRoomToRoot) {
    float Matrix[9];
    float Position[3];
    memcpy(Matrix, pBaseGeom->m_mMat, sizeof(Matrix));
    memcpy(Position, pBaseGeom->m_vPos, sizeof(Position));
    const ZBaseGeom *pGeom = pBaseGeom;
    while (!(pGeom->m_lControl & BASEGEOM_Dynamic)) {
        pGeom = pGeom->m_pParent;
        float ParentMatrix[9];
        float ParentPosition[3];
        vmmul(&ParentMatrix[0], &Matrix[0], pGeom->m_mMat);
        vmmul(&ParentMatrix[3], &Matrix[3], pGeom->m_mMat);
        vmmul(&ParentMatrix[6], &Matrix[6], pGeom->m_mMat);
        TransformPoint(ParentPosition, Position, pGeom->m_mMat, pGeom->m_vPos);
        memcpy(Matrix, ParentMatrix, sizeof(Matrix));
        memcpy(Position, ParentPosition, sizeof(Position));
    }
    const float *pRoomMatrix = pRoomToRoot->m0[0];
    float Offset[3];
    for (int32 j = 0; j < 3; j++) {
        Offset[j] = Position[j] - pRoomToRoot->p0[j];
    }
    float RoomPosition[3];
    vmtmul(&pBoundElement->mMatrix[0], &Matrix[0], pRoomMatrix);
    vmtmul(&pBoundElement->mMatrix[3], &Matrix[3], pRoomMatrix);
    vmtmul(&pBoundElement->mMatrix[6], &Matrix[6], pRoomMatrix);
    vmtmul(RoomPosition, Offset, pRoomMatrix);
    TransformPoint(pBoundElement->vCenter, pBaseGeom->m_vCen, pBoundElement->mMatrix, RoomPosition);
    pBoundElement->fRadius = pBaseGeom->m_fRadius;
    memcpy(pBoundElement->vSize, pBaseGeom->m_vSize, sizeof(pBoundElement->vSize));
}
#endif
