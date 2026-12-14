#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/pcdata/pcarray.h"
#include "engine/system/_sdl/pcdata/pcerror.h"
#include "engine/system/_sdl/pcdata/pcmaterials.h"
#include "engine/system/_sdl/pcdata/pcprimsmap.h"
#include "engine/system/_sdl/pcdata/pcmodels.h"
#include "engine/system/_sdl/pcdata/pccollision.h"
#include "engine/system/_sdl/pcdata/pcdecals.h"
#include "engine/system/_sdl/pcdata/pcwater.h"
#include "engine/system/_sdl/pcdata/pcstaticshadow.h"
#include "engine/system/_sdl/pcdata/pcmaterialfx.h"
#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The PC and PS2 record layouts used here are the engine's (zprimcontrolbase.h,
// zolddrawps2.h, _ps2/zprimcontrolps2.h, zolddrawbase.h); they are spelled out
// as byte offsets so the converter needs none of the engine headers. Every
// field is a 32-bit or smaller integer or a float, so the layouts are the same
// on a 64-bit host. docs/internals/formats/prm.md ("PC version") lists them.

// pc_shading (PcPrimsSetPcShading): append the PC material terms to dot3
// records and write the Standard materials that reflect or self-illuminate,
// and blended bump-mapped ones, as dot3 records too. Off: the conversion the
// PS2 dot3 passes draw. Set once before a scene is converted, so the prim and
// collision conversions of a scene agree.
static bool s_bPcShading;

void PcPrimsSetPcShading(bool bPcShading)
{
    s_bPcShading = bPcShading;
}

namespace {

// ---------------------------------------------------------------------------
// Engine constants

enum {
    PRIMTYPE_STRIPS = 0,
    PRIMTYPE_BONE_STRIPS = 1,
    PRIMTYPE_SPRITES_ARRAY = 2,
    PRIMTYPE_OBJECT_HEADER = 7,
    PRIMTYPE_OBJECT = 8,
    PRIMTYPE_STRIPS_DOT3 = 6,
    PRIMTYPE_SCATTER = 9,
    PRIMTYPE_SHADOW_MESH = 10,
    PRIMTYPE_WATER_PATCH = 11,
    PRIMTYPE_LIGHT = 12
};

enum {
    DRAWMODE_TRANSPARENT = 0x1,
    DRAWMODE_ADDITIVE = 0x2,
    DRAWMODE_PS2_DEFAULT = 0x10,        // set on nearly every PS2 strips record; no name in zprimcontrolbase.h
    DRAWMODE_LIT = 0x80,
    DRAWMODE_NO_ZWRITE = 0x100,
    DRAWMODE_ALPHA_BLEND = 0x200,
    DRAWMODE_RECEIVE_SHADOWS = 0x800,
    DRAWMODE_SUBTRACTIVE = 0x2000,
    DRAWMODE_CLAMP_U = 0x4000,
    DRAWMODE_CLAMP_V = 0x8000,
    DRAWMODE_MIRROR_MASK = 0x10000,     // a mirror surface: ZOldDrawBase::GeomCreate gives the geom a mirror id list
    DRAWMODE_FORCE_NO_ZWRITE = 0x40000,
    DRAWMODE_NO_FOG = 0x100000,         // PRIMDRAWMODE_NO_FOG; the PC's effects test the same bit
    DRAWMODE_PC_BLEND = 0x400000,       // PC object flag; CalcGSRegs reads it as "alpha blend", so it is dropped
    DRAWMODE_HIDDEN = 0x800000,
    DRAWMODE_ONE_SIDED = 0x4000000,
    DRAWMODE_SKIP_MIRROR_VIEW = 0x80000000u
};

enum {
    DD_RGB = 1,
    DD_MIRROR = 8,
    PRIMDEST_CUSTOM = 0x80
};

enum {
    PROPERTY_HAS_BONES = 1,
    PROPERTY_INDEX_BONES = 1,
    PROPERTY_HAS_REFLECTION2D = 0x10,
    PROPERTY_INDEX_REFLECTION2D = 2
};

enum {
    PC_SUBTYPE_STANDARD = 0,
    PC_SUBTYPE_TWEENED = 1,
    PC_SUBTYPE_RIGID = 2,
    PC_SUBTYPE_WEIGHTED = 3
};

enum {
    PS2_PACK_STATIC = 0,
    PS2_PACK_BACKGROUND = 4,
    PS2_PACK_WEIGHTED = 7,
    PS2_PACK_RIGID = 8
};

enum {
    MAX_HANDLES = 0xa000,
    HANDLE_RESERVE = 0x1000,            // left for InstallPrimBuffer's run-time handles (0x9fff down)
    MAX_CHUNKS = 127,                   // collision ids have 7 chunk bits; GetStripsFromPrim gives up above 127
    MAX_CHUNK_ELEMS = 62,               // measured maximum of every PS2 strips chunk
    MAX_CHUNK_STRIPS = 16,
    MAX_BONE_CHUNK_ELEMS = 62,
    MAX_WEIGHT_BLOCK = 352,             // largest PS2 weight block; it is unpacked below the vertices at 0x5d
    MAX_BONE_SLOTS = 30,                // VU1 matrices at 0x388
    MAX_KEYS = 255
};

const uint32 VIF_STMOD_DIFFERENCE = 0x05000002;
const uint32 VIF_STMOD_RESET = 0x05000000;
const uint32 VIFCODE_UNPACK_V4_16 = 0x6D008000;
const uint32 STRIPS_VERTEX_ADDRESS = 3;     // + elems
const uint32 STRIPS_UV_ADDRESS = 4;         // + elems
const uint32 BONE_VERTEX_ADDRESS = 0x5d;
const uint32 BONE_UV_ADDRESS = 0x5e;
const uint32 PC_WATER_SIZE = 0xb0;
const uint32 PC_WATER_WAVES = 0x48;          // four SWaterPatchSineWaveDesc, as on the PS2
const uint32 PC_WATER_GROUP = 0x98;
const float VERTEX_GRID = 1.0f / 64.0f;        // the finest position grid (ObjectVertexScale)
const int32 WATER_MAX_SEGMENTS = 255;        // the port's grid (zoldviewwatersdl.cpp)
// The PS2 dot3 records' usual cut-offs (519 of 1,008): the normal map from
// 2,000 units, the specular pass from 3,000 (squared distances).
const float DOT3_OFF_DISTANCE_SQ = 4000000.0f;
const float DOT3_SPECULAR_OFF_DISTANCE_SQ = 9000000.0f;
const uint32 PC_SCATTER_SIZE = 0x80;
const uint32 PC_SCATTER_VERTEX = 20;         // tile id, size, R, G, B, 3 pad bytes, position (3 floats)
const uint32 PC_SCATTER_OBJECT = 16;         // barycentric a, b, a constant, random height (floats)
const uint32 SCATTER_RECORD_SIZE = 0xa0;     // SScatterHeader
const uint32 SCATTER_MASTER_TILES = 0x80;    // eight (count, count, start, pad) words before the objects
const uint32 SCATTER_SUBGRID = 8;
const uint32 PC_WATER_UV_RECT = 0x9c;        // u0, v0, u size, v size (no PS2 field)
const uint32 WATER_FLAG_PROJECTIVE = 0x1;    // SPrimHeaderStripWaterPatch::m_lFlags: the true (projective) reflection
const uint32 WATER_FLAG_REFRACTION = 0x2;    // SPrimHeaderStripWaterPatch::m_lFlags: the refraction pass
const uint16 WATER_TRUE_REFLECTION = 0xffff; // lTextureId of a patch drawn with a mirror group (ZOldDrawBase, g_bUseTrueReflections)
const uint32 WATER_DRAWMODE = 0x4;           // every PS2 water record
const uint32 NO_PLANE = 0x7e967699;         // 1e38f: SPrimHeaderStrip planes disabled

// Short names for the little-endian reads and writes: this file has hundreds.
inline uint32 Read32(const uint8 *p) { return PortReadU32LE(p); }
inline uint16 Read16(const uint8 *p) { return PortReadU16LE(p); }
inline float ReadF(const uint8 *p) { return PortReadF32LE(p); }
inline void Write32(uint8 *p, uint32 v) { PortWriteU32LE(p, v); }
inline void Write16(uint8 *p, uint16 v) { PortWriteU16LE(p, v); }
inline void WriteF(uint8 *p, float v) { PortWriteF32LE(p, v); }

inline uint32 RoundUp16(uint32 v) { return (v + 15) & ~15u; }

void SetError(SPcPrimsReport *pReport, const char *pszText)
{
    if (pReport && !pReport->szError[0])
        PcCopyError(pReport->szError, sizeof(pReport->szError), pszText);
}

// ---------------------------------------------------------------------------
// The PC buffer

struct SPcBuffer {
    const uint8 *pData;
    size_t lSize;
    uint32 lNumHandles;
    const uint8 *pTable;

    bool Open(const uint8 *pPrm, size_t lPrmSize, SPcPrimsReport *pReport)
    {
        pData = pPrm;
        lSize = lPrmSize;
        if (!pPrm || lPrmSize < 0x20) {
            SetError(pReport, "prim member too small");
            return false;
        }
        uint32 lTable = Read32(pPrm);
        lNumHandles = Read32(pPrm + 4);
        if (lNumHandles == 0 || lNumHandles >= MAX_HANDLES || lTable > lPrmSize ||
            static_cast<size_t>(lNumHandles) * 16 > lPrmSize - lTable) {
            SetError(pReport, "prim handle table out of range");
            return false;
        }
        pTable = pPrm + lTable;
        for (uint32 h = 0; h != lNumHandles; h++) {
            uint32 lOffset = Read32(pTable + 16 * h);
            uint32 lBlock = Read32(pTable + 16 * h + 4);
            if (lOffset > lTable || lBlock > lTable - lOffset) {
                SetError(pReport, "prim block out of range");
                return false;
            }
        }
        return true;
    }

    bool Valid(uint32 h) const { return h != 0 && h < lNumHandles && Refs(h) != 0; }
    uint32 Size(uint32 h) const { return h < lNumHandles ? Read32(pTable + 16 * h + 4) : 0; }
    uint32 Refs(uint32 h) const { return h < lNumHandles ? Read32(pTable + 16 * h + 8) : 0; }
    uint32 Pad(uint32 h) const { return h < lNumHandles ? Read32(pTable + 16 * h + 12) : 0; }
    const uint8 *Block(uint32 h) const { return pData + Read32(pTable + 16 * h); }

    // The block of a handle if it holds at least lMin bytes.
    const uint8 *Get(uint32 h, uint32 lMin) const
    {
        if (!Valid(h) || Size(h) < lMin)
            return 0;
        return Block(h);
    }

    uint16 Type(uint32 h) const
    {
        const uint8 *p = Get(h, 4);
        return p ? Read16(p + 2) : 0xffff;
    }
};

// ---------------------------------------------------------------------------
// The output buffer: one block per handle

struct SOutBlock {
    const uint8 *pSrc;          // a kept PC block
    uint8 *pOwn;                // or a converted block (malloc'd)
    uint32 lSize;
    uint32 lRefs;
    uint32 lPad;
};

struct SBuilder {
    TPcArray<SOutBlock> Blocks;
    TPcArray<uint32> FreeHandles;     // reusable handles, taken from the back
    uint32 lReused;
    bool bFailed;
    // Strip-length blocks: the decoder reads only a chunk's m_lNrStrips bytes,
    // so a chunk can use any block that starts with its lengths. Blocks are
    // 16 bytes (MAX_CHUNK_STRIPS); a table maps every used prefix of every
    // block to the block, and a block whose used part is a prefix of a new
    // sequence is extended in place.
    struct SLengthBlock {
        uint8 aBytes[16];
        uint32 lUsed;
        uint32 lHandle;
    };
    TPcArray<SLengthBlock> LengthBlocks;
    TPcArray<uint32> PrefixKeys;      // 5 words per slot: 16 bytes, length
    TPcArray<int32> PrefixBlocks;     // block index, -1 when empty
    uint32 lPrefixCount;
    uint32 lLengthsShared;

    SBuilder() : lReused(0), bFailed(false), lPrefixCount(0), lLengthsShared(0) {}

    static void PrefixKey(const uint8 *pBytes, uint32 lLength, uint32 *aKey)
    {
        uint8 a[16];
        memset(a, 0, sizeof(a));
        memcpy(a, pBytes, lLength);
        memcpy(aKey, a, 16);
        aKey[4] = lLength;
    }

    uint32 PrefixSlot(const uint32 *aKey) const
    {
        uint32 lMask = PrefixBlocks.n - 1;
        uint32 lHash = (aKey[0] * 0x9e3779b1u) ^ (aKey[1] * 0x85ebca77u) ^ (aKey[2] * 0xc2b2ae3du) ^ (aKey[3] * 0x27d4eb2fu) ^
            (aKey[4] * 0x165667b1u);
        uint32 s = (lHash ^ (lHash >> 15)) & lMask;
        while (PrefixBlocks[s] >= 0 && memcmp(PrefixKeys.p + 5 * s, aKey, 20))
            s = (s + 1) & lMask;
        return s;
    }

    int32 FindPrefix(const uint8 *pBytes, uint32 lLength) const
    {
        if (!PrefixBlocks.n)
            return -1;
        uint32 aKey[5];
        PrefixKey(pBytes, lLength, aKey);
        return PrefixBlocks[PrefixSlot(aKey)];
    }

    bool GrowPrefixes()
    {
        uint32 lOld = PrefixBlocks.n;
        uint32 lSlots = lOld ? lOld * 2 : 4096;
        uint32 *pOldKeys = PrefixKeys.Detach();
        int32 *pOldBlocks = PrefixBlocks.Detach();
        if (!PrefixKeys.Resize(lSlots * 5) || !PrefixBlocks.Resize(lSlots)) {
            free(pOldKeys);
            free(pOldBlocks);
            return false;
        }
        for (uint32 i = 0; i != lSlots; i++)
            PrefixBlocks[i] = -1;
        for (uint32 i = 0; i != lOld; i++) {
            if (pOldBlocks[i] >= 0) {
                uint32 s = PrefixSlot(pOldKeys + 5 * i);
                memcpy(PrefixKeys.p + 5 * s, pOldKeys + 5 * i, 20);
                PrefixBlocks[s] = pOldBlocks[i];
            }
        }
        free(pOldKeys);
        free(pOldBlocks);
        return true;
    }

    // Records the prefixes [lFrom, lTo] of a block.
    bool AddPrefixes(int32 lBlock, uint32 lFrom, uint32 lTo)
    {
        for (uint32 l = lFrom; l <= lTo; l++) {
            if ((lPrefixCount + 1) * 2 >= PrefixBlocks.n && !GrowPrefixes())
                return false;
            uint32 aKey[5];
            PrefixKey(LengthBlocks[lBlock].aBytes, l, aKey);
            uint32 s = PrefixSlot(aKey);
            if (PrefixBlocks[s] < 0) {
                memcpy(PrefixKeys.p + 5 * s, aKey, 20);
                PrefixBlocks[s] = lBlock;
                lPrefixCount++;
            }
        }
        return true;
    }

    uint32 AddLengths(const uint8 *pLengths, uint32 lCount)
    {
        if (lCount == 0 || lCount > 16)
            return 0;
        int32 b = FindPrefix(pLengths, lCount);
        if (b >= 0) {
            AddRef(LengthBlocks[b].lHandle);
            lLengthsShared++;
            return LengthBlocks[b].lHandle;
        }
        for (uint32 k = lCount - 1; k >= 1; k--) {
            b = FindPrefix(pLengths, k);
            if (b >= 0 && LengthBlocks[b].lUsed == k) {
                SLengthBlock &Block = LengthBlocks[b];
                memcpy(Block.aBytes + k, pLengths + k, lCount - k);
                memcpy(Data(Block.lHandle) + k, pLengths + k, lCount - k);
                Block.lUsed = lCount;
                if (!AddPrefixes(b, k + 1, lCount)) {
                    bFailed = true;
                    return 0;
                }
                AddRef(Block.lHandle);
                lLengthsShared++;
                return Block.lHandle;
            }
        }
        SLengthBlock Block;
        memset(&Block, 0, sizeof(Block));
        memcpy(Block.aBytes, pLengths, lCount);
        Block.lUsed = lCount;
        Block.lHandle = Add(Block.aBytes, 16);
        if (!Block.lHandle || !LengthBlocks.Push(Block) || !AddPrefixes(static_cast<int32>(LengthBlocks.n - 1), 1, lCount)) {
            bFailed = true;
            return 0;
        }
        return Block.lHandle;
    }

    ~SBuilder()
    {
        for (uint32 i = 0; i != Blocks.n; i++)
            free(Blocks[i].pOwn);
    }

    // Starts the output as a copy of every block of Src, kept byte for byte.
    bool Keep(const SPcBuffer &Src)
    {
        if (!Blocks.Resize(Src.lNumHandles))
            return false;
        for (uint32 h = 0; h != Src.lNumHandles; h++) {
            SOutBlock &B = Blocks[h];
            B.pOwn = 0;
            B.pSrc = h ? Src.Block(h) : 0;
            B.lSize = h ? Src.Size(h) : 0;
            B.lRefs = h ? Src.Refs(h) : 0;
            B.lPad = h ? Src.Pad(h) : 0;
        }
        return true;
    }

    void Release(uint32 h)
    {
        free(Blocks[h].pOwn);
        Blocks[h].pOwn = 0;
        Blocks[h].pSrc = 0;
        Blocks[h].lSize = 0;
        Blocks[h].lRefs = 0;
        Blocks[h].lPad = 0;
    }

    uint32 NewHandle()
    {
        if (FreeHandles.n) {
            lReused++;
            return FreeHandles[--FreeHandles.n];
        }
        SOutBlock Empty = { 0, 0, 0, 0, 0 };
        if (Blocks.n >= MAX_HANDLES - HANDLE_RESERVE || !Blocks.Push(Empty)) {
            bFailed = true;
            return 0;
        }
        return Blocks.n - 1;
    }

    // Stores a copy of the bytes (padded to 16) at a handle.
    bool Set(uint32 h, const void *pData, uint32 lSize, uint32 lRefs)
    {
        if (!h || h >= Blocks.n)
            return false;
        uint32 lPadded = RoundUp16(lSize ? lSize : 16);
        uint8 *pOwn = static_cast<uint8 *>(calloc(lPadded, 1));
        if (!pOwn) {
            bFailed = true;
            return false;
        }
        if (lSize)
            memcpy(pOwn, pData, lSize);
        free(Blocks[h].pOwn);
        Blocks[h].pOwn = pOwn;
        Blocks[h].pSrc = 0;
        Blocks[h].lSize = lPadded;
        Blocks[h].lRefs = lRefs;
        Blocks[h].lPad = 0;
        return true;
    }

    uint32 Add(const void *pData, uint32 lSize)
    {
        uint32 h = NewHandle();
        if (!h || !Set(h, pData, lSize, 1))
            return 0;
        return h;
    }

    uint32 Add(const SPcBytes &Bytes) { return Add(Bytes.p, Bytes.n); }

    void AddRef(uint32 h)
    {
        if (h && h < Blocks.n)
            Blocks[h].lRefs++;
    }

    uint8 *Data(uint32 h) { return Blocks[h].pOwn; }

    bool Write(uint8 **ppOut, size_t *plOut)
    {
        uint64 lTotal = 0x10;
        for (uint32 h = 1; h != Blocks.n; h++)
            lTotal += Blocks[h].lSize;
        uint64 lTableOffset = lTotal;
        lTotal += static_cast<uint64>(Blocks.n) * 16;
        if (lTotal >= 0x7fffffff)
            return false;
        uint8 *pOut = static_cast<uint8 *>(malloc(static_cast<size_t>(lTotal)));
        if (!pOut)
            return false;
        Write32(pOut, static_cast<uint32>(lTableOffset));
        Write32(pOut + 4, Blocks.n);
        Write32(pOut + 8, static_cast<uint32>(lTableOffset));
        Write32(pOut + 12, 0);
        uint32 lOffset = 0x10;
        uint8 *pTable = pOut + lTableOffset;
        Write32(pTable, 0);
        Write32(pTable + 4, 0x10);
        Write32(pTable + 8, 1);
        Write32(pTable + 12, 0);
        for (uint32 h = 1; h != Blocks.n; h++) {
            const SOutBlock &B = Blocks[h];
            const uint8 *pSrc = B.pOwn ? B.pOwn : B.pSrc;
            if (B.lSize)
                memcpy(pOut + lOffset, pSrc, B.lSize);
            Write32(pTable + 16 * h, lOffset);
            Write32(pTable + 16 * h + 4, B.lSize);
            Write32(pTable + 16 * h + 8, B.lRefs);
            Write32(pTable + 16 * h + 12, B.lPad);
            lOffset += B.lSize;
        }
        *ppOut = pOut;
        *plOut = static_cast<size_t>(lTotal);
        return true;
    }
};

// ---------------------------------------------------------------------------
// Draw setup from the PC object and its material

struct SDrawSetup {
    uint8 lDrawDestination;
    uint16 lTextureId;
    uint32 lDrawMode;
    uint32 lDiffuseColor;
    uint8 lAlphaCutoff;
    uint8 lBias;
    bool bHidden;
    bool bInsideBound;
    // Dot3 (SPrimStripsDot3PS2): an opaque bump-mapped material.
    bool bDot3;
    uint16 lNormalMapId;
    uint16 lSpecularMapId;
    uint32 lSpecularColor;
    // pc_shading: the PC material terms appended to the dot3 record.
    bool bPcFx;
    SPcMaterialExtension PcFx;
    // pc_shading: the terms appended to a plain strips record (from 0x48)
    // for the classes and blend modes the PS2 records cannot express.
    bool bStripFx;
    // pc_shading: a Mirror-class surface drawn with the PS2 engine's planar
    // mirror (DRAWMODE_MIRROR_MASK and an SPrimHeaderStripMirror).
    bool bMirror;
};

// A colour channel, 1.0 = 255, truncated as the PS2 exporter did.
uint8 ColorByte(float f)
{
    float v = f * 255.0f;
    if (!(v > 0.0f))
        return 0;
    if (v >= 255.0f)
        return 255;
    return static_cast<uint8>(v);
}

bool ContainsNoCase(const char *pszText, const char *pszWord)
{
    size_t lWord = strlen(pszWord);
    for (const char *p = pszText; *p; p++) {
        size_t i = 0;
        while (i < lWord && p[i]) {
            char a = p[i], b = pszWord[i];
            if (a >= 'A' && a <= 'Z')
                a = static_cast<char>(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z')
                b = static_cast<char>(b - 'A' + 'a');
            if (a != b)
                break;
            i++;
        }
        if (i == lWord)
            return true;
    }
    return false;
}

// The PC Standard material terms of a dot3 record with pc_shading.
// The PC blend factors the PS2 blend equation lacks (ZRenderMaterialD3DFX,
// PC 0x494820: TRANSADD_ON_OPAQUE is One, InvSrcAlpha and SHADOW Zero,
// InvSrcColor; the others are SrcAlpha with InvSrcAlpha or One).
uint8 PcFxBlend(const SPcMaterial *pMat)
{
    if (pMat->lBlend == PCBLEND_TRANSADD_ON_OPAQUE)
        return PCMATFX_BLEND_PREMULTIPLIED;
    if (pMat->lBlend == PCBLEND_SHADOW)
        return PCMATFX_BLEND_INVERSE_COLOR;
    return PCMATFX_BLEND_DRAWMODE;
}

uint8 PcFxTechnique(const SPcMaterial *pMat)
{
    switch (pMat->lClass) {
    case PCMATCLASS_GLOW:
        return PCMATFX_TECH_GLOW;
    case PCMATCLASS_GLASS:
        return PCMATFX_TECH_GLASS;
    case PCMATCLASS_GLASS_SURFACE:
        return PCMATFX_TECH_GLASS_SURFACE;
    case PCMATCLASS_MIRROR:
        return PCMATFX_TECH_MIRROR;
    case PCMATCLASS_ANISOTROPIC:
        return PCMATFX_TECH_ANISOTROPIC;
    default:
        return PCMATFX_TECH_STANDARD;
    }
}

void MakePcMaterialFx(const SPcMaterial *pMat, bool bBlend, SPcMaterialExtension *pOut)
{
    memset(pOut, 0, sizeof(*pOut));
    pOut->lMagic = PCMATFX_MAGIC;
    pOut->lTechnique = PcFxTechnique(pMat);
    pOut->lBlend = PcFxBlend(pMat);
    uint32 lFlags = 0;
    if (pMat->bBump && pMat->lNormalMap) {
        lFlags |= PCMATFX_BUMP;
        pOut->lNormalMap = pMat->lNormalMap;
        if (pMat->bBumpDetail && pMat->lNormalDetailMap) {
            lFlags |= PCMATFX_BUMP_DETAIL;
            pOut->lNormalDetailMap = pMat->lNormalDetailMap;
        }
        if (pMat->bParallax && pMat->lParallaxMap) {
            lFlags |= PCMATFX_PARALLAX;
            pOut->lParallaxMap = pMat->lParallaxMap;
        }
    }
    if (pMat->bSpecular) {
        lFlags |= PCMATFX_SPECULAR;
        pOut->lSpecularMap = pMat->lSpecularMap;
    }
    if (pMat->bReflection && pMat->lEnvironmentMap) {
        lFlags |= PCMATFX_REFLECTION;
        pOut->lEnvironmentMap = pMat->lEnvironmentMap;
        pOut->lReflectionMask = pMat->lReflectionMask;
        pOut->lReflectionFallOff = pMat->lReflectionFallOff;
    }
    if (pMat->bIllumination) {
        lFlags |= PCMATFX_ILLUMINATION;
        pOut->lIlluminationMap = pMat->lIlluminationMap;
    }
    if (bBlend)
        lFlags |= PCMATFX_BLEND;
    if (pMat->bWobble)
        lFlags |= PCMATFX_WOBBLE;
    if (pMat->bFog)
        lFlags |= PCMATFX_FOG;
    if (pMat->lCull == PCCULL_TWOSIDED)
        lFlags |= PCMATFX_TWO_SIDED;
    if (pMat->lClass == PCMATCLASS_SKINCLOTH) {
        if (pMat->bRimLight)
            lFlags |= PCMATFX_RIM_LIGHT;
        if (pMat->bSubSurface) {
            lFlags |= PCMATFX_SUB_SURFACE;
            pOut->lTranslucencyMap = pMat->lTranslucencyMap;
        }
    }
    if (pMat->bAlphaFade)
        lFlags |= PCMATFX_ALPHA_FADE;
    if (pMat->bScroll && pMat->bScrollSpeed && (pMat->vScrollSpeed[0] != 0.0f || pMat->vScrollSpeed[1] != 0.0f))
        lFlags |= PCMATFX_SCROLL;
    if (pMat->bRefraction2D)
        lFlags |= PCMATFX_REFRACTION2D;
    if (pMat->bReflection2D)
        lFlags |= PCMATFX_REFLECTION2D;
    if (pMat->bMirror)
        lFlags |= PCMATFX_MIRROR;
    if (pMat->bMirrorMask)
        lFlags |= PCMATFX_MIRROR_MASK;
    pOut->lFlags = lFlags;
    memcpy(pOut->vAlphaFadeDist, pMat->vAlphaFadeDist, sizeof(pOut->vAlphaFadeDist));
    memcpy(pOut->vAlphaFadeAngle, pMat->vAlphaFadeAngle, sizeof(pOut->vAlphaFadeAngle));
    memcpy(pOut->vScrollSpeed, pMat->vScrollSpeed, sizeof(pOut->vScrollSpeed));
    pOut->lRefraction2DMask = pMat->lRefraction2DMask;
    pOut->lReflection2DMask = pMat->lReflection2DMask;
    pOut->lMirrorMask = pMat->lMirrorMask;
    pOut->lMirrorColor = pMat->lMirrorColor;
    pOut->lAnisoMap = pMat->lAnisoMap;
    pOut->fRefraction2DScale = pMat->fRefraction2DScale;
    memcpy(pOut->vRefraction2DColor, pMat->vRefraction2DColor, sizeof(pOut->vRefraction2DColor));
    pOut->fReflection2DScale = pMat->fReflection2DScale;
    memcpy(pOut->vReflection2DColor, pMat->vReflection2DColor, sizeof(pOut->vReflection2DColor));
    pOut->vFresnel[0] = pMat->fFresnelMin;
    pOut->vFresnel[1] = pMat->fFresnelMax;
    pOut->vFresnel[2] = pMat->fFresnelPow;
    memcpy(pOut->vMirrorBumpScale, pMat->vMirrorBumpScale, sizeof(pOut->vMirrorBumpScale));
    memcpy(pOut->vAnisoColor, pMat->vAnisoColor, sizeof(pOut->vAnisoColor));
    memcpy(pOut->vBumpScale, pMat->vBumpScale, sizeof(pOut->vBumpScale));
    memcpy(pOut->vBumpDetailScale, pMat->vBumpDetailScale, sizeof(pOut->vBumpDetailScale));
    memcpy(pOut->vBumpDetailTile, pMat->vBumpDetailTile, sizeof(pOut->vBumpDetailTile));
    memcpy(pOut->vSpecularColor, pMat->vSpecularColor, sizeof(pOut->vSpecularColor));
    pOut->fSpecularPower = pMat->fSpecularPower;
    pOut->fSpecularLevel = pMat->fSpecularLevel;
    memcpy(pOut->vReflectionColor, pMat->vReflectionColor, sizeof(pOut->vReflectionColor));
    pOut->fReflectionLevel = pMat->fReflectionLevel;
    memcpy(pOut->vIlluminationColor, pMat->vIlluminationColor, sizeof(pOut->vIlluminationColor));
    pOut->fParallaxScale = pMat->fParallaxScale;
    pOut->fParallaxBias = pMat->fParallaxBias;
    pOut->fOpacity = pMat->fOpacity;
    memcpy(pOut->vWobble, pMat->vWobble, sizeof(pOut->vWobble));
    memcpy(pOut->vRimLightColor, pMat->vRimLightColor, sizeof(pOut->vRimLightColor));
    pOut->fRimLightPower = pMat->fRimLightPower;
    pOut->fRimLightStrength = pMat->fRimLightStrength;
    memcpy(pOut->vSubSurfaceColor, pMat->vSubSurfaceColor, sizeof(pOut->vSubSurfaceColor));
    pOut->fSubSurfaceTransparency = pMat->fSubSurfaceTransparency;
    uint32 lSlot6Addr = 0;
    uint32 lSlot7Addr = 0;
    if (pOut->lTechnique == PCMATFX_TECH_STANDARD) {
        lSlot6Addr = (pMat->lClass == PCMATCLASS_SKINCLOTH && pMat->bSubSurface)
            ? pMat->aTexAddr[PCMAT_TEX_TRANSLUCENCY]
            : pMat->aTexAddr[PCMAT_TEX_ILLUMINATION];
        lSlot7Addr = pMat->aTexAddr[PCMAT_TEX_PARALLAX];
    } else if (pOut->lTechnique == PCMATFX_TECH_GLASS || pOut->lTechnique == PCMATFX_TECH_GLASS_SURFACE) {
        lSlot6Addr = pMat->aTexAddr[PCMAT_TEX_REFRACTION_MASK];
    } else if (pOut->lTechnique == PCMATFX_TECH_MIRROR) {
        lSlot6Addr = pMat->aTexAddr[PCMAT_TEX_MIRROR_MASK];
        lSlot7Addr = pMat->aTexAddr[PCMAT_TEX_MIRROR_COLOR];
    }
    pOut->lTexAddress =
        (static_cast<uint32>(pMat->aTexAddr[PCMAT_TEX_DIFFUSE]) & 0xfu) |
        ((static_cast<uint32>(pMat->aTexAddr[PCMAT_TEX_NORMAL]) & 0xfu) << 4) |
        ((static_cast<uint32>(pMat->aTexAddr[PCMAT_TEX_SPECULAR]) & 0xfu) << 8) |
        ((static_cast<uint32>(pMat->aTexAddr[PCMAT_TEX_REFLECTION_MASK]) & 0xfu) << 12) |
        ((lSlot6Addr & 0xfu) << 16) |
        ((lSlot7Addr & 0xfu) << 20) |
        ((static_cast<uint32>(pMat->aTexAddr[PCMAT_TEX_NORMAL_DETAIL]) & 0xfu) << 24);
}

// pc_shading: the classes and blend modes round 2's dot3 records leave out
// become plain strips that carry the PC terms from offset 0x48
// (pcmaterialfx.h), drawn by the port's PC material program
// (zoldviewpcmaterialsdl.cpp):
//   - Glow (Glow20.fx) with its alpha fade, cube-map reflection or scrolling;
//   - Glass and GlassSurface (Glass.fx, GlassSurface.fx), which draw over the
//     refracted frame: DRAWMODE_ALPHA_BLEND sorts them after the opaque strips
//     (ZOldViewBase::CalcTexturePrioity), as the PC draws its Refraction layer
//     after the Ambient one;
//   - Mirror (Mirror.fx): DRAWMODE_MIRROR_MASK makes the geom a PS2 planar
//     mirror (ZOldDrawBase::GeomCreate), so the engine gathers and the port
//     draws the reflected view where the surface is (the PC's
//     mapReflection2D), and the PC material draws Mirror.fx's mix over it;
//   - Anisotropic (Anisotropic20.fx);
//   - Standard materials with a blend the PS2 equation lacks
//     (TRANSADD_ON_OPAQUE, SHADOW), scrolling or an alpha fade.
// Records that already carry the terms (dot3) are left as they are.
void MakePcStripFx(const SPcMaterial *pMat, bool bBlend, SDrawSetup *pOut, uint32 *plMode)
{
    if (pOut->bPcFx)
        return;
    bool bSpecialBlend = PcFxBlend(pMat) != PCMATFX_BLEND_DRAWMODE;
    bool bScroll = pMat->bScroll && pMat->bScrollSpeed && (pMat->vScrollSpeed[0] != 0.0f || pMat->vScrollSpeed[1] != 0.0f);
    bool bFade = pMat->bAlphaFade && bBlend;
    bool bReflect = pMat->bReflection && pMat->lEnvironmentMap;
    uint8 lDiffAddr = pMat->aTexAddr[PCMAT_TEX_DIFFUSE];
    bool bMirrored = (lDiffAddr & 3u) == PCTILE_MIRRORED || ((lDiffAddr >> 2) & 3u) == PCTILE_MIRRORED;
    bool bWant = false;
    switch (pMat->lClass) {
    case PCMATCLASS_STANDARD:
    case PCMATCLASS_GLOW:
        bWant = bSpecialBlend || bScroll || bFade || bMirrored || (pMat->lClass == PCMATCLASS_GLOW && bReflect);
        break;
    case PCMATCLASS_SKINCLOTH:
        bWant = bSpecialBlend || bScroll || bFade || bMirrored || pMat->bRimLight;
        break;
    case PCMATCLASS_GLASS:
    case PCMATCLASS_GLASS_SURFACE:
        bWant = true;
        *plMode |= DRAWMODE_ALPHA_BLEND;
        break;
    case PCMATCLASS_MIRROR:
        bWant = true;
        pOut->bMirror = true;
        *plMode |= DRAWMODE_MIRROR_MASK;
        break;
    case PCMATCLASS_ANISOTROPIC:
        bWant = true;
        break;
    default:
        break;
    }
    if (!bWant)
        return;
    MakePcMaterialFx(pMat, bBlend, &pOut->PcFx);
    pOut->bStripFx = true;
    // A Glow material is drawn as it is lit: the class has no Lighting layer.
    if (pMat->lClass == PCMATCLASS_GLOW)
        *plMode &= ~DRAWMODE_LIT;
}

// The PS2 draw mode, destination and material fields of a PC object
// (measured over the objects both releases share; prm.md "PC version"):
//   - the PC object's draw mode bits carry over (LIT, RECEIVE_SHADOWS,
//     ONE_SIDED, 0x80000, HIDDEN), except 0x400000, a PC flag CalcGSRegs
//     would read as alpha blending, SUBTRACTIVE, and FORCE_NO_ZWRITE (PC
//     mesh rendering in ZRenderMaterialBinderRenderStateD3DFX 0x00495670
//     sets ZWriteEnable solely from RSTA BMOD: on for opaque/TRANS, off
//     for decals, additive, and shadows; only sprites read bit 0x40000);
//   - a PC destination without DD_MIRROR becomes SKIP_MIRROR_VIEW (the PS2
//     never sets DD_MIRROR);
//   - the material's blend mode adds the PS2 blend bits and drops
//     RECEIVE_SHADOWS; an opacity below 1 adds TRANSPARENT;
//   - culling, clamping, alpha test, z bias, texture and colour come from the
//     material; 0x10, which no PS2 code reads, is set like the PS2 data does.
void MakeDrawSetup(const SPcMaterial *pMat, uint8 lPcDrawDestination, uint32 lPcDrawMode, SDrawSetup *pOut)
{
    uint32 lMode = lPcDrawMode & ~(DRAWMODE_PC_BLEND | DRAWMODE_SUBTRACTIVE | DRAWMODE_FORCE_NO_ZWRITE);
    pOut->bHidden = (lPcDrawMode & DRAWMODE_HIDDEN) != 0;
    pOut->lDrawDestination = static_cast<uint8>(lPcDrawDestination & ~DD_MIRROR);
    if ((lPcDrawDestination & DD_RGB) && !(lPcDrawDestination & DD_MIRROR))
        lMode |= DRAWMODE_SKIP_MIRROR_VIEW;
    pOut->lTextureId = 0;
    pOut->lDiffuseColor = 0xffffffff;
    pOut->lAlphaCutoff = 0x80;
    pOut->lBias = 0;
    pOut->bInsideBound = false;
    pOut->bDot3 = false;
    pOut->lNormalMapId = 0;
    pOut->lSpecularMapId = 0;
    pOut->lSpecularColor = 0;
    pOut->bPcFx = false;
    pOut->bStripFx = false;
    pOut->bMirror = false;
    memset(&pOut->PcFx, 0, sizeof(pOut->PcFx));
    bool bBlend = pMat && pMat->lBlend != PCBLEND_NONE;
    if (pOut->bHidden) {
        // Collision and helper meshes: the PS2 marks them LIT | RECEIVE_SHADOWS too.
        lMode |= DRAWMODE_LIT | DRAWMODE_RECEIVE_SHADOWS | (bBlend ? DRAWMODE_TRANSPARENT : DRAWMODE_PS2_DEFAULT);
    } else if (pMat && ContainsNoCase(pMat->szName, "InsideBound")) {
        // Inside-bound boxes: TRANSPARENT only, as on the PS2.
        lMode |= DRAWMODE_TRANSPARENT;
    } else {
        lMode |= DRAWMODE_PS2_DEFAULT;
    }
    if (pMat) {
        pOut->lTextureId = pMat->lDiffuseMap;
        pOut->lBias = pMat->lZBias;
        pOut->bInsideBound = ContainsNoCase(pMat->szName, "InsideBound");
        if (pMat->bAlphaTest)
            pOut->lAlphaCutoff = static_cast<uint8>(pMat->lAlphaRef >> 1);
        if (bBlend && !pOut->bHidden && !pOut->bInsideBound) {
            lMode &= ~DRAWMODE_RECEIVE_SHADOWS;
            switch (pMat->lBlend) {
            case PCBLEND_TRANS:
                lMode |= DRAWMODE_ALPHA_BLEND;
                break;
            case PCBLEND_SHADOW:
                lMode |= DRAWMODE_ALPHA_BLEND | DRAWMODE_FORCE_NO_ZWRITE;
                break;
            case PCBLEND_TRANS_ON_OPAQUE:
                lMode |= DRAWMODE_ALPHA_BLEND | DRAWMODE_NO_ZWRITE;
                break;
            case PCBLEND_ADD:
            case PCBLEND_ADD_BEFORE_TRANS:
                lMode |= DRAWMODE_ADDITIVE | DRAWMODE_FORCE_NO_ZWRITE;
                break;
            case PCBLEND_ADD_ON_OPAQUE:
            case PCBLEND_TRANSADD_ON_OPAQUE:
                lMode |= DRAWMODE_ADDITIVE | DRAWMODE_NO_ZWRITE;
                break;
            case PCBLEND_STATICSHADOW:
                lMode |= DRAWMODE_SUBTRACTIVE | DRAWMODE_FORCE_NO_ZWRITE;
                break;
            default:
                lMode |= DRAWMODE_ALPHA_BLEND;
                break;
            }
            if (pMat->fOpacity < 1.0f)
                lMode |= DRAWMODE_TRANSPARENT;
        }
        if (pMat->lCull == PCCULL_ONESIDED)
            lMode |= DRAWMODE_ONE_SIDED;
        if (pMat->bClampU)
            lMode |= DRAWMODE_CLAMP_U;
        if (pMat->bClampV)
            lMode |= DRAWMODE_CLAMP_V;
        // RGB from v4DiffuseColor (255 = 1.0, like the PS2 white 0xffffffff);
        // alpha 0xff, or the opacity (255 = 1.0) when it is below 1. The
        // draw's alpha is 127 x vertex x diffuse / 32768 (VUStaticDraw,
        // vu-programs.md), so 0xff is 1.0. The disc's records carry the
        // opacity x 127 (M11's puddle, OPAC 0.8: 0x65; its glass, 0.5: 0x3d)
        // and the PS2 draws them at half; the PC multiplies the alpha by OPAC
        // (Standard20.fx: IN.Diffuse.a = vertex alpha x v4Opacity.a).
        uint32 r = 0xff, g = 0xff, b = 0xff;
        if (pMat->bHasDiffuseColor) {
            r = ColorByte(pMat->vDiffuseColor[0]);
            g = ColorByte(pMat->vDiffuseColor[1]);
            b = ColorByte(pMat->vDiffuseColor[2]);
        }
        uint32 a = 0xff;
        if (bBlend && !pOut->bHidden && pMat->fOpacity < 1.0f)
            a = ColorByte(pMat->fOpacity);
        pOut->lDiffuseColor = r | (g << 8) | (b << 16) | (a << 24);
        // A bump-mapped opaque material draws with the PS2's dot3 passes
        // (ZOldViewPS2::DrawNormalMapped): the normal map, the specular mask
        // and the specular colour (0x80 = 1.0, the PS2's most common value)
        // times vSpecularLevel. The dot3 passes blend by destination alpha,
        // so blended materials stay plain strips.
        bool bStandard = pMat->lClass == PCMATCLASS_STANDARD && !pOut->bHidden && !pOut->bInsideBound;
        bool bSkinCloth = pMat->lClass == PCMATCLASS_SKINCLOTH && !pOut->bHidden && !pOut->bInsideBound;
        bool bBumped = pMat->bBump && pMat->lNormalMap;
        if (s_bPcShading && (bStandard || bSkinCloth)) {
            // The port's PC material draw (pcmaterialfx.h) lights in one pass
            // and blends like a strip, so blended (TRANS) materials can be
            // dot3 records too; materials that reflect or glow without a
            // normal map become dot3 records for their effect passes.
            bool bEffects = (pMat->bReflection && pMat->lEnvironmentMap) || pMat->bIllumination || (bSkinCloth && pMat->bRimLight);
            bool bBlendOk = !bBlend || pMat->lBlend == PCBLEND_TRANS;
            // ZOldViewBase::PrimCreate enters a dot3 record's diffuse texture
            // without checking it (the disc's dot3 records all have one), so
            // a record only pc_shading makes needs a diffuse map.
            if (!pMat->lDiffuseMap && !(bBumped && !bBlend))
                bBlendOk = false;
            if ((bBumped || bEffects) && bBlendOk)
                MakePcMaterialFx(pMat, bBlend, &pOut->PcFx);
            pOut->bPcFx = (bBumped || bEffects) && bBlendOk;
        }
        // Static and rigid SkinCloth meshes also use Cloth20.fx (bump, specular,
        // and rim lighting), so let them emit dot3 + PcFx records just like Standard.
        // A blended material's terms stay on a dot3 record, whose tangent
        // and binormal streams the PC material program reads; the port's
        // ZOldViewBase::CalcTexturePrioity (viewoverridesdl.cpp) sorts a dot3
        // record whose PC material blends with the blended strips (19), after
        // the opaque ground a decal lies on (M11's puddle and tyre marks) and
        // the characters behind a window (M03's glass doors). As plain strips
        // records (round 9) they lost the tangent streams, and the frame the
        // program rebuilds from the derivatives striped M06's tablecloths and
        // left black and white pixels on them (pc-data.md "Blended surfaces").
        const bool bStandardOrCloth = bStandard || bSkinCloth;
        if ((bBumped && !bBlend && bStandardOrCloth) || (pOut->bPcFx && bStandardOrCloth)) {
            pOut->bDot3 = true;
            pOut->lNormalMapId = bBumped ? pMat->lNormalMap : 0;
            if (pMat->bSpecular) {
                pOut->lSpecularMapId = pMat->lSpecularMap;
                for (uint32 c = 0; c != 3; c++) {
                    float f = pMat->vSpecularColor[c] * pMat->fSpecularLevel * 128.0f;
                    uint32 v = f > 255.0f ? 255 : (f > 0.0f ? static_cast<uint32>(f) : 0);
                    pOut->lSpecularColor |= v << (8 * c);
                }
            }
            // The records only pc_shading makes (no normal map, or blended)
            // name their maps in the extension alone: ZOldViewBase::PrimCreate
            // enters the record's maps without checking that the texture
            // exists, and some of these materials name ids their scene's TEX
            // lacks (M13_main).
            if (!(bBumped && !bBlend)) {
                pOut->lNormalMapId = 0;
                pOut->lSpecularMapId = 0;
            }
        }
        if (s_bPcShading && !pOut->bHidden && !pOut->bInsideBound)
            MakePcStripFx(pMat, bBlend, pOut, &lMode);
    }
    // The material's RenderState FENA switches the PC's fog off (the sky,
    // clouds and sun of M00's backdrop): the PS2 bit that does that.
    if (pMat && !pMat->bFog)
        lMode |= DRAWMODE_NO_FOG;
    pOut->lDrawMode = lMode;
    // OPENBLOOD_TRACE_MATERIAL=TEXT: the setup of every object whose material
    // name contains TEXT, as it is converted.
    // Read once without a guarded static, which the tests' -nostdinc++ build
    // cannot link (__cxa_guard_acquire).
    static int s_lTraceRead;
    static const char *s_pszTraceMaterial;
    if (!s_lTraceRead) {
        s_pszTraceMaterial = getenv("OPENBLOOD_TRACE_MATERIAL");
        s_lTraceRead = 1;
    }
    if (s_pszTraceMaterial && pMat && ContainsNoCase(pMat->szName, s_pszTraceMaterial))
        SDL_Log(
            "material %s: class %u, blend %u, opacity %.3f, alpha test %d above %u, fog %d, texture %u, PC destination %02x mode %08x, "
            "PS2 destination %02x mode %08x colour %08x",
            pMat->szName, pMat->lClass, pMat->lBlend, pMat->fOpacity, static_cast<int>(pMat->bAlphaTest), pMat->lAlphaRef, static_cast<int>(pMat->bFog),
            pMat->lDiffuseMap, lPcDrawDestination, lPcDrawMode, pOut->lDrawDestination, lMode, pOut->lDiffuseColor);
}

// ---------------------------------------------------------------------------
// PC mesh objects

struct SVertex {
    float p[3];
    float n[3];
    float t[3];                 // tangent and binormal (0x28-byte vertices only)
    float b[3];
    float uv[2];
    uint8 c[4];                 // RGBA, PS2 units (0x80 = 1.0)
    uint8 cRaw[3];              // RGB, PC 0..255 for untextured plain strips (general.hlsl:88)
    uint8 lNrBones;
    uint8 aSlot[4];             // copy-bone slots, most weight first
    uint8 aWeight[4];           // 0..255, summing to 255
};

struct SObject {
    uint32 lHandle;
    const uint8 *pRecord;
    uint32 lRecordSize;
    uint8 lSubType;
    uint8 lPcPack;
    uint8 lPcDrawDestination;
    uint8 lLODMask;
    uint8 lVariantId;
    uint16 lMaterialId;
    uint32 lColiBits;
    uint32 lPcDrawMode;
    uint32 lNrKeys;             // 1 unless tweened
    uint16 lFrameStart;
    uint16 lFrameStep;
    uint32 lNrVertices;         // per key
    uint32 lStride;
    TPcArray<SVertex> Vertices;   // lNrKeys * lNrVertices
    TPcArray<uint32> Triangles;   // three indices each, PS2 winding
    uint8 lRigidBoneId;
    TPcArray<uint32> CopyBones;   // (rows, offset) pairs for lCopyBones
    uint32 lNrSlots;
    bool bHasNormals;
    // Static shadow objects (0x80 bytes, 16-byte vertices: position, colour
    // whose alpha is the shadow intensity).
    bool bShadow;
    uint32 lShadowColor;        // object word 0x78 (D3DCOLOR)
    float aShadowMatrix[16];    // object words 0x38 to 0x74: texture projection, row vectors
    TPcArray<uint8> Intensity;    // per vertex
    // Water patches (type 11 objects, 0xb0 bytes): pRecord holds the patch.
    bool bWater;
    bool bHasReflection2D;
    uint32 lMirrorFogColor;
    float fMirrorFogNear;
    float fMirrorFogFar;
};

// Objects live in calloc'd memory: an all-zero TPcArray is a valid empty array.
SObject *NewObject()
{
    return static_cast<SObject *>(calloc(1, sizeof(SObject)));
}

void DeleteObject(SObject *pObj)
{
    if (!pObj)
        return;
    free(pObj->Vertices.p);
    free(pObj->Triangles.p);
    free(pObj->CopyBones.p);
    free(pObj->Intensity.p);
    free(pObj);
}

// The PC vertex normal: three biased bytes, x in byte 2, z in byte 0.
void UnpackNormal(uint32 w, float *n)
{
    n[0] = ((w >> 16) & 0xff) / 127.5f - 1.0f;
    n[1] = ((w >> 8) & 0xff) / 127.5f - 1.0f;
    n[2] = (w & 0xff) / 127.5f - 1.0f;
    float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if (l > 1e-6f) {
        n[0] /= l;
        n[1] /= l;
        n[2] /= l;
    }
}

// D3DCOLOR (A8R8G8B8) to a PS2 RGBA8 colour (0x80 = 1.0).
void UnpackColor(uint32 w, uint8 *c)
{
    c[0] = static_cast<uint8>((((w >> 16) & 0xff) + 1) >> 1);
    c[1] = static_cast<uint8>((((w >> 8) & 0xff) + 1) >> 1);
    c[2] = static_cast<uint8>(((w & 0xff) + 1) >> 1);
    c[3] = static_cast<uint8>(((w >> 24) + 1) >> 1);
}

// Quantises up to four (slot, weight) influences into PS2 weight bytes.
void SetWeights(SVertex *pV, const uint8 *aSlots, const float *aWeights, uint32 lCount)
{
    uint8 aSlot[4];
    float aW[4];
    uint32 n = 0;
    for (uint32 i = 0; i != lCount; i++) {
        if (aWeights[i] <= 0.5f / 255.0f)
            continue;
        uint32 j = 0;
        for (; j != n; j++) {
            if (aSlot[j] == aSlots[i])
                break;
        }
        if (j != n) {
            aW[j] += aWeights[i];
            continue;
        }
        aSlot[n] = aSlots[i];
        aW[n] = aWeights[i];
        n++;
    }
    if (n == 0) {
        aSlot[0] = aSlots[0];
        aW[0] = 1.0f;
        n = 1;
    }
    for (uint32 i = 1; i < n; i++) {
        for (uint32 j = i; j > 0 && aW[j] > aW[j - 1]; j--) {
            float fw = aW[j];
            aW[j] = aW[j - 1];
            aW[j - 1] = fw;
            uint8 ls = aSlot[j];
            aSlot[j] = aSlot[j - 1];
            aSlot[j - 1] = ls;
        }
    }
    float fSum = 0.0f;
    for (uint32 i = 0; i != n; i++)
        fSum += aW[i];
    uint32 lListed = 0;
    for (uint32 i = 0; i + 1 < n; i++) {
        uint32 w = static_cast<uint32>(aW[i] / fSum * 255.0f + 0.5f);
        if (lListed + w > 255)
            w = 255 - lListed;
        pV->aWeight[i] = static_cast<uint8>(w);
        lListed += w;
    }
    pV->aWeight[n - 1] = static_cast<uint8>(255 - lListed);
    // An influence that rounded to nothing is dropped (the VU1 still runs it, harmless).
    pV->lNrBones = static_cast<uint8>(n);
    for (uint32 i = 0; i != n; i++)
        pV->aSlot[i] = aSlot[i];
}

uint32 VertexStride(const SPcBuffer &Pc, const SObject &Obj, const SPcMaterial *pMat, uint32 lVertexBuffer)
{
    uint32 lSize = Pc.Size(lVertexBuffer);
    uint32 lCount = Obj.lNrVertices * Obj.lNrKeys;
    if (Obj.lSubType == PC_SUBTYPE_WEIGHTED)
        return RoundUp16(lCount * 0x34) == lSize ? 0x34 : 0;
    if (Obj.lSubType == PC_SUBTYPE_STANDARD && Obj.lRecordSize >= 0x80 && RoundUp16(lCount * 0x10) == lSize)
        return 0x10;
    bool b28 = RoundUp16(lCount * 0x28) == lSize;
    bool b24 = RoundUp16(lCount * 0x24) == lSize;
    if (b24 && (!b28 || (pMat && pMat->lClass == PCMATCLASS_BAD)))
        return 0x24;
    if (b28)
        return 0x28;
    if (lSize >= lCount * 0x28)
        return 0x28;
    if (lSize >= lCount * 0x24)
        return 0x24;
    return 0;
}

// A PC water patch object (prm.md "Water patches"): 0xb0 bytes, the PS2
// SPrimHeaderStripWaterPatch fields and the four sine waves, without the
// Fresnel range and pass colours, which the material carries. A hidden patch
// (draw mode bit 0x800000: collision-only surfaces) is left out, as the
// engine draws every water patch it finds.
bool ReadWater(const SPcBuffer &Pc, uint32 h, SObject *pObj)
{
    const uint8 *p = Pc.Get(h, PC_WATER_SIZE);
    if (!p || Read16(p + 2) != PRIMTYPE_WATER_PATCH || Pc.Size(h) != PC_WATER_SIZE)
        return false;
    pObj->lHandle = h;
    pObj->pRecord = p;
    pObj->lRecordSize = PC_WATER_SIZE;
    pObj->lPcDrawDestination = p[0];
    pObj->lPcPack = p[1];
    pObj->lLODMask = p[0x0e];
    pObj->lMaterialId = Read16(p + 0x12);
    pObj->lColiBits = Read32(p + 0x14);
    pObj->lPcDrawMode = Read32(p + 0x1c);
    pObj->lNrKeys = 1;
    pObj->bWater = true;
    if (pObj->lPcDrawMode & DRAWMODE_HIDDEN)
        return false;
    int32 lXSegs = static_cast<int32>(Read32(p + 0x28)), lZSegs = static_cast<int32>(Read32(p + 0x2c));
    float fXSize = ReadF(p + 0x30), fZSize = ReadF(p + 0x34);
    if (lXSegs < 1 || lZSegs < 1 || lXSegs > WATER_MAX_SEGMENTS || lZSegs > WATER_MAX_SEGMENTS || !(fXSize > 0.0f) || !(fZSize > 0.0f) ||
        !(fXSize < 1e7f) || !(fZSize < 1e7f))
        return false;
    for (uint32 k = 0; k != 4; k++) {
        float fLength = ReadF(p + PC_WATER_WAVES + 20 * k + 12);
        if (!(fLength > 0.0f || fLength < 0.0f))
            return false;   // the engine divides by each wave's length
    }
    return true;
}

// Reads a PC mesh object. Returns false when it is not a mesh this converter
// handles (the reason goes to the report counters).
bool ReadObject(const SPcBuffer &Pc, const SPcMaterials &Materials, uint32 h, SObject *pObj, SPcPrimsReport *pReport,
    TPcArray<uint32> *pInternals)
{
    const uint8 *p = Pc.Get(h, 0x30);
    if (!p || Read16(p + 2) != PRIMTYPE_OBJECT)
        return false;
    pObj->lHandle = h;
    pObj->pRecord = p;
    pObj->lRecordSize = Pc.Size(h);
    pObj->lPcDrawDestination = p[0];
    pObj->lPcPack = p[1];
    pObj->lSubType = p[0x0c];
    pObj->lLODMask = p[0x0e];
    pObj->lVariantId = p[0x0f];
    pObj->lMaterialId = Read16(p + 0x12);
    pObj->lColiBits = Read32(p + 0x14);
    // Byte 0x0d holds the PS2 draw mode's bits 28 and 29: every mission-scene
    // mesh object with 3 there (glows, glow-system discs, dust, candles,
    // billboard palms; 1,583 paired by name) has a PS2 twin with 0x30000000,
    // and no other paired object has those bits (prm.md "Mesh object").
    // 0x10000000 is the plane align the port's draws apply.
    pObj->lPcDrawMode = Read32(p + 0x1c) | static_cast<uint32>(p[0x0d] & 3) << 28;
    pObj->lNrKeys = 1;
    pObj->lFrameStart = 0;
    pObj->lFrameStep = 1;
    pObj->lRigidBoneId = 0;
    pObj->lNrSlots = 0;
    pObj->bHasNormals = false;
    const SPcMaterial *pMat = PcFindMaterial(&Materials, pObj->lMaterialId);
    if (pObj->lSubType > PC_SUBTYPE_WEIGHTED) {
        pReport->lObjectsOther++;
        return false;
    }
    if (pObj->lSubType == PC_SUBTYPE_TWEENED) {
        // The key fields run to 0x34, past the 0x30 every object has.
        if (pObj->lRecordSize < 0x34) {
            pReport->lObjectsFailed++;
            return false;
        }
        pObj->lNrKeys = Read32(p + 0x2c);
        pObj->lFrameStart = Read16(p + 0x30);
        pObj->lFrameStep = Read16(p + 0x32);
        if (pObj->lNrKeys == 0 || pObj->lNrKeys > MAX_KEYS) {
            pReport->lObjectsFailed++;
            return false;
        }
    }
    uint32 lMeshList = Read32(p + 0x28);
    const uint8 *pMeshList = Pc.Get(lMeshList, 4);
    if (!pMeshList) {
        pReport->lObjectsFailed++;
        return false;
    }
    uint32 lMeshRecord = Read32(pMeshList);
    const uint8 *pMesh = Pc.Get(lMeshRecord, 16);
    if (!pMesh) {
        pReport->lObjectsFailed++;
        return false;
    }
    pObj->lNrVertices = Read32(pMesh);
    uint32 lVertexBuffer = Read32(pMesh + 4);
    uint32 lIndexBuffer = Read32(pMesh + 12);
    const uint8 *pIndices = Pc.Get(lIndexBuffer, 4);
    if (!pIndices || !Pc.Valid(lVertexBuffer) || pObj->lNrVertices == 0 || pObj->lNrVertices > 0x10000) {
        pReport->lObjectsFailed++;
        return false;
    }
    pObj->lStride = VertexStride(Pc, *pObj, pMat, lVertexBuffer);
    if (pObj->lStride == 0x10) {
        pObj->bShadow = true;
        pObj->lShadowColor = Read32(p + 0x78);
        for (uint32 i = 0; i != 16; i++)
            pObj->aShadowMatrix[i] = ReadF(p + 0x38 + 4 * i);
        if (!pObj->Intensity.Resize(pObj->lNrVertices))
            return false;
    }
    if (pObj->lStride == 0) {
        pReport->lObjectsFailed++;
        return false;
    }
    uint32 lTotal = pObj->lNrVertices * pObj->lNrKeys;
    if (static_cast<uint64>(lTotal) * pObj->lStride > Pc.Size(lVertexBuffer)) {
        pReport->lObjectsFailed++;
        return false;
    }
    // Weighted objects: the copy-bone palette, (12 bytes per bone, 12 x first bone) pairs.
    if (pObj->lSubType == PC_SUBTYPE_WEIGHTED) {
        uint32 lPairs = pObj->lRecordSize >= 0x40 ? Read32(p + 0x38) : 0;
        uint32 lPalette = pObj->lRecordSize >= 0x40 ? Read32(p + 0x3c) : 0;
        const uint8 *pPalette = lPairs <= MAX_BONE_SLOTS ? Pc.Get(lPalette, lPairs * 8) : 0;
        if (!pPalette || lPairs == 0) {
            pReport->lObjectsFailed++;
            return false;
        }
        for (uint32 i = 0; i != lPairs; i++) {
            uint32 lBytes = Read32(pPalette + 8 * i);
            uint32 lOffset = Read32(pPalette + 8 * i + 4);
            // Each pair is bounded on its own, so the slot sum below cannot wrap.
            if (lBytes % 12 || lOffset % 12 || lBytes / 12 > MAX_BONE_SLOTS) {
                pReport->lObjectsFailed++;
                return false;
            }
            pObj->CopyBones.Push(lBytes / 12 * 4);
            pObj->CopyBones.Push(lOffset / 12 * 16);
            pObj->lNrSlots += lBytes / 12;
        }
        if (pObj->lNrSlots > MAX_BONE_SLOTS) {
            pReport->lObjectsFailed++;
            return false;
        }
        pInternals->Push(lPalette);
    } else if (pObj->lSubType == PC_SUBTYPE_RIGID) {
        pObj->lRigidBoneId = pObj->lRecordSize >= 0x40 ? p[0x3c] : 0;
    }
    // Vertices
    if (!pObj->Vertices.Resize(lTotal))
        return false;
    // A blended, textured material's vertex alpha: the PC draws texel alpha
    // times vertex alpha, both 255 = 1.0 (Standard20.fx and Glow20.fx:
    // OUT.col.a = IN.Diffuse.a * cTexel.a), and its TRANS, TRANS_ON_OPAQUE
    // and ADD modes blend by that source alpha (PC 0x495430: SrcBlend
    // SRCALPHA). The PS2 modulates on the GS, where a texel's 255 is 2.0 and
    // a vertex's 0x80 is 1.0, so its records carry a quarter of the alpha (the
    // pause map's ZoomBox, Raster_Plane_01 and Background noise layers: PC 64,
    // 90 and 128, disc 16, 22 and 32; its GLOW: PC 76, disc 19). Half of it,
    // as UnpackColor gives, drew these surfaces twice as opaque as either
    // version does. SHADOW (ZERO, INVSRCCOLOR) and TRANSADD_ON_OPAQUE (ONE,
    // INVSRCALPHA) do not blend by source alpha, and opaque materials keep
    // 0x80 for 255, as the disc's records have it, for their alpha test.
    bool bSourceAlpha = false;
    if (pMat && pMat->lDiffuseMap && !pObj->bShadow && !(pObj->lPcDrawMode & DRAWMODE_HIDDEN)) {
        switch (pMat->lBlend) {
        case PCBLEND_TRANS:
        case PCBLEND_TRANS_ON_OPAQUE:
        case PCBLEND_ADD:
        case PCBLEND_ADD_ON_OPAQUE:
        case PCBLEND_ADD_BEFORE_TRANS:
            bSourceAlpha = true;
            break;
        default:
            break;
        }
    }
    const uint8 *pV = Pc.Block(lVertexBuffer);
    for (uint32 i = 0; i != lTotal; i++) {
        const uint8 *q = pV + static_cast<size_t>(i) * pObj->lStride;
        SVertex &V = pObj->Vertices[i];
        memset(&V, 0, sizeof(V));
        V.p[0] = ReadF(q);
        V.p[1] = ReadF(q + 4);
        V.p[2] = ReadF(q + 8);
        uint32 lColor = 0xffffffff;
        if (pObj->lStride == 0x10) {
            pObj->Intensity[i] = static_cast<uint8>(Read32(q + 12) >> 24);
        } else if (pObj->lStride == 0x24) {
            V.n[0] = ReadF(q + 12);
            V.n[1] = ReadF(q + 16);
            V.n[2] = ReadF(q + 20);
            lColor = Read32(q + 24);
            V.uv[0] = ReadF(q + 28);
            V.uv[1] = ReadF(q + 32);
        } else if (pObj->lStride == 0x28) {
            UnpackNormal(Read32(q + 12), V.n);
            lColor = Read32(q + 16);
            V.uv[0] = ReadF(q + 20);
            V.uv[1] = ReadF(q + 24);
            UnpackNormal(Read32(q + 28), V.t);
            UnpackNormal(Read32(q + 32), V.b);
        } else {
            float aW[4];
            aW[0] = ReadF(q + 12);
            aW[1] = ReadF(q + 16);
            aW[2] = ReadF(q + 20);
            aW[3] = 1.0f - aW[0] - aW[1] - aW[2];
            uint8 aSlots[4];
            for (uint32 k = 0; k != 4; k++) {
                aSlots[k] = static_cast<uint8>(q[24 + k] / 3);
                if (aSlots[k] >= pObj->lNrSlots)
                    aSlots[k] = 0;
            }
            SetWeights(&V, aSlots, aW, 4);
            UnpackNormal(Read32(q + 28), V.n);
            lColor = Read32(q + 32);
            V.uv[0] = ReadF(q + 36);
            V.uv[1] = ReadF(q + 40);
        }
        V.cRaw[0] = static_cast<uint8>((lColor >> 16) & 0xff);
        V.cRaw[1] = static_cast<uint8>((lColor >> 8) & 0xff);
        V.cRaw[2] = static_cast<uint8>(lColor & 0xff);
        UnpackColor(lColor, V.c);
        if (bSourceAlpha)
            V.c[3] = static_cast<uint8>(((lColor >> 24) + 2) >> 2);
        if (V.n[0] != 0.0f || V.n[1] != 0.0f || V.n[2] != 0.0f)
            pObj->bHasNormals = true;
        for (uint32 k = 0; k != 3; k++) {
            if (!(V.p[k] == V.p[k]) || fabsf(V.p[k]) > 1e7f)
                V.p[k] = 0.0f;
        }
        for (uint32 k = 0; k != 2; k++) {
            if (!(V.uv[k] == V.uv[k]) || fabsf(V.uv[k]) > 1e5f)
                V.uv[k] = 0.0f;
        }
    }
    // Triangles: the PC lists them clockwise; the PS2 strip decoder's winding is the other one.
    uint32 lKind = Read16(pIndices);
    uint32 lCount = Read16(pIndices + 2);
    if (lKind != 1 || 4 + lCount * 2 > Pc.Size(lIndexBuffer)) {
        pReport->lObjectsFailed++;
        return false;
    }
    pObj->Triangles.Reserve(lCount);
    for (uint32 i = 0; i + 2 < lCount; i += 3) {
        uint32 a = Read16(pIndices + 4 + 2 * i);
        uint32 b = Read16(pIndices + 6 + 2 * i);
        uint32 c = Read16(pIndices + 8 + 2 * i);
        if (a >= pObj->lNrVertices || b >= pObj->lNrVertices || c >= pObj->lNrVertices || a == b || b == c || a == c)
            continue;
        pObj->Triangles.Push(a);
        pObj->Triangles.Push(c);
        pObj->Triangles.Push(b);
    }
    pReport->lTrianglesIn += pObj->Triangles.n / 3;
    pInternals->Push(lMeshList);
    pInternals->Push(lMeshRecord);
    pInternals->Push(lVertexBuffer);
    pInternals->Push(lIndexBuffer);
    return true;
}

// ---------------------------------------------------------------------------
// Strips (tools/port/scene/prm.py add_mesh, which prm_dump.strip_triangles decodes)

// Directed edge -> triangles, an open-addressing table of linked lists.
struct SEdgeMap {
    TPcArray<uint64> Keys;
    TPcArray<int32> Heads;
    TPcArray<int32> Next;         // per triangle corner (3 per triangle)
    TPcArray<uint32> Tri;         // corner -> triangle
    uint32 lMask;

    static uint64 Key(uint32 a, uint32 b) { return (static_cast<uint64>(a) << 32) | b; }

    static uint32 Hash(uint64 k)
    {
        k ^= k >> 33;
        k *= 0xff51afd7ed558ccdULL;
        k ^= k >> 33;
        return static_cast<uint32>(k);
    }

    bool Build(const TPcArray<uint32> &Triangles)
    {
        uint32 lCorners = Triangles.n;
        uint32 lSlots = 64;
        while (lSlots < lCorners * 2)
            lSlots *= 2;
        lMask = lSlots - 1;
        if (!Keys.Resize(lSlots) || !Heads.Resize(lSlots) || !Next.Resize(lCorners) || !Tri.Resize(lCorners))
            return false;
        for (uint32 i = 0; i != lSlots; i++) {
            Keys[i] = ~0ULL;
            Heads[i] = -1;
        }
        for (uint32 c = 0; c != lCorners; c++) {
            uint32 t = c / 3;
            uint32 a = Triangles[c];
            uint32 b = Triangles[t * 3 + (c % 3 + 1) % 3];
            uint64 k = Key(a, b);
            uint32 s = Hash(k) & lMask;
            while (Keys[s] != ~0ULL && Keys[s] != k)
                s = (s + 1) & lMask;
            Keys[s] = k;
            Next[c] = Heads[s];
            Heads[s] = static_cast<int32>(c);
            Tri[c] = t;
        }
        return true;
    }

    int32 First(uint32 a, uint32 b) const
    {
        uint64 k = Key(a, b);
        uint32 s = Hash(k) & lMask;
        while (Keys[s] != ~0ULL) {
            if (Keys[s] == k)
                return Heads[s];
            s = (s + 1) & lMask;
        }
        return -1;
    }
};

struct SStrips {
    TPcArray<uint32> Indices;     // strip vertices back to back
    TPcArray<uint32> Lengths;
};

// Follows a strip as far as unused triangles allow. Marks the triangles it
// takes with lStamp in Mark and lists them in Taken; returns how many
// vertices it appended.
uint32 ExtendStrip(const TPcArray<uint32> &Triangles, const SEdgeMap &Edges, const TPcArray<uint8> &Used, TPcArray<uint32> &Mark,
    uint32 lStamp, TPcArray<uint32> &Strip, TPcArray<uint32> &Taken)
{
    uint32 lAdded = 0;
    for (;;) {
        uint32 k = Strip.n - 2;
        uint32 pp = Strip[Strip.n - 2];
        uint32 q = Strip[Strip.n - 1];
        uint32 ea = (k & 1) ? pp : q;
        uint32 eb = (k & 1) ? q : pp;
        int32 c = Edges.First(ea, eb);
        int32 lFound = -1;
        for (; c >= 0; c = Edges.Next[c]) {
            uint32 t = Edges.Tri[c];
            if (!Used[t] && Mark[t] != lStamp) {
                lFound = c;
                break;
            }
        }
        if (lFound < 0)
            return lAdded;
        uint32 t = Edges.Tri[lFound];
        uint32 lCorner = static_cast<uint32>(lFound) % 3;
        uint32 v = Triangles[t * 3 + (lCorner + 2) % 3];
        Mark[t] = lStamp;
        if (!Strip.Push(v) || !Taken.Push(t))
            return lAdded;
        lAdded++;
    }
}

bool MakeStrips(const TPcArray<uint32> &Triangles, SStrips *pOut)
{
    uint32 lTris = Triangles.n / 3;
    SEdgeMap Edges;
    if (!Edges.Build(Triangles))
        return false;
    TPcArray<uint8> Used;
    TPcArray<uint32> Mark;
    if (!Used.Resize(lTris) || !Mark.Resize(lTris))
        return false;
    memset(Used.p, 0, lTris);
    memset(Mark.p, 0, lTris * sizeof(uint32));
    uint32 lStamp = 0;
    TPcArray<uint32> Trial, TrialTaken;
    TPcArray<uint32> Best, BestTaken;
    for (uint32 t = 0; t != lTris; t++) {
        if (Used[t])
            continue;
        Used[t] = 1;
        uint32 a = Triangles[t * 3], b = Triangles[t * 3 + 1], c = Triangles[t * 3 + 2];
        // (a, b, c) is drawn by each of the strip starts [a, c, b], [b, a, c] and [c, b, a].
        uint32 aStarts[3][3] = { { a, c, b }, { b, a, c }, { c, b, a } };
        Best.Clear();
        BestTaken.Clear();
        for (uint32 s = 0; s != 3; s++) {
            Trial.Clear();
            TrialTaken.Clear();
            Trial.Push(aStarts[s][0]);
            Trial.Push(aStarts[s][1]);
            Trial.Push(aStarts[s][2]);
            lStamp++;
            ExtendStrip(Triangles, Edges, Used, Mark, lStamp, Trial, TrialTaken);
            if (Trial.n > Best.n || s == 0) {
                Best.Clear();
                BestTaken.Clear();
                for (uint32 i = 0; i != Trial.n; i++)
                    Best.Push(Trial[i]);
                for (uint32 i = 0; i != TrialTaken.n; i++)
                    BestTaken.Push(TrialTaken[i]);
            }
        }
        for (uint32 i = 0; i != BestTaken.n; i++)
            Used[BestTaken[i]] = 1;
        for (uint32 i = 0; i != Best.n; i++)
            pOut->Indices.Push(Best[i]);
        pOut->Lengths.Push(Best.n);
    }
    return true;
}

struct SStripRef {
    uint32 lLength;
    uint32 lOffset;
};

int CompareStrips(const void *pA, const void *pB)
{
    const SStripRef *a = static_cast<const SStripRef *>(pA);
    const SStripRef *b = static_cast<const SStripRef *>(pB);
    if (a->lLength != b->lLength)
        return a->lLength > b->lLength ? -1 : 1;
    return a->lOffset < b->lOffset ? -1 : (a->lOffset > b->lOffset ? 1 : 0);
}

// Longest strips first (ties in their original order, a total order, so the
// result does not depend on the qsort): chunks then repeat the same length
// patterns and share their length blocks.
bool SortStrips(SStrips *pStrips)
{
    uint32 n = pStrips->Lengths.n;
    TPcArray<SStripRef> Refs;
    if (!Refs.Resize(n))
        return false;
    uint32 lOffset = 0;
    for (uint32 i = 0; i != n; i++) {
        Refs[i].lLength = pStrips->Lengths[i];
        Refs[i].lOffset = lOffset;
        lOffset += pStrips->Lengths[i];
    }
    if (n > 1)
        qsort(Refs.p, n, sizeof(SStripRef), CompareStrips);
    TPcArray<uint32> Indices;
    if (!Indices.Resize(pStrips->Indices.n))
        return false;
    uint32 lOut = 0;
    for (uint32 i = 0; i != n; i++) {
        memcpy(Indices.p + lOut, pStrips->Indices.p + Refs[i].lOffset, Refs[i].lLength * 4);
        lOut += Refs[i].lLength;
        pStrips->Lengths[i] = Refs[i].lLength;
    }
    memcpy(pStrips->Indices.p, Indices.p, lOut * 4);
    return true;
}

// A chunk: a run of strip pieces.
struct SChunk {
    uint32 lFirst;              // into SPieces::Indices
    uint32 lElems;
    uint32 lFirstPiece;
    uint32 lNrPieces;
};

struct SPieces {
    TPcArray<uint32> Indices;
    TPcArray<uint32> Lengths;
    TPcArray<SChunk> Chunks;
};

// Weight-block bytes a set of vertices needs (BuildWeightBlock's layout).
uint32 WeightBlockSize(uint32 n1, uint32 n2, uint32 n34)
{
    uint32 lSize = (4 + 2 * n1 + 1 + 3) & ~3u;
    lSize += 4 * n2 + 8 * n34 + 1;
    return RoundUp16(lSize);
}

// Cuts strips into pieces of at most lLimit vertices (each starting on an even
// step so the winding holds) and packs them into chunks.
bool MakeChunks(const SStrips &Strips, const SObject &Obj, bool bBones, SPieces *pOut)
{
    uint32 lLimit = bBones ? MAX_BONE_CHUNK_ELEMS : MAX_CHUNK_ELEMS;
    lLimit &= ~1u;
    uint32 lFirst = 0;
    SChunk Current = { 0, 0, 0, 0 };
    uint32 n1 = 0, n2 = 0, n34 = 0;
    for (uint32 s = 0; s != Strips.Lengths.n; s++) {
        uint32 lLength = Strips.Lengths[s];
        uint32 lStart = 0;
        for (;;) {
            uint32 lPiece = lLength - lStart;
            bool bLast = lPiece <= lLimit;
            if (!bLast)
                lPiece = lLimit;
            const uint32 *pPiece = Strips.Indices.p + lFirst + lStart;
            uint32 m1 = 0, m2 = 0, m34 = 0;
            if (bBones) {
                for (uint32 i = 0; i != lPiece; i++) {
                    uint32 lBones = Obj.Vertices[pPiece[i]].lNrBones;
                    if (lBones <= 1)
                        m1++;
                    else if (lBones == 2)
                        m2++;
                    else
                        m34++;
                }
            }
            bool bFull = Current.lNrPieces != 0 &&
                (Current.lElems + lPiece > lLimit || Current.lNrPieces == MAX_CHUNK_STRIPS ||
                    (bBones && WeightBlockSize(n1 + m1, n2 + m2, n34 + m34) > MAX_WEIGHT_BLOCK));
            if (bFull) {
                pOut->Chunks.Push(Current);
                Current.lFirst = pOut->Indices.n;
                Current.lElems = 0;
                Current.lFirstPiece = pOut->Lengths.n;
                Current.lNrPieces = 0;
                n1 = n2 = n34 = 0;
            }
            for (uint32 i = 0; i != lPiece; i++)
                pOut->Indices.Push(pPiece[i]);
            pOut->Lengths.Push(lPiece);
            Current.lElems += lPiece;
            Current.lNrPieces++;
            n1 += m1;
            n2 += m2;
            n34 += m34;
            if (bLast)
                break;
            lStart += lLimit - 2;
        }
        lFirst += lLength;
    }
    if (Current.lNrPieces)
        pOut->Chunks.Push(Current);
    return true;
}

// ---------------------------------------------------------------------------
// Sub-prim encoding

struct SBounds {
    float vMin[3];
    float vMax[3];
    bool bValid;

    void Reset()
    {
        bValid = false;
        vMin[0] = vMin[1] = vMin[2] = 0.0f;
        vMax[0] = vMax[1] = vMax[2] = 0.0f;
    }

    void Add(const float *p)
    {
        if (!bValid) {
            for (uint32 k = 0; k != 3; k++)
                vMin[k] = vMax[k] = p[k];
            bValid = true;
            return;
        }
        for (uint32 k = 0; k != 3; k++) {
            if (p[k] < vMin[k])
                vMin[k] = p[k];
            if (p[k] > vMax[k])
                vMax[k] = p[k];
        }
    }

    void Add(const SBounds &B)
    {
        if (B.bValid) {
            Add(B.vMin);
            Add(B.vMax);
        }
    }
};

// The SPrimHeaderStrip part every temp header starts with: planes disabled, then the bounds.
void PutTempBounds(uint8 *a, const SBounds &B)
{
    Write32(a + 0x00, NO_PLANE);
    Write32(a + 0x10, NO_PLANE);
    for (uint32 k = 0; k != 3; k++) {
        WriteF(a + 0x20 + 4 * k, B.vMax[k]);
        WriteF(a + 0x2c + 4 * k, B.vMin[k]);
    }
}

// SPrimHeaderStrip (0x38) or SPrimHeaderStripBones (0x4c).
uint32 AddTempHeader(SBuilder &Out, const SBounds &B, const uint16 *pBonesUsedLOD, uint32 lConstraints)
{
    uint8 a[0x50];
    memset(a, 0, sizeof(a));
    PutTempBounds(a, B);
    if (!pBonesUsedLOD)
        return Out.Add(a, 0x40);
    for (uint32 i = 0; i != 8; i++)
        Write16(a + 0x38 + 2 * i, pBonesUsedLOD[i]);
    Write32(a + 0x48, lConstraints);
    return Out.Add(a, 0x50);
}

// pc_shading: SPrimHeaderStripMirror (0x80 bytes) for a chain with a mirror
// surface. ZOldDrawIdListMirror::SetViewEntry reads m_bOnlyCurrentRoom (0x7c)
// from the temp header of every prim of the geom, so the whole chain shares
// it; the PS2 mirrors' headers are the strip header followed by zeros (no
// mirror fog, not only the current room).
uint32 AddMirrorTempHeader(SBuilder &Out, const SBounds &B)
{
    uint8 a[0x80];
    memset(a, 0, sizeof(a));
    PutTempBounds(a, B);
    return Out.Add(a, 0x80);
}

int32 RoundToInt(float f)
{
    return static_cast<int32>(f >= 0.0f ? f + 0.5f : f - 0.5f);
}

// A tangent-frame component as the PS2 dot3 records store it: a signed byte at 1/127.
int8 TangentByte(float f)
{
    float v = f * 127.0f;
    v = v > 127.0f ? 127.0f : (v < -127.0f ? -127.0f : v);
    return static_cast<int8>(v < 0.0f ? v - 0.5f : v + 0.5f);
}

int32 NormalComponent(float f)
{
    int32 v = static_cast<int32>(f * 63.0f);  // truncation, like SetPrimExtraData
    if (v > 63)
        v = 63;
    if (v < -63)
        v = -63;
    return v;
}

// One chunk packet: STROW start values, two zero words, STMOD (vertex packet)
// or 0, UNPACK V4-16, then a 16-bit delta per element.
void PutPacket(SPcBytes &Out, const int32 *pValues, uint32 lElems, uint32 lAddress, uint32 lStmod, bool bExtraQword)
{
    uint32 lStart = Out.n;
    for (uint32 k = 0; k != 4; k++)
        Out.I32(pValues[k]);
    Out.U32(0);
    Out.U32(0);
    Out.U32(lStmod);
    Out.U32(VIFCODE_UNPACK_V4_16 | (lElems << 16) | lAddress);
    const int32 *pPrev = pValues;
    for (uint32 i = 0; i != lElems; i++) {
        const int32 *pCur = pValues + 4 * i;
        for (uint32 k = 0; k != 4; k++) {
            int32 d = pCur[k] - pPrev[k];
            if (d > 32767)
                d = 32767;
            if (d < -32768)
                d = -32768;
            Out.U16(static_cast<uint16>(static_cast<int16>(d)));
        }
        pPrev = pCur;
    }
    uint32 lBytes = Out.n - lStart;
    uint32 lQwords = bExtraQword ? lBytes / 16 + 1 : (lBytes + 15) / 16;
    if (bExtraQword) {
        Out.U32(VIF_STMOD_RESET);       // the PS2 UV packets end by resetting STMOD
        lBytes += 4;
    }
    Out.Zero(lQwords * 16 - lBytes);
}

// The PS2 VU1 weight block of a bone chunk (prm.md "Bone strips"): header,
// one-bone pairs to a 0xff byte, two-, three- and four-bone entries, then an
// empty copy list.
void PutWeightBlock(SPcBytes &Out, const SObject &Obj, const uint32 *pIndices, uint32 lElems)
{
    uint32 lStart = Out.n;
    uint32 n2 = 0, n3 = 0, n4 = 0;
    for (uint32 i = 0; i != lElems; i++) {
        uint32 lBones = Obj.Vertices[pIndices[i]].lNrBones;
        if (lBones == 2)
            n2++;
        else if (lBones == 3)
            n3++;
        else if (lBones >= 4)
            n4++;
    }
    Out.Zero(4);
    for (uint32 i = 0; i != lElems; i++) {
        const SVertex &V = Obj.Vertices[pIndices[i]];
        if (V.lNrBones <= 1) {
            Out.U8(static_cast<uint8>(2 * i));
            Out.U8(static_cast<uint8>(4 * V.aSlot[0]));
        }
    }
    Out.U8(0xff);
    while ((Out.n - lStart) % 4)
        Out.U8(0);
    uint32 lDoubles = Out.n - lStart;
    uint8 *pHeader = Out.p + lStart;
    pHeader[0] = static_cast<uint8>(lDoubles / 4 + 2);
    pHeader[1] = static_cast<uint8>(n2);
    pHeader[2] = static_cast<uint8>(n3);
    pHeader[3] = static_cast<uint8>(n4);
    for (uint32 i = 0; i != lElems; i++) {
        const SVertex &V = Obj.Vertices[pIndices[i]];
        if (V.lNrBones == 2) {
            uint8 a[4] = { static_cast<uint8>(2 * i), static_cast<uint8>(4 * V.aSlot[0]), V.aWeight[0], static_cast<uint8>(4 * V.aSlot[1]) };
            Out.Put(a, 4);
        }
    }
    for (uint32 i = 0; i != lElems; i++) {
        const SVertex &V = Obj.Vertices[pIndices[i]];
        if (V.lNrBones == 3) {
            uint8 a[8] = { static_cast<uint8>(2 * i), V.aWeight[0], V.aWeight[1], static_cast<uint8>(4 * V.aSlot[0]),
                static_cast<uint8>(4 * V.aSlot[1]), static_cast<uint8>(4 * V.aSlot[2]), 0, 0 };
            Out.Put(a, 8);
        }
    }
    for (uint32 i = 0; i != lElems; i++) {
        const SVertex &V = Obj.Vertices[pIndices[i]];
        if (V.lNrBones >= 4) {
            uint8 a[8] = { static_cast<uint8>(2 * i), V.aWeight[0], V.aWeight[1], V.aWeight[2], static_cast<uint8>(4 * V.aSlot[0]),
                static_cast<uint8>(4 * V.aSlot[1]), static_cast<uint8>(4 * V.aSlot[2]), static_cast<uint8>(4 * V.aSlot[3]) };
            Out.Put(a, 8);
        }
    }
    Out.U8(0xff);
    Out.Align(16);
}

// The bone data the engine's bone code reads, from the PC SPropertyBones.
struct SBoneData {
    bool bValid;
    uint32 lNumBones;
    uint32 lStateModel;
    uint32 lBoneDefinitions, lGlobalBones, lLocalBones, lConvBones, lBoneIdToIndexLookup, lLocalBonesQuats;
    uint32 lBoneConstraintsHeader, lBoneIdToIndexLookup2, lBoneIndexToIdLookup2, lBoneIdToPosLookup, lBonePoseHeader;
    uint32 lParentLookup, lInvertGlobalBones, lParentBones;
    uint16 aNumBonesUsedLOD[8];
};

bool ReadBoneData(const SPcBuffer &Pc, uint32 lPropertyData, SBoneData *pBones)
{
    memset(pBones, 0, sizeof(*pBones));
    const uint8 *pTable = Pc.Get(lPropertyData, 8);
    if (!pTable)
        return false;
    const uint8 *p = Pc.Get(Read32(pTable + 4 * PROPERTY_INDEX_BONES), 0x50);
    if (!p)
        return false;
    pBones->lNumBones = Read32(p + 0x00);
    pBones->lBoneDefinitions = Read32(p + 0x04);
    pBones->lGlobalBones = Read32(p + 0x08);
    pBones->lLocalBones = Read32(p + 0x0c);
    pBones->lConvBones = Read32(p + 0x10);
    pBones->lBoneIdToIndexLookup = Read32(p + 0x14);
    pBones->lLocalBonesQuats = Read32(p + 0x18);
    pBones->lBoneConstraintsHeader = Read32(p + 0x1c);
    pBones->lBoneIdToIndexLookup2 = Read32(p + 0x20);
    pBones->lBoneIndexToIdLookup2 = Read32(p + 0x24);
    pBones->lBoneIdToPosLookup = Read32(p + 0x28);
    pBones->lBonePoseHeader = Read32(p + 0x2c);
    pBones->lStateModel = Read32(p + 0x30);
    pBones->lParentLookup = Read32(p + 0x34);
    for (uint32 i = 0; i != 8; i++)
        pBones->aNumBonesUsedLOD[i] = Read16(p + 0x38 + 2 * i);
    pBones->lInvertGlobalBones = Read32(p + 0x48);
    pBones->lParentBones = Read32(p + 0x4c);
    if (pBones->lNumBones == 0 || pBones->lNumBones > 255 || !Pc.Get(pBones->lBoneDefinitions, pBones->lNumBones * 0x40) ||
        !Pc.Get(pBones->lGlobalBones, pBones->lNumBones * 0x30) || !Pc.Get(pBones->lBoneIdToIndexLookup, 1))
        return false;
    pBones->bValid = true;
    return true;
}

void PutBoneFields(uint8 *pRecord, const SBoneData &B)
{
    Write16(pRecord + 0x48, static_cast<uint16>(B.lNumBones));
    pRecord[0x4d] = static_cast<uint8>(B.lStateModel);
    Write32(pRecord + 0x50, B.lLocalBonesQuats);
    Write32(pRecord + 0x54, B.lLocalBones);
    Write32(pRecord + 0x58, B.lGlobalBones);
    Write32(pRecord + 0x5c, B.lParentBones);
    Write32(pRecord + 0x60, B.lInvertGlobalBones);
    Write32(pRecord + 0x64, B.lConvBones);
    Write32(pRecord + 0x70, B.lBoneDefinitions);
    Write32(pRecord + 0x74, B.lBoneIdToIndexLookup);
    Write32(pRecord + 0x7c, B.lBoneIdToIndexLookup2);
    Write32(pRecord + 0x80, B.lBoneIndexToIdLookup2);
    Write32(pRecord + 0x84, B.lBoneIdToPosLookup);
    Write32(pRecord + 0x88, B.lBonePoseHeader);
    Write32(pRecord + 0x8c, B.lParentLookup);
}

// A converted sub-prim: its record (not yet placed at a handle) and bounds.
struct SSubPrim {
    uint8 aRecord[0x90 + sizeof(SPcMaterialExtension)];
    // 0x50 strips, 0x90 bone strips, 0x60 dot3; pc_shading's
    // SPcMaterialExtension follows a dot3 or bone strips record.
    uint32 lRecordSize;
    SBounds Bounds;
    uint32 lObject;             // index into the objects array
};

// A bone strips record (0x90 bytes, more with a PC material extension).
bool IsBoneRecord(const SSubPrim &Sub)
{
    return Sub.lRecordSize >= 0x90 && Read16(Sub.aRecord + 2) == PRIMTYPE_BONE_STRIPS;
}

// One position grid for a whole object: VERTEX_GRID (1/64 unit) times the
// smallest power of two whose steps carry every chunk's deltas from one
// vertex to the next (16 bits, PutPacket) and its start values (30 bits),
// over every key. A position two chunks or sub-prims share, or two vertices
// that split it at a texture seam, then decodes to the same point in each,
// bit for bit. The first converter gave every chunk its own scale (extent /
// 32,000) and the background showed through the seams as single pixels; the
// grid then covered chunks up to 500 units across, and the wider ones (1,412
// of M01_main's 15,586 chunks: ground, walls, terrain) kept scales of their
// own, whose seams still let single bright pixels through (docs/development/port/pc-data.md
// "Seams and white dots").
float ObjectVertexScale(const SObject &Obj, const SPieces &Pieces)
{
    float fNeed = 1.0f;
    for (uint32 c = 0; c != Pieces.Chunks.n; c++) {
        const SChunk &C = Pieces.Chunks[c];
        const uint32 *pIndices = Pieces.Indices.p + C.lFirst;
        for (uint32 k = 0; k != Obj.lNrKeys; k++) {
            const SVertex *pPrev = 0;
            for (uint32 i = 0; i != C.lElems; i++) {
                const SVertex &V = Obj.Vertices[k * Obj.lNrVertices + pIndices[i]];
                for (uint32 a = 0; a != 3; a++) {
                    // One step of rounding at each end of a delta.
                    float fDelta = pPrev ? (fabsf(V.p[a] - pPrev->p[a]) / VERTEX_GRID + 2.0f) / 32767.0f : 0.0f;
                    float fStart = fabsf(V.p[a]) / VERTEX_GRID / 536870912.0f;
                    if (fDelta > fNeed)
                        fNeed = fDelta;
                    if (fStart > fNeed)
                        fNeed = fStart;
                }
                pPrev = &V;
            }
        }
    }
    float fScale = VERTEX_GRID;
    while (fScale < VERTEX_GRID * fNeed)
        fScale *= 2.0f;
    return fScale;
}

// Encodes the chunks [lFirstChunk, lFirstChunk + lNrChunks) of an object.
bool EncodeSubPrim(SBuilder &Out, const SObject &Obj, const SPieces &Pieces, uint32 lFirstChunk, uint32 lNrChunks,
    const SDrawSetup &Setup, bool bBones, float fScale, SSubPrim *pSub, SPcPrimsReport *pReport)
{
    memset(pSub->aRecord, 0, sizeof(pSub->aRecord));
    pSub->Bounds.Reset();
    bool bUVs = !Setup.bHidden;
    // Dot3: one signed byte vector (x, y, z, 0) per element at 1/127, the
    // tangent and binormal the dot3 lighting projects onto (PrimDecodeStrips).
    bool bDot3 = Setup.bDot3 && !bBones && Obj.lNrKeys == 1 && Obj.lStride == 0x28;
    // Plain untextured strips (e.g. M05's GradientSky_M05_01a) draw through
    // general.hlsl's Untextured branch, which does not multiply RGB by
    // GS_COLOR_SCALE (2.0), unlike textured and PC-material draws; they need
    // full 0..255 vertex RGB (and a colour stream so decoding does not fall
    // back to 0x80 half-grey) while keeping halved 0..128 alpha.
    const bool bBonePcMat = bBones && ((Setup.bPcFx && (Setup.PcFx.lFlags & (PCMATFX_BUMP | PCMATFX_REFLECTION))) || (Setup.bStripFx && Setup.PcFx.lTechnique == PCMATFX_TECH_GLASS));
    const bool bUntexturedPlain = !Setup.lTextureId && !bDot3 && !(!bBones && Setup.bStripFx) && !bBonePcMat && !Setup.bHidden;
    bool bColors = bUntexturedPlain;
    uint32 lElemsTotal = 0;
    uint32 lStripsTotal = 0;
    for (uint32 c = 0; c != lNrChunks; c++) {
        const SChunk &C = Pieces.Chunks[lFirstChunk + c];
        lElemsTotal += C.lElems;
        lStripsTotal += C.lNrPieces;
        for (uint32 i = 0; i != C.lElems; i++) {
            uint32 v = Pieces.Indices[C.lFirst + i];
            for (uint32 k = 0; k != Obj.lNrKeys; k++) {
                const SVertex &V = Obj.Vertices[k * Obj.lNrVertices + v];
                pSub->Bounds.Add(V.p);
                if (V.c[0] != 0x80 || V.c[1] != 0x80 || V.c[2] != 0x80 || V.c[3] != 0x80)
                    bColors = true;
            }
        }
    }
    if (Setup.bHidden)
        bColors = false;
    // UV scale: the finest power of two whose deltas fit 16 bits and values fit 30 bits.
    int32 lShift = 10;
    if (bUVs) {
        for (; lShift > 0; lShift--) {
            float fScale = static_cast<float>(1 << lShift);
            bool bFits = true;
            for (uint32 c = 0; c != lNrChunks && bFits; c++) {
                const SChunk &C = Pieces.Chunks[lFirstChunk + c];
                for (uint32 k = 0; k != Obj.lNrKeys && bFits; k++) {
                    int32 aPrev[2] = { 0, 0 };
                    for (uint32 i = 0; i != C.lElems; i++) {
                        const SVertex &V = Obj.Vertices[k * Obj.lNrVertices + Pieces.Indices[C.lFirst + i]];
                        for (uint32 j = 0; j != 2; j++) {
                            float f = V.uv[j] * fScale;
                            if (fabsf(f) > 1073741824.0f) {
                                bFits = false;
                                break;
                            }
                            int32 lValue = RoundToInt(f);
                            if (i && (lValue - aPrev[j] > 32767 || lValue - aPrev[j] < -32768))
                                bFits = false;
                            aPrev[j] = lValue;
                        }
                    }
                }
            }
            if (bFits)
                break;
        }
    }
    float fUVScale = 1.0f / static_cast<float>(1 << lShift);
    float fUVMul = static_cast<float>(1 << lShift);

    SPcBytes ChunkTable, UVStream, ColorStream, WeightStream, TangentStream, BiNormalStream;
    uint32 lKeyCount = Obj.lNrKeys;
    // calloc'd: an all-zero TPcArray is a valid empty one (the port links no C++ runtime for new).
    SPcBytes *aVertexStreams = static_cast<SPcBytes *>(calloc(lKeyCount, sizeof(SPcBytes)));
    if (!aVertexStreams)
        return false;
    TPcArray<int32> Values;
    uint32 lChunkSize = bBones ? 0x24 : 0x1c;
    uint32 lVertexAddress = bBones ? BONE_VERTEX_ADDRESS : STRIPS_VERTEX_ADDRESS;
    uint32 lUVAddress = bBones ? BONE_UV_ADDRESS : STRIPS_UV_ADDRESS;
    bool bOk = true;
    for (uint32 c = 0; c != lNrChunks && bOk; c++) {
        const SChunk &C = Pieces.Chunks[lFirstChunk + c];
        const uint32 *pIndices = Pieces.Indices.p + C.lFirst;
        // The object's one position grid (ObjectVertexScale), and the bounds.
        SBounds B;
        B.Reset();
        for (uint32 k = 0; k != lKeyCount; k++) {
            for (uint32 i = 0; i != C.lElems; i++)
                B.Add(Obj.Vertices[k * Obj.lNrVertices + pIndices[i]].p);
        }
        // Bounding sphere around the AABB centre.
        float vCen[3], fRadius2 = 0.0f;
        for (uint32 a = 0; a != 3; a++)
            vCen[a] = (B.vMin[a] + B.vMax[a]) * 0.5f;
        for (uint32 k = 0; k != lKeyCount; k++) {
            for (uint32 i = 0; i != C.lElems; i++) {
                const float *p = Obj.Vertices[k * Obj.lNrVertices + pIndices[i]].p;
                float d = (p[0] - vCen[0]) * (p[0] - vCen[0]) + (p[1] - vCen[1]) * (p[1] - vCen[1]) + (p[2] - vCen[2]) * (p[2] - vCen[2]);
                if (d > fRadius2)
                    fRadius2 = d;
            }
        }
        // Strip lengths, one block per chunk.
        uint8 aLengths[16];
        memset(aLengths, 0, sizeof(aLengths));
        for (uint32 s = 0; s != C.lNrPieces; s++)
            aLengths[s] = static_cast<uint8>(Pieces.Lengths[C.lFirstPiece + s]);
        uint32 lLengths = Out.AddLengths(aLengths, C.lNrPieces);
        if (!lLengths) {
            bOk = false;
            break;
        }
        // Packets.
        Values.Resize(C.lElems * 4);
        uint32 lVertexQwords = 0;
        for (uint32 k = 0; k != lKeyCount; k++) {
            for (uint32 i = 0; i != C.lElems; i++) {
                const SVertex &V = Obj.Vertices[k * Obj.lNrVertices + pIndices[i]];
                for (uint32 a = 0; a != 3; a++)
                    Values[4 * i + a] = RoundToInt(V.p[a] / fScale);
                Values[4 * i + 3] = Obj.bHasNormals ? NormalComponent(V.n[2]) : 0;
            }
            uint32 lBefore = aVertexStreams[k].n;
            PutPacket(aVertexStreams[k], Values.p, C.lElems, lVertexAddress + (bBones ? 0 : C.lElems), VIF_STMOD_DIFFERENCE, false);
            lVertexQwords = (aVertexStreams[k].n - lBefore) / 16;
        }
        uint32 lUVQwords = 0;
        if (bUVs) {
            for (uint32 i = 0; i != C.lElems; i++) {
                const SVertex &V = Obj.Vertices[pIndices[i]];
                Values[4 * i + 0] = RoundToInt(V.uv[0] * fUVMul);
                Values[4 * i + 1] = RoundToInt(V.uv[1] * fUVMul);
                Values[4 * i + 2] = Obj.bHasNormals ? NormalComponent(V.n[0]) : 0;
                Values[4 * i + 3] = Obj.bHasNormals ? NormalComponent(V.n[1]) : 0;
            }
            uint32 lBefore = UVStream.n;
            PutPacket(UVStream, Values.p, C.lElems, lUVAddress + (bBones ? 0 : C.lElems), 0, true);
            lUVQwords = (UVStream.n - lBefore) / 16;
        }
        if (bColors) {
            if (bUntexturedPlain) {
                for (uint32 i = 0; i != C.lElems; i++) {
                    const SVertex &V = Obj.Vertices[pIndices[i]];
                    uint8 aC[4] = { V.cRaw[0], V.cRaw[1], V.cRaw[2], V.c[3] };
                    ColorStream.Put(aC, 4);
                }
            } else {
                for (uint32 i = 0; i != C.lElems; i++)
                    ColorStream.Put(Obj.Vertices[pIndices[i]].c, 4);
            }
        }
        if (bDot3) {
            for (uint32 i = 0; i != C.lElems; i++) {
                const SVertex &V = Obj.Vertices[pIndices[i]];
                int8 aT[4] = { TangentByte(V.t[0]), TangentByte(V.t[1]), TangentByte(V.t[2]), 0 };
                int8 aB[4] = { TangentByte(V.b[0]), TangentByte(V.b[1]), TangentByte(V.b[2]), 0 };
                TangentStream.Put(aT, 4);
                BiNormalStream.Put(aB, 4);
            }
        }
        uint32 lWeightOffset = WeightStream.n;
        if (bBones)
            PutWeightBlock(WeightStream, Obj, pIndices, C.lElems);
        uint8 aChunk[0x24];
        memset(aChunk, 0, sizeof(aChunk));
        aChunk[0] = static_cast<uint8>(lVertexQwords);
        aChunk[1] = static_cast<uint8>(lUVQwords);
        aChunk[2] = static_cast<uint8>(C.lNrPieces);
        aChunk[3] = static_cast<uint8>(C.lElems);
        Write32(aChunk + 4, lLengths);
        WriteF(aChunk + 8, fScale);
        WriteF(aChunk + 0x0c, vCen[0]);
        WriteF(aChunk + 0x10, vCen[1]);
        WriteF(aChunk + 0x14, vCen[2]);
        WriteF(aChunk + 0x18, sqrtf(fRadius2));
        if (bBones) {
            Write32(aChunk + 0x1c, lWeightOffset);
            Write32(aChunk + 0x20, WeightStream.n - lWeightOffset);
        }
        ChunkTable.Put(aChunk, lChunkSize);
        pReport->lChunks++;
        pReport->lStripVertices += C.lElems;
        for (uint32 s = 0; s != C.lNrPieces; s++)
            pReport->lTriangles += Pieces.Lengths[C.lFirstPiece + s] - 2;
    }
    uint32 lVertices = 0, lUVs = 0, lColors = 0, lChunks = 0, lWeights = 0, lKeys = 0, lTangents = 0, lBiNormals = 0;
    if (bOk) {
        lVertices = Out.Add(aVertexStreams[0]);
        lChunks = Out.Add(ChunkTable);
        bOk = lVertices && lChunks;
        if (bOk && bUVs) {
            lUVs = Out.Add(UVStream);
            bOk = lUVs != 0;
        }
        if (bOk && bColors) {
            lColors = Out.Add(ColorStream);
            bOk = lColors != 0;
            pReport->lColorStreams++;
        }
        if (bOk && bBones) {
            lWeights = Out.Add(WeightStream);
            bOk = lWeights != 0;
        }
        if (bOk && bDot3) {
            // One block, tangents then binormals; lBiNormals is its handle
            // with bit 31 set (primdecodesdl.cpp), which spares a handle per
            // sub-prim: the mission scenes are close to the handle table's size.
            TangentStream.Put(BiNormalStream.p, BiNormalStream.n);
            lTangents = Out.Add(TangentStream);
            lBiNormals = lTangents | 0x80000000u;
            bOk = lTangents != 0;
            if (bOk)
                Out.AddRef(lTangents);
        }
        if (bOk && lKeyCount > 1) {
            SPcBytes Keys;
            Keys.U16(static_cast<uint16>(lKeyCount));
            Keys.U16(Obj.lFrameStart);
            Keys.U16(static_cast<uint16>(Obj.lFrameStart + (lKeyCount - 1) * Obj.lFrameStep));
            Keys.U16(Obj.lFrameStep);
            for (uint32 k = 0; k != lKeyCount && bOk; k++) {
                uint32 lKeyVertices = lVertices;
                if (k) {
                    lKeyVertices = Out.Add(aVertexStreams[k]);
                    bOk = lKeyVertices != 0;
                } else {
                    Out.AddRef(lVertices);
                }
                // The UVs are the base stream's; the colours too (a zero handle would be white).
                Keys.U32(lKeyVertices);
                Keys.U32(0);
                Keys.U32(lColors);
                if (lColors)
                    Out.AddRef(lColors);
            }
            if (bOk) {
                lKeys = Out.Add(Keys);
                bOk = lKeys != 0;
                pReport->lKeys += lKeyCount;
            }
        }
    }
    for (uint32 k = 0; k != lKeyCount; k++)
        free(aVertexStreams[k].p);
    free(aVertexStreams);
    if (!bOk)
        return false;
    uint8 *r = pSub->aRecord;
    r[0] = Setup.lDrawDestination;
    r[1] = bBones                          ? PS2_PACK_WEIGHTED
        : Obj.lSubType == PC_SUBTYPE_RIGID ? PS2_PACK_RIGID
                                           : (Obj.lPcPack == PS2_PACK_BACKGROUND ? PS2_PACK_BACKGROUND : PS2_PACK_STATIC);
    Write16(r + 2, bBones ? PRIMTYPE_BONE_STRIPS : (bDot3 ? PRIMTYPE_STRIPS_DOT3 : PRIMTYPE_STRIPS));
    Write16(r + 4, Setup.lTextureId);
    r[0x0c] = Obj.lLODMask;
    r[0x0d] = Setup.lBias;
    Write16(r + 0x0e, Obj.lVariantId);
    Write32(r + 0x10, Setup.lDrawMode);
    Write32(r + 0x14, Setup.lDiffuseColor);
    Write16(r + 0x1c, static_cast<uint16>(lStripsTotal));
    Write16(r + 0x1e, static_cast<uint16>(lElemsTotal));
    Write32(r + 0x20, lVertices);
    Write32(r + 0x24, lColors);
    Write32(r + 0x28, lKeys);
    Write32(r + 0x34, Obj.lColiBits);
    Write32(r + 0x38, lUVs);
    Write32(r + 0x3c, lChunks);
    r[0x40] = Obj.lRigidBoneId;
    r[0x42] = Setup.lAlphaCutoff;
    r[0x43] = static_cast<uint8>(lNrChunks);
    WriteF(r + 0x44, fUVScale);
    pSub->lRecordSize = bBones ? 0x90 : 0x50;
    // pc_shading: a plain strips record's terms from 0x48 (the record is
    // 0x50 bytes, so a reader that finds no PCMATFX_MAGIC there stays in it).
    if (!bBones && !bDot3 && Setup.bStripFx) {
        memcpy(r + PCMATFX_STRIPS_OFFSET, &Setup.PcFx, sizeof(Setup.PcFx));
        pSub->lRecordSize = PCMATFX_STRIPS_OFFSET + sizeof(Setup.PcFx);
        pReport->lPcMaterialFx++;
        pReport->lPcStripFx++;
    }
    if (bDot3) {
        Write32(r + 0x48, lTangents);
        Write32(r + 0x4c, lBiNormals);
        Write32(r + 0x50, Setup.lSpecularColor);
        WriteF(r + 0x54, DOT3_OFF_DISTANCE_SQ);
        WriteF(r + 0x58, DOT3_SPECULAR_OFF_DISTANCE_SQ);
        Write16(r + 0x5c, Setup.lNormalMapId);
        Write16(r + 0x5e, Setup.lSpecularMapId);
        pSub->lRecordSize = 0x60;
        if (Setup.bPcFx) {
            memcpy(r + PCMATFX_OFFSET, &Setup.PcFx, sizeof(Setup.PcFx));
            pSub->lRecordSize = PCMATFX_OFFSET + sizeof(Setup.PcFx);
            pReport->lPcMaterialFx++;
        }
        pReport->lDot3SubPrims++;
    }
    if (bBones) {
        Write16(r + 0x4a, static_cast<uint16>(Obj.CopyBones.n / 2));
        Write32(r + 0x68, lWeights);
        // pc_shading: a skinned material's terms after the bone record (the
        // port draws it per pixel, zoldviewpcmaterialsdl.cpp): bump-mapped
        // Standard and SkinCloth, reflecting Standard (sunglasses) and Glass.
        if (bBonePcMat) {
            memcpy(r + PCMATFX_BONE_OFFSET, &Setup.PcFx, sizeof(Setup.PcFx));
            pSub->lRecordSize = PCMATFX_BONE_OFFSET + sizeof(Setup.PcFx);
            pReport->lPcMaterialFx++;
        }
    }
    return true;
}

// Planes of a convex InsideBound mesh: one per distinct face plane, facing out.
uint32 AddInsideCheckData(SBuilder &Out, const SObject &Obj)
{
    TPcArray<float> Planes;
    float vCen[3] = { 0.0f, 0.0f, 0.0f };
    for (uint32 i = 0; i != Obj.lNrVertices; i++) {
        for (uint32 k = 0; k != 3; k++)
            vCen[k] += Obj.Vertices[i].p[k];
    }
    for (uint32 k = 0; k != 3; k++)
        vCen[k] /= static_cast<float>(Obj.lNrVertices ? Obj.lNrVertices : 1);
    for (uint32 t = 0; t + 2 < Obj.Triangles.n; t += 3) {
        const float *a = Obj.Vertices[Obj.Triangles[t]].p;
        const float *b = Obj.Vertices[Obj.Triangles[t + 1]].p;
        const float *c = Obj.Vertices[Obj.Triangles[t + 2]].p;
        float e1[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
        float e2[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
        float n[3] = { e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0] };
        float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        if (l < 1e-6f)
            continue;
        for (uint32 k = 0; k != 3; k++)
            n[k] /= l;
        float d = -(n[0] * a[0] + n[1] * a[1] + n[2] * a[2]);
        if (n[0] * vCen[0] + n[1] * vCen[1] + n[2] * vCen[2] + d > 0.0f) {
            for (uint32 k = 0; k != 3; k++)
                n[k] = -n[k];
            d = -d;
        }
        bool bSeen = false;
        for (uint32 i = 0; i + 3 < Planes.n; i += 4) {
            if (fabsf(Planes[i] - n[0]) < 1e-3f && fabsf(Planes[i + 1] - n[1]) < 1e-3f && fabsf(Planes[i + 2] - n[2]) < 1e-3f &&
                fabsf(Planes[i + 3] - d) < 0.05f) {
                bSeen = true;
                break;
            }
        }
        if (bSeen)
            continue;
        Planes.Push(n[0]);
        Planes.Push(n[1]);
        Planes.Push(n[2]);
        Planes.Push(d);
    }
    if (!Planes.n)
        return 0;
    SPcBytes Data;
    Data.U32(Planes.n / 4);
    Data.Put(Planes.p, Planes.n * 4);
    return Out.Add(Data);
}

// ---------------------------------------------------------------------------
// Static shadow meshes (type 10): a VIF stream for VUStaticShadowDraw
// (prm.md "Static shadow meshes"), batches of at most SHADOW_BATCH_VERTICES
// vertices whose index bytes make strips: bit 7 (the GS ADC flag) set on a
// strip's first two indices, the vertex in bits 0 to 6.

enum {
    SHADOW_BATCH_VERTICES = 126,        // the disc's largest batch has 127
    SHADOW_BATCH_INDICES = 380,         // and 382 indices
    SHADOW_NO_KICK = 0x80
};

const uint32 VIF_STROW = 0x30000000;
const uint32 VIF_STMOD_OFFSET = 0x05000001;
const uint32 VIF_STMOD_NORMAL = 0x05000000;
const uint32 VIF_MSCAL_SHADOW = 0x14000008;
const uint32 VIF_UNPACK_S32_RADIUS = 0x60018001;    // S-32, 1 element, TOPS+1
const uint32 VIF_UNPACK_V2_32_HEADER = 0x64018000;  // V2-32, 1 element, TOPS+0
const uint32 VIF_UNPACK_S8_INTENSITY = 0x6200c002;  // S-8 unsigned, TOPS+2 (| elements << 16)
const uint32 VIF_UNPACK_V3_8_CENTRE = 0x7a018001;   // masked V3-8, 1 element, TOPS+1
const uint32 VIF_UNPACK_V3_16_OFFSETS = 0x79008002; // masked V3-16, TOPS+2 (| elements << 16)
const uint32 VIF_UNPACK_V4_8_INDICES = 0x6e008082;  // V4-8, TOPS+0x82 (| quadwords << 16)

struct SShadowBatch {
    TPcArray<uint32> Vertices;    // object vertex indices
    TPcArray<uint8> Indices;      // batch index bytes
    uint32 lTriangles;
};

int32 ShadowFindVertex(const SShadowBatch &B, uint32 v)
{
    for (uint32 i = 0; i != B.Vertices.n; i++) {
        if (B.Vertices[i] == v)
            return static_cast<int32>(i);
    }
    return -1;
}

// Vertices a strip piece adds to a batch.
uint32 ShadowNewVertices(const SShadowBatch &B, const uint32 *pStrip, uint32 lLength)
{
    uint32 lNew = 0;
    for (uint32 i = 0; i != lLength; i++) {
        bool bSeen = ShadowFindVertex(B, pStrip[i]) >= 0;
        for (uint32 j = 0; j != i && !bSeen; j++)
            bSeen = pStrip[j] == pStrip[i];
        if (!bSeen)
            lNew++;
    }
    return lNew;
}

void ShadowAddStrip(SShadowBatch *pB, const uint32 *pStrip, uint32 lLength)
{
    // Strips start on an even index so the decoder's winding parity holds.
    if (pB->Indices.n & 1)
        pB->Indices.Push(static_cast<uint8>(pB->Indices[pB->Indices.n - 1] | SHADOW_NO_KICK));
    for (uint32 i = 0; i != lLength; i++) {
        int32 lIndex = ShadowFindVertex(*pB, pStrip[i]);
        if (lIndex < 0) {
            pB->Vertices.Push(pStrip[i]);
            lIndex = static_cast<int32>(pB->Vertices.n - 1);
        }
        pB->Indices.Push(static_cast<uint8>(lIndex | (i < 2 ? SHADOW_NO_KICK : 0)));
    }
    pB->lTriangles += lLength - 2;
}

// A batch's centre and half extent (its largest axis).
void ShadowBatchBounds(const SObject &Obj, const SShadowBatch &B, float *pCen, float *pHalf, float *pAbs)
{
    SBounds Bounds;
    Bounds.Reset();
    for (uint32 i = 0; i != B.Vertices.n; i++)
        Bounds.Add(Obj.Vertices[B.Vertices[i]].p);
    *pHalf = 0.0f;
    *pAbs = 0.0f;
    for (uint32 k = 0; k != 3; k++) {
        pCen[k] = (Bounds.vMin[k] + Bounds.vMax[k]) * 0.5f;
        float h = (Bounds.vMax[k] - Bounds.vMin[k]) * 0.5f;
        if (h > *pHalf)
            *pHalf = h;
        if (fabsf(pCen[k]) > *pAbs)
            *pAbs = fabsf(pCen[k]);
    }
}

// One position grid for every batch of a shadow mesh: the finest power of
// two (times 1/64 unit, as for the strips' ObjectVertexScale) that keeps
// every batch's 16-bit offsets from its centre and its 30-bit centre. A
// vertex two batches share then decodes to the same point in both. With a
// scale per batch (half its extent / 32,000) the seams between batches could
// open by a fraction of a step. Unlike the strips' grid it may be finer than
// 1/64 unit: a 1/64 floor collapses the PC meshes' sliver triangles, whose
// vertices lie closer than that.
float ShadowMeshScale(const SObject &Obj, const TPcArray<SShadowBatch *> &Batches)
{
    float fNeed = 1.0f / 1048576.0f;
    for (uint32 b = 0; b != Batches.n; b++) {
        if (!Batches[b]->Indices.n)
            continue;
        float vCen[3], fHalf, fAbs;
        ShadowBatchBounds(Obj, *Batches[b], vCen, &fHalf, &fAbs);
        float fOffsets = (fHalf / VERTEX_GRID + 2.0f) / 32767.0f;
        float fCentre = fAbs / VERTEX_GRID / 1073741824.0f;
        if (fOffsets > fNeed)
            fNeed = fOffsets;
        if (fCentre > fNeed)
            fNeed = fCentre;
    }
    float fScale = VERTEX_GRID / 1048576.0f;
    while (fScale < VERTEX_GRID * fNeed)
        fScale *= 2.0f;
    return fScale;
}

void PutShadowBatch(SPcBytes &Out, const SObject &Obj, const SShadowBatch &B, float fScale)
{
    float vCen[3], fHalf, fAbs;
    ShadowBatchBounds(Obj, B, vCen, &fHalf, &fAbs);
    int32 aRow[3];
    for (uint32 k = 0; k != 3; k++)
        aRow[k] = RoundToInt(vCen[k] / fScale);
    float fRadius2 = 0.0f;
    TPcArray<int16> Offsets;
    Offsets.Resize(B.Vertices.n * 3);
    for (uint32 i = 0; i != B.Vertices.n; i++) {
        float d2 = 0.0f;
        for (uint32 k = 0; k != 3; k++) {
            int32 lOffset = RoundToInt(Obj.Vertices[B.Vertices[i]].p[k] / fScale) - aRow[k];
            if (lOffset > 32767)
                lOffset = 32767;
            if (lOffset < -32768)
                lOffset = -32768;
            Offsets[3 * i + k] = static_cast<int16>(lOffset);
            d2 += static_cast<float>(lOffset) * static_cast<float>(lOffset);
        }
        if (d2 > fRadius2)
            fRadius2 = d2;
    }
    uint32 lStart = Out.n;
    Out.U32(VIF_STROW);
    Out.I32(aRow[0]);
    Out.I32(aRow[1]);
    Out.I32(aRow[2]);
    Out.U32(0);
    Out.U32(VIF_UNPACK_S32_RADIUS);
    Out.F32(sqrtf(fRadius2));
    Out.U32(VIF_UNPACK_V2_32_HEADER);
    Out.U32(B.Indices.n);
    Out.F32(fScale);
    Out.U32(VIF_UNPACK_S8_INTENSITY | (B.Vertices.n << 16));
    for (uint32 i = 0; i != B.Vertices.n; i++)
        Out.U8(Obj.Intensity[B.Vertices[i]]);
    Out.Align(4);
    Out.U32(VIF_STMOD_OFFSET);
    Out.U32(VIF_UNPACK_V3_8_CENTRE);
    Out.U32(0);
    Out.U32(VIF_UNPACK_V3_16_OFFSETS | (B.Vertices.n << 16));
    Out.Put(Offsets.p, B.Vertices.n * 6);
    Out.Align(4);
    Out.U32(VIF_STMOD_NORMAL);
    uint32 lQwords = (B.Indices.n + 3) / 4;
    Out.U32(VIF_UNPACK_V4_8_INDICES | (lQwords << 16));
    Out.Put(B.Indices.p, B.Indices.n);
    Out.Zero(lQwords * 4 - B.Indices.n);
    Out.U32(VIF_MSCAL_SHADOW);
    while ((Out.n - lStart) % 16)
        Out.U32(0);
}

// One SPrimShadowMesh (0x60) for a PC static shadow object.
bool EncodeShadow(SBuilder &Out, const SPcMaterial *pMat, const SObject &Obj, SSubPrim *pSub, SPcPrimsReport *pReport)
{
    memset(pSub->aRecord, 0, sizeof(pSub->aRecord));
    pSub->Bounds.Reset();
    for (uint32 i = 0; i != Obj.lNrVertices; i++)
        pSub->Bounds.Add(Obj.Vertices[i].p);
    SStrips Strips;
    if (!MakeStrips(Obj.Triangles, &Strips) || !SortStrips(&Strips))
        return false;
    // Batches.
    TPcArray<SShadowBatch *> Batches;
    SShadowBatch *pBatch = static_cast<SShadowBatch *>(calloc(1, sizeof(SShadowBatch)));
    if (!pBatch || !Batches.Push(pBatch))
        return false;
    uint32 lFirst = 0;
    for (uint32 s = 0; s != Strips.Lengths.n; s++) {
        uint32 lLength = Strips.Lengths[s];
        uint32 lStart = 0;
        while (lStart + 2 < lLength) {
            uint32 lPiece = lLength - lStart;
            if (lPiece > 64)
                lPiece = 64;
            const uint32 *pPiece = Strips.Indices.p + lFirst + lStart;
            uint32 lNew = ShadowNewVertices(*pBatch, pPiece, lPiece);
            if (pBatch->Vertices.n + lNew > SHADOW_BATCH_VERTICES || pBatch->Indices.n + lPiece + 1 > SHADOW_BATCH_INDICES) {
                pBatch = static_cast<SShadowBatch *>(calloc(1, sizeof(SShadowBatch)));
                if (!pBatch || !Batches.Push(pBatch))
                    return false;
            }
            ShadowAddStrip(pBatch, pPiece, lPiece);
            if (lStart + lPiece >= lLength)
                break;
            lStart += lPiece - 2;
            if (lStart & 1)
                lStart--;       // keep the winding: a piece starts on an even step
        }
        lFirst += lLength;
    }
    SPcBytes Stream;
    uint32 lTriangles = 0;
    const float fScale = ShadowMeshScale(Obj, Batches);
    for (uint32 b = 0; b != Batches.n; b++) {
        if (Batches[b]->Indices.n)
            PutShadowBatch(Stream, Obj, *Batches[b], fScale);
        lTriangles += Batches[b]->lTriangles;
        free(Batches[b]->Vertices.p);
        free(Batches[b]->Indices.p);
        free(Batches[b]);
    }
    uint32 lStream = Out.Add(Stream);
    if (!lStream)
        return false;
    bool bTextured = pMat && (pMat->lClass == PCMATCLASS_STATICSHADOW_TEXTURE || pMat->lClass == PCMATCLASS_STATICSHADOW_TEXTURE_ADDITIVE);
    // BMOD STATICSHADOW darkens (the ShadowSub layer); the ADD modes add light
    // (ShadowAdd, StaticShadowTextureAdditive.fx), as the disc's non-lerp meshes do.
    bool bSubtractive = !pMat || pMat->lBlend == PCBLEND_STATICSHADOW;
    bool bAdditive = pMat && (pMat->lBlend == PCBLEND_ADD || pMat->lBlend == PCBLEND_ADD_ON_OPAQUE || pMat->lBlend == PCBLEND_ADD_BEFORE_TRANS);
    uint32 lProjection = 0;
    if (bTextured) {
        // (s, t, q) = x P0 + y P1 + z P2 + P3 from the object's row-vector
        // matrix: columns 0, 1 and 3 (the PS2 headers hold those values).
        float aP[12];
        for (uint32 r = 0; r != 4; r++) {
            aP[3 * r + 0] = Obj.aShadowMatrix[4 * r + 0];
            aP[3 * r + 1] = Obj.aShadowMatrix[4 * r + 1];
            aP[3 * r + 2] = Obj.aShadowMatrix[4 * r + 3];
        }
        lProjection = Out.Add(aP, sizeof(aP));
        if (!lProjection)
            return false;
    }
    uint8 *r = pSub->aRecord;
    r[0] = 0;
    r[1] = 1;
    Write16(r + 2, PRIMTYPE_SHADOW_MESH);
    Write16(r + 4, bTextured ? pMat->lDiffuseMap : 0);
    r[0x0c] = Obj.lLODMask;
    uint32 lMode = Obj.lPcDrawMode & DRAWMODE_HIDDEN;
    // A material that does not blend (BENA 0) has no pass that draws it: its
    // class's only layers are ShadowSub and ShadowAdd. M13's
    // ShadowCaster_M13_01, the one such material, is on strips that hang in
    // the chapel's air, the shadow tool's casters; drawn, they lay dark bands
    // over the view.
    if (pMat && pMat->lBlend == PCBLEND_NONE)
        lMode |= DRAWMODE_HIDDEN;
    if (!bTextured) {
        lMode |= DRAWMODE_CLAMP_U | DRAWMODE_CLAMP_V;
    } else {
        if (pMat->bClampU)
            lMode |= DRAWMODE_CLAMP_U;
        if (pMat->bClampV)
            lMode |= DRAWMODE_CLAMP_V;
    }
    Write32(r + 0x10, lMode);
    // The PC colour multiplies; the PS2 one, a few units per channel, is about a 21st of it.
    // An additive mesh adds its colour, at 0x80 = 1.0 on the PS2.
    uint32 c = Obj.lShadowColor;
    uint32 lRed = ((((c >> 16) & 0xff) * 3) + 32) >> 6;
    uint32 lGreen = ((((c >> 8) & 0xff) * 3) + 32) >> 6;
    uint32 lBlue = (((c & 0xff) * 3) + 32) >> 6;
    if (bAdditive) {
        lRed = (((c >> 16) & 0xff) + 1) >> 1;
        lGreen = (((c >> 8) & 0xff) + 1) >> 1;
        lBlue = ((c & 0xff) + 1) >> 1;
    }
    Write32(r + 0x14, lRed | (lGreen << 8) | (lBlue << 16));
    Write32(r + 0x18, lProjection);
    Write32(r + 0x34, Obj.lColiBits);
    Write32(r + 0x38, lTriangles);
    r[0x3c] = bAdditive ? 0 : 1;                // bIsLerp, as 489 of 505 disc meshes
    for (uint32 k = 0; k != 3; k++) {
        WriteF(r + 0x40 + 4 * k, (pSub->Bounds.vMin[k] + pSub->Bounds.vMax[k]) * 0.5f);
        WriteF(r + 0x4c + 4 * k, (pSub->Bounds.vMax[k] - pSub->Bounds.vMin[k]) * 0.5f);
    }
    Write32(r + 0x58, Stream.n);
    Write32(r + 0x5c, lStream);
    // The PC colour itself and the kind, for the PC's formula (pcstaticshadow.h).
    Write32(r + PCSTATICSHADOW_OFFSET, PCSTATICSHADOW_MAGIC);
    Write32(r + PCSTATICSHADOW_OFFSET + 4, Obj.lShadowColor);
    Write32(r + PCSTATICSHADOW_OFFSET + 8, bSubtractive ? PCSTATICSHADOW_SUBTRACTIVE : (bAdditive ? PCSTATICSHADOW_ADDITIVE : PCSTATICSHADOW_OTHER));
    pSub->lRecordSize = PCSTATICSHADOW_OFFSET + sizeof(SPcStaticShadowExtension);
    pReport->lTriangles += lTriangles;
    return true;
}

// A water patch: a type 11 record without chunks whose temp header is the
// SPrimWaterPatch ZOldDrawPS2::PrimInstanceCreateWaterPatch (and the port's
// WaterPatchCreate) read. Grid, size, position, waves and mirror group come
// from the PC object; the Fresnel range, the reflection and refraction scales
// and the two pass colours from the WaterSurface material, which is where the
// PS2 values of the same surfaces come from (prm.md "Water patches"). The
// record has the PS2 water records' draw mode and alpha cutoff.
//
// The PC draws the surface with a planar reflection (a render target of the
// scene seen in the water plane), the refraction of the frame behind and the
// material's normal map (WaterSurface.fx); it never samples the diffuse map.
// The PS2 engine has the same planar reflection: a patch whose lTextureId is
// 0xffff is put in a mirror group (ZOldDrawBase::GeomCreate, with
// g_bUseTrueReflections) and ZOldViewBase gathers the reflected view for it.
// So a material with Reflection2DEnabled gets texture 0xffff and the
// projective flag, the other materials no texture, and the PC-only terms go
// into an SPcWaterExtension after the SPrimWaterPatch (pcwater.h), which the
// port's water draw reads in PC-data mode.
bool EncodeWater(SBuilder &Out, const SPcMaterial *pMat, const SObject &Obj, SSubPrim *pSub)
{
    const uint8 *p = Obj.pRecord;
    uint8 t[PCWATER_OFFSET + sizeof(SPcWaterExtension)];
    memset(t, 0, sizeof(t));
    Write32(t + 0x00, NO_PLANE);
    Write32(t + 0x10, NO_PLANE);
    memcpy(t + 0x38, p + 0x28, 8);              // m_iXSegs, m_iZSegs
    memcpy(t + 0x40, p + 0x30, 8);              // m_fXSize, m_fZSize
    memcpy(t + 0x48, p + 0x38, 12);             // m_vPos
    bool bReflection = !pMat || pMat->bReflection2D;
    bool bRefraction = !pMat || pMat->bRefraction2D;
    Write32(t + 0x54, (bReflection ? WATER_FLAG_PROJECTIVE : 0) | (bRefraction ? WATER_FLAG_REFRACTION : 0));
    memcpy(t + 0x58, p + PC_WATER_WAVES, 0x50); // m_pWavesDesc
    Write32(t + 0xa8, Read32(p + PC_WATER_GROUP));
    WriteF(t + 0xac, pMat ? pMat->fFresnelMin : 0.0f);
    WriteF(t + 0xb0, pMat ? pMat->fFresnelMax : 1.0f);
    WriteF(t + 0xb4, pMat ? pMat->fReflection2DScale : 0.0f);
    WriteF(t + 0xb8, pMat ? pMat->fRefraction2DScale : 0.0f);
    // Pass 0 is the reflection colour, or the diffuse colour without a
    // reflection pass; pass 1 the refraction colour.
    const float *pPass0 = pMat ? (bReflection ? pMat->vReflection2DColor : pMat->vDiffuseColor) : 0;
    for (uint32 k = 0; k != 3; k++) {
        t[0xbc + k] = ColorByte(pPass0 ? pPass0[k] : 1.0f);
        t[0xc0 + k] = ColorByte(pMat ? pMat->vRefraction2DColor[k] : 1.0f);
    }
    t[0xbf] = 0x7f;                             // every PS2 patch colour
    t[0xc3] = 0x7f;
    SPcWaterExtension Ext;
    memset(&Ext, 0, sizeof(Ext));
    Ext.lMagic = PCWATER_MAGIC;
    Ext.lFlags = (bReflection ? PCWATER_REFLECTION : 0) | (bRefraction ? PCWATER_REFRACTION : 0);
    for (uint32 k = 0; k != 4; k++)
        Ext.vUVRect[k] = ReadF(p + PC_WATER_UV_RECT + 4 * k);
    Ext.vBumpScale[0] = Ext.vBumpScale[1] = 1.0f;
    Ext.fSpecularLevel = 1.0f;
    Ext.fFresnelMax = 1.0f;
    Ext.fFresnelPow = 1.0f;
    for (uint32 k = 0; k != 4; k++) {
        Ext.vReflectionColor[k] = 1.0f;
        Ext.vRefractionColor[k] = 1.0f;
        Ext.vSpecularColor[k] = 1.0f;
    }
    if (pMat) {
        if (pMat->bBump && pMat->lNormalMap) {
            Ext.lFlags |= PCWATER_BUMP;
            Ext.lNormalMap = pMat->lNormalMap;
        }
        if (pMat->bSpecular)
            Ext.lFlags |= PCWATER_SPECULAR;
        if (pMat->bScroll && pMat->bScrollSpeed) {
            Ext.lFlags |= PCWATER_SCROLL;
            Ext.vScrollSpeed[0] = pMat->vScrollSpeed[0];
            Ext.vScrollSpeed[1] = pMat->vScrollSpeed[1];
        }
        if (pMat->bFog)
            Ext.lFlags |= PCWATER_FOG;
        Ext.vBumpScale[0] = pMat->vBumpScale[0];
        Ext.vBumpScale[1] = pMat->vBumpScale[1];
        memcpy(Ext.vSpecularColor, pMat->vSpecularColor, sizeof(Ext.vSpecularColor));
        Ext.fSpecularPower = pMat->fSpecularPower;
        Ext.fSpecularLevel = pMat->fSpecularLevel;
        Ext.fFresnelMin = pMat->fFresnelMin;
        Ext.fFresnelMax = pMat->fFresnelMax;
        Ext.fFresnelPow = pMat->fFresnelPow;
        Ext.fReflectionScale = pMat->fReflection2DScale;
        Ext.fRefractionScale = pMat->fRefraction2DScale;
        memcpy(Ext.vReflectionColor, pMat->vReflection2DColor, sizeof(Ext.vReflectionColor));
        memcpy(Ext.vRefractionColor, pMat->vRefraction2DColor, sizeof(Ext.vRefractionColor));
    }
    if (Obj.bHasReflection2D) {
        Ext.lMirrorFogColor = Obj.lMirrorFogColor;
        Ext.fMirrorFogNear = Obj.fMirrorFogNear;
        Ext.fMirrorFogFar = Obj.fMirrorFogFar;
    }
    memcpy(t + PCWATER_OFFSET, &Ext, sizeof(Ext));
    uint32 lTemp = Out.Add(t, sizeof(t));
    if (!lTemp)
        return false;
    SDrawSetup Setup;
    MakeDrawSetup(pMat, Obj.lPcDrawDestination, Obj.lPcDrawMode, &Setup);
    uint8 *r = pSub->aRecord;
    memset(pSub->aRecord, 0, sizeof(pSub->aRecord));
    r[0] = DD_RGB;
    Write16(r + 2, PRIMTYPE_WATER_PATCH);
    Write16(r + 4, bReflection ? WATER_TRUE_REFLECTION : 0);
    r[0x0c] = Obj.lLODMask;
    Write32(r + 0x10, WATER_DRAWMODE);
    Write32(r + 0x14, Setup.lDiffuseColor);
    Write32(r + 0x18, lTemp);
    Write32(r + 0x34, Obj.lColiBits);
    r[0x42] = 0x80;
    pSub->lRecordSize = 0x50;
    pSub->Bounds.Reset();
    float vMin[3] = { ReadF(p + 0x38), ReadF(p + 0x3c), ReadF(p + 0x40) };
    float vMax[3] = { vMin[0] + ReadF(p + 0x30), vMin[1], vMin[2] + ReadF(p + 0x34) };
    pSub->Bounds.Add(vMin);
    pSub->Bounds.Add(vMax);
    return true;
}

// A scatter field (docs/internals/formats/prm.md, "Scatter"). The PC object
// (0x80 bytes) and the PS2 SScatterHeader (0xa0) describe the same field:
//
//   PC 0x28 tile X, tile Z, density, billboard types   PS2 0x38
//   PC 0x2c master tiles (handle), 0x30 its size       PS2 0x48 (master and objects), 0x4c 3 x objects
//   PC 0x34 distribution (handle), 0x38 objects         PS2 0x50, 0x54 and 0x5c
//   PC 0x40 vCen, 0x4c vSize, 0x58 fDrawDist            PS2 0x78, 0x84, 0x90 (1e38, see below)
//   PC 0x5c colour A, 0x68 colour B (3 floats each)     PS2 0x94, 0x98 (R in the low byte)
//
// and the material gives the texture, the alpha reference (AREF, the PS2's
// lAlphaRef) and the billboard size (ScatterWidth, ScatterHeight,
// ScatterRandomHeight: the PS2's fWidth, fHeight, fRandomHeight). The tile
// grid is the block after the object: (X + 1) x (Z + 1) vertices of 20 bytes
// (tile id, size, colour, position in floats). The PS2 packs it right after
// the record, in 8 x 8 sub-grids, each a header (the first vertex's position
// and (stop Z << 4) | stop X) and one TileFlexVertex per vertex: a byte delta
// per axis from the previous vertex of the row (the previous row's first for
// a row's first) times vScale plus vBaseline, the tile id, the colour and the
// size. The master tile table is the same; each object is three bytes on the
// PS2 (a, b, random height) where the PC has four floats.
struct SScatterGrid {
    const uint8 *pVertices;
    uint32 lColumns;
};

const float *ScatterPosition(const SScatterGrid &G, uint32 x, uint32 z, float *pOut)
{
    const uint8 *v = G.pVertices + PC_SCATTER_VERTEX * (z * G.lColumns + x);
    for (uint32 c = 0; c != 3; c++)
        pOut[c] = ReadF(v + 8 + 4 * c);
    return pOut;
}

uint8 ScatterByte(float f)
{
    float v = f * 255.0f;
    return static_cast<uint8>(v < 0.0f ? 0 : (v > 255.0f ? 255 : static_cast<int32>(v)));
}

bool EncodeScatter(SBuilder &Out, const SPcBuffer &Pc, const SPcMaterials &Materials, uint32 o, uint32 lRootHandle, uint32 lRootRefs)
{
    const uint8 *p = Pc.Get(o, PC_SCATTER_SIZE);
    if (!p || Read16(p + 2) != PRIMTYPE_SCATTER || Pc.Size(o) != PC_SCATTER_SIZE)
        return false;
    uint32 lTileX = p[0x28], lTileZ = p[0x29];
    uint32 lColumns = lTileX + 1, lRows = lTileZ + 1;
    const uint8 *pVertices = Pc.Get(o + 1, PC_SCATTER_VERTEX * lColumns * lRows);
    uint32 lMaster = Read32(p + 0x2c), lDistribution = Read32(p + 0x34), lObjects = Read32(p + 0x38);
    const uint8 *pMasterPc = Pc.Get(lMaster, SCATTER_MASTER_TILES + PC_SCATTER_OBJECT * lObjects);
    const uint8 *pDistributionPc = Pc.Get(lDistribution, lObjects);
    if (!lTileX || !lTileZ || !pVertices || !pMasterPc || !pDistributionPc || !lObjects || lObjects > 0x10000)
        return false;
    for (uint32 t = 0; t != 8; t++) {
        // In 64 bits: the file's words could overflow an int32 sum.
        const int64 lStart = static_cast<int32>(Read32(pMasterPc + 16 * t + 8));
        const int64 lCount = static_cast<int64>(static_cast<int32>(Read32(pMasterPc + 16 * t))) + static_cast<int32>(Read32(pMasterPc + 16 * t + 4));
        if (lStart < 0 || lCount < 0 || lStart + lCount > static_cast<int64>(lObjects))
            return false;
    }
    SScatterGrid G = { pVertices, lColumns };
    // The deltas the packing needs: along each row of a sub-grid, and down its
    // first column (sub-grids share their edge rows and columns).
    float vMin[3] = { 1e30f, 1e30f, 1e30f }, vMax[3] = { -1e30f, -1e30f, -1e30f };
    for (uint32 z0 = 0; z0 < lTileZ; z0 += SCATTER_SUBGRID) {
        uint32 lStopZ = lTileZ - z0 < SCATTER_SUBGRID ? lTileZ - z0 : SCATTER_SUBGRID;
        for (uint32 x0 = 0; x0 < lTileX; x0 += SCATTER_SUBGRID) {
            uint32 lStopX = lTileX - x0 < SCATTER_SUBGRID ? lTileX - x0 : SCATTER_SUBGRID;
            for (uint32 z = 0; z <= lStopZ; z++) {
                for (uint32 x = 0; x <= lStopX; x++) {
                    if (!x && !z)
                        continue;
                    float a[3], b[3];
                    ScatterPosition(G, x0 + x, z0 + z, a);
                    if (x)
                        ScatterPosition(G, x0 + x - 1, z0 + z, b);
                    else
                        ScatterPosition(G, x0, z0 + z - 1, b);
                    for (uint32 c = 0; c != 3; c++) {
                        float d = a[c] - b[c];
                        if (!(d == d) || d > 1e7f || d < -1e7f)
                            return false;
                        vMin[c] = d < vMin[c] ? d : vMin[c];
                        vMax[c] = d > vMax[c] ? d : vMax[c];
                    }
                }
            }
        }
    }
    // A sub-grid's first vertex is its header's position: a zero delta.
    float vBaseline[3], vScale[3];
    for (uint32 c = 0; c != 3; c++) {
        vMin[c] = vMin[c] < 0.0f ? vMin[c] : 0.0f;
        vMax[c] = vMax[c] > 0.0f ? vMax[c] : 0.0f;
        vBaseline[c] = vMin[c];
        vScale[c] = (vMax[c] - vMin[c]) / 255.0f;
        if (!(vScale[c] > 1e-6f))
            vScale[c] = 1e-6f;
    }
    SPcBytes Block;
    uint8 r[SCATTER_RECORD_SIZE];
    memset(r, 0, sizeof(r));
    const SPcMaterial *pMat = PcFindMaterial(&Materials, Read16(p + 0x12));
    r[0] = DD_RGB;
    r[1] = 1;
    Write16(r + 2, PRIMTYPE_SCATTER);
    Write16(r + 4, pMat ? pMat->lDiffuseMap : 0);
    r[0x0c] = p[0x0e];                                  // LOD mask
    Write32(r + 0x10, Read32(p + 0x1c) & DRAWMODE_HIDDEN);
    memcpy(r + 0x38, p + 0x28, 4);                      // tile X, tile Z, density, billboard types
    WriteF(r + 0x3c, pMat ? pMat->fScatterWidth : 100.0f);
    WriteF(r + 0x40, pMat ? pMat->fScatterHeight : 100.0f);
    WriteF(r + 0x44, pMat ? pMat->fScatterRandomHeight : 0.0f);
    Write32(r + 0x4c, 3 * lObjects);
    Write32(r + 0x54, lObjects);
    Write32(r + 0x5c, lObjects);
    for (uint32 c = 0; c != 3; c++) {
        WriteF(r + 0x60 + 4 * c, vBaseline[c]);
        WriteF(r + 0x6c + 4 * c, vScale[c]);
    }
    memcpy(r + 0x78, p + 0x40, 24);                     // vCen, vSize
    // fDrawDist: the PS2's grass draw fades the billboards out beyond it
    // (VU_GrassDraw, the port's GrassVertexColor). The PC never reads the PC
    // object's 0x58: ZRenderObjectScatterD3D (PC 0x4a0430) puts every
    // billboard of the field in one static vertex buffer and
    // ZRenderObjectInstanceScatterD3D (0x4a0230) draws all of it, and
    // ScatterBillboard.fx has no fade. M08's backdrop trees (500, at 26,000 to
    // 33,000 units) were invisible with the fade. 1e38 is the value the PC data
    // itself uses for "no limit". OPENBLOOD_SCATTER_FADE=1 keeps the PC value
    // (the PS2's fade), for comparisons.
    static int s_lScatterFade = -1;
    if (s_lScatterFade < 0)
        s_lScatterFade = getenv("OPENBLOOD_SCATTER_FADE") && atoi(getenv("OPENBLOOD_SCATTER_FADE")) ? 1 : 0;
    if (s_lScatterFade)
        memcpy(r + 0x90, p + 0x58, 4);
    else
        Write32(r + 0x90, NO_PLANE);
    uint32 lColorA = 0, lColorB = 0;
    for (uint32 c = 0; c != 3; c++) {
        lColorA |= static_cast<uint32>(ScatterByte(ReadF(p + 0x5c + 4 * c))) << (8 * c);
        lColorB |= static_cast<uint32>(ScatterByte(ReadF(p + 0x68 + 4 * c))) << (8 * c);
    }
    Write32(r + 0x94, lColorA);
    Write32(r + 0x98, lColorB);
    if (getenv("OPENBLOOD_TRACE_SCATTER")) {
        uint32 aSum[4] = { 0, 0, 0, 0 };
        for (uint32 i = 0; i != lColumns * lRows; i++)
            for (uint32 c = 0; c != 4; c++)
                aSum[c] += pVertices[PC_SCATTER_VERTEX * i + 1 + c];
        uint32 n = lColumns * lRows;
        SDL_Log("scatter convert: material %s, alpha test %d above %u, colour A %.3f %.3f %.3f, B %.3f %.3f %.3f, vertex mean size %u colour %u %u %u",
            pMat ? pMat->szName : "?", pMat ? static_cast<int>(pMat->bAlphaTest) : -1, pMat ? pMat->lAlphaRef : 0u, ReadF(p + 0x5c),
            ReadF(p + 0x60), ReadF(p + 0x64), ReadF(p + 0x68), ReadF(p + 0x6c), ReadF(p + 0x70), aSum[0] / n, aSum[1] / n, aSum[2] / n, aSum[3] / n);
    }
    // The alpha reference. The PS2's grass program sets TEST to alpha GREATER
    // lAlphaRef after modulating with a vertex alpha of 64, so its billboards
    // reach at most 127 and the disc's references (76, 127, 191 in M01) are
    // compared against half the texture alpha. The PC tests the texture alpha
    // itself (ScatterBillboard.fx: AlphaTestEnable, AlphaRef = AREF,
    // AlphaFunc Greater, the texel's alpha as output), so its reference is
    // halved here to keep the texels the PC keeps (pixels at 127 or below drew
    // no depth: M08's AREF 127 left the backdrop trees without any, and the
    // fire's bloom behind them showed through). The grass draw then leaves
    // out the PS2's second pass for the failing texels in PC-data mode.
    r[0x9c] = pMat ? (pMat->bAlphaTest ? static_cast<uint8>(pMat->lAlphaRef >> 1) : 0) : 0x3f;
    // Master tiles and objects in one block, as PrimInstanceCreateScatter and
    // the port's grass draw read the objects right after the tiles.
    SPcBytes Master;
    Master.Put(pMasterPc, SCATTER_MASTER_TILES);
    for (uint32 i = 0; i != lObjects; i++) {
        const uint8 *q = pMasterPc + SCATTER_MASTER_TILES + PC_SCATTER_OBJECT * i;
        uint8 aObject[3] = { ScatterByte(ReadF(q)), ScatterByte(ReadF(q + 4)), ScatterByte(ReadF(q + 12)) };
        Master.Put(aObject, 3);
    }
    uint32 lMasterBlock = Out.Add(Master);
    uint32 lDistributionBlock = Out.Add(pDistributionPc, lObjects);
    if (!lMasterBlock || !lDistributionBlock)
        return false;
    Write32(r + 0x48, lMasterBlock);
    Write32(r + 0x50, lDistributionBlock);
    Block.Put(r, sizeof(r));
    for (uint32 lSubZ = 0; lSubZ * SCATTER_SUBGRID < lTileZ; lSubZ++) {
        uint32 lStopZ = lTileZ - lSubZ * SCATTER_SUBGRID;
        lStopZ = lStopZ < SCATTER_SUBGRID ? lStopZ : SCATTER_SUBGRID;
        for (uint32 lSubX = 0; lSubX * SCATTER_SUBGRID < lTileX; lSubX++) {
            uint32 lStopX = lTileX - lSubX * SCATTER_SUBGRID;
            lStopX = lStopX < SCATTER_SUBGRID ? lStopX : SCATTER_SUBGRID;
            uint32 x0 = lSubX * SCATTER_SUBGRID, z0 = lSubZ * SCATTER_SUBGRID;
            float vHeader[3];
            ScatterPosition(G, x0, z0, vHeader);
            uint8 aHeader[16];
            memset(aHeader, 0, sizeof(aHeader));
            for (uint32 c = 0; c != 3; c++)
                WriteF(aHeader + 4 * c, vHeader[c]);
            Write32(aHeader + 12, (lStopZ << 4) | lStopX);
            Block.Put(aHeader, sizeof(aHeader));
            // Quantise against the positions the decoder rebuilds, so the
            // rounding does not add up along a row.
            float vRowStart[3] = { vHeader[0], vHeader[1], vHeader[2] };
            uint32 lBytes = 0;
            for (uint32 z = 0; z <= lStopZ; z++) {
                float vPos[3] = { vRowStart[0], vRowStart[1], vRowStart[2] };
                for (uint32 x = 0; x <= lStopX; x++) {
                    const uint8 *v = pVertices + PC_SCATTER_VERTEX * ((z0 + z) * lColumns + x0 + x);
                    float vTarget[3];
                    ScatterPosition(G, x0 + x, z0 + z, vTarget);
                    uint8 aVertex[8];
                    for (uint32 c = 0; c != 3; c++) {
                        float d = (vTarget[c] - vPos[c] - vBaseline[c]) / vScale[c] + 0.5f;
                        int32 n = d < 0.0f ? 0 : (d > 255.0f ? 255 : static_cast<int32>(d));
                        aVertex[c] = static_cast<uint8>(n);
                        vPos[c] += static_cast<float>(n) * vScale[c] + vBaseline[c];
                    }
                    if (x == 0)
                        memcpy(vRowStart, vPos, sizeof(vRowStart));
                    aVertex[3] = v[0];                  // tile id
                    aVertex[4] = v[2];                  // colour
                    aVertex[5] = v[3];
                    aVertex[6] = v[4];
                    aVertex[7] = v[1];                  // size
                    Block.Put(aVertex, sizeof(aVertex));
                    lBytes += sizeof(aVertex);
                }
            }
            static const uint8 s_aZero[16] = { 0 };
            if (lBytes & 15)
                Block.Put(s_aZero, 16 - (lBytes & 15));
        }
    }
    return Out.Set(lRootHandle, Block.p, Block.n, lRootRefs);
}

// Whether a header's chain holds a Mirror-class surface the PS2 mirror can
// draw. ZOldDrawIdListMirror::UpdateCamera takes the plane from the geom's
// bound (its shortest axis through its centre), so the bound must be flat: a
// chain whose shortest side is more than a fifth of the next keeps its
// surface without a reflection (M09's water mirror, the only one). A chain
// that fails clears DRAWMODE_MIRROR_MASK again.
bool MirrorChain(TPcArray<SSubPrim> &Subs, const TPcArray<uint32> &Chain, const SBounds &B)
{
    bool bAny = false;
    for (uint32 c = 0; c != Chain.n; c++) {
        const uint8 *r = Subs[Chain[c]].aRecord;
        if (Read16(r + 2) == PRIMTYPE_STRIPS && (Read32(r + 0x10) & DRAWMODE_MIRROR_MASK))
            bAny = true;
    }
    if (!bAny)
        return false;
    float aSize[3];
    for (uint32 k = 0; k != 3; k++)
        aSize[k] = B.vMax[k] - B.vMin[k];
    for (uint32 i = 0; i != 2; i++) {
        for (uint32 j = 0; j != 2 - i; j++) {
            if (aSize[j] > aSize[j + 1]) {
                float f = aSize[j];
                aSize[j] = aSize[j + 1];
                aSize[j + 1] = f;
            }
        }
    }
    bool bFlat = B.bValid && aSize[0] <= 0.2f * aSize[1];
    if (!bFlat) {
        for (uint32 c = 0; c != Chain.n; c++) {
            uint8 *r = Subs[Chain[c]].aRecord;
            if (Read16(r + 2) == PRIMTYPE_STRIPS)
                Write32(r + 0x10, Read32(r + 0x10) & ~static_cast<uint32>(DRAWMODE_MIRROR_MASK));
        }
    }
    return bFlat;
}

// Converts one object into one or more sub-prims (more when it needs over
// MAX_CHUNKS chunks).
bool ConvertObject(SBuilder &Out, const SPcMaterials &Materials, const SObject &Obj, uint32 lObjectIndex, TPcArray<SSubPrim> &Subs,
    uint32 lDot3MinTriangles, SPcPrimsReport *pReport)
{
    const SPcMaterial *pMat = PcFindMaterial(&Materials, Obj.lMaterialId);
    if (!pMat)
        pReport->lMaterialsMissing++;
    if (Obj.bWater) {
        SSubPrim Sub;
        if (!EncodeWater(Out, pMat, Obj, &Sub))
            return false;
        Sub.lObject = lObjectIndex;
        return Subs.Push(Sub);
    }
    if (Obj.bShadow) {
        SSubPrim Sub;
        if (!EncodeShadow(Out, pMat, Obj, &Sub, pReport))
            return false;
        Sub.lObject = lObjectIndex;
        return Subs.Push(Sub);
    }
    SDrawSetup Setup;
    MakeDrawSetup(pMat, Obj.lPcDrawDestination, Obj.lPcDrawMode, &Setup);
    if (Obj.Triangles.n / 3 < lDot3MinTriangles)
        Setup.bDot3 = false;
    bool bBones = Obj.lSubType == PC_SUBTYPE_WEIGHTED;
    SStrips Strips;
    if (!MakeStrips(Obj.Triangles, &Strips) || !SortStrips(&Strips))
        return false;
    SPieces Pieces;
    if (!MakeChunks(Strips, Obj, bBones, &Pieces))
        return false;
    const float fScale = ObjectVertexScale(Obj, Pieces);
    uint32 lInside = Setup.bInsideBound && !bBones ? AddInsideCheckData(Out, Obj) : 0;
    if (lInside)
        pReport->lInsideBounds++;
    uint32 lCopyBones = 0;
    if (bBones) {
        lCopyBones = Out.Add(Obj.CopyBones.p, Obj.CopyBones.n * 4);
        if (!lCopyBones)
            return false;
    }
    for (uint32 lFirst = 0; lFirst < Pieces.Chunks.n || (lFirst == 0 && Pieces.Chunks.n == 0); lFirst += MAX_CHUNKS) {
        uint32 lCount = Pieces.Chunks.n - lFirst;
        if (lCount > MAX_CHUNKS)
            lCount = MAX_CHUNKS;
        SSubPrim Sub;
        if (!EncodeSubPrim(Out, Obj, Pieces, lFirst, lCount, Setup, bBones, fScale, &Sub, pReport))
            return false;
        if (lInside) {
            Write32(Sub.aRecord + 0x2c, lInside);
            if (lFirst)
                Out.AddRef(lInside);
        }
        if (bBones) {
            Write32(Sub.aRecord + 0x6c, lCopyBones);
            if (lFirst)
                Out.AddRef(lCopyBones);
        }
        Sub.lObject = lObjectIndex;
        Subs.Push(Sub);
        if (Pieces.Chunks.n == 0)
            break;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Lights: the PS2 records carry what ZPrimControlPS2::Modify*Light computes.

bool ConvertLight(SBuilder &Out, const SPcBuffer &Pc, uint32 h)
{
    const uint8 *p = Pc.Get(h, 0x20);
    if (!p)
        return false;
    uint32 lSize = Pc.Size(h);
    uint8 a[0x60];
    memset(a, 0, sizeof(a));
    uint32 lLightType = p[0x0c];
    uint32 lCopy = 0, lOut = 0;
    switch (lLightType) {
    case 0:
        lCopy = 0x40;
        lOut = 0x50;
        break;       // spot
    case 1:
        lCopy = 0x2c;
        lOut = 0x40;
        break;       // omni
    case 2:
        lCopy = 0x44;
        lOut = 0x58;
        break;       // square spot
    case 3:
    case 4:
        lCopy = 0x28;
        lOut = 0x40;
        break;       // environment
    default:
        return false;
    }
    if (lSize < lCopy)
        return false;
    memcpy(a, p, lCopy);
    uint32 lColor = Read32(a + 0x10);
    if (lLightType <= 2 && ReadF(a + 0x14) < 0.0f)
        WriteF(a + 0x14, 0.0f);
    float fNear = ReadF(a + 0x20), fFar = ReadF(a + 0x24);
    if (lLightType == 1) {
        WriteF(a + 0x2c, fFar * ReadF(a + 0x28));
        WriteF(a + 0x30, static_cast<float>((lColor >> 16) & 0xff) * 0.5f);
        WriteF(a + 0x34, static_cast<float>((lColor >> 8) & 0xff) * 0.5f);
        WriteF(a + 0x38, static_cast<float>(lColor & 0xff) * 0.5f);
    } else if (lLightType == 0) {
        int32 lFallOff = static_cast<int32>((ReadF(a + 0x34) - 0.5f) * 255.0f);
        uint32 lHalfRed = ((lColor >> 16) >> 1) & 0x7f;
        uint32 lHalfGreen = ((lColor >> 8) >> 1) & 0x7f;
        uint32 lHalfBlue = (lColor >> 1) & 0x7f;
        Write32(a + 0x40, (static_cast<uint32>(lFallOff) << 24) | (lHalfBlue << 16) | (lHalfGreen << 8) | lHalfRed);
        float fScale = 1.0f / (fFar - fNear);
        WriteF(a + 0x44, fScale);
        WriteF(a + 0x48, fFar * fScale);
        WriteF(a + 0x4c, 1.0f / (ReadF(a + 0x38) - ReadF(a + 0x34)));
    } else if (lLightType == 2) {
        float fScale = 1.0f / (fFar - fNear);
        WriteF(a + 0x44, fScale);
        WriteF(a + 0x48, fFar * fScale);
        WriteF(a + 0x4c, static_cast<float>((lColor >> 16) & 0xff) * 0.5f);
        WriteF(a + 0x50, static_cast<float>((lColor >> 8) & 0xff) * 0.5f);
        WriteF(a + 0x54, static_cast<float>(lColor & 0xff) * 0.5f);
    } else {
        uint32 lBack = Read32(a + 0x20);
        WriteF(a + 0x28, static_cast<float>((lBack >> 16) & 0xff) * 0.5f);
        WriteF(a + 0x2c, static_cast<float>((lBack >> 8) & 0xff) * 0.5f);
        WriteF(a + 0x30, static_cast<float>(lBack & 0xff) * 0.5f);
        WriteF(a + 0x34, static_cast<float>((lColor >> 16) & 0xff) * 0.5f);
        WriteF(a + 0x38, static_cast<float>((lColor >> 8) & 0xff) * 0.5f);
        WriteF(a + 0x3c, static_cast<float>(lColor & 0xff) * 0.5f);
    }
    return Out.Set(h, a, lOut, Pc.Refs(h));
}

// ---------------------------------------------------------------------------
// Object headers

struct SHeader {
    uint32 lHandle;
    uint32 lPropertyFlags;
    uint32 lPropertyData;
    uint32 lNumObjects;
    uint32 lObjectTable;
    uint32 lColiId;
    SBounds Bounds;
};

bool ReadHeader(const SPcBuffer &Pc, uint32 h, SHeader *pHeader)
{
    const uint8 *p = Pc.Get(h, 0x3c);
    if (!p || Read16(p + 2) != PRIMTYPE_OBJECT_HEADER)
        return false;
    pHeader->lHandle = h;
    pHeader->lPropertyFlags = Read32(p + 0x0c);
    pHeader->lPropertyData = Read32(p + 0x10);
    pHeader->lNumObjects = Read32(p + 0x14);
    pHeader->lObjectTable = Read32(p + 0x18);
    pHeader->lColiId = Read32(p + 0x1c);
    pHeader->Bounds.Reset();
    float vMin[3], vMax[3];
    for (uint32 k = 0; k != 3; k++) {
        vMin[k] = ReadF(p + 0x20 + 4 * k);
        vMax[k] = ReadF(p + 0x2c + 4 * k);
    }
    pHeader->Bounds.Add(vMin);
    pHeader->Bounds.Add(vMax);
    if (pHeader->lNumObjects > 0x10000 || !Pc.Get(pHeader->lObjectTable, pHeader->lNumObjects * 4))
        return false;
    return true;
}

// A hidden zero-chunk strips prim: what a header becomes when nothing in it converts.
void MakePlaceholder(SSubPrim *pSub, const SBounds &Bounds)
{
    memset(pSub->aRecord, 0, sizeof(pSub->aRecord));
    pSub->aRecord[0] = PRIMDEST_CUSTOM | DD_RGB;
    pSub->aRecord[0x0c] = 0xff;
    Write32(pSub->aRecord + 0x10, DRAWMODE_HIDDEN | DRAWMODE_PS2_DEFAULT);
    Write32(pSub->aRecord + 0x14, 0xffffffff);
    pSub->aRecord[0x42] = 0x80;
    WriteF(pSub->aRecord + 0x44, 1.0f);
    pSub->lRecordSize = 0x50;
    pSub->Bounds = Bounds;
    pSub->lObject = ~0u;
}

// The PS2 tool's decal prim (prm.md "Decal prims"): a strips prim of two
// 48-element chunks, sixteen 3-vertex strips each, so 32 triangles; its
// placeholder triangles stand one metre apart in z, 1000 units wide, which
// fixes the vertex scale (1000 / 32767) and the bounds. ZGeometryDecal
// rewrites the positions, UVs and normals (SetPrimExtraData), the triangle
// count, the draw setup and the bias of each prim it uses.
const uint32 DECAL_CHUNKS = 2;
const uint32 DECAL_CHUNK_ELEMS = 48;
const uint32 DECAL_CHUNK_STRIPS = 16;
const uint32 DECAL_TRIANGLES = DECAL_CHUNKS * DECAL_CHUNK_STRIPS;
const uint32 DECAL_FIRST_BIAS = 12;

bool AddDecalPrims(SBuilder &Out, const SPcDecalSystems &Systems, uint32 lPcHandles)
{
    if (!Systems.lMarks)
        return true;
    const float fScale = 1000.0f / 32767.0f;
    const float fTop = static_cast<float>(DECAL_TRIANGLES - 1);
    SPcBytes Vertices, UVs;
    int32 aValues[DECAL_CHUNK_ELEMS * 4];
    static const int32 s_aCorner[3][2] = { { 0, 32767 }, { 0, 0 }, { 32767, 0 } };
    static const int32 s_aCornerUV[3][2] = { { 0, 512 }, { 0, 0 }, { 512, 0 } };
    for (uint32 c = 0; c != DECAL_CHUNKS; c++) {
        for (uint32 e = 0; e != DECAL_CHUNK_ELEMS; e++) {
            uint32 t = c * DECAL_CHUNK_STRIPS + e / 3;
            aValues[4 * e + 0] = s_aCorner[e % 3][0];
            aValues[4 * e + 1] = s_aCorner[e % 3][1];
            aValues[4 * e + 2] = RoundToInt(static_cast<float>(DECAL_TRIANGLES - 1 - t) / fScale);
            aValues[4 * e + 3] = 0;
        }
        PutPacket(Vertices, aValues, DECAL_CHUNK_ELEMS, 3 + DECAL_CHUNK_ELEMS, VIF_STMOD_DIFFERENCE, false);
        for (uint32 e = 0; e != DECAL_CHUNK_ELEMS; e++) {
            aValues[4 * e + 0] = s_aCornerUV[e % 3][0];
            aValues[4 * e + 1] = s_aCornerUV[e % 3][1];
            aValues[4 * e + 2] = 0;
            aValues[4 * e + 3] = 0;
        }
        PutPacket(UVs, aValues, DECAL_CHUNK_ELEMS, 4 + DECAL_CHUNK_ELEMS, 0, true);
    }
    uint32 lVertexQwords = Vertices.n / (16 * DECAL_CHUNKS);
    uint32 lUVQwords = UVs.n / (16 * DECAL_CHUNKS);
    uint8 aLengths[16];
    memset(aLengths, 3, sizeof(aLengths));
    SBounds Bounds;
    Bounds.Reset();
    float vMin[3] = { 0.0f, 0.0f, 0.0f };
    float vMax[3] = { 32767.0f * fScale, 32767.0f * fScale, RoundToInt(fTop / fScale) * fScale };
    Bounds.Add(vMin);
    Bounds.Add(vMax);
    uint32 lMark = 0;
    for (uint32 s = 0; s != Systems.lCount; s++) {
        const SPcDecalSystem &S = Systems.aSystems[s];
        for (uint32 k = 0; k != S.lMarks; k++, lMark++) {
            uint8 aChunks[DECAL_CHUNKS * 0x1c];
            memset(aChunks, 0, sizeof(aChunks));
            uint32 aLengthHandles[DECAL_CHUNKS];
            for (uint32 c = 0; c != DECAL_CHUNKS; c++)
                aLengthHandles[c] = Out.Add(aLengths, 16);
            uint32 lUVs = Out.Add(UVs);
            uint32 lVertices = Out.Add(Vertices);
            for (uint32 c = 0; c != DECAL_CHUNKS; c++) {
                uint8 *pChunk = aChunks + 0x1c * c;
                pChunk[0] = static_cast<uint8>(lVertexQwords);
                pChunk[1] = static_cast<uint8>(lUVQwords);
                pChunk[2] = static_cast<uint8>(DECAL_CHUNK_STRIPS);
                pChunk[3] = static_cast<uint8>(DECAL_CHUNK_ELEMS);
                Write32(pChunk + 4, aLengthHandles[c]);
                WriteF(pChunk + 8, fScale);
                Write32(pChunk + 0x18, NO_PLANE);       // radius 1e38: never culled
            }
            uint32 lChunks = Out.Add(aChunks, sizeof(aChunks));
            uint32 lTemp = AddTempHeader(Out, Bounds, 0, 0);
            uint8 r[0x50];
            memset(r, 0, sizeof(r));
            r[0] = DD_RGB;
            Write16(r + 2, PRIMTYPE_STRIPS);
            Write16(r + 4, 1);
            r[0x0c] = 0xff;
            r[0x0d] = static_cast<uint8>(DECAL_FIRST_BIAS + k < 0xff ? DECAL_FIRST_BIAS + k : 0xff);
            Write32(r + 0x10, DRAWMODE_PS2_DEFAULT);
            Write32(r + 0x18, lTemp);
            Write16(r + 0x1c, static_cast<uint16>(DECAL_TRIANGLES));
            Write16(r + 0x1e, static_cast<uint16>(DECAL_TRIANGLES * 3));
            Write32(r + 0x20, lVertices);
            Write32(r + 0x38, lUVs);
            Write32(r + 0x3c, lChunks);
            r[0x43] = static_cast<uint8>(DECAL_CHUNKS);
            WriteF(r + 0x44, 1.0f / 512.0f);
            uint32 lPrim = Out.Add(r, sizeof(r));
            if (Out.bFailed || lPrim != PcDecalPrimHandle(lPcHandles, lMark))
                return false;
        }
    }
    return true;
}

} // namespace

void PcFreePrimsObjectMap(SPcPrimsObjectMap *pMap)
{
    if (!pMap)
        return;
    free(pMap->pFirst);
    free(pMap->pCount);
    free(pMap->pHandles);
    free(pMap->pHeaders);
    memset(pMap, 0, sizeof(*pMap));
}

// Per-prim surface material description (+0x18 in .MAT, PC 0x004bba00)
// recorded for the most recently converted scene prim buffer.
static uint16 s_alPrimMaterialDesc[0xa000];

static void SetPrimMaterialDesc(uint32 lHandle, const SPcMaterials &Materials, uint16 lMaterialId)
{
    if (lHandle < 0xa000) {
        const SPcMaterial *pMat = PcFindMaterial(&Materials, lMaterialId);
        uint32 lDesc = pMat ? pMat->lMaterialDescription : 1;
        s_alPrimMaterialDesc[lHandle] = static_cast<uint16>(lDesc > 0xffffu ? 0xffffu : lDesc);
    }
}

// Per-prim position of its PC object in its header's object table, plus one
// (0 when not recorded), for the same buffer: Reprisal's sub-object numbers
// ("Object %d"), which the chain's order stops matching once an object is
// split into several prims or one is not converted.
static uint16 s_alPrimPcObject[0xa000];

static void SetPrimPcObject(uint32 lHandle, uint32 lSlot)
{
    if (lHandle < 0xa000 && lSlot < 0xffff)
        s_alPrimPcObject[lHandle] = static_cast<uint16>(lSlot + 1);
}

// One conversion; bump-mapped objects of fewer than lDot3MinTriangles
// triangles stay plain strips.
static bool ConvertPrimsOnce(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pPrp, size_t lPrpSize,
    uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport, SPcPrimsObjectMap *pMap, uint32 lDot3MinTriangles)
{
    memset(s_alPrimMaterialDesc, 0, sizeof(s_alPrimMaterialDesc));
    memset(s_alPrimPcObject, 0, sizeof(s_alPrimPcObject));
    if (pMap)
        memset(pMap, 0, sizeof(*pMap));
    SPcPrimsReport LocalReport;
    if (!pReport)
        pReport = &LocalReport;
    memset(pReport, 0, sizeof(*pReport));
    *ppOut = 0;
    *plOut = 0;
    SPcBuffer Pc;
    if (!Pc.Open(pPrm, lPrmSize, pReport))
        return false;
    SPcMaterials Materials;
    char szMatError[96] = "";
    if (!PcParseMaterials(pMat, lMatSize, &Materials, szMatError, sizeof(szMatError))) {
        char szError[160];
        PcPrefixError(szError, sizeof(szError), "materials", szMatError);
        SetError(pReport, szError);
        return false;
    }
    pReport->lHandlesIn = Pc.lNumHandles;

    SBuilder Out;
    if (!Out.Keep(Pc)) {
        PcFreeMaterials(&Materials);
        SetError(pReport, "out of memory");
        return false;
    }
    // Decal prims come first after the PC handles, where PcConvertProperties
    // expects them.
    if (pPrp) {
        SPcDecalSystems Systems;
        char szDecalError[128] = "";
        if (!PcFindDecalSystems(pPrp, lPrpSize, &Systems, szDecalError, sizeof(szDecalError))) {
            char szError[160];
            PcPrefixError(szError, sizeof(szError), "properties", szDecalError);
            SetError(pReport, szError);
            PcFreeMaterials(&Materials);
            return false;
        }
        if (!AddDecalPrims(Out, Systems, Pc.lNumHandles)) {
            SetError(pReport, "the decal prims do not fit the handle table");
            PcFreeMaterials(&Materials);
            return false;
        }
    }

    // Pass 1: read every object header and its objects; count the references
    // the converted structures held to PC internals.
    TPcArray<SHeader> Headers;
    TPcArray<SObject *> Objects;          // by object handle order of first use
    TPcArray<int32> ObjectIndex;          // PC handle -> index in Objects, or -1
    TPcArray<uint32> Consumed;            // PC handle -> references from consumed structures
    TPcArray<uint32> Internals;
    ObjectIndex.Resize(Pc.lNumHandles);
    Consumed.Resize(Pc.lNumHandles);
    for (uint32 h = 0; h != Pc.lNumHandles; h++) {
        ObjectIndex[h] = -1;
        Consumed[h] = 0;
    }
    bool bFailed = false;
    for (uint32 h = 1; h != Pc.lNumHandles && !bFailed; h++) {
        uint16 lType = Pc.Type(h);
        if (lType == PRIMTYPE_OBJECT_HEADER && Pc.Size(h) == 0x40) {
            SHeader Header;
            if (!ReadHeader(Pc, h, &Header))
                continue;
            Headers.Push(Header);
            Consumed[Header.lObjectTable]++;
            const uint8 *pTable = Pc.Block(Header.lObjectTable);
            for (uint32 i = 0; i != Header.lNumObjects; i++) {
                uint32 o = Read32(pTable + 4 * i);
                if (o < Pc.lNumHandles && (Pc.Type(o) == PRIMTYPE_OBJECT || Pc.Type(o) == PRIMTYPE_WATER_PATCH) && ObjectIndex[o] < 0)
                    ObjectIndex[o] = -2;        // to read below
            }
        }
    }
    for (uint32 h = 1; h != Pc.lNumHandles && !bFailed; h++) {
        if (!(ObjectIndex[h] == -2 || (ObjectIndex[h] == -1 && Pc.Type(h) == PRIMTYPE_OBJECT && Pc.Size(h) >= 0x40)))
            continue;
        SObject *pObj = NewObject();
        if (!pObj) {
            bFailed = true;
            break;
        }
        Internals.Clear();
        bool bRead = Pc.Type(h) == PRIMTYPE_WATER_PATCH ? ReadWater(Pc, h, pObj) : ReadObject(Pc, Materials, h, pObj, pReport, &Internals);
        if (!bRead) {
            DeleteObject(pObj);
            ObjectIndex[h] = -1;
            continue;
        }
        for (uint32 i = 0; i != Internals.n; i++)
            Consumed[Internals[i]]++;
        ObjectIndex[h] = static_cast<int32>(Objects.n);
        Objects.Push(pObj);
        pReport->lObjects++;
        if (pObj->bWater)
            continue;
        switch (pObj->bShadow ? 0xff : pObj->lSubType) {
        case 0xff:
            pReport->lObjectsShadow++;
            break;
        case PC_SUBTYPE_STANDARD:
            pReport->lObjectsStatic++;
            break;
        case PC_SUBTYPE_TWEENED:
            pReport->lObjectsTweened++;
            break;
        case PC_SUBTYPE_RIGID:
            pReport->lObjectsRigid++;
            break;
        default:
            pReport->lObjectsWeighted++;
            break;
        }
    }
    // Counts for objects of other types inside headers, and header-level
    // PROPERTY_REFLECTION2D fog settings for water patches (PC 0x4b8290).
    for (uint32 i = 0; i != Headers.n; i++) {
        const uint8 *pTable = Pc.Block(Headers[i].lObjectTable);
        bool bRefl = false;
        uint32 lMirrorFogColor = 0;
        float fMirrorFogNear = 0.0f;
        float fMirrorFogFar = 0.0f;
        if (Headers[i].lPropertyFlags & PROPERTY_HAS_REFLECTION2D) {
            const uint8 *pProp = Pc.Get(Headers[i].lPropertyData, (PROPERTY_INDEX_REFLECTION2D + 1) * 4);
            const uint8 *pRefl = pProp ? Pc.Get(Read32(pProp + 4 * PROPERTY_INDEX_REFLECTION2D), 16) : 0;
            if (pRefl) {
                bRefl = true;
                lMirrorFogColor = Read32(pRefl + 4);
                fMirrorFogNear = ReadF(pRefl + 8);
                fMirrorFogFar = ReadF(pRefl + 12);
            }
        }
        for (uint32 j = 0; j != Headers[i].lNumObjects; j++) {
            uint32 o = Read32(pTable + 4 * j);
            uint16 lType = Pc.Type(o);
            if (lType == PRIMTYPE_SCATTER)
                pReport->lObjectsScatter++;
            else if (lType == PRIMTYPE_WATER_PATCH) {
                if (o >= Pc.lNumHandles || ObjectIndex[o] < 0)
                    pReport->lObjectsWater++;
                else if (bRefl && Objects[ObjectIndex[o]]->bWater) {
                    SObject *pWater = Objects[ObjectIndex[o]];
                    pWater->bHasReflection2D = true;
                    pWater->lMirrorFogColor = lMirrorFogColor;
                    pWater->fMirrorFogNear = fMirrorFogNear;
                    pWater->fMirrorFogFar = fMirrorFogFar;
                }
            }
        }
    }
    // Free the PC internals nothing else refers to; they are reused first.
    for (uint32 h = Pc.lNumHandles - 1; h != 0; h--) {
        if (Consumed[h] && Consumed[h] >= Pc.Refs(h) && ObjectIndex[h] < 0 && Pc.Type(h) != PRIMTYPE_OBJECT_HEADER) {
            Out.Release(h);
            Out.FreeHandles.Push(h);
        }
    }

    // Pass 2: objects -> sub-prims.
    TPcArray<SSubPrim> Subs;
    TPcArray<uint32> FirstSub;            // per object: first index into Subs
    TPcArray<uint32> NrSubs;
    TPcArray<uint32> SubHandle;           // per sub-prim: the handle it was first placed at
    FirstSub.Resize(Objects.n);
    NrSubs.Resize(Objects.n);
    for (uint32 i = 0; i != Objects.n && !bFailed; i++) {
        FirstSub[i] = Subs.n;
        NrSubs[i] = 0;
        if (!ConvertObject(Out, Materials, *Objects[i], i, Subs, lDot3MinTriangles, pReport)) {
            if (Out.bFailed)
                bFailed = true;
            pReport->lObjectsFailed++;
            Subs.n = FirstSub[i];
        }
        NrSubs[i] = Subs.n - FirstSub[i];
    }

    // Pass 3: chains. The header's handle holds the chain's first record; each
    // object's handle holds its first sub-prim.
    TPcArray<uint8> ObjectPlaced;
    ObjectPlaced.Resize(Objects.n);
    if (Objects.n)
        memset(ObjectPlaced.p, 0, Objects.n);
    TPcArray<uint32> Chain;               // sub-prim indices
    TPcArray<uint32> ChainSlots;          // per chain element: its object's place in the header's table
    TPcArray<uint32> ChainHandles;
    for (uint32 hi = 0; hi != Headers.n && !bFailed; hi++) {
        const SHeader &Header = Headers[hi];
        Chain.Clear();
        ChainSlots.Clear();
        ChainHandles.Clear();
        // A header holding one scatter field becomes the field's PS2 record.
        if (Header.lNumObjects == 1) {
            uint32 o = Read32(Pc.Block(Header.lObjectTable));
            if (o < Pc.lNumHandles && Pc.Type(o) == PRIMTYPE_SCATTER && Pc.Size(o) == PC_SCATTER_SIZE &&
                EncodeScatter(Out, Pc, Materials, o, Header.lHandle, Pc.Refs(Header.lHandle))) {
                pReport->lHeaders++;
                pReport->lScatterConverted++;
                if (pReport->lObjectsScatter)
                    pReport->lObjectsScatter--;
                continue;
            }
            if (Out.bFailed) {
                bFailed = true;
                break;
            }
        }
        bool bRigid = false, bWeighted = false;
        TPcArray<uint32> HeaderObjects;
        const uint8 *pTable = Pc.Block(Header.lObjectTable);
        for (uint32 j = 0; j != Header.lNumObjects; j++) {
            uint32 o = Read32(pTable + 4 * j);
            if (o >= Pc.lNumHandles || ObjectIndex[o] < 0)
                continue;
            uint32 lIndex = static_cast<uint32>(ObjectIndex[o]);
            HeaderObjects.Push(lIndex);
            for (uint32 s = 0; s != NrSubs[lIndex]; s++) {
                Chain.Push(FirstSub[lIndex] + s);
                ChainSlots.Push(j);
            }
            if (Objects[lIndex]->lSubType == PC_SUBTYPE_RIGID)
                bRigid = true;
            if (Objects[lIndex]->lSubType == PC_SUBTYPE_WEIGHTED)
                bWeighted = true;
        }
        SBoneData Bones;
        bool bHasBones = (Header.lPropertyFlags & PROPERTY_HAS_BONES) && ReadBoneData(Pc, Header.lPropertyData, &Bones);
        if (bWeighted && !bHasBones) {
            // Weighted meshes without bones cannot be drawn; keep the header drawable.
            Chain.Clear();
            ChainSlots.Clear();
            bWeighted = false;
        }
        if (!bHasBones)
            bRigid = false;
        if (bWeighted)
            bRigid = false;
        pReport->lHeaders++;
        // Handles: chain element i>0 goes to its object's handle when that is
        // the object's first sub-prim and the handle is still free, else new.
        TPcArray<uint32> Handles;
        for (uint32 c = 0; c != Chain.n; c++) {
            const SSubPrim &Sub = Subs[Chain[c]];
            uint32 lObj = Sub.lObject;
            uint32 h = 0;
            bool bFirstOfObject = Chain[c] == FirstSub[lObj];
            if (bFirstOfObject && !ObjectPlaced[lObj]) {
                h = Objects[lObj]->lHandle;
                ObjectPlaced[lObj] = 1;
            } else {
                h = Out.NewHandle();
            }
            Handles.Push(h);
            if (h) {
                while (SubHandle.n <= Chain[c])
                    SubHandle.Push(0);
                if (!SubHandle[Chain[c]])
                    SubHandle[Chain[c]] = h;
            }
        }
        if (Out.bFailed) {
            bFailed = true;
            break;
        }
        // Root temp header with the header's bounds (bones: SPrimHeaderStripBones).
        SBounds Bounds = Header.Bounds;
        bool bMirrorChain = !bHasBones && MirrorChain(Subs, Chain, Bounds);
        // A rigid or skinned chain gets a bone temp header, which has no mirror
        // fields (ZOldDrawIdListMirror::SetViewEntry reads past it), so its
        // records lose the mirror bit MakePcStripFx gave them.
        for (uint32 c = 0; bHasBones && c != Chain.n; c++) {
            uint8 *r = Subs[Chain[c]].aRecord;
            const uint16 lType = Read16(r + 2);
            if ((lType == PRIMTYPE_STRIPS || lType == PRIMTYPE_BONE_STRIPS) && (Read32(r + 0x10) & DRAWMODE_MIRROR_MASK)) {
                Write32(r + 0x10, Read32(r + 0x10) & ~static_cast<uint32>(DRAWMODE_MIRROR_MASK));
                pReport->lMirrorsDropped++;
            }
        }
        uint32 lRootTemp = bHasBones && (bRigid || bWeighted) ? AddTempHeader(Out, Bounds, Bones.aNumBonesUsedLOD, Bones.lBoneConstraintsHeader)
            : bMirrorChain                                    ? AddMirrorTempHeader(Out, Bounds)
                                                              : AddTempHeader(Out, Bounds, 0, 0);
        if (bMirrorChain)
            pReport->lMirrors++;
        // The records that name lRootTemp; a chain with none (a shadow or water
        // root alone) frees it below.
        uint32 lRootTempRefs = 0;
        // Records.
        for (uint32 c = 0; c != Chain.n; c++) {
            SSubPrim &Sub = Subs[Chain[c]];
            uint8 *r = Sub.aRecord;
            Write32(r + 0x08, c + 1 < Chain.n ? Handles[c + 1] : 0);
            if (bWeighted && IsBoneRecord(Sub)) {
                PutBoneFields(r, Bones);
            } else if (Read16(r + 2) != PRIMTYPE_SHADOW_MESH && Read16(r + 2) != PRIMTYPE_WATER_PATCH) {
                Write32(r + 0x18, lRootTemp);
                lRootTempRefs++;
            }
            Out.Set(Handles[c], r, Sub.lRecordSize, 1);
            SetPrimMaterialDesc(Handles[c], Materials, Objects[Sub.lObject]->lMaterialId);
            SetPrimPcObject(Handles[c], ChainSlots[c]);
            pReport->lSubPrims++;
        }
        // The variant array of a skinned chain whose objects carry several variant ids.
        uint32 lVariantArray = 0, lNumVariants = 0;
        if (bWeighted) {
            uint32 lMaxVariant = 0, lDistinct = 0;
            uint8 aSeen[256];
            memset(aSeen, 0, sizeof(aSeen));
            for (uint32 c = 0; c != Chain.n; c++) {
                uint8 v = Objects[Subs[Chain[c]].lObject]->lVariantId;
                if (v && !aSeen[v]) {
                    aSeen[v] = 1;
                    lDistinct++;
                }
                if (v > lMaxVariant)
                    lMaxVariant = v;
            }
            if (lDistinct > 1) {
                lNumVariants = lMaxVariant + 1;
                SPcBytes Array;
                for (uint32 v = 0; v != lNumVariants; v++) {
                    SPcBytes List;
                    uint32 lCount = 0;
                    for (uint32 c = 0; v && c != Chain.n; c++) {
                        const SSubPrim &Sub = Subs[Chain[c]];
                        if (Objects[Sub.lObject]->lVariantId != v)
                            continue;
                        uint8 aVariant[0x20];
                        memcpy(aVariant, Sub.aRecord, 0x1c);
                        Write16(aVariant + 2, 5);               // PRIMTYPE_BONE_VARIANT
                        Write32(aVariant + 0x08, 0);
                        Write32(aVariant + 0x1c, Handles[c]);
                        Out.AddRef(Handles[c]);
                        List.Put(aVariant, 0x20);
                        lCount++;
                    }
                    uint32 lList = lCount ? Out.Add(List) : 0;
                    Array.U32(lCount);
                    Array.U32(lList);
                }
                lVariantArray = Out.Add(Array);
                pReport->lVariantArrays++;
            }
        }
        // The root.
        SSubPrim Root;
        if (bRigid) {
            memset(Root.aRecord, 0, sizeof(Root.aRecord));
            Root.aRecord[0] = DD_RGB;
            Root.aRecord[1] = PS2_PACK_RIGID;
            Write16(Root.aRecord + 2, PRIMTYPE_BONE_STRIPS);
            Write32(Root.aRecord + 0x08, Chain.n ? Handles[0] : 0);
            Root.aRecord[0x0c] = 0xff;
            if (Chain.n) {
                memcpy(Root.aRecord + 0x10, Subs[Chain[0]].aRecord + 0x10, 8);  // draw mode, diffuse colour
            }
            Write32(Root.aRecord + 0x18, lRootTemp);
            lRootTempRefs++;
            PutBoneFields(Root.aRecord, Bones);
            Root.lRecordSize = 0x90;
        } else if (Chain.n) {
            Root = Subs[Chain[0]];
            Write32(Root.aRecord + 0x08, Chain.n > 1 ? Handles[1] : 0);
            if (Read16(Root.aRecord + 2) == PRIMTYPE_WATER_PATCH)
                Out.AddRef(Read32(Root.aRecord + 0x18));
            else if (Read16(Root.aRecord + 2) != PRIMTYPE_SHADOW_MESH) {
                Write32(Root.aRecord + 0x18, lRootTemp);
                lRootTempRefs++;
            }
            // The root shares the first sub-prim's streams. A shadow record
            // holds its triangle count and lerp flag at 0x38 and 0x3c, no
            // handles; its streams are counted below.
            const uint8 *r = Root.aRecord;
            static const uint32 s_aStreams[] = { 0x20, 0x24, 0x28, 0x2c, 0x38, 0x3c };
            for (uint32 i = 0; Read16(r + 2) != PRIMTYPE_SHADOW_MESH && i != sizeof(s_aStreams) / sizeof(s_aStreams[0]); i++)
                Out.AddRef(Read32(r + s_aStreams[i]) & 0x7fffffff);
            if (IsBoneRecord(Root)) {
                Out.AddRef(Read32(r + 0x68));
                Out.AddRef(Read32(r + 0x6c));
            }
            if (Read16(r + 2) == PRIMTYPE_SHADOW_MESH) {
                Out.AddRef(Read32(r + 0x18));
                Out.AddRef(Read32(r + 0x5c));
            }
            if (Read16(r + 2) == PRIMTYPE_STRIPS_DOT3) {
                Out.AddRef(Read32(r + 0x48));
                Out.AddRef(Read32(r + 0x4c) & 0x7fffffff);
            }
        } else {
            MakePlaceholder(&Root, Bounds);
            Write32(Root.aRecord + 0x18, lRootTemp);
            lRootTempRefs++;
            pReport->lPlaceholders++;
        }
        // A water root has no collision tree (the PC trees of water headers
        // are empty, and the PS2 water records have none).
        if (Read16(Root.aRecord + 2) == PRIMTYPE_WATER_PATCH)
            Write32(Root.aRecord + 0x30, 0);
        else if (Read16(Root.aRecord + 2) != PRIMTYPE_SHADOW_MESH)
            Write32(Root.aRecord + 0x30, Header.lColiId);
        if (bWeighted) {
            Root.aRecord[0x4c] = static_cast<uint8>(lNumVariants);
            Write32(Root.aRecord + 0x78, lVariantArray);
        }
        if (lRootTemp && !lRootTempRefs) {
            Out.Release(lRootTemp);
            Out.FreeHandles.Push(lRootTemp);
        } else if (Out.Blocks[lRootTemp].lRefs) {
            Out.Blocks[lRootTemp].lRefs = lRootTempRefs;
        }
        Out.Set(Header.lHandle, Root.aRecord, Root.lRecordSize, Pc.Refs(Header.lHandle));
        if (Chain.n)
            SetPrimMaterialDesc(Header.lHandle, Materials, Objects[Subs[Chain[0]].lObject]->lMaterialId);
        // The root is the first sub-prim, except a rigid chain's bone header.
        if (Chain.n && !bRigid)
            SetPrimPcObject(Header.lHandle, ChainSlots[0]);
        if (Out.bFailed)
            bFailed = true;
    }
    // Objects outside any header (or not yet placed) keep a standalone record at their handle.
    for (uint32 i = 0; i != Objects.n && !bFailed; i++) {
        if (ObjectPlaced[i])
            continue;
        if (!NrSubs[i]) {
            // Nothing converted: a hidden placeholder keeps the handle a prim.
            SSubPrim Sub;
            SBounds B;
            B.Reset();
            for (uint32 v = 0; v != Objects[i]->Vertices.n; v++)
                B.Add(Objects[i]->Vertices[v].p);
            MakePlaceholder(&Sub, B);
            Write32(Sub.aRecord + 0x18, AddTempHeader(Out, B, 0, 0));
            Out.Set(Objects[i]->lHandle, Sub.aRecord, Sub.lRecordSize, Pc.Refs(Objects[i]->lHandle));
            continue;
        }
        SSubPrim &Sub = Subs[FirstSub[i]];
        Write32(Sub.aRecord + 0x08, 0);
        if (Sub.lRecordSize == 0x50 || Sub.lRecordSize == PCMATFX_STRIPS_OFFSET + sizeof(SPcMaterialExtension) ||
            Read16(Sub.aRecord + 2) == PRIMTYPE_STRIPS_DOT3 || (IsBoneRecord(Sub) && Read32(Sub.aRecord + 0x18) == 0))
            Write32(Sub.aRecord + 0x18, AddTempHeader(Out, Sub.Bounds, 0, 0));
        Out.Set(Objects[i]->lHandle, Sub.aRecord, Sub.lRecordSize, Pc.Refs(Objects[i]->lHandle));
        SetPrimMaterialDesc(Objects[i]->lHandle, Materials, Objects[i]->lMaterialId);
        ObjectPlaced[i] = 1;
        while (SubHandle.n <= FirstSub[i])
            SubHandle.Push(0);
        if (!SubHandle[FirstSub[i]])
            SubHandle[FirstSub[i]] = Objects[i]->lHandle;
    }
    // PC objects that were not converted (static shadows, unknown kinds) must
    // not be read as PS2 records: they become hidden placeholders.
    for (uint32 h = 1; h != Pc.lNumHandles && !bFailed; h++) {
        if (Out.Blocks[h].pOwn || !Out.Blocks[h].pSrc || Pc.Type(h) != PRIMTYPE_OBJECT || ObjectIndex[h] >= 0)
            continue;
        SSubPrim Sub;
        SBounds B;
        B.Reset();
        MakePlaceholder(&Sub, B);
        Write32(Sub.aRecord + 0x18, AddTempHeader(Out, B, 0, 0));
        Out.Set(h, Sub.aRecord, Sub.lRecordSize, Pc.Refs(h));
    }
    // Lights and particle sprite arrays.
    for (uint32 h = 1; h != Pc.lNumHandles && !bFailed; h++) {
        if (Out.Blocks[h].pOwn || !Out.Blocks[h].pSrc)
            continue;
        uint16 lType = Pc.Type(h);
        const uint8 *p = Pc.Block(h);
        uint32 lSize = Pc.Size(h);
        if (lType == PRIMTYPE_LIGHT && p[1] == 0 && p[0] == 0 && (lSize == 0x30 || lSize == 0x40 || lSize == 0x50)) {
            if (ConvertLight(Out, Pc, h))
                pReport->lLights++;
        } else if (lType == PRIMTYPE_SPRITES_ARRAY && lSize == 0x20 && p[0] == 0 && p[1] == 0) {
            uint32 lSpriteType = Read32(p + 0x0c);
            if (lSpriteType >= 1 && lSpriteType <= 7) {
                uint8 a[0x20];
                memcpy(a, p, 0x20);
                a[0] = PRIMDEST_CUSTOM | DD_RGB;
                Out.Set(h, a, 0x20, Pc.Refs(h));
                pReport->lSprites++;
            }
        }
    }
    // Freed handles nobody reused stay empty (reference count 0).
    pReport->lHandlesFreed = Out.FreeHandles.n;
    pReport->lLengthBlocks = Out.LengthBlocks.n;
    pReport->lLengthsShared = Out.lLengthsShared;
    pReport->lHandlesReused = Out.lReused;
    if (pMap && !bFailed && !Out.bFailed) {
        pMap->lNumPcHandles = Pc.lNumHandles;
        pMap->pFirst = static_cast<uint32 *>(calloc(Pc.lNumHandles, 4));
        pMap->pCount = static_cast<uint32 *>(calloc(Pc.lNumHandles, 4));
        pMap->pHandles = static_cast<uint32 *>(calloc(Subs.n + 1, 4));
        pMap->pHeaders = static_cast<uint32 *>(calloc(Headers.n + 1, 4));
        if (!pMap->pFirst || !pMap->pCount || !pMap->pHandles || !pMap->pHeaders) {
            bFailed = true;
        } else {
            for (uint32 i = 0; i != Objects.n; i++) {
                uint32 h = Objects[i]->lHandle;
                pMap->pFirst[h] = pMap->lNumHandles;
                for (uint32 k = 0; k != NrSubs[i]; k++) {
                    uint32 lSub = FirstSub[i] + k;
                    if (lSub < SubHandle.n && SubHandle[lSub])
                        pMap->pHandles[pMap->lNumHandles++] = SubHandle[lSub];
                }
                pMap->pCount[h] = pMap->lNumHandles - pMap->pFirst[h];
            }
            for (uint32 i = 0; i != Headers.n; i++)
                pMap->pHeaders[pMap->lNumHeaders++] = Headers[i].lHandle;
        }
    }
    for (uint32 i = 0; i != Objects.n; i++)
        DeleteObject(Objects[i]);
    PcFreeMaterials(&Materials);
    if (bFailed || Out.bFailed) {
        SetError(pReport, "the converted prims need more handles than the engine's table holds");
        return false;
    }
    pReport->lHandlesOut = Out.Blocks.n;
    if (!Out.Write(ppOut, plOut)) {
        SetError(pReport, "out of memory writing the prim buffer");
        return false;
    }
    pReport->lBytesOut = static_cast<uint32>(*plOut);
    return true;
}

// Dot3 sub-prims take a handle each for their tangent frames, and the larger
// mission scenes are close to the handle table's size (M06 does not fit with
// every bump-mapped object as dot3). A scene that does not fit is converted
// again with dot3 kept for the larger objects only, then without dot3. The
// prim and collision converters both call this, so they reach the same buffer.
bool PcConvertPrimsMapped(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pPrp, size_t lPrpSize,
    uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport, SPcPrimsObjectMap *pMap)
{
    SPcPrimsReport LocalReport;
    if (!pReport)
        pReport = &LocalReport;
    static const uint32 s_aDot3MinTriangles[] = { 0, 32, 128, 512, 0xffffffff };
    for (uint32 i = 0; i != sizeof(s_aDot3MinTriangles) / sizeof(s_aDot3MinTriangles[0]); i++) {
        if (ConvertPrimsOnce(pPrm, lPrmSize, pMat, lMatSize, pPrp, lPrpSize, ppOut, plOut, pReport, pMap, s_aDot3MinTriangles[i]))
            return true;
        if (pMap)
            PcFreePrimsObjectMap(pMap);
        if (!pReport->lDot3SubPrims)
            return false;               // no dot3 to drop: the failure has another cause
    }
    return false;
}

bool PcConvertPrims(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pOct, size_t lOctSize,
    const uint8 *pPrp, size_t lPrpSize, uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport)
{
    SPcPrimsReport LocalReport;
    if (!pReport)
        pReport = &LocalReport;
    if (!pOct)
        return PcConvertPrimsMapped(pPrm, lPrmSize, pMat, lMatSize, pPrp, lPrpSize, ppOut, plOut, pReport, 0);
    SPcPrimsObjectMap Map;
    if (!PcConvertPrimsMapped(pPrm, lPrmSize, pMat, lMatSize, pPrp, lPrpSize, ppOut, plOut, pReport, &Map))
        return false;
    // The roots' lColiId must name the rebuilt collision trees.
    SPcCollisionReport ColiReport;
    uint8 *pNewOct = 0;
    size_t lNewOct = 0;
    bool bOk = PcRebuildCollision(pOct, lOctSize, *ppOut, *plOut, &Map, &pNewOct, &lNewOct, true, &ColiReport);
    free(pNewOct);
    PcFreePrimsObjectMap(&Map);
    if (!bOk) {
        char szError[160];
        PcPrefixError(szError, sizeof(szError), "collision", ColiReport.szError);
        SetError(pReport, szError);
        free(*ppOut);
        *ppOut = 0;
        *plOut = 0;
        return false;
    }
    return true;
}

bool PcConvertPrims(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pOct, size_t lOctSize,
    uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport)
{
    return PcConvertPrims(pPrm, lPrmSize, pMat, lMatSize, pOct, lOctSize, 0, 0, ppOut, plOut, pReport);
}

uint32 PcPrimMaterialDescription(uint32 lPrim)
{
    return lPrim < 0xa000 ? static_cast<uint32>(s_alPrimMaterialDesc[lPrim]) : 0;
}

int32 PcPrimPcObject(uint32 lPrim)
{
    return lPrim < 0xa000 ? static_cast<int32>(s_alPrimPcObject[lPrim]) - 1 : -1;
}

// ---------------------------------------------------------------------------
// The PC character levels of detail in a PS2 buffer (pcmodels.h)

namespace {

const uint32 PS2_BONE_RECORD = 0x90;
const uint32 VARIANT_RECORD = 0x20;
const uint32 BONE_DEFINITION = 0x40;        // a bone definition: parent index at 0x0c, name at 0x1c
const uint32 BONE_DEFINITION_PARENT = 0x0c;
const uint32 BONE_DEFINITION_NAME = 0x1c;
const uint32 BONE_NAME_BYTES = 0x22;        // to the definition's last two bytes
const uint32 GLOBAL_BONE = 0x30;            // one 3x4 matrix per bone
const uint32 PC_WEIGHTED_STRIDE = 0x34;
const float BIND_POSE_TOLERANCE = 1e-3f;
const float VERTEX_TOLERANCE = 0.05f;       // PS2 positions are quantised to about 0.006 units
const float VERTEX_CELL = 10.0f;            // spatial hash cells of 0.1 units
const float SLOT_TIE = 0.02f;               // vote shares this close to the best are ambiguous
const float GEOMETRY_MIN_SHARE = 0.75f;     // a LOD 0 object placed by geometry lies on a LOD 1 material
const uint32 MAX_GROUPS = 64;
const uint32 MAX_SLOT_CANDIDATES = 7;
const uint32 MAX_BACKTRACK_SLOTS = 16;
const uint32 MAX_ACTIVE_PRIMS = 255;        // ZOldDrawBase::GeomCreate keeps 256 active prims per geom

inline int32 Cell(float f)
{
    return static_cast<int32>(floorf(f * VERTEX_CELL));
}

// Points with a group each, hashed by cell, to count which groups a set of
// points lies on.
struct SPointSet {
    TPcArray<float> Points;
    TPcArray<uint32> Group;
    TPcArray<int32> Heads;
    TPcArray<int32> Next;
    uint32 lGroups;

    SPointSet() : lGroups(0) {}

    static uint32 Hash(int32 x, int32 y, int32 z)
    {
        return static_cast<uint32>(x) * 0x9e3779b1u ^ static_cast<uint32>(y) * 0x85ebca77u ^ static_cast<uint32>(z) * 0xc2b2ae3du;
    }

    bool Add(const float *p, uint32 lGroup)
    {
        if (!Points.Push(p[0]) || !Points.Push(p[1]) || !Points.Push(p[2]) || !Group.Push(lGroup))
            return false;
        if (lGroup + 1 > lGroups)
            lGroups = lGroup + 1;
        return true;
    }

    bool Build()
    {
        uint32 n = Group.n;
        uint32 lSlots = 64;
        while (lSlots < n * 2)
            lSlots *= 2;
        if (!Heads.Resize(lSlots) || !Next.Resize(n ? n : 1))
            return false;
        for (uint32 i = 0; i != lSlots; i++)
            Heads[i] = -1;
        for (uint32 i = 0; i != n; i++) {
            const float *p = Points.p + 3 * i;
            uint32 s = Hash(Cell(p[0]), Cell(p[1]), Cell(p[2])) & (lSlots - 1);
            Next[i] = Heads[s];
            Heads[s] = static_cast<int32>(i);
        }
        return true;
    }

    // The share of the query points that lie on each group (pShares has
    // MAX_GROUPS entries).
    void Votes(const float *pQuery, uint32 lCount, float *pShares) const
    {
        uint32 aCounts[MAX_GROUPS];
        memset(aCounts, 0, sizeof(aCounts));
        for (uint32 g = 0; g != MAX_GROUPS; g++)
            pShares[g] = 0.0f;
        if (!lCount || !Heads.n)
            return;
        uint32 lMask = Heads.n - 1;
        uint8 aSeen[MAX_GROUPS];
        for (uint32 q = 0; q != lCount; q++) {
            const float *p = pQuery + 3 * q;
            memset(aSeen, 0, sizeof(aSeen));
            int32 cx = Cell(p[0]), cy = Cell(p[1]), cz = Cell(p[2]);
            for (int32 dx = -1; dx <= 1; dx++) {
                for (int32 dy = -1; dy <= 1; dy++) {
                    for (int32 dz = -1; dz <= 1; dz++) {
                        for (int32 i = Heads[Hash(cx + dx, cy + dy, cz + dz) & lMask]; i >= 0; i = Next[i]) {
                            const float *t = Points.p + 3 * i;
                            uint32 g = Group[i];
                            if (g < MAX_GROUPS && !aSeen[g] && fabsf(t[0] - p[0]) <= VERTEX_TOLERANCE && fabsf(t[1] - p[1]) <= VERTEX_TOLERANCE &&
                                fabsf(t[2] - p[2]) <= VERTEX_TOLERANCE) {
                                aSeen[g] = 1;
                                aCounts[g]++;
                            }
                        }
                    }
                }
            }
        }
        for (uint32 g = 0; g != MAX_GROUPS; g++)
            pShares[g] = static_cast<float>(aCounts[g]) / static_cast<float>(lCount);
    }
};

// A PS2 bone strips sub-prim: its triangles and positions (bind pose).
struct SPs2Piece {
    uint32 lHandle;
    uint32 lTriangles;
    uint32 lFirstPoint;     // into SMerge::Ps2Points, three floats each
    uint32 lNrPoints;
};

// A weighted PC mesh object of a skinned header.
struct SPcPart {
    uint32 lHandle;
    uint8 lLODMask;
    uint8 lVariantId;
    uint16 lMaterialId;
    uint32 lDrawMode;
    uint32 lTriangles;      // index count / 3
    uint32 lVertexBuffer;
    uint32 lIndexBuffer;
    uint32 lFirstPoint;     // into SMerge::PcPoints
    uint32 lNrPoints;
};

// A record a PS2 chain or variant list draws.
struct SItem {
    uint32 lPrim;           // the sub-prim (bone strips record)
    uint32 lList;           // the variant list holding the record, 0 for the chain record
    uint32 lIndex;          // record index in the list
    uint8 lMask;            // the record's LOD mask
    int32 lPiece;
    int32 lGroup;           // the PC LOD 1 material it draws, -1 if none
};

// A PC LOD 1 material of one variant.
struct SGroup {
    uint16 lMaterialId;
    uint32 lTriangles;      // PC triangles
    bool bLod0;             // its objects keep LOD bit 0 (a mesh shared by both levels)
    bool bMixed;
    int32 lBestItem;        // the item with the most triangles on it: the draw setup source
    uint32 lBestTriangles;
};

// A LOD 0 object to add and the item whose setup it takes.
struct SAddition {
    uint32 lPart;
    int32 lSourceItem;
    uint32 lVariantSet;
};

// One variant's records; the chain for a character without variants.
struct SVariantSet {
    uint32 lVariantId;
    uint32 lList;           // variant list handle (0: the chain)
    uint32 lFirstItem;      // into SMerge::Items
    uint32 lNrItems;
    uint32 lLod0Ps2;        // LOD 0 triangles before
    uint32 lLod0Pc;         // and after
    bool bAdds;
};

struct SMerge {
    SPcBuffer Ps2;
    SPcBuffer Pc;
    SPcMaterials Materials;
    TPcArray<int32> PieceOf;          // PS2 handle -> piece, -1 not decoded, -2 not decodable
    TPcArray<SPs2Piece> Pieces;
    TPcArray<float> Ps2Points;
    TPcArray<float> PcPoints;
    TPcArray<SItem> Items;
    TPcArray<SVariantSet> Sets;
    TPcArray<SGroup> Groups;
    TPcArray<SAddition> Additions;
    PcModelsLogFn pfnLog;
    void *pLogContext;

    SMerge() : pfnLog(0), pLogContext(0) { memset(&Materials, 0, sizeof(Materials)); }
    ~SMerge() { PcFreeMaterials(&Materials); }

    void Log(const char *pszLine) const
    {
        if (pfnLog)
            pfnLog(pLogContext, pszLine);
    }
};

bool IsBoneStrips(const SPcBuffer &B, uint32 h)
{
    const uint8 *r = B.Get(h, PS2_BONE_RECORD);
    return r && Read16(r + 2) == PRIMTYPE_BONE_STRIPS && r[1] == PS2_PACK_WEIGHTED;
}

// Decodes the positions and triangle count of a PS2 bone strips sub-prim
// (prm.md "Data layout"); -1 when it does not decode.
int32 Ps2Piece(SMerge &M, uint32 h)
{
    if (h >= M.PieceOf.n)
        return -1;
    if (M.PieceOf[h] != -1)
        return M.PieceOf[h] >= 0 ? M.PieceOf[h] : -1;
    M.PieceOf[h] = -2;
    const uint8 *r = M.Ps2.Get(h, PS2_BONE_RECORD);
    if (!r)
        return -1;
    uint32 lNrChunks = r[0x43];
    const uint8 *pChunks = M.Ps2.Get(Read32(r + 0x3c), lNrChunks * 0x24);
    uint32 lStream = Read32(r + 0x20);
    const uint8 *pStream = M.Ps2.Get(lStream, 0);
    if (lNrChunks && (!pChunks || !pStream))
        return -1;
    uint32 lStreamSize = M.Ps2.Size(lStream);
    SPs2Piece Piece;
    Piece.lHandle = h;
    Piece.lTriangles = 0;
    Piece.lFirstPoint = M.Ps2Points.n / 3;
    uint32 lOffset = 0;
    uint32 lFirstFloat = M.Ps2Points.n;
    for (uint32 c = 0; c != lNrChunks; c++) {
        const uint8 *k = pChunks + 0x24 * c;
        uint32 lQuads = k[0];
        uint32 lStrips = k[2];
        uint32 lElems = k[3];
        float fScale = ReadF(k + 8);
        const uint8 *pLengths = M.Ps2.Get(Read32(k + 4), lStrips);
        if (lOffset + 32 > lStreamSize || lOffset + lQuads * 16 > lStreamSize || (lStrips && !pLengths)) {
            M.Ps2Points.n = lFirstFloat;
            return -1;
        }
        const uint8 *pPacket = pStream + lOffset;
        bool b16 = (Read32(pPacket + 28) >> 24) == 0x6d;
        if (32 + lElems * (b16 ? 8 : 4) > lQuads * 16) {
            M.Ps2Points.n = lFirstFloat;
            return -1;
        }
        int32 aRun[3] = { static_cast<int32>(Read32(pPacket)), static_cast<int32>(Read32(pPacket + 4)), static_cast<int32>(Read32(pPacket + 8)) };
        for (uint32 e = 0; e != lElems; e++) {
            for (uint32 i = 0; i != 3; i++) {
                int32 d = b16 ? static_cast<int16>(Read16(pPacket + 32 + 8 * e + 2 * i)) : static_cast<int8>(pPacket[32 + 4 * e + i]);
                aRun[i] += d;
                if (!M.Ps2Points.Push(static_cast<float>(aRun[i]) * fScale))
                    return -1;
            }
        }
        for (uint32 s = 0; s != lStrips; s++)
            Piece.lTriangles += pLengths[s] > 2 ? pLengths[s] - 2u : 0u;
        lOffset += lQuads * 16;
    }
    Piece.lNrPoints = M.Ps2Points.n / 3 - Piece.lFirstPoint;
    if (!M.Pieces.Push(Piece))
        return -1;
    M.PieceOf[h] = static_cast<int32>(M.Pieces.n - 1);
    return M.PieceOf[h];
}

// The weighted objects of a PC skinned header, with their positions.
bool ReadPcParts(SMerge &M, const SHeader &Header, TPcArray<SPcPart> &Parts)
{
    const uint8 *pTable = M.Pc.Block(Header.lObjectTable);
    for (uint32 i = 0; i != Header.lNumObjects; i++) {
        uint32 o = Read32(pTable + 4 * i);
        const uint8 *p = M.Pc.Get(o, 0x40);
        if (!p || Read16(p + 2) != PRIMTYPE_OBJECT || p[0x0c] != PC_SUBTYPE_WEIGHTED)
            continue;
        const uint8 *pList = M.Pc.Get(Read32(p + 0x28), 4);
        const uint8 *pMesh = pList ? M.Pc.Get(Read32(pList), 16) : 0;
        if (!pMesh)
            return false;
        SPcPart Part;
        Part.lHandle = o;
        Part.lLODMask = p[0x0e];
        Part.lVariantId = p[0x0f];
        Part.lMaterialId = Read16(p + 0x12);
        Part.lDrawMode = Read32(p + 0x1c);
        uint32 lVertices = Read32(pMesh);
        Part.lVertexBuffer = Read32(pMesh + 4);
        Part.lIndexBuffer = Read32(pMesh + 12);
        const uint8 *pIndices = M.Pc.Get(Part.lIndexBuffer, 4);
        const uint8 *pV = lVertices <= 0x10000 ? M.Pc.Get(Part.lVertexBuffer, lVertices * PC_WEIGHTED_STRIDE) : 0;
        if (!pIndices || !pV || !lVertices || RoundUp16(lVertices * PC_WEIGHTED_STRIDE) != M.Pc.Size(Part.lVertexBuffer))
            return false;
        Part.lTriangles = Read16(pIndices + 2) / 3u;
        Part.lFirstPoint = M.PcPoints.n / 3;
        Part.lNrPoints = lVertices;
        for (uint32 v = 0; v != lVertices; v++) {
            for (uint32 k = 0; k != 3; k++) {
                if (!M.PcPoints.Push(ReadF(pV + PC_WEIGHTED_STRIDE * v + 4 * k)))
                    return false;
            }
        }
        if (!Parts.Push(Part))
            return false;
    }
    return true;
}

bool SameBoneName(const uint8 *a, const uint8 *b)
{
    for (uint32 i = 0; i != BONE_NAME_BYTES; i++) {
        if (a[i] != b[i])
            return false;
        if (!a[i])
            return true;
    }
    return true;
}

// PC bone index -> PS2 bone index by name. Every PS2 bone must be on the PC
// with the same bind pose; a PC bone the PS2 lacks takes its nearest ancestor
// the PS2 has. lUsable is the PS2's LOD 0 bone count: bones past it are not
// updated at LOD 0, so they also go to an ancestor.
bool MapBones(const SMerge &M, const uint8 *pPs2Root, const SBoneData &PcBones, uint32 lUsable, TPcArray<uint32> &Map)
{
    uint32 lPs2Bones = Read16(pPs2Root + 0x48);
    const uint8 *pPs2Defs = M.Ps2.Get(Read32(pPs2Root + 0x70), lPs2Bones * BONE_DEFINITION);
    const uint8 *pPs2Global = M.Ps2.Get(Read32(pPs2Root + 0x58), lPs2Bones * GLOBAL_BONE);
    const uint8 *pPcDefs = M.Pc.Get(PcBones.lBoneDefinitions, PcBones.lNumBones * BONE_DEFINITION);
    const uint8 *pPcGlobal = M.Pc.Get(PcBones.lGlobalBones, PcBones.lNumBones * GLOBAL_BONE);
    if (!lPs2Bones || !pPs2Defs || !pPs2Global || !pPcDefs || !pPcGlobal || PcBones.lNumBones < lPs2Bones ||
        lPs2Bones * 10 < PcBones.lNumBones * 9)
        return false;
    if (!Map.Resize(PcBones.lNumBones))
        return false;
    uint32 lFound = 0;
    for (uint32 j = 0; j != PcBones.lNumBones; j++) {
        Map[j] = ~0u;
        const uint8 *pName = pPcDefs + BONE_DEFINITION * j + BONE_DEFINITION_NAME;
        for (uint32 i = 0; i != lPs2Bones; i++) {
            if (!SameBoneName(pName, pPs2Defs + BONE_DEFINITION * i + BONE_DEFINITION_NAME))
                continue;
            for (uint32 k = 0; k != 12; k++) {
                if (fabsf(ReadF(pPs2Global + GLOBAL_BONE * i + 4 * k) - ReadF(pPcGlobal + GLOBAL_BONE * j + 4 * k)) > BIND_POSE_TOLERANCE)
                    return false;
            }
            Map[j] = i;
            lFound++;
            break;
        }
    }
    if (lFound != lPs2Bones)
        return false;
    TPcArray<uint32> Mapped;
    if (!Mapped.Resize(PcBones.lNumBones))
        return false;
    for (uint32 j = 0; j != PcBones.lNumBones; j++) {
        // Up the PC parents to a bone the PS2 has.
        uint32 b = j;
        for (uint32 lDepth = 0; Map[b] == ~0u && lDepth != PcBones.lNumBones; lDepth++) {
            int32 lParent = static_cast<int32>(Read32(pPcDefs + BONE_DEFINITION * b + BONE_DEFINITION_PARENT));
            if (lParent < 0 || static_cast<uint32>(lParent) >= PcBones.lNumBones)
                return false;
            b = static_cast<uint32>(lParent);
        }
        if (Map[b] == ~0u)
            return false;
        // And up the PS2 parents to one the PS2 updates at LOD 0.
        uint32 i = Map[b];
        for (uint32 lDepth = 0; i >= lUsable && lDepth != lPs2Bones; lDepth++) {
            int32 lParent = static_cast<int32>(Read32(pPs2Defs + BONE_DEFINITION * i + BONE_DEFINITION_PARENT));
            if (lParent < 0 || static_cast<uint32>(lParent) >= lPs2Bones)
                return false;
            i = static_cast<uint32>(lParent);
        }
        if (i >= lUsable)
            return false;
        Mapped[j] = i;
    }
    for (uint32 j = 0; j != PcBones.lNumBones; j++)
        Map[j] = Mapped[j];
    return true;
}

// Places the PS2 LOD 1 records of one variant on the PC LOD 1 materials.
// Records are grouped by their sub-prim's material slot (lVariantId), each
// slot goes to the material it lies on, and every material must get exactly
// its triangles.
bool PlaceSlots(SMerge &M, SVariantSet &Set, uint32 lFirstGroup, const SPointSet &Points, char *pszWhy, size_t lWhy)
{
    uint32 lGroups = M.Groups.n - lFirstGroup;
    TPcArray<uint32> SlotKeys;
    TPcArray<int32> ItemSlot;
    if (!ItemSlot.Resize(Set.lNrItems))
        return false;
    for (uint32 i = 0; i != Set.lNrItems; i++) {
        const SItem &It = M.Items[Set.lFirstItem + i];
        ItemSlot[i] = -1;
        if (!(It.lMask & 2))
            continue;
        uint32 lKey = Read16(M.Ps2.Block(It.lPrim) + 0x0e);
        uint32 s = 0;
        while (s != SlotKeys.n && SlotKeys[s] != lKey)
            s++;
        if (s == SlotKeys.n && !SlotKeys.Push(lKey))
            return false;
        ItemSlot[i] = static_cast<int32>(s);
    }
    uint32 lSlots = SlotKeys.n;
    TPcArray<uint32> SlotTriangles;
    TPcArray<uint32> Candidates;      // per slot: groups, best first, ~0u ends
    const uint32 lStride = MAX_SLOT_CANDIDATES + 1;
    if (!SlotTriangles.Resize(lSlots) || !Candidates.Resize(lSlots * lStride))
        return false;
    float aShares[MAX_GROUPS];
    TPcArray<float> Query;
    for (uint32 s = 0; s != lSlots; s++) {
        Query.Clear();
        SlotTriangles[s] = 0;
        for (uint32 i = 0; i != Set.lNrItems; i++) {
            if (ItemSlot[i] != static_cast<int32>(s))
                continue;
            const SPs2Piece &P = M.Pieces[M.Items[Set.lFirstItem + i].lPiece];
            SlotTriangles[s] += P.lTriangles;
            for (uint32 k = 0; k != P.lNrPoints * 3; k++)
                Query.Push(M.Ps2Points[3 * P.lFirstPoint + k]);
        }
        Points.Votes(Query.p, Query.n / 3, aShares);
        float fTop = 0.0f;
        for (uint32 g = 0; g != lGroups; g++)
            fTop = aShares[g] > fTop ? aShares[g] : fTop;
        if (fTop < 0.5f) {
            snprintf(pszWhy, lWhy, "variant %u: a LOD 1 slot (%u triangles) lies on no PC material (%.2f)", Set.lVariantId, SlotTriangles[s],
                static_cast<double>(fTop));
            return false;
        }
        uint32 n = 0;
        while (n != MAX_SLOT_CANDIDATES) {
            int32 lBest = -1;
            for (uint32 g = 0; g != lGroups; g++) {
                bool bTaken = false;
                for (uint32 c = 0; c != n; c++)
                    bTaken |= Candidates[s * lStride + c] == g;
                if (!bTaken && aShares[g] >= fTop - SLOT_TIE && (lBest < 0 || aShares[g] > aShares[lBest]))
                    lBest = static_cast<int32>(g);
            }
            if (lBest < 0)
                break;
            Candidates[s * lStride + n++] = static_cast<uint32>(lBest);
        }
        Candidates[s * lStride + n] = ~0u;
    }
    // Unique slots first, then a search over the ambiguous ones for a
    // placement that gives every material its triangles.
    TPcArray<int32> Left;
    TPcArray<uint32> Assigned;
    TPcArray<uint32> Ambiguous;
    if (!Left.Resize(lGroups ? lGroups : 1) || !Assigned.Resize(lSlots ? lSlots : 1))
        return false;
    for (uint32 g = 0; g != lGroups; g++)
        Left[g] = static_cast<int32>(M.Groups[lFirstGroup + g].lTriangles);
    for (uint32 s = 0; s != lSlots; s++) {
        if (Candidates[s * lStride + 1] == ~0u) {
            Assigned[s] = Candidates[s * lStride];
            Left[Assigned[s]] -= static_cast<int32>(SlotTriangles[s]);
        } else {
            Ambiguous.Push(s);
        }
    }
    if (Ambiguous.n > MAX_BACKTRACK_SLOTS) {
        snprintf(pszWhy, lWhy, "variant %u: %u ambiguous LOD 1 slots", Set.lVariantId, Ambiguous.n);
        return false;
    }
    // Depth-first search; aChoice[d] is the candidate tried at depth d.
    uint32 aChoice[MAX_BACKTRACK_SLOTS + 1];
    uint32 d = 0;
    bool bFound = false;
    aChoice[0] = 0;
    for (;;) {
        if (d == Ambiguous.n) {
            bool bAll = true;
            for (uint32 g = 0; g != lGroups; g++)
                bAll = bAll && Left[g] == 0;
            if (bAll) {
                bFound = true;
                break;
            }
        } else {
            uint32 s = Ambiguous[d];
            uint32 g = Candidates[s * lStride + aChoice[d]];
            if (g != ~0u) {
                if (Left[g] >= static_cast<int32>(SlotTriangles[s])) {
                    Left[g] -= static_cast<int32>(SlotTriangles[s]);
                    d++;
                    aChoice[d] = 0;
                } else {
                    aChoice[d]++;
                }
                continue;
            }
        }
        // Back up one level and try its next candidate.
        if (!d)
            break;
        d--;
        uint32 s = Ambiguous[d];
        Left[Candidates[s * lStride + aChoice[d]]] += static_cast<int32>(SlotTriangles[s]);
        aChoice[d]++;
    }
    if (!bFound) {
        snprintf(pszWhy, lWhy, "variant %u: the LOD 1 slots do not add up to the PC materials' triangles", Set.lVariantId);
        return false;
    }
    for (uint32 a = 0; a != Ambiguous.n; a++)
        Assigned[Ambiguous[a]] = Candidates[Ambiguous[a] * lStride + aChoice[a]];
    for (uint32 i = 0; i != Set.lNrItems; i++) {
        if (ItemSlot[i] < 0)
            continue;
        SItem &It = M.Items[Set.lFirstItem + i];
        It.lGroup = static_cast<int32>(lFirstGroup + Assigned[ItemSlot[i]]);
        SGroup &G = M.Groups[It.lGroup];
        uint32 lTris = M.Pieces[It.lPiece].lTriangles;
        if (G.lBestItem < 0 || lTris > G.lBestTriangles) {
            G.lBestItem = static_cast<int32>(Set.lFirstItem + i);
            G.lBestTriangles = lTris;
        }
    }
    return true;
}

// How a LOD 0 object found the PS2 record whose draw setup it takes.
enum EPlacement {
    PLACED_MATERIAL = 0,        // the same material instance at LOD 1
    PLACED_DIFFUSE,             // a LOD 1 material with the same diffuse map
    PLACED_NAME,                // a LOD 1 material with the same name
    PLACED_GEOMETRY,            // the LOD 1 material it lies on
    PLACED_LEFT_OUT,            // a PC-only layer
    PLACEMENTS
};

// The LOD 1 group whose draw setup a LOD 0 material takes: the same
// instance, diffuse map or name. -1: none; -2: a PC-only layer (no diffuse
// map, blended, or the Glass class) to leave out.
int32 GroupForMaterial(const SMerge &M, uint32 lFirstGroup, uint16 lMaterialId, uint32 *plHow)
{
    *plHow = PLACED_MATERIAL;
    for (uint32 g = lFirstGroup; g != M.Groups.n; g++) {
        if (M.Groups[g].lMaterialId == lMaterialId)
            return static_cast<int32>(g);
    }
    const SPcMaterial *pMat = PcFindMaterial(&M.Materials, lMaterialId);
    if (!pMat)
        return -1;
    *plHow = PLACED_DIFFUSE;
    for (uint32 g = lFirstGroup; g != M.Groups.n; g++) {
        const SPcMaterial *pOther = PcFindMaterial(&M.Materials, M.Groups[g].lMaterialId);
        if (pOther && pMat->lDiffuseMap && pOther->lDiffuseMap == pMat->lDiffuseMap)
            return static_cast<int32>(g);
    }
    *plHow = PLACED_NAME;
    for (uint32 g = lFirstGroup; g != M.Groups.n; g++) {
        const SPcMaterial *pOther = PcFindMaterial(&M.Materials, M.Groups[g].lMaterialId);
        if (pOther && pMat->szName[0] && strcmp(pOther->szName, pMat->szName) == 0)
            return static_cast<int32>(g);
    }
    *plHow = PLACED_LEFT_OUT;
    if (!pMat->lDiffuseMap || pMat->lBlend != PCBLEND_NONE || pMat->lClass == PCMATCLASS_GLASS)
        return -2;
    *plHow = PLACED_GEOMETRY;
    return -1;
}

// Pairs one PS2 character with one PC header; on success fills M.Sets,
// M.Items, M.Groups and M.Additions for it. pszWhy says why not.
bool PairCharacter(SMerge &M, uint32 lRoot, const TPcArray<uint32> &Chain, const TPcArray<SPcPart> &Parts, char *pszWhy, size_t lWhy,
    uint32 *pPlaced)
{
    const uint8 *pRoot = M.Ps2.Block(lRoot);
    M.Sets.Clear();
    M.Items.Clear();
    M.Groups.Clear();
    M.Additions.Clear();
    for (uint32 k = 0; k != PLACEMENTS; k++)
        pPlaced[k] = 0;
    uint8 aPcVariant[256];
    memset(aPcVariant, 0, sizeof(aPcVariant));
    uint32 lPcVariants = 0;
    for (uint32 i = 0; i != Parts.n; i++) {
        if (!aPcVariant[Parts[i].lVariantId])
            lPcVariants++;
        aPcVariant[Parts[i].lVariantId] = 1;
    }
    // PS2 sets: the variant lists, or the chain.
    uint32 lNumVariants = pRoot[0x4c];
    const uint8 *pArray = lNumVariants ? M.Ps2.Get(Read32(pRoot + 0x78), lNumVariants * 8) : 0;
    if (pArray) {
        uint32 lPs2Variants = 0;
        for (uint32 v = 0; v != lNumVariants; v++) {
            uint32 lCount = Read32(pArray + 8 * v);
            uint32 lList = Read32(pArray + 8 * v + 4);
            if (!lCount)
                continue;
            const uint8 *pList = lCount <= MAX_ACTIVE_PRIMS ? M.Ps2.Get(lList, lCount * VARIANT_RECORD) : 0;
            if (!pList) {
                snprintf(pszWhy, lWhy, "variant %u: list %u out of range", v, lList);
                return false;
            }
            lPs2Variants++;
            if (!aPcVariant[v]) {
                snprintf(pszWhy, lWhy, "PS2 variant %u is not on the PC", v);
                return false;
            }
            SVariantSet Set;
            memset(&Set, 0, sizeof(Set));
            Set.lVariantId = v;
            Set.lList = lList;
            Set.lFirstItem = M.Items.n;
            for (uint32 i = 0; i != lCount; i++) {
                SItem It;
                It.lPrim = Read32(pList + VARIANT_RECORD * i + 0x1c);
                It.lList = lList;
                It.lIndex = i;
                It.lMask = pList[VARIANT_RECORD * i + 0x0c];
                It.lGroup = -1;
                It.lPiece = IsBoneStrips(M.Ps2, It.lPrim) ? Ps2Piece(M, It.lPrim) : -1;
                if (It.lPiece < 0) {
                    snprintf(pszWhy, lWhy, "variant %u: record %u names no bone strips", v, i);
                    return false;
                }
                M.Items.Push(It);
            }
            Set.lNrItems = M.Items.n - Set.lFirstItem;
            M.Sets.Push(Set);
        }
        if (lPs2Variants != lPcVariants) {
            snprintf(pszWhy, lWhy, "%u PS2 variants, %u on the PC", lPs2Variants, lPcVariants);
            return false;
        }
    } else {
        if (lPcVariants != 1) {
            snprintf(pszWhy, lWhy, "no PS2 variants, %u on the PC", lPcVariants);
            return false;
        }
        SVariantSet Set;
        memset(&Set, 0, sizeof(Set));
        Set.lVariantId = Parts[0].lVariantId;
        Set.lFirstItem = M.Items.n;
        for (uint32 c = 0; c != Chain.n; c++) {
            SItem It;
            It.lPrim = Chain[c];
            It.lList = 0;
            It.lIndex = 0;
            It.lMask = M.Ps2.Block(Chain[c])[0x0c];
            It.lGroup = -1;
            It.lPiece = Ps2Piece(M, Chain[c]);
            if (It.lPiece < 0) {
                snprintf(pszWhy, lWhy, "sub-prim %u does not decode", Chain[c]);
                return false;
            }
            M.Items.Push(It);
        }
        Set.lNrItems = M.Items.n - Set.lFirstItem;
        M.Sets.Push(Set);
    }
    bool bAnyAdds = false;
    float aShares[MAX_GROUPS];
    for (uint32 s = 0; s != M.Sets.n; s++) {
        SVariantSet &Set = M.Sets[s];
        // The PC LOD 1 materials of this variant.
        uint32 lFirstGroup = M.Groups.n;
        uint32 lPcLod1 = 0, lPs2Lod1 = 0;
        for (uint32 i = 0; i != Parts.n; i++) {
            const SPcPart &P = Parts[i];
            if (P.lVariantId != Set.lVariantId || !(P.lLODMask & 2))
                continue;
            lPcLod1 += P.lTriangles;
            uint32 g = lFirstGroup;
            while (g != M.Groups.n && M.Groups[g].lMaterialId != P.lMaterialId)
                g++;
            if (g == M.Groups.n) {
                SGroup G;
                memset(&G, 0, sizeof(G));
                G.lMaterialId = P.lMaterialId;
                G.bLod0 = (P.lLODMask & 1) != 0;
                G.lBestItem = -1;
                M.Groups.Push(G);
            }
            SGroup &G = M.Groups[g];
            G.lTriangles += P.lTriangles;
            if (G.bLod0 != ((P.lLODMask & 1) != 0))
                G.bMixed = true;
        }
        for (uint32 i = 0; i != Set.lNrItems; i++) {
            const SItem &It = M.Items[Set.lFirstItem + i];
            if (It.lMask & 2)
                lPs2Lod1 += M.Pieces[It.lPiece].lTriangles;
            if (It.lMask & 1)
                Set.lLod0Ps2 += M.Pieces[It.lPiece].lTriangles;
        }
        if (lPcLod1 != lPs2Lod1 || M.Groups.n - lFirstGroup > MAX_GROUPS) {
            snprintf(pszWhy, lWhy, "variant %u: LOD 1 has %u PS2 and %u PC triangles", Set.lVariantId, lPs2Lod1, lPcLod1);
            return false;
        }
        SPointSet Points;
        for (uint32 i = 0; i != Parts.n; i++) {
            const SPcPart &P = Parts[i];
            if (P.lVariantId != Set.lVariantId || !(P.lLODMask & 2))
                continue;
            uint32 g = lFirstGroup;
            while (M.Groups[g].lMaterialId != P.lMaterialId)
                g++;
            for (uint32 v = 0; v != P.lNrPoints; v++)
                Points.Add(M.PcPoints.p + 3 * (P.lFirstPoint + v), g - lFirstGroup);
        }
        if (!Points.Build() || !PlaceSlots(M, Set, lFirstGroup, Points, pszWhy, lWhy))
            return false;
        uint32 lLod0Pc = 0;
        for (uint32 g = lFirstGroup; g != M.Groups.n; g++) {
            if (M.Groups[g].bMixed) {
                snprintf(pszWhy, lWhy, "variant %u: material %u has LOD 1 meshes with and without LOD bit 0", Set.lVariantId,
                    M.Groups[g].lMaterialId);
                return false;
            }
            if (M.Groups[g].bLod0)
                lLod0Pc += M.Groups[g].lTriangles;
        }
        // A disc character with a level 0 of its own (records with bit 0
        // and without bit 1: the M09 dog's 966 triangles, the PC's level 0)
        // would draw both.
        for (uint32 i = 0; i != Set.lNrItems; i++) {
            const SItem &It = M.Items[Set.lFirstItem + i];
            if ((It.lMask & 1) && !(It.lMask & 2)) {
                snprintf(pszWhy, lWhy, "variant %u: the disc has a level 0 of its own", Set.lVariantId);
                return false;
            }
        }
        // The LOD 0 objects and the records whose setup they take.
        for (uint32 i = 0; i != Parts.n; i++) {
            const SPcPart &P = Parts[i];
            if (P.lVariantId != Set.lVariantId || !(P.lLODMask & 1) || (P.lLODMask & 2))
                continue;
            uint32 lHow = PLACED_LEFT_OUT;
            int32 g = (P.lDrawMode & DRAWMODE_HIDDEN) ? -2 : GroupForMaterial(M, lFirstGroup, P.lMaterialId, &lHow);
            if (g == -1) {
                Points.Votes(M.PcPoints.p + 3 * P.lFirstPoint, P.lNrPoints, aShares);
                int32 lBest = -1;
                for (uint32 k = 0; k != M.Groups.n - lFirstGroup; k++) {
                    if (aShares[k] >= GEOMETRY_MIN_SHARE && (lBest < 0 || aShares[k] > aShares[lBest]))
                        lBest = static_cast<int32>(k);
                }
                if (lBest >= 0)
                    g = static_cast<int32>(lFirstGroup) + lBest;
            }
            pPlaced[lHow]++;
            if (g == -2)
                continue;
            if (g < 0 || M.Groups[g].lBestItem < 0) {
                const SPcMaterial *pMat = PcFindMaterial(&M.Materials, P.lMaterialId);
                snprintf(pszWhy, lWhy, "variant %u: no PS2 texture for LOD 0 material %u (%s, %u triangles)", Set.lVariantId, P.lMaterialId,
                    pMat ? pMat->szName : "?", P.lTriangles);
                return false;
            }
            SAddition A;
            A.lPart = i;
            A.lSourceItem = M.Groups[g].lBestItem;
            A.lVariantSet = s;
            M.Additions.Push(A);
            lLod0Pc += P.lTriangles;
            Set.bAdds = true;
            bAnyAdds = true;
        }
        Set.lLod0Pc = Set.bAdds ? lLod0Pc : Set.lLod0Ps2;
    }
    if (!bAnyAdds) {
        snprintf(pszWhy, lWhy, "no LOD 0 meshes to add");
        return false;
    }
    // A PC LOD 0 no finer than its LOD 1 (the burned actor, the body bag)
    // would only add a copy.
    bool bFiner = false;
    for (uint32 s = 0; s != M.Sets.n; s++)
        bFiner = bFiner || (M.Sets[s].bAdds && M.Sets[s].lLod0Pc > M.Sets[s].lLod0Ps2);
    if (!bFiner) {
        snprintf(pszWhy, lWhy, "the PC LOD 0 meshes are no finer than the PS2 ones");
        return false;
    }
    return true;
}

// The block of a handle as an own, writable copy (its reference count and pad kept).
uint8 *OwnBlock(SBuilder &Out, uint32 h)
{
    if (!h || h >= Out.Blocks.n)
        return 0;
    SOutBlock &B = Out.Blocks[h];
    if (!B.pOwn) {
        uint32 lPad = B.lPad;
        if (!Out.Set(h, B.pSrc, B.lSize, B.lRefs))
            return 0;
        Out.Blocks[h].lPad = lPad;
    }
    return Out.Blocks[h].pOwn;
}

// Replaces a block's bytes (a variant list that grows), keeping its references and pad.
bool ReplaceBlock(SBuilder &Out, uint32 h, const void *pData, uint32 lSize)
{
    uint32 lRefs = Out.Blocks[h].lRefs;
    uint32 lPad = Out.Blocks[h].lPad;
    if (!Out.Set(h, pData, lSize, lRefs))
        return false;
    Out.Blocks[h].lPad = lPad;
    return true;
}

const uint8 *OutBlock(const SBuilder &Out, uint32 h)
{
    return Out.Blocks[h].pOwn ? Out.Blocks[h].pOwn : Out.Blocks[h].pSrc;
}

// Checks that a paired character fits before anything is written: the chain
// and every variant list stay within the engine's active prims.
bool CharacterFits(const SMerge &M, const TPcArray<uint32> &Chain, const TPcArray<SPcPart> &Parts)
{
    uint32 lNew = 0;
    for (uint32 a = 0; a != M.Additions.n; a++) {
        bool bSeen = false;
        const SPcPart &P = Parts[M.Additions[a].lPart];
        for (uint32 b = 0; b != a && !bSeen; b++) {
            const SPcPart &Q = Parts[M.Additions[b].lPart];
            bSeen = Q.lVertexBuffer == P.lVertexBuffer && Q.lIndexBuffer == P.lIndexBuffer;
        }
        lNew += bSeen ? 0 : 1;
    }
    // Sub-prims of more than 127 chunks split; allow for one split each.
    if (Chain.n + 2 * lNew > MAX_ACTIVE_PRIMS)
        return false;
    for (uint32 s = 0; s != M.Sets.n; s++) {
        uint32 lAdds = 0;
        for (uint32 a = 0; a != M.Additions.n; a++)
            lAdds += M.Additions[a].lVariantSet == s ? 2 : 0;
        if (M.Sets[s].lNrItems + lAdds > MAX_ACTIVE_PRIMS)
            return false;
    }
    return true;
}

// Writes the paired character into the output buffer.
bool ApplyCharacter(SMerge &M, SBuilder &Out, const TPcArray<uint32> &Chain, const TPcArray<SPcPart> &Parts, const TPcArray<uint32> &BoneMap,
    SPcModelsReport *pReport, uint32 *plSubPrims)
{
    SPcPrimsReport PrimsReport;
    memset(&PrimsReport, 0, sizeof(PrimsReport));
    *plSubPrims = 0;
    // Each distinct PC object is converted once (variants share identical meshes).
    TPcArray<uint32> FirstNew;        // per addition: first entry of NewHandles
    TPcArray<uint32> NrNew;
    TPcArray<uint32> NewHandles;
    for (uint32 a = 0; a != M.Additions.n; a++) {
        const SPcPart &P = Parts[M.Additions[a].lPart];
        uint32 lSame = a;
        for (uint32 b = 0; b != a && lSame == a; b++) {
            const SPcPart &Q = Parts[M.Additions[b].lPart];
            if (Q.lVertexBuffer == P.lVertexBuffer && Q.lIndexBuffer == P.lIndexBuffer)
                lSame = b;
        }
        if (lSame != a) {
            FirstNew.Push(FirstNew[lSame]);
            NrNew.Push(NrNew[lSame]);
            continue;
        }
        SObject *pObj = NewObject();
        TPcArray<uint32> Internals;
        if (!pObj || !ReadObject(M.Pc, M.Materials, P.lHandle, pObj, &PrimsReport, &Internals)) {
            DeleteObject(pObj);
            return false;
        }
        // The palette in PS2 bones: one matrix per pair, in slot order.
        TPcArray<uint32> Pairs;
        for (uint32 i = 0; i + 1 < pObj->CopyBones.n; i += 2) {
            uint32 lCount = pObj->CopyBones[i] / 4, lFirst = pObj->CopyBones[i + 1] / 16;
            for (uint32 k = 0; k != lCount; k++) {
                uint32 b = lFirst + k;
                if (b >= BoneMap.n) {
                    DeleteObject(pObj);
                    return false;
                }
                Pairs.Push(4);
                Pairs.Push(BoneMap[b] * 16);
            }
        }
        pObj->CopyBones.Clear();
        for (uint32 i = 0; i != Pairs.n; i++)
            pObj->CopyBones.Push(Pairs[i]);
        TPcArray<SSubPrim> Subs;
        bool bOk = ConvertObject(Out, M.Materials, *pObj, 0, Subs, 0xffffffffu, &PrimsReport) && Subs.n;
        DeleteObject(pObj);
        if (!bOk)
            return false;
        // The draw setup and bone fields of the PS2 sub-prim that draws the material.
        const SItem &Source = M.Items[M.Additions[a].lSourceItem];
        const uint8 *s = M.Ps2.Block(Source.lPrim);
        FirstNew.Push(NewHandles.n);
        NrNew.Push(Subs.n);
        static const uint32 s_aBoneFields[] = { 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x70, 0x74, 0x7c, 0x80, 0x84, 0x88, 0x8c };
        for (uint32 k = 0; k != Subs.n; k++) {
            uint8 *r = Subs[k].aRecord;
            r[0] = s[0];
            Write16(r + 4, Read16(s + 4));
            r[0x0d] = s[0x0d];
            Write16(r + 0x0e, Read16(s + 0x0e));
            memcpy(r + 0x10, s + 0x10, 8);
            Write32(r + 0x18, Read32(s + 0x18));
            Out.AddRef(Read32(s + 0x18));
            Write32(r + 0x30, 0);
            Write32(r + 0x34, Read32(s + 0x34));
            r[0x41] = s[0x41];
            r[0x42] = s[0x42];
            Write16(r + 0x48, Read16(s + 0x48));
            r[0x4c] = 0;
            r[0x4d] = s[0x4d];
            r[0x4e] = s[0x4e];
            r[0x4f] = s[0x4f];
            Write32(r + 0x78, 0);
            for (uint32 f = 0; f != sizeof(s_aBoneFields) / sizeof(s_aBoneFields[0]); f++) {
                Write32(r + s_aBoneFields[f], Read32(s + s_aBoneFields[f]));
                Out.AddRef(Read32(s + s_aBoneFields[f]));
            }
            uint32 h = Out.Add(r, PS2_BONE_RECORD);
            if (!h)
                return false;
            NewHandles.Push(h);
            pReport->lSubPrimsAdded++;
            (*plSubPrims)++;
        }
        pReport->lObjectsAdded++;
    }
    // LOD bit 0 off for the PS2 records the PC draws at LOD 1 only.
    for (uint32 s = 0; s != M.Sets.n; s++) {
        const SVariantSet &Set = M.Sets[s];
        if (!Set.bAdds)
            continue;
        for (uint32 i = 0; i != Set.lNrItems; i++) {
            const SItem &It = M.Items[Set.lFirstItem + i];
            if (It.lGroup < 0 || M.Groups[It.lGroup].bLod0 || !(It.lMask & 1))
                continue;
            uint8 *pRecord = OwnBlock(Out, It.lPrim);
            if (!pRecord)
                return false;
            pRecord[0x0c] &= ~1u;
            if (It.lList) {
                uint8 *pList = OwnBlock(Out, It.lList);
                if (!pList)
                    return false;
                pList[VARIANT_RECORD * It.lIndex + 0x0c] &= ~1u;
            }
            pReport->lSubPrimsLod1++;
        }
    }
    // The chain: the new sub-prims after the last PS2 one, which keeps its link.
    uint8 *pLast = OwnBlock(Out, Chain[Chain.n - 1]);
    if (!pLast || Chain.n + NewHandles.n > MAX_ACTIVE_PRIMS)
        return false;
    uint32 lOldNext = Read32(pLast + 0x08);
    Write32(pLast + 0x08, NewHandles.n ? NewHandles[0] : lOldNext);
    for (uint32 i = 0; i != NewHandles.n; i++)
        Write32(Out.Data(NewHandles[i]) + 0x08, i + 1 < NewHandles.n ? NewHandles[i + 1] : lOldNext);
    // The variant lists: each grows by its variant's new records.
    for (uint32 s = 0; s != M.Sets.n; s++) {
        const SVariantSet &Set = M.Sets[s];
        if (!Set.lList || !Set.bAdds)
            continue;
        bool bDone = false;
        for (uint32 t = 0; t != s; t++)
            bDone = bDone || (M.Sets[t].lList == Set.lList && M.Sets[t].bAdds);
        if (bDone)
            continue;               // a list two variants share grows once
        SPcBytes List;
        const uint8 *pOld = OwnBlock(Out, Set.lList);
        if (!pOld || !List.Put(pOld, Set.lNrItems * VARIANT_RECORD))
            return false;
        uint32 lCount = Set.lNrItems;
        for (uint32 a = 0; a != M.Additions.n; a++) {
            if (M.Additions[a].lVariantSet != s)
                continue;
            const SItem &Source = M.Items[M.Additions[a].lSourceItem];
            const uint8 *pSourceRecord = OutBlock(Out, Source.lList) + VARIANT_RECORD * Source.lIndex;
            for (uint32 k = 0; k != NrNew[a]; k++) {
                uint8 aRecord[VARIANT_RECORD];
                memcpy(aRecord, pSourceRecord, VARIANT_RECORD);
                aRecord[0x0c] = Parts[M.Additions[a].lPart].lLODMask;
                Write32(aRecord + 0x08, 0);
                Write32(aRecord + 0x1c, NewHandles[FirstNew[a] + k]);
                Out.AddRef(NewHandles[FirstNew[a] + k]);
                List.Put(aRecord, VARIANT_RECORD);
                lCount++;
                pReport->lVariantRecordsAdded++;
            }
        }
        if (lCount > MAX_ACTIVE_PRIMS || !ReplaceBlock(Out, Set.lList, List.p, List.n))
            return false;
        // Every array entry naming this list gets the new count.
        const uint8 *pRoot = OutBlock(Out, Chain[0]);
        uint8 *pArray = OwnBlock(Out, Read32(pRoot + 0x78));
        if (!pArray)
            return false;
        for (uint32 v = 0; v != pRoot[0x4c]; v++) {
            if (Read32(pArray + 8 * v + 4) == Set.lList)
                Write32(pArray + 8 * v, lCount);
        }
    }
    return !Out.bFailed;
}

} // namespace

bool PcMergeCharacterModels(const uint8 *pPs2Prm, size_t lPs2Size, const uint8 *pPcPrm, size_t lPcSize, const uint8 *pPcMat,
    size_t lPcMatSize, uint8 **ppOut, size_t *plOut, SPcModelsReport *pReport, PcModelsLogFn pfnLog, void *pLogContext)
{
    SPcModelsReport LocalReport;
    if (!pReport)
        pReport = &LocalReport;
    memset(pReport, 0, sizeof(*pReport));
    *ppOut = 0;
    *plOut = 0;
    SPcPrimsReport OpenReport;
    memset(&OpenReport, 0, sizeof(OpenReport));
    SMerge M;
    M.pfnLog = pfnLog;
    M.pLogContext = pLogContext;
    if (!M.Ps2.Open(pPs2Prm, lPs2Size, &OpenReport) || !M.Pc.Open(pPcPrm, lPcSize, &OpenReport)) {
        snprintf(pReport->szError, sizeof(pReport->szError), "%s", OpenReport.szError);
        return false;
    }
    char szMatError[96] = "";
    if (!PcParseMaterials(pPcMat, lPcMatSize, &M.Materials, szMatError, sizeof(szMatError))) {
        PcPrefixError(pReport->szError, sizeof(pReport->szError), "materials", szMatError);
        return false;
    }
    pReport->lHandlesIn = M.Ps2.lNumHandles;
    if (!M.PieceOf.Resize(M.Ps2.lNumHandles)) {
        snprintf(pReport->szError, sizeof(pReport->szError), "out of memory");
        return false;
    }
    for (uint32 h = 0; h != M.Ps2.lNumHandles; h++)
        M.PieceOf[h] = -1;

    // PS2 chain roots: bone strips (pack 7) no record links to.
    TPcArray<uint8> Linked;
    if (!Linked.Resize(M.Ps2.lNumHandles)) {
        snprintf(pReport->szError, sizeof(pReport->szError), "out of memory");
        return false;
    }
    memset(Linked.p, 0, M.Ps2.lNumHandles);
    for (uint32 h = 1; h != M.Ps2.lNumHandles; h++) {
        // A strips record (0x50, wire strips and splines too), dot3 (0x60)
        // or bone strips (0x90) block whose temp header and chunk table are
        // handles; stream blocks hold STMOD and unpack codes there.
        const uint8 *r = M.Ps2.Get(h, 0x50);
        if (!r)
            continue;
        uint16 lType = Read16(r + 2);
        uint32 lSize = M.Ps2.Size(h);
        bool bRecord = lType == PRIMTYPE_BONE_STRIPS ? lSize == PS2_BONE_RECORD
            : lType == PRIMTYPE_STRIPS_DOT3          ? lSize == 0x60
                                                     : (lType == PRIMTYPE_STRIPS || lType == 3 || lType == 4) && lSize == 0x50;
        if (!bRecord || Read32(r + 0x18) >= M.Ps2.lNumHandles || Read32(r + 0x3c) >= M.Ps2.lNumHandles)
            continue;
        uint32 n = Read32(r + 0x08);
        if (n && n < M.Ps2.lNumHandles)
            Linked[n] = 1;
    }
    // PC skinned headers.
    TPcArray<SHeader> PcHeaders;
    for (uint32 h = 1; h != M.Pc.lNumHandles; h++) {
        SHeader Header;
        if (M.Pc.Type(h) == PRIMTYPE_OBJECT_HEADER && M.Pc.Size(h) == 0x40 && ReadHeader(M.Pc, h, &Header) && (Header.lPropertyFlags & 8) &&
            (Header.lPropertyFlags & PROPERTY_HAS_BONES))
            PcHeaders.Push(Header);
    }

    SBuilder Out;
    if (!Out.Keep(M.Ps2)) {
        snprintf(pReport->szError, sizeof(pReport->szError), "out of memory");
        return false;
    }

    TPcArray<uint32> Chain;
    TPcArray<SPcPart> Parts;
    TPcArray<uint32> BoneMap;
    char szLine[512];
    for (uint32 lRoot = 1; lRoot != M.Ps2.lNumHandles; lRoot++) {
        if (Linked[lRoot] || !IsBoneStrips(M.Ps2, lRoot))
            continue;
        pReport->lCharacters++;
        Chain.Clear();
        for (uint32 h = lRoot; h && h < M.Ps2.lNumHandles && IsBoneStrips(M.Ps2, h) && Chain.n != 4096; h = Read32(M.Ps2.Block(h) + 0x08))
            Chain.Push(h);
        const uint8 *pRoot = M.Ps2.Block(lRoot);
        const uint8 *pTemp = M.Ps2.Get(Read32(pRoot + 0x18), 0x48);
        uint32 lPs2Bones = Read16(pRoot + 0x48);
        // NumBonesUsedLOD[7 - level] (ZGeomDrawEntry::UpdateActiveNumBones).
        uint32 lUsable = pTemp ? Read16(pTemp + 0x38 + 2 * 7) : lPs2Bones;
        if (!lUsable || lUsable > lPs2Bones)
            lUsable = lPs2Bones;
        char szWhy[256] = "";
        bool bCandidate = false, bMerged = false;
        for (uint32 i = 0; i != PcHeaders.n && !bMerged; i++) {
            SBoneData Bones;
            if (!ReadBoneData(M.Pc, PcHeaders[i].lPropertyData, &Bones) || !MapBones(M, pRoot, Bones, lUsable, BoneMap))
                continue;
            Parts.Clear();
            M.PcPoints.Clear();
            if (!ReadPcParts(M, PcHeaders[i], Parts) || !Parts.n)
                continue;
            bool bLod0 = false;
            for (uint32 p = 0; p != Parts.n; p++)
                bLod0 = bLod0 || ((Parts[p].lLODMask & 1) && !(Parts[p].lLODMask & 2));
            if (!bLod0)
                continue;
            bCandidate = true;
            uint32 aPlaced[PLACEMENTS];
            char szThisWhy[192] = "";
            if (!PairCharacter(M, lRoot, Chain, Parts, szThisWhy, sizeof(szThisWhy), aPlaced) || !CharacterFits(M, Chain, Parts)) {
                if (!szWhy[0])
                    snprintf(szWhy, sizeof(szWhy), "PC %u: %s", PcHeaders[i].lHandle, szThisWhy[0] ? szThisWhy : "too many sub-prims");
                continue;
            }
            // A failure while writing leaves the buffer half changed, so the
            // whole merge stops and the PS2 buffer is used.
            uint32 lSubPrims = 0;
            if (!ApplyCharacter(M, Out, Chain, Parts, BoneMap, pReport, &lSubPrims)) {
                snprintf(pReport->szError, sizeof(pReport->szError), "character %u: the new sub-prims do not fit", lRoot);
                return false;
            }
            bMerged = true;
            pReport->lMerged++;
            pReport->lObjectsLeftOut += aPlaced[PLACED_LEFT_OUT];
            uint32 lBefore = 0, lAfter = 0;
            char szSets[200] = "";
            size_t lUsed = 0;
            for (uint32 s = 0; s != M.Sets.n; s++) {
                const SVariantSet &Set = M.Sets[s];
                lBefore = Set.lLod0Ps2 > lBefore ? Set.lLod0Ps2 : lBefore;
                lAfter = Set.lLod0Pc > lAfter ? Set.lLod0Pc : lAfter;
                if (lUsed + 24 < sizeof(szSets))
                    lUsed += static_cast<size_t>(
                        snprintf(szSets + lUsed, sizeof(szSets) - lUsed, "%s%u:%u>%u", s ? " " : "", Set.lVariantId, Set.lLod0Ps2, Set.lLod0Pc));
            }
            pReport->lTrianglesPs2 += lBefore;
            pReport->lTrianglesPc += lAfter;
            snprintf(szLine, sizeof(szLine),
                "character %u (%u bones) <- PC %u (%u bones): LOD 0 %u -> %u triangles, %u sub-prims added; objects placed by material %u, "
                "diffuse map %u, name %u, geometry %u, %u PC-only layers left out; variants %s",
                lRoot, lPs2Bones, PcHeaders[i].lHandle, Bones.lNumBones, lBefore, lAfter, lSubPrims, aPlaced[PLACED_MATERIAL], aPlaced[PLACED_DIFFUSE],
                aPlaced[PLACED_NAME], aPlaced[PLACED_GEOMETRY], aPlaced[PLACED_LEFT_OUT], szSets);
            M.Log(szLine);
        }
        if (bCandidate)
            pReport->lCandidates++;
        if (bCandidate && !bMerged) {
            pReport->lRejected++;
            snprintf(szLine, sizeof(szLine), "character %u (%u bones) stays the PS2's: %s", lRoot, lPs2Bones, szWhy);
            M.Log(szLine);
        }
    }
    if (Out.bFailed) {
        snprintf(pReport->szError, sizeof(pReport->szError), "the merged prims need more handles than the engine's table holds");
        return false;
    }
    if (!pReport->lMerged) {
        snprintf(pReport->szError, sizeof(pReport->szError), "no character was merged");
        return false;
    }
    pReport->lHandlesOut = Out.Blocks.n;
    if (!Out.Write(ppOut, plOut)) {
        snprintf(pReport->szError, sizeof(pReport->szError), "out of memory writing the prim buffer");
        return false;
    }
    return true;
}
