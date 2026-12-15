// SPDX-License-Identifier: GPL-2.0-or-later
// Ahead-of-Time (AOT) NV2A Vertex/Pixel Shader & Pipeline Pre-Compiler
// shared across Win64 D3D12 and Native Linux Vulkan 1.2 backends.
//
// Copyright hygiene: ZERO copyrighted game shader microcode or asset bytes are
// embedded here. At cold boot this module scans the user's mounted read-only
// XISO disc image (or extracted game data folder) for ESPx v6 'shrx' shader
// entries (.vsh NV2A vertex microcode + 240-byte .psh D3DPIXELSHADERDEF blobs),
// translates every discovered shader through gpu::VertexProgramHlsl /
// gpu::PixelHlsl, and pairs them with copyright-clean numeric D3D8/NV2A
// render-state pipeline key seeds.

#include "gpu/shader_precompile.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

#ifdef _WIN32
#include <dxgiformat.h>
#else
#include "gpu/dxgi_compat.h"
#endif

#include "app/app.h"
#include "core/log.h"
#include "gpu/vertex.h"
#include "imgui.h"
#include "kernel/disc.h"

extern const char kImageSha1[];

namespace gpu {

namespace {

namespace fs = std::filesystem;

constexpr uint64_t kDeclarationSalt = 0x10000ull;
constexpr uint64_t kPretransformedSalt = 0x5A5Aull;
constexpr uint64_t kQuadSalt = 0xC3C30000ull;
constexpr uint64_t kSpriteSalt = 0x3C3C0000ull;
constexpr uint64_t kPixelKeySalt = 0x9E3779B97F4A7C15ull;

FILE* OpenRead(const fs::path& p) {
#ifdef _WIN32
    return _wfopen(p.c_str(), L"rb");
#else
    return std::fopen(p.c_str(), "rb");
#endif
}

FILE* OpenWrite(const fs::path& p) {
#ifdef _WIN32
    return _wfopen(p.c_str(), L"wb");
#else
    return std::fopen(p.c_str(), "wb");
#endif
}

struct DiskD3D12ShaderHeader {
    char magic[4];
    uint32_t version;
    uint32_t ptr_size;
    uint32_t reserved;
};
static_assert(sizeof(DiskD3D12ShaderHeader) == 16);

struct DiskVkShaderHeader {
    char magic[4];
    uint32_t version;
    uint32_t abi;
    uint32_t reserved;
};
static_assert(sizeof(DiskVkShaderHeader) == 16);

struct DiskD3D12MetaHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t sizeof_pso_key;
    uint32_t vendor_id;
    uint32_t device_id;
    uint32_t subsys_id;
    uint32_t revision;
    uint32_t src_count;
    uint32_t pso_count;
    uint32_t reserved;
};
static_assert(sizeof(DiskD3D12MetaHeader) == 40);

struct DiskVkMetaHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t sizeof_pso_key;
    uint32_t vendor_id;
    uint32_t device_id;
    uint32_t driver_version;
    uint8_t uuid[16];
    uint32_t src_count;
    uint32_t pso_count;
};
static_assert(sizeof(DiskVkMetaHeader) == 48);

// ESPx v6 container headers used by .xbox archives on the mounted disc
struct EspxV6Header {
    char magic[4];            // "ESPx"
    uint32_t version;         // 6
    uint32_t build_id;
    uint32_t type_dir_off;
    uint32_t type_dir_size;
    uint32_t entry_tbl_off;
    uint32_t entry_tbl_size;
    uint32_t reloc_off;
    uint32_t reloc_size;
    uint32_t str_tbl_off;
    uint32_t str_tbl_size;
};
static_assert(sizeof(EspxV6Header) == 44);

struct EspxTypeRecord {
    char fourcc[4];
    uint32_t count;
    uint32_t flag;
    uint32_t entry_rel_off;
};
static_assert(sizeof(EspxTypeRecord) == 16);

struct EspxEntryRecord {
    char fourcc[4];
    uint32_t unk04;
    uint32_t data_size;
    uint32_t name_str_off;
    uint32_t data_file_off;
    uint32_t unk14;
};
static_assert(sizeof(EspxEntryRecord) == 24);

uint32_t ReadLe32(const uint8_t* p) {
    uint32_t v = 0;
    std::memcpy(&v, p, 4);
    return v;
}

std::string LowerAscii(std::string_view sv) {
    std::string out(sv.size(), '\0');
    for (size_t i = 0; i < sv.size(); ++i) {
        out[i] = char(std::tolower(static_cast<unsigned char>(sv[i])));
    }
    return out;
}

bool EndsWith(std::string_view s, std::string_view suffix) {
    return s.size() >= suffix.size() && s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string BaseLowerName(std::string_view raw) {
    size_t pos = raw.find_last_of("\\/");
    std::string_view base = (pos == std::string_view::npos) ? raw : raw.substr(pos + 1);
    return LowerAscii(base);
}

std::string SpriteSizeHlslLocal(std::string s) {
    const char* tc3 = "    o.tc3 = oT3;\n";
    size_t at = s.find(tc3);
    if (at != std::string::npos) {
        s.replace(at, std::strlen(tc3), "    o.tc3 = oPts;\n");
    }
    return s;
}

uint32_t PackElem(uint8_t fmt, uint8_t buf, uint16_t off) {
    return uint32_t(fmt) | (uint32_t(buf) << 8) | (uint32_t(off) << 16);
}

struct VertexLayoutSeed {
    uint16_t regs = 0;
    uint64_t decode = 0;
    uint32_t elements[16] = {};
    uint32_t buf_count = 1;
    uint16_t strides[16] = {};
    bool pretransformed = false;
    uint32_t fvf_or_handle = 1u;  // 1u = decl-only, else FVF value
};

struct BlendSeed {
    uint32_t blend = 0;
    uint32_t src = 0;
    uint32_t dst = 0;
    uint32_t op = 0;
    uint32_t wmask = 15;
};

struct DepthStencilSeed {
    uint32_t has_ds = 1;
    uint32_t zen = 0;
    uint32_t zwrite = 0;
    uint32_t zfunc = 0;
    uint32_t sten = 0;
    uint32_t sfunc = 0;
    uint32_t smask = 0;
    uint32_t swmask = 0;
    uint32_t sfail = 0;
    uint32_t szfail = 0;
    uint32_t spass = 0;
};

// Copyright-clean standard D3D8/NV2A numeric pipeline state enums
constexpr uint32_t kBlendOne = 1;
constexpr uint32_t kBlendSrcAlpha = 0x0302;     // 770
constexpr uint32_t kBlendInvSrcAlpha = 0x0303;  // 771
constexpr uint32_t kBlendOpAdd = 0x8006;        // 32774
constexpr uint32_t kBlendOpRevSub = 0x800B;     // 32779
constexpr uint32_t kCmpEqual = 0x0202;          // 514
constexpr uint32_t kCmpLessEqual = 0x0203;      // 515
constexpr uint32_t kCmpAlways = 0x0207;         // 519
constexpr uint32_t kStenZero = 0;
constexpr uint32_t kStenKeep = 0x1E00;          // 7680
constexpr uint32_t kStenIncr = 0x1E02;          // 7682

// Standard D3D8 Texture Stage State enums (D3DTOP / D3DTA)
constexpr uint32_t kTopDisable = 1;
constexpr uint32_t kTopSelectArg1 = 2;
constexpr uint32_t kTopSelectArg2 = 3;
constexpr uint32_t kTopModulate = 4;
constexpr uint32_t kTaDiffuse = 0;
constexpr uint32_t kTaCurrent = 1;
constexpr uint32_t kTaTexture = 2;

// Fixed-function layouts (FVF 0x104, 0x142, 0x144, Font custom decl 0x209)
VertexLayoutSeed MakeLayout_Fvf104() {
    VertexLayoutSeed v{};
    v.regs = 0x0201;  // v0 (XYZRHW), v9 (TEX0)
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0);
    v.elements[9] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 16);
    v.buf_count = 1;
    v.strides[0] = 24;
    v.pretransformed = true;
    v.fvf_or_handle = 0x104u;
    return v;
}

VertexLayoutSeed MakeLayout_Fvf142() {
    VertexLayoutSeed v{};
    v.regs = 0x0209;  // v0 (XYZ), v3 (DIFFUSE), v9 (TEX0)
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 0);
    v.elements[3] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 12);
    v.elements[9] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 16);
    v.buf_count = 1;
    v.strides[0] = 24;
    v.pretransformed = false;
    v.fvf_or_handle = 0x142u;
    return v;
}

VertexLayoutSeed MakeLayout_Fvf144() {
    VertexLayoutSeed v{};
    v.regs = 0x0209;  // v0 (XYZRHW), v3 (DIFFUSE), v9 (TEX0)
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0);
    v.elements[3] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 16);
    v.elements[9] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 20);
    v.buf_count = 1;
    v.strides[0] = 28;
    v.pretransformed = true;
    v.fvf_or_handle = 0x144u;
    return v;
}

VertexLayoutSeed MakeLayout_Decl209Float() {
    VertexLayoutSeed v = MakeLayout_Fvf142();
    v.fvf_or_handle = 1u;
    return v;
}

VertexLayoutSeed MakeLayout_Decl209Short2() {
    VertexLayoutSeed v{};
    v.regs = 0x0209;  // Font decl: v0 FLOAT3, v3 D3DCOLOR, v9 SHORT2 (kDecodeInt)
    v.decode = uint64_t(kDecodeInt) << (9 * 4);
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 0);
    v.elements[3] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 12);
    v.elements[9] = PackElem(DXGI_FORMAT_R16G16_SINT, 0, 16);
    v.buf_count = 1;
    v.strides[0] = 20;
    v.pretransformed = false;
    v.fvf_or_handle = 1u;
    return v;
}

// Programmable NV2A vertex layouts
VertexLayoutSeed MakeLayout_Prog025() {
    VertexLayoutSeed v{};
    v.regs = 0x0025;  // v0 pos, v2 diffuse, v5 uv0
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 0);
    v.elements[2] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 12);
    v.elements[5] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 16);
    v.buf_count = 1;
    v.strides[0] = 24;
    return v;
}

VertexLayoutSeed MakeLayout_Prog065() {
    VertexLayoutSeed v = MakeLayout_Prog025();
    v.regs = 0x0065;  // + v6 uv1 (ParticleDistortion)
    v.elements[6] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 24);
    v.strides[0] = 32;
    return v;
}

VertexLayoutSeed MakeLayout_Prog027() {
    VertexLayoutSeed v{};
    v.regs = 0x0027;  // v0 pos, v1 norm, v2 diffuse, v5 uv0
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 0);
    v.elements[1] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 12);
    v.elements[2] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 24);
    v.elements[5] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 28);
    v.buf_count = 1;
    v.strides[0] = 36;
    return v;
}

VertexLayoutSeed MakeLayout_Prog067() {
    VertexLayoutSeed v = MakeLayout_Prog027();
    v.regs = 0x0067;  // + v6 uv1
    v.elements[6] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 36);
    v.strides[0] = 44;
    return v;
}

VertexLayoutSeed MakeLayout_Prog0E7() {
    VertexLayoutSeed v = MakeLayout_Prog067();
    v.regs = 0x00E7;  // + v7 uv2
    v.elements[7] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 44);
    v.strides[0] = 52;
    return v;
}

VertexLayoutSeed MakeLayout_Prog1E7() {
    VertexLayoutSeed v = MakeLayout_Prog0E7();
    v.regs = 0x01E7;  // + v8 uv3 (4-UV zoneMesh material)
    v.elements[8] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, 52);
    v.strides[0] = 60;
    return v;
}

VertexLayoutSeed MakeLayout_Prog03F(bool raw_int_decode = true) {
    VertexLayoutSeed v{};
    v.regs = 0x003F;  // v0 pos, v1 norm, v2 color, v3 bone idx (SHORT4), v4 weights (FLOAT4), v5 uv0
    v.decode = raw_int_decode ? (uint64_t(kDecodeInt) << (3 * 4)) : 0ull;
    v.elements[0] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 0);
    v.elements[1] = PackElem(DXGI_FORMAT_R32G32B32_FLOAT, 0, 12);
    v.elements[2] = PackElem(DXGI_FORMAT_B8G8R8A8_UNORM, 0, 24);
    v.elements[3] = PackElem(raw_int_decode ? DXGI_FORMAT_R16G16B16A16_SINT : DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 28);
    v.elements[4] = PackElem(DXGI_FORMAT_R32G32B32A32_FLOAT, 0, raw_int_decode ? 36 : 44);
    v.elements[5] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, raw_int_decode ? 52 : 60);
    v.buf_count = 1;
    v.strides[0] = raw_int_decode ? 60 : 68;
    return v;
}

VertexLayoutSeed MakeLayout_Prog07F(bool raw_int_decode = true) {
    VertexLayoutSeed v = MakeLayout_Prog03F(raw_int_decode);
    v.regs = 0x007F;  // + v6 uv1 (2-UV skinned mesh material)
    v.elements[6] = PackElem(DXGI_FORMAT_R32G32_FLOAT, 0, raw_int_decode ? 60 : 68);
    v.strides[0] = raw_int_decode ? 68 : 76;
    return v;
}

bool IsValidNv2aVertexProgram(const uint32_t* words, uint32_t instr_count) {
    if (!words || instr_count < 2 || instr_count > 136) return false;
    bool writes_opos = false;
    for (uint32_t i = 0; i < instr_count; ++i) {
        const uint32_t w0 = words[i * 4 + 0];
        const uint32_t w1 = words[i * 4 + 1];
        const uint32_t w3 = words[i * 4 + 3];
        if (w0 != 0u) return false;
        const uint32_t mac = (w1 >> 21) & 0xFu;
        const uint32_t ilu = (w1 >> 25) & 0x7u;
        if (mac > 13u || ilu > 7u) return false;
        const bool is_last = (w3 & 1u) != 0u;
        if (i + 1u < instr_count && is_last) return false;
        if (i + 1u == instr_count && !is_last) return false;
        const uint32_t r = (w3 >> 20) & 0xFu;
        const uint32_t omask = (w3 >> 12) & 0xFu;
        if (r == 12u && (((w3 >> 24) & 0xFu) != 0u || ((w3 >> 16) & 0xFu) != 0u)) writes_opos = true;
        if (omask != 0u && ((w3 >> 11) & 1u) != 0u && (((w3 >> 3) & 0xFu) == 0u)) writes_opos = true;
    }
    return writes_opos;
}

uint16_t DetectReferencedInputs(const std::vector<uint32_t>& prog) {
    uint16_t mask = 0;
    for (size_t i = 0; i + 4 <= prog.size(); i += 4) {
        const uint32_t w1 = prog[i + 1];
        const uint32_t w2 = prog[i + 2];
        const uint32_t w3 = prog[i + 3];
        const bool uses_in =
            (((w2 >> 26) & 3u) == 2u) || (((w2 >> 11) & 3u) == 2u) || (((w3 >> 28) & 3u) == 2u);
        if (uses_in) {
            uint32_t v = (w1 >> 9) & 0xFu;
            mask |= uint16_t(1u << v);
        }
    }
    return mask;
}

// Replicates gpu::MakePixelKey for programmable D3DPIXELSHADERDEF (240 bytes / 60 dwords)
PixelKey BuildProgPixelKey(const uint32_t def[60], const TexInfo tex[4], uint32_t quad, uint32_t alphatest) {
    PixelKey k{};
    std::memset(&k, 0, sizeof(k));
    k.programmable = 1;
    k.count = def[53];
    for (int i = 0; i < 8; ++i) {
        k.a_in[i] = def[i];
        k.a_out[i] = def[26 + i];
        k.rgb_in[i] = def[34 + i];
        k.rgb_out[i] = def[45 + i];
    }
    k.final_abcd = def[8];
    k.final_efg = def[9];
    k.compare_mode = def[42];
    k.dot_mapping = def[55];
    k.input_texture = def[56];
    k.quad = quad;
    k.alphatest = alphatest;

    const uint32_t modes = def[54];
    for (int i = 0; i < 4; ++i) {
        k.tex[i] = tex[i];
        uint32_t m = (modes >> (i * 5)) & 0x1Fu;
        const TexInfo& t = tex[i];
        if (!t.kind && m != 4u && m != 5u && m != 0xAu && m != 0x11u) m = 0u;
        else if (m >= 1u && m <= 3u) m = t.kind == kTexCube ? 3u : (t.kind == kTex3D || t.shadow) ? 2u : 1u;
        else if (m == 0xDu || m == 0xEu) m = t.kind == kTexCube ? 0xEu : 0xDu;
        k.tex_modes |= m << (i * 5);
    }
    return k;
}

struct ScannedVs {
    std::string name;
    std::vector<uint32_t> prog;
};

struct ScannedPs {
    std::vector<std::string> names;
    uint32_t def[60] = {};
    bool has_name(std::string_view needle) const {
        for (const auto& n : names) {
            if (n.find(needle) != std::string::npos) return true;
        }
        return false;
    }
};

struct CompiledVsRef {
    uint64_t hash = 0;
    VertexLayoutSeed layout{};
    uint8_t num_uvs = 1;
};

struct LayerPsRef {
    uint64_t hash = 0;
    uint8_t num_tex = 1;
    bool additive = false;
    bool subtractive = false;
};

struct PlanBuilder {
    AotPlan plan{};
    bool is_vulkan = false;
    uint32_t scanned_archives = 0;

    std::unordered_set<uint64_t> seen_shader_src;
    std::unordered_set<uint64_t> seen_blob_hashes;

    std::unordered_map<uint64_t, ScannedVs> scanned_vs;
    std::vector<uint64_t> scanned_vs_order;
    std::unordered_map<uint64_t, ScannedPs> scanned_ps;
    std::vector<uint64_t> scanned_ps_order;

    // Compiled shader hashes indexed by game role for accurate PSO seeding
    std::vector<CompiledVsRef> mesh_vs;      // zoneMesh, mesh, meshUnlit, skinMesh
    std::vector<CompiledVsRef> shadow_vs;    // shadow, shadowSkinned
    std::vector<CompiledVsRef> generic_vs;   // GenericMesh
    std::vector<CompiledVsRef> generic2d_vs; // GenericMesh2D
    std::vector<CompiledVsRef> mblur_vs;     // MotionBlurMesh
    std::vector<CompiledVsRef> fog_vs;       // PerPixelFog
    std::vector<CompiledVsRef> psimple_vs;   // ParticleSimple
    std::vector<CompiledVsRef> pdistort_vs;  // ParticleDistortion

    std::vector<LayerPsRef> layer_ps;        // layer1*, layer2*, layer3*, layer4* (opaque/atest)
    std::vector<uint64_t> shadow_ps;         // shadow.psh
    std::vector<uint64_t> generic_ps;        // GenericMesh.psh / layer1.psh
    std::vector<uint64_t> generic2d_ps;      // GenericMesh2D.psh
    std::vector<uint64_t> mblur_ps;          // MotionBlurMesh.psh / fullScreenEffect*.psh
    std::vector<uint64_t> sat_ps;            // SaturationAdjustPPMesh.psh
    std::vector<uint64_t> fog_ps;            // PerPixelFog.psh
    std::vector<uint64_t> psimple_ps;        // ParticleSimple.psh
    std::vector<uint64_t> pdistort_ps;       // ParticleDistortion.psh

    uint64_t AddShaderJob(const std::string& hlsl, uint64_t src_key, const char* entry, const char* profile,
                          bool is_pixel) {
        uint64_t blob_hash = ComputeShaderBlobHash(hlsl, entry, profile);
        uint64_t dedup = src_key ? (src_key ^ (blob_hash * 0x9E3779B97F4A7C15ull)) : blob_hash;
        if (seen_shader_src.insert(dedup).second) {
            seen_blob_hashes.insert(blob_hash);
            plan.shaders.push_back(AotShaderJob{blob_hash, src_key, hlsl, entry, profile, is_pixel});
        }
        return blob_hash;
    }

    uint64_t AddFixedVs(const VertexLayoutSeed& lay, const FixedKey& fk, bool quad) {
        uint32_t hkey = lay.fvf_or_handle;
        uint64_t seed = Hash(&hkey, 4, uint64_t(lay.regs) | kDeclarationSalt);
        uint64_t vkey = Hash(&lay.decode, 8, seed);
        if (lay.pretransformed) vkey ^= kPretransformedSalt;
        if (quad) vkey ^= kQuadSalt;
        vkey = Hash(&fk, sizeof(fk), vkey);

        std::string src = ReversedDepthHlsl(FixedVertexHlsl(lay.regs, lay.pretransformed, lay.decode, fk));
        if (quad) src = QuadHlsl(std::move(src));
        return AddShaderJob(src, vkey, "main", "vs_5_0", false);
    }

    uint64_t AddProgVs(const std::vector<uint32_t>& prog, const VertexLayoutSeed& lay, bool quad, bool sprite) {
        uint64_t prog_hash = Hash(prog.data(), prog.size() * 4) | 1ull;
        uint64_t vkey = Hash(&lay.decode, 8, prog_hash ^ uint64_t(lay.regs));
        if (quad) vkey ^= kQuadSalt;
        if (sprite) vkey ^= kSpriteSalt;

        std::string src = VertexProgramHlsl(prog, lay.regs, lay.decode);
        if (sprite) src = SpriteSizeHlslLocal(std::move(src));
        src = ReversedDepthHlsl(std::move(src));
        if (quad) src = QuadHlsl(std::move(src));
        return AddShaderJob(src, vkey, "main", "vs_5_0", false);
    }

    uint64_t AddPixelShader(const PixelKey& pk) {
        uint64_t pkey = Hash(&pk, sizeof(pk));
        uint64_t src_key = pkey ^ kPixelKeySalt;
        std::string src = PixelHlsl(pk);
        return AddShaderJob(src, src_key, "main", "ps_5_0", true);
    }

    void AddPso(uint64_t vs_hash, uint64_t ps_hash, const VertexLayoutSeed& lay, const BlendSeed& bl,
                const DepthStencilSeed& ds, uint32_t strip = 0, uint32_t has_rt = 1) {
        if (!vs_hash || !ps_hash) return;
        AotPsoSeed s{};
        s.vs_hash = vs_hash;
        s.ps_hash = ps_hash;
        s.regs = lay.regs;
        std::memcpy(s.elements, lay.elements, sizeof(s.elements));
        s.buf_count = lay.buf_count;
        std::memcpy(s.strides, lay.strides, sizeof(s.strides));
        s.topo = uint32_t(Topology::Triangles);
        s.strip = strip;
        s.has_rt = has_rt;
        s.has_ds = ds.has_ds;
        s.blend = bl.blend;
        s.src = bl.src;
        s.dst = bl.dst;
        s.op = bl.op;
        s.wmask = bl.wmask;
        s.zen = ds.zen;
        s.zwrite = ds.zwrite;
        s.zfunc = ds.zfunc;
        s.sten = ds.sten;
        s.sfunc = ds.sfunc;
        s.smask = ds.smask;
        s.swmask = ds.swmask;
        s.sfail = ds.sfail;
        s.szfail = ds.szfail;
        s.spass = ds.spass;
        s.cull = 0;
        s.ccw = 0;
        s.fill = 0x1B02;  // D3DFILL_SOLID
        plan.psos.push_back(s);
    }

    void RecordShrxVertexProgram(const std::string& lower_name, const std::vector<uint32_t>& words) {
        uint64_t ph = Hash(words.data(), words.size() * 4) | 1ull;
        if (scanned_vs.find(ph) != scanned_vs.end()) return;
        scanned_vs[ph] = ScannedVs{lower_name, words};
        scanned_vs_order.push_back(ph);
    }

    void RecordShrxPixelShader(const std::string& lower_name, const uint32_t def[60]) {
        uint64_t dh = Hash(def, 60 * sizeof(uint32_t));
        auto it = scanned_ps.find(dh);
        if (it == scanned_ps.end()) {
            ScannedPs sp{};
            sp.names.push_back(lower_name);
            std::memcpy(sp.def, def, sizeof(sp.def));
            scanned_ps[dh] = std::move(sp);
            scanned_ps_order.push_back(dh);
        } else {
            auto& names = it->second.names;
            if (std::find(names.begin(), names.end(), lower_name) == names.end()) {
                names.push_back(lower_name);
            }
        }
    }

    template <typename ReadFn>
    void ScanEspxArchive(uint64_t file_size, ReadFn&& read_at) {
        if (file_size < sizeof(EspxV6Header)) return;
        EspxV6Header hdr{};
        if (read_at(0, &hdr, uint32_t(sizeof(hdr))) != sizeof(hdr)) return;
        if (std::memcmp(hdr.magic, "ESPx", 4) != 0 || hdr.version != 6u) return;
        if (hdr.type_dir_size < 4u || hdr.type_dir_size > (1u << 20)) return;
        if (uint64_t(hdr.type_dir_off) + hdr.type_dir_size > file_size) return;
        if (uint64_t(hdr.entry_tbl_off) + hdr.entry_tbl_size > file_size) return;
        if (uint64_t(hdr.str_tbl_off) + hdr.str_tbl_size > file_size) return;

        scanned_archives++;

        std::vector<uint8_t> type_dir(hdr.type_dir_size);
        if (read_at(hdr.type_dir_off, type_dir.data(), hdr.type_dir_size) != hdr.type_dir_size) return;
        const uint32_t num_types = ReadLe32(type_dir.data());
        if (4ull + uint64_t(num_types) * sizeof(EspxTypeRecord) > type_dir.size()) return;

        for (uint32_t t = 0; t < num_types; ++t) {
            EspxTypeRecord tr{};
            std::memcpy(&tr, type_dir.data() + 4 + size_t(t) * sizeof(EspxTypeRecord), sizeof(tr));
            if (std::memcmp(tr.fourcc, "shrx", 4) != 0) continue;
            if (tr.count == 0u || tr.count > 4096u) continue;
            const uint64_t entries_bytes = uint64_t(tr.count) * sizeof(EspxEntryRecord);
            if (uint64_t(tr.entry_rel_off) + entries_bytes > hdr.entry_tbl_size) continue;

            std::vector<EspxEntryRecord> entries(tr.count);
            if (read_at(uint64_t(hdr.entry_tbl_off) + tr.entry_rel_off, entries.data(), uint32_t(entries_bytes)) !=
                entries_bytes) {
                continue;
            }

            std::vector<uint8_t> payload;
            for (const EspxEntryRecord& er : entries) {
                if (er.data_size < 12u || er.data_size > (256u << 10)) continue;
                if (uint64_t(er.data_file_off) + er.data_size > file_size) continue;

                // Read entry name from string table (bounded 128-byte slice)
                char name_buf[129] = {};
                if (er.name_str_off < hdr.str_tbl_size) {
                    uint32_t nlen = uint32_t(std::min<uint64_t>(128ull, hdr.str_tbl_size - er.name_str_off));
                    read_at(uint64_t(hdr.str_tbl_off) + er.name_str_off, name_buf, nlen);
                    name_buf[nlen] = '\0';
                }
                const std::string base_name = BaseLowerName(name_buf);

                payload.resize(er.data_size);
                if (read_at(er.data_file_off, payload.data(), er.data_size) != er.data_size) continue;
                const uint32_t body_size = ReadLe32(payload.data() + 4);
                if (body_size == 0u || body_size > er.data_size - 8u) continue;
                const uint8_t* body = payload.data() + 8;

                if (EndsWith(base_name, ".vsh")) {
                    if (body_size < 20u) continue;
                    const uint32_t vsh_hdr = ReadLe32(body);
                    const uint32_t magic = vsh_hdr & 0xFFFFu;
                    const uint32_t insns = vsh_hdr >> 16;
                    if (magic != 0x2078u || insns < 2u || insns > 136u) continue;
                    if (4u + insns * 16u > body_size) continue;
                    std::vector<uint32_t> words(size_t(insns) * 4u);
                    std::memcpy(words.data(), body + 4, size_t(insns) * 16u);
                    if (IsValidNv2aVertexProgram(words.data(), insns)) {
                        RecordShrxVertexProgram(base_name, words);
                    }
                } else if (EndsWith(base_name, ".psh")) {
                    if (body_size != 240u) continue;
                    uint32_t def[60];
                    std::memcpy(def, body, sizeof(def));
                    RecordShrxPixelShader(base_name, def);
                }
            }
        }
    }

    void WalkDiscEntry(const kernel::Disc& disc, const kernel::Disc::Entry& entry) {
        if (entry.dir) {
            for (const auto& child : entry.children) {
                WalkDiscEntry(disc, child);
            }
            return;
        }
        if (EndsWith(LowerAscii(entry.name), ".xbox")) {
            ScanEspxArchive(entry.size, [&](uint64_t pos, void* out, uint32_t len) -> uint32_t {
                return disc.Read(entry, pos, out, len);
            });
        }
    }

    void ScanExtractedAssetsFolder() {
        fs::path dir = app::ExeDir();
        std::error_code ec;
        fs::path assets_root;
        for (int i = 0; i < 6; ++i) {
            if (fs::is_directory(dir / "assets" / "data", ec)) {
                assets_root = dir / "assets" / "data";
                break;
            }
            if (!dir.has_parent_path() || dir.parent_path() == dir) break;
            dir = dir.parent_path();
        }
        if (assets_root.empty()) return;

        for (auto it = fs::recursive_directory_iterator(assets_root, ec); !ec && it != fs::recursive_directory_iterator();
             it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            if (!EndsWith(LowerAscii(it->path().filename().string()), ".xbox")) continue;
            uint64_t fsz = it->file_size(ec);
            if (ec || fsz < sizeof(EspxV6Header)) continue;
            FILE* f = OpenRead(it->path());
            if (!f) continue;
            ScanEspxArchive(fsz, [&](uint64_t pos, void* out, uint32_t len) -> uint32_t {
                if (pos >= fsz) return 0u;
#ifdef _WIN32
                if (_fseeki64(f, static_cast<__int64>(pos), SEEK_SET) != 0) return 0u;
#else
                if (std::fseek(f, static_cast<long>(pos), SEEK_SET) != 0) return 0u;
#endif
                return uint32_t(std::fread(out, 1, len, f));
            });
            std::fclose(f);
        }
    }

    void ScanMountedSources() {
        if (const kernel::Disc* disc = kernel::MountedDisc()) {
            if (const kernel::Disc::Entry* root = disc->Find("")) {
                WalkDiscEntry(*disc, *root);
            }
        } else {
            ScanExtractedAssetsFolder();
        }
        plan.scanned_vs_programs = uint32_t(scanned_vs.size());
        plan.scanned_ps_defs = uint32_t(scanned_ps.size());
    }

    void EmitScannedProgrammableShaders() {
        // 1. Translate all discovered .vsh NV2A vertex programs with their exact runtime declaration permutations
        const VertexLayoutSeed lay_025 = MakeLayout_Prog025();
        const VertexLayoutSeed lay_065 = MakeLayout_Prog065();
        const VertexLayoutSeed lay_027 = MakeLayout_Prog027();
        const VertexLayoutSeed lay_067 = MakeLayout_Prog067();
        const VertexLayoutSeed lay_0e7 = MakeLayout_Prog0E7();
        const VertexLayoutSeed lay_1e7 = MakeLayout_Prog1E7();
        const VertexLayoutSeed lay_03f_raw = MakeLayout_Prog03F(true);
        const VertexLayoutSeed lay_03f_flt = MakeLayout_Prog03F(false);
        const VertexLayoutSeed lay_07f_raw = MakeLayout_Prog07F(true);
        const VertexLayoutSeed lay_07f_flt = MakeLayout_Prog07F(false);

        for (uint64_t ph : scanned_vs_order) {
            const ScannedVs& sv = scanned_vs[ph];
            const std::string& nm = sv.name;
            const auto& prog = sv.prog;

            if (nm == "particledistortion.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_065, false, false);
                AddProgVs(prog, lay_065, true, false);
                pdistort_vs.push_back({h0, lay_065});
            } else if (nm == "particlesimple.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_025, false, false);
                AddProgVs(prog, lay_025, true, false);
                psimple_vs.push_back({h0, lay_025});
            } else if (nm == "genericmesh.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_025, false, false);
                AddProgVs(prog, lay_025, true, false);
                generic_vs.push_back({h0, lay_025});
            } else if (nm == "genericmesh2d.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_025, false, false);
                uint64_t hq = AddProgVs(prog, lay_025, true, false);
                generic2d_vs.push_back({h0, lay_025});
                generic2d_vs.push_back({hq, lay_025});
            } else if (nm == "motionblurmesh.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_025, false, false);
                uint64_t hq = AddProgVs(prog, lay_025, true, false);
                mblur_vs.push_back({h0, lay_025});
                mblur_vs.push_back({hq, lay_025});
            } else if (nm == "perpixelfog.vsh") {
                uint64_t h0 = AddProgVs(prog, lay_025, false, false);
                uint64_t hq = AddProgVs(prog, lay_025, true, false);
                fog_vs.push_back({h0, lay_025});
                fog_vs.push_back({hq, lay_025});
            } else if (nm == "zonemesh.vsh") {
                mesh_vs.push_back({AddProgVs(prog, lay_027, false, false), lay_027, 1});
                mesh_vs.push_back({AddProgVs(prog, lay_067, false, false), lay_067, 2});
                mesh_vs.push_back({AddProgVs(prog, lay_0e7, false, false), lay_0e7, 3});
                mesh_vs.push_back({AddProgVs(prog, lay_1e7, false, false), lay_1e7, 4});
            } else if (nm == "mesh.vsh" || nm == "meshunlit.vsh") {
                mesh_vs.push_back({AddProgVs(prog, lay_027, false, false), lay_027, 1});
                mesh_vs.push_back({AddProgVs(prog, lay_067, false, false), lay_067, 2});
                mesh_vs.push_back({AddProgVs(prog, lay_0e7, false, false), lay_0e7, 3});
                if (nm == "meshunlit.vsh") {
                    AddProgVs(prog, lay_027, true, false);
                    AddProgVs(prog, lay_067, true, false);
                    AddProgVs(prog, lay_0e7, true, false);
                }
            } else if (nm == "shadow.vsh") {
                for (const auto& lay : {lay_027, lay_067, lay_0e7}) {
                    uint64_t h0 = AddProgVs(prog, lay, false, false);
                    AddProgVs(prog, lay, true, false);
                    shadow_vs.push_back({h0, lay, 1});
                }
            } else if (nm == "skinmesh.vsh") {
                uint64_t h1 = AddProgVs(prog, lay_03f_raw, false, false);
                AddProgVs(prog, lay_03f_flt, false, false);
                uint64_t h2 = AddProgVs(prog, lay_07f_raw, false, false);
                AddProgVs(prog, lay_07f_flt, false, false);
                mesh_vs.push_back({h1, lay_03f_raw, 1});
                mesh_vs.push_back({h2, lay_07f_raw, 2});
            } else if (nm == "shadowskinned.vsh") {
                uint64_t h1 = AddProgVs(prog, lay_03f_raw, false, false);
                AddProgVs(prog, lay_03f_flt, false, false);
                uint64_t h2 = AddProgVs(prog, lay_07f_raw, false, false);
                AddProgVs(prog, lay_07f_flt, false, false);
                shadow_vs.push_back({h1, lay_03f_raw, 1});
                shadow_vs.push_back({h2, lay_07f_raw, 2});
            } else {
                // Generic structural fallback for any additional .vsh
                const uint16_t ref_mask = DetectReferencedInputs(prog);
                const bool skinned = (ref_mask & 0x0018u) != 0u;
                if (skinned) {
                    AddProgVs(prog, lay_03f_raw, false, false);
                    AddProgVs(prog, lay_07f_raw, false, false);
                } else {
                    for (const auto& lay : {lay_025, lay_065, lay_027, lay_067, lay_0e7}) {
                        if ((ref_mask & lay.regs) == ref_mask) AddProgVs(prog, lay, false, false);
                    }
                }
            }
        }

        // 2. Translate all discovered 240-byte .psh D3DPIXELSHADERDEF definitions across active texture & state variants
        for (uint64_t dh : scanned_ps_order) {
            const ScannedPs& sp = scanned_ps[dh];
            const uint32_t raw_modes = sp.def[54];

            TexInfo base_tex[4]{};
            uint32_t active_stages = 0;
            for (int i = 0; i < 4; ++i) {
                uint32_t m = (raw_modes >> (i * 5)) & 0x1Fu;
                if (m != 0u) {
                    base_tex[i].kind = (m == 3u || m == 0xEu) ? kTexCube : kTex2D;
                    active_stages++;
                }
            }

            const bool is_layer = sp.has_name("layer");
            const bool is_shadow = sp.has_name("shadow");
            const bool is_generic = sp.has_name("genericmesh.psh");
            const bool is_generic2d = sp.has_name("genericmesh2d");
            const bool is_mblur = sp.has_name("motionblur") || sp.has_name("fullscreeneffect");
            const bool is_sat = sp.has_name("saturationadjust");
            const bool is_fog = sp.has_name("perpixelfog");
            const bool is_psimple = sp.has_name("particlesimple");
            const bool is_pdistort = sp.has_name("particledistortion");
            const bool is_quad_capable =
                is_generic || is_generic2d || is_mblur || is_sat || is_fog || is_psimple || is_pdistort || is_shadow;

            // Core swizzled texture path: alphatest in {0, 1}, plus quad=1 for 2D/effect/particle shaders
            for (uint32_t quad = 0; quad <= (is_quad_capable ? 1u : 0u); ++quad) {
                for (uint32_t atest = 0; atest <= 1u; ++atest) {
                    uint64_t h = AddPixelShader(BuildProgPixelKey(sp.def, base_tex, quad, atest));
                    if (quad == 0) {
                        if (is_layer) {
                            layer_ps.push_back(LayerPsRef{
                                h,
                                uint8_t(std::max<uint32_t>(1u, active_stages)),
                                sp.has_name("additive"),
                                sp.has_name("subtractive"),
                            });
                        }
                        if (is_shadow) shadow_ps.push_back(h);
                        if (is_generic) generic_ps.push_back(h);
                        if (is_psimple) psimple_ps.push_back(h);
                        if (is_pdistort) pdistort_ps.push_back(h);
                    }
                    if (is_generic2d && atest == 0) generic2d_ps.push_back(h);
                    if (is_mblur && atest == 0) mblur_ps.push_back(h);
                    if (is_sat && atest == 0) sat_ps.push_back(h);
                    if (is_fog && atest == 0) fog_ps.push_back(h);
                }
            }

            // 1-texture unbound fallback (tex[0].kind = kTexNone) for untextured draws using layer1/genericmesh/shadow
            if (active_stages == 1u) {
                TexInfo none_tex[4]{};
                for (uint32_t atest = 0; atest <= 1u; ++atest) {
                    uint64_t h0 = AddPixelShader(BuildProgPixelKey(sp.def, none_tex, 0, atest));
                    if (is_shadow) shadow_ps.push_back(h0);
                    if (is_generic) generic_ps.push_back(h0);
                    if (is_generic2d && atest == 0) generic2d_ps.push_back(h0);
                    if (is_quad_capable) {
                        uint64_t h1 = AddPixelShader(BuildProgPixelKey(sp.def, none_tex, 1, atest));
                        if (is_generic2d && atest == 0) generic2d_ps.push_back(h1);
                    }
                }
            }

            // Post-process / render-target / linear-rect texture variants (kTexTarget, kTexWide, rect=1)
            if (is_mblur || is_sat || is_generic2d || is_shadow) {
                for (uint8_t rect : {uint8_t(0), uint8_t(1)}) {
                    for (uint8_t fl : {uint8_t(0), uint8_t(kTexTarget), uint8_t(kTexTarget | kTexWide)}) {
                        if (rect == 0 && fl == 0) continue;
                        TexInfo rt_tex[4];
                        std::memcpy(rt_tex, base_tex, sizeof(rt_tex));
                        rt_tex[0].rect = rect;
                        rt_tex[0].flags = fl;
                        for (uint32_t quad = 0; quad <= 1u; ++quad) {
                            for (uint32_t atest = 0; atest <= 1u; ++atest) {
                                uint64_t h = AddPixelShader(BuildProgPixelKey(sp.def, rt_tex, quad, atest));
                                if (atest == 0) {
                                    if (is_mblur) mblur_ps.push_back(h);
                                    if (is_sat) sat_ps.push_back(h);
                                    if (is_generic2d) generic2d_ps.push_back(h);
                                    if (is_shadow && quad == 0) shadow_ps.push_back(h);
                                }
                            }
                        }
                    }
                }
            } else if (is_pdistort) {
                // Stage 1 samples backbuffer RT (may be linear or swizzled, kTexTarget / kTexWide)
                for (uint8_t rect : {uint8_t(0), uint8_t(1)}) {
                    for (uint8_t fl : {uint8_t(0), uint8_t(kTexTarget), uint8_t(kTexTarget | kTexWide)}) {
                        if (rect == 0 && fl == 0) continue;
                        TexInfo dt_tex[4];
                        std::memcpy(dt_tex, base_tex, sizeof(dt_tex));
                        dt_tex[1].rect = rect;
                        dt_tex[1].flags = fl;
                        for (uint32_t quad = 0; quad <= 1u; ++quad) {
                            for (uint32_t atest = 0; atest <= 1u; ++atest) {
                                uint64_t h = AddPixelShader(BuildProgPixelKey(sp.def, dt_tex, quad, atest));
                                if (quad == 0 && atest == 0) {
                                    pdistort_ps.push_back(h);
                                }
                            }
                        }
                    }
                }
            } else if (is_fog) {
                // PerPixelFog: stage 0 reads depth/color target, stages 1 & 2 are DPNDNT_GB 2D lookup textures
                for (uint8_t rect0 : {uint8_t(0), uint8_t(1)}) {
                    for (uint8_t fl0 : {uint8_t(0), uint8_t(kTexTarget), uint8_t(kTexTarget | kTexWide)}) {
                        if (rect0 == 0 && fl0 == 0) continue;
                        TexInfo fg_tex[4];
                        std::memcpy(fg_tex, base_tex, sizeof(fg_tex));
                        fg_tex[0].rect = rect0;
                        fg_tex[0].flags = fl0;
                        for (uint32_t quad = 0; quad <= 1u; ++quad) {
                            uint64_t h = AddPixelShader(BuildProgPixelKey(sp.def, fg_tex, quad, 0));
                            AddPixelShader(BuildProgPixelKey(sp.def, fg_tex, quad, 1));
                            fog_ps.push_back(h);
                        }
                    }
                }
            }
        }
    }

    void SeedFixedFunctionAndBuildPsos() {
        FixedKey fk_default{};
        std::memset(&fk_default, 0, sizeof(fk_default));
        fk_default.tex[0] = 0x2000u;
        fk_default.tex[1] = 0x2001u;
        fk_default.tex[2] = 0x2002u;
        fk_default.tex[3] = 0x2003u;

        FixedKey fk_t0{};
        std::memset(&fk_t0, 0, sizeof(fk_t0));
        fk_t0.tex[0] = 0x2000u;
        fk_t0.tex[1] = 0x2000u;
        fk_t0.tex[2] = 0x2000u;
        fk_t0.tex[3] = 0x2000u;

        const VertexLayoutSeed lay_104 = MakeLayout_Fvf104();
        const VertexLayoutSeed lay_142 = MakeLayout_Fvf142();
        const VertexLayoutSeed lay_144 = MakeLayout_Fvf144();
        const VertexLayoutSeed lay_209f = MakeLayout_Decl209Float();
        const VertexLayoutSeed lay_209s = MakeLayout_Decl209Short2();

        const uint64_t vs_104_q = AddFixedVs(lay_104, fk_default, true);
        const uint64_t vs_104_n = AddFixedVs(lay_104, fk_default, false);
        const uint64_t vs_142_q = AddFixedVs(lay_142, fk_default, true);
        const uint64_t vs_142_n = AddFixedVs(lay_142, fk_default, false);
        const uint64_t vs_144_q = AddFixedVs(lay_144, fk_default, true);
        const uint64_t vs_144_n = AddFixedVs(lay_144, fk_default, false);
        const uint64_t vs_209f_q = AddFixedVs(lay_209f, fk_default, true);
        const uint64_t vs_209f_n = AddFixedVs(lay_209f, fk_default, false);
        const uint64_t vs_209s_q = AddFixedVs(lay_209s, fk_default, true);
        const uint64_t vs_209s_n = AddFixedVs(lay_209s, fk_default, false);
        AddFixedVs(lay_209f, fk_t0, true);
        AddFixedVs(lay_209f, fk_t0, false);
        AddFixedVs(lay_209s, fk_t0, true);
        AddFixedVs(lay_209s, fk_t0, false);

        // Copyright-clean numeric fixed-function PixelKey table (FMV, HUD, UI, Fonts, untextured)
        // Note: when the title leaves D3D8 stages 1..3 enabled with no texture bound, MakePixelKey's
        // PassMissingTexture rewrites stages 1..3 to SELECTARG1(CURRENT) + ALPHAOP=DISABLE (pass_s13=true).
        auto make_ff_pk = [](uint32_t c_op0, uint32_t c_a10, uint32_t c_a20, uint32_t a_op0, uint32_t a_a10,
                             uint32_t a_a20, uint8_t tex0_kind, uint8_t tex0_rect, uint8_t tex0_flags, uint32_t proj,
                             uint32_t quad, uint32_t alphatest, bool pass_s13 = false) {
            PixelKey pk{};
            std::memset(&pk, 0, sizeof(pk));
            pk.ff[0][0] = c_op0;
            pk.ff[0][1] = c_a10;
            pk.ff[0][2] = c_a20;
            pk.ff[0][3] = kTaCurrent;
            pk.ff[0][4] = a_op0;
            pk.ff[0][5] = a_a10;
            pk.ff[0][6] = a_a20;
            pk.ff[0][7] = kTaCurrent;
            pk.ff[0][8] = kTaCurrent;
            if (pass_s13) {
                for (int st = 1; st < 4; ++st) {
                    pk.ff[st][0] = kTopSelectArg1;
                    pk.ff[st][1] = kTaCurrent;
                    pk.ff[st][2] = kTaCurrent;
                    pk.ff[st][3] = kTaCurrent;
                    pk.ff[st][4] = kTopDisable;
                    pk.ff[st][5] = kTaCurrent;
                    pk.ff[st][6] = kTaCurrent;
                    pk.ff[st][7] = kTaCurrent;
                    pk.ff[st][8] = kTaCurrent;
                }
            } else {
                pk.ff[1][0] = kTopDisable;
                pk.ff[1][4] = kTopDisable;
            }
            pk.tex[0].kind = tex0_kind;
            pk.tex[0].rect = tex0_rect;
            pk.tex[0].flags = tex0_flags;
            pk.proj = proj;
            pk.quad = quad;
            pk.alphatest = alphatest;
            return pk;
        };

        uint64_t ps_fmv_quad = 0;
        uint64_t ps_fmv_p13_q0 = 0;   // CRI Sofdec FMV: SELECTARG1(TEX), ALPHAOP=DISABLE, pass_s13, rect=1, quad=1, atest=0
        uint64_t ps_fmv_p13_q1 = 0;   // CRI Sofdec FMV: same with atest=1
        uint64_t ps_ui_mod_q = 0;
        uint64_t ps_ui_mod_n = 0;
        uint64_t ps_ui_notex_q = 0;
        uint64_t ps_ui_notex_n = 0;
        uint64_t ps_ui_mod[2][2][2] = {};         // [rect][quad][atest] stage1=DISABLE
        uint64_t ps_ui_p13_mod[2][2][2] = {};     // [rect][quad][atest] stages1..3=PassMissingTexture
        uint64_t ps_ui_p13_mod_da[2][2][2] = {};  // [rect][quad][atest] ALPHAOP=DISABLE
        uint64_t ps_ui_p13_notex[2][2] = {};      // [quad][atest]

        for (uint32_t quad = 0; quad <= 1u; ++quad) {
            for (uint32_t atest = 0; atest <= 1u; ++atest) {
                uint64_t h_untex = AddPixelShader(make_ff_pk(kTopSelectArg1, kTaCurrent, kTaCurrent, kTopSelectArg1,
                                                             kTaCurrent, kTaCurrent, kTexNone, 0, 0, 0, quad, atest));
                if (quad && !atest) ps_ui_notex_q = h_untex;
                if (!quad && !atest) ps_ui_notex_n = h_untex;
                AddPixelShader(make_ff_pk(kTopSelectArg1, kTaDiffuse, kTaCurrent, kTopSelectArg1, kTaDiffuse,
                                          kTaCurrent, kTexNone, 0, 0, 0, quad, atest));
                AddPixelShader(make_ff_pk(kTopDisable, kTaTexture, kTaCurrent, kTopDisable, kTaTexture, kTaCurrent,
                                          kTexNone, 0, 0, 0, quad, atest));
                ps_ui_p13_notex[quad][atest] = AddPixelShader(make_ff_pk(
                    kTopSelectArg1, kTaCurrent, kTaCurrent, kTopDisable, kTaCurrent, kTaCurrent, kTexNone, 0, 0, 0,
                    quad, atest, true));
                AddPixelShader(make_ff_pk(kTopSelectArg1, kTaCurrent, kTaCurrent, kTopSelectArg1, kTaCurrent,
                                          kTaCurrent, kTexNone, 0, 0, 0, quad, atest, true));

                for (uint8_t rect = 0; rect <= 1u; ++rect) {
                    uint64_t h_sel = AddPixelShader(make_ff_pk(kTopSelectArg1, kTaTexture, kTaCurrent, kTopSelectArg1,
                                                               kTaTexture, kTaCurrent, kTex2D, rect, 0, 0, quad, atest));
                    if (quad && !atest && rect) ps_fmv_quad = h_sel;

                    // Stage 0 SELECTARG1(TEX) + ALPHAOP=DISABLE (both stage1=DISABLE and stages 1..3 PassMissingTexture)
                    AddPixelShader(make_ff_pk(kTopSelectArg1, kTaTexture, kTaCurrent, kTopDisable, kTaTexture,
                                              kTaCurrent, kTex2D, rect, 0, 0, quad, atest, false));
                    uint64_t h_sel_p13 = AddPixelShader(make_ff_pk(
                        kTopSelectArg1, kTaTexture, kTaCurrent, kTopDisable, kTaTexture, kTaCurrent, kTex2D, rect, 0,
                        0, quad, atest, true));
                    if (rect && quad && !atest) ps_fmv_p13_q0 = h_sel_p13;
                    if (rect && quad && atest) ps_fmv_p13_q1 = h_sel_p13;

                    uint64_t h_mod = AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaCurrent, kTopModulate,
                                                               kTaTexture, kTaCurrent, kTex2D, rect, 0, 0, quad, atest));
                    ps_ui_mod[rect][quad][atest] = h_mod;
                    if (quad && !atest && !rect) ps_ui_mod_q = h_mod;
                    if (!quad && !atest && !rect) ps_ui_mod_n = h_mod;

                    // Stage 0 MODULATE(TEX, CURRENT) + stages 1..3 PassMissingTexture (Psi-Ops UI / Fonts / HUD)
                    ps_ui_p13_mod[rect][quad][atest] = AddPixelShader(make_ff_pk(
                        kTopModulate, kTaTexture, kTaCurrent, kTopModulate, kTaTexture, kTaCurrent, kTex2D, rect, 0,
                        0, quad, atest, true));
                    ps_ui_p13_mod_da[rect][quad][atest] = AddPixelShader(make_ff_pk(
                        kTopModulate, kTaTexture, kTaCurrent, kTopDisable, kTaTexture, kTaCurrent, kTex2D, rect, 0,
                        0, quad, atest, true));

                    AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaDiffuse, kTopModulate, kTaTexture,
                                              kTaDiffuse, kTex2D, rect, 0, 0, quad, atest));
                    AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaCurrent, kTopSelectArg1, kTaTexture,
                                              kTaCurrent, kTex2D, rect, 0, 0, quad, atest));
                    AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaCurrent, kTopSelectArg2, kTaTexture,
                                              kTaCurrent, kTex2D, rect, 0, 0, quad, atest));
                }

                // Prog-VS with FFP PS fallback (SetPixelShader(0) during debug/special draws)
                AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaCurrent, kTopModulate, kTaTexture, kTaCurrent,
                                          kTex2D, 0, 0, 1u, quad, atest));
                AddPixelShader(make_ff_pk(kTopSelectArg1, kTaCurrent, kTaCurrent, kTopSelectArg1, kTaCurrent,
                                          kTaCurrent, kTexNone, 0, 0, 1u, quad, atest));
            }
        }

        // Render-target FFP post-process passes
        for (uint8_t flags : {uint8_t(kTexTarget), uint8_t(kTexTarget | kTexWide)}) {
            for (uint32_t quad = 0; quad <= 1u; ++quad) {
                AddPixelShader(make_ff_pk(kTopSelectArg1, kTaTexture, kTaCurrent, kTopSelectArg1, kTaTexture,
                                          kTaCurrent, kTex2D, 0, flags, 0, quad, 0));
                AddPixelShader(make_ff_pk(kTopModulate, kTaTexture, kTaCurrent, kTopModulate, kTaTexture, kTaCurrent,
                                          kTex2D, 0, flags, 0, quad, 0));
            }
        }

        // Standard numeric blend and depth/stencil state seeds
        const BlendSeed bl_opaque_rgba{0, 0, 0, 0, 15};
        const BlendSeed bl_opaque_rgb{0, 0, 0, 0, 7};
        const BlendSeed bl_depth_only{0, 0, 0, 0, 0};
        const BlendSeed bl_alpha_rgb{1, kBlendSrcAlpha, kBlendInvSrcAlpha, kBlendOpAdd, 7};
        const BlendSeed bl_alpha_rgba{1, kBlendSrcAlpha, kBlendInvSrcAlpha, kBlendOpAdd, 15};
        const BlendSeed bl_additive{1, kBlendSrcAlpha, kBlendOne, kBlendOpAdd, 7};
        const BlendSeed bl_subtractive{1, kBlendSrcAlpha, kBlendOne, kBlendOpRevSub, 7};

        const DepthStencilSeed ds_2d_nods{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        const DepthStencilSeed ds_2d_off{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        const DepthStencilSeed ds_3d_opaque{1, 1, 1, kCmpLessEqual, 0, 0, 0, 0, 0, 0, 0};
        const DepthStencilSeed ds_3d_trans{1, 1, 0, kCmpLessEqual, 0, 0, 0, 0, 0, 0, 0};
        const DepthStencilSeed ds_sten_write{1, 0, 0, 0, 1, kCmpAlways, 255, 255, kStenKeep, kStenKeep, kStenZero};
        const DepthStencilSeed ds_sten_incr{1, 0, 0, 0, 1, kCmpAlways, 255, 255, kStenKeep, kStenKeep, kStenIncr};
        const DepthStencilSeed ds_sten_test{1, 0, 0, 0, 1, kCmpEqual, 255, 255, kStenKeep, kStenKeep, kStenKeep};
        const DepthStencilSeed ds_3d_opaque_sten_zero{1, 1, 1, kCmpLessEqual, 1, kCmpAlways, 255, 255, kStenKeep,
                                                      kStenKeep, kStenZero};
        const DepthStencilSeed ds_3d_shadow_test{1, 1, 0, kCmpLessEqual, 1, kCmpEqual, 255, 255, kStenKeep, kStenKeep,
                                                 kStenIncr};

        const uint32_t max_strip = is_vulkan ? 1u : 0u;
        for (uint32_t strip = 0; strip <= max_strip; ++strip) {
            // 1. CRI Sofdec FMV, 2D UI, Fonts, SaturationAdjust FFP PSOs
            for (uint64_t fmv_ps : {ps_fmv_quad, ps_fmv_p13_q0, ps_fmv_p13_q1}) {
                AddPso(vs_104_q, fmv_ps, lay_104, bl_opaque_rgba, ds_2d_nods, strip);
                AddPso(vs_104_q, fmv_ps, lay_104, bl_opaque_rgba, ds_2d_off, strip);
                AddPso(vs_104_q, fmv_ps, lay_104, bl_alpha_rgb, ds_2d_nods, strip);
                AddPso(vs_104_q, fmv_ps, lay_104, bl_alpha_rgb, ds_sten_test, strip);
            }
            AddPso(vs_104_n, ps_fmv_quad, lay_104, bl_opaque_rgba, ds_2d_off, strip);

            for (const auto& bl : {bl_opaque_rgb, bl_alpha_rgb, bl_alpha_rgba, bl_additive}) {
                AddPso(vs_142_q, ps_ui_mod_q, lay_142, bl, ds_2d_off, strip);
                AddPso(vs_142_n, ps_ui_mod_n, lay_142, bl, ds_2d_off, strip);
                AddPso(vs_144_q, ps_ui_mod_q, lay_144, bl, ds_2d_off, strip);
                AddPso(vs_144_n, ps_ui_mod_n, lay_144, bl, ds_2d_off, strip);
                AddPso(vs_209f_q, ps_ui_mod_q, lay_209f, bl, ds_2d_off, strip);
                AddPso(vs_209f_n, ps_ui_mod_n, lay_209f, bl, ds_2d_off, strip);
                AddPso(vs_209s_q, ps_ui_mod_q, lay_209s, bl, ds_2d_off, strip);
                AddPso(vs_209s_n, ps_ui_mod_n, lay_209s, bl, ds_2d_off, strip);
            }
            // Exact Psi-Ops UI / Font / Menu PSOs (both stage1=DISABLE and stages 1..3 PassMissingTexture)
            for (int rect = 0; rect <= 1; ++rect) {
                for (int atest = 0; atest <= 1; ++atest) {
                    for (int p13 = 0; p13 <= 1; ++p13) {
                        const uint64_t ps_n = p13 ? ps_ui_p13_mod[rect][0][atest] : ps_ui_mod[rect][0][atest];
                        const uint64_t ps_q = p13 ? ps_ui_p13_mod[rect][1][atest] : ps_ui_mod[rect][1][atest];
                        // Non-quad UI & Fonts (Z-test LEQUAL no-write, alpha RGBA/RGB)
                        for (const auto& bl : {bl_alpha_rgb, bl_alpha_rgba}) {
                            AddPso(vs_142_n, ps_n, lay_142, bl, ds_3d_trans, strip);
                            AddPso(vs_209f_n, ps_n, lay_209f, bl, ds_3d_trans, strip);
                            AddPso(vs_209s_n, ps_n, lay_209s, bl, ds_3d_trans, strip);
                            AddPso(vs_209f_n, ps_n, lay_209f, bl, ds_2d_off, strip);
                            AddPso(vs_209s_n, ps_n, lay_209s, bl, ds_2d_off, strip);
                        }
                        // Quad UI overlays & stencil masks
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_depth_only, ds_sten_write, strip);
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_alpha_rgb, ds_2d_nods, strip);
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_alpha_rgb, ds_2d_off, strip);
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_alpha_rgb, ds_3d_trans, strip);
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_alpha_rgb, ds_sten_incr, strip);
                        AddPso(vs_209f_q, ps_q, lay_209f, bl_alpha_rgb, ds_sten_test, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_depth_only, ds_sten_write, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_alpha_rgb, ds_2d_nods, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_alpha_rgb, ds_2d_off, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_alpha_rgb, ds_3d_trans, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_alpha_rgb, ds_sten_incr, strip);
                        AddPso(vs_209s_q, ps_q, lay_209s, bl_alpha_rgb, ds_sten_test, strip);
                    }

                    // Stage 0 MODULATE(TEX, CURRENT) + ALPHAOP=DISABLE (LEVEL97C shell/quit-to-menu & 2D UI)
                    const uint64_t ps_da_n = ps_ui_p13_mod_da[rect][0][atest];
                    const uint64_t ps_da_q = ps_ui_p13_mod_da[rect][1][atest];
                    for (const auto& bl : {bl_alpha_rgb, bl_alpha_rgba, bl_opaque_rgb}) {
                        AddPso(vs_209f_n, ps_da_n, lay_209f, bl, ds_3d_trans, strip);
                        AddPso(vs_209s_n, ps_da_n, lay_209s, bl, ds_3d_trans, strip);
                        AddPso(vs_209f_n, ps_da_n, lay_209f, bl, ds_2d_off, strip);
                        AddPso(vs_209s_n, ps_da_n, lay_209s, bl, ds_2d_off, strip);
                        AddPso(vs_209f_q, ps_da_q, lay_209f, bl, ds_3d_trans, strip);
                        AddPso(vs_209s_q, ps_da_q, lay_209s, bl, ds_3d_trans, strip);
                        AddPso(vs_209f_q, ps_da_q, lay_209f, bl, ds_2d_off, strip);
                        AddPso(vs_209s_q, ps_da_q, lay_209s, bl, ds_2d_off, strip);
                        AddPso(vs_209f_q, ps_da_q, lay_209f, bl, ds_2d_nods, strip);
                        AddPso(vs_209s_q, ps_da_q, lay_209s, bl, ds_2d_nods, strip);
                    }
                }
            }
            for (int atest = 0; atest <= 1; ++atest) {
                AddPso(vs_209f_q, ps_ui_p13_notex[1][atest], lay_209f, bl_depth_only, ds_sten_write, strip);
                AddPso(vs_209f_q, ps_ui_p13_notex[1][atest], lay_209f, bl_alpha_rgb, ds_2d_nods, strip);
                AddPso(vs_209f_q, ps_ui_p13_notex[1][atest], lay_209f, bl_alpha_rgb, ds_2d_off, strip);
                AddPso(vs_209f_q, ps_ui_p13_notex[1][atest], lay_209f, bl_alpha_rgb, ds_3d_trans, strip);
                AddPso(vs_209f_q, ps_ui_p13_notex[1][atest], lay_209f, bl_alpha_rgb, ds_sten_incr, strip);
                AddPso(vs_209f_n, ps_ui_p13_notex[0][atest], lay_209f, bl_alpha_rgb, ds_3d_trans, strip);
                AddPso(vs_209s_n, ps_ui_p13_notex[0][atest], lay_209s, bl_alpha_rgb, ds_3d_trans, strip);
            }
            AddPso(vs_209f_q, ps_ui_notex_q, lay_209f, bl_alpha_rgb, ds_2d_off, strip);
            AddPso(vs_209f_n, ps_ui_notex_n, lay_209f, bl_alpha_rgb, ds_2d_off, strip);
            AddPso(vs_209f_q, ps_ui_notex_q, lay_209f, bl_depth_only, ds_sten_write, strip);
            AddPso(vs_209f_q, ps_ui_notex_q, lay_209f, bl_depth_only, ds_sten_incr, strip);
            AddPso(vs_209f_n, ps_ui_mod_n, lay_209f, bl_alpha_rgb, ds_sten_test, strip);
            for (uint64_t ps : sat_ps) {
                AddPso(vs_142_q, ps, lay_142, bl_opaque_rgb, ds_2d_off, strip);
                AddPso(vs_142_q, ps, lay_142, bl_alpha_rgb, ds_2d_off, strip);
            }

            // 2. 3D Mesh VS (zoneMesh, mesh, meshUnlit, skinMesh) x Material Layer PS (UV-count matched)
            for (const auto& vs : mesh_vs) {
                for (const LayerPsRef& lps : layer_ps) {
                    if (lps.num_tex > vs.num_uvs && !(lps.num_tex == 2 && lps.additive)) continue;
                    AddPso(vs.hash, lps.hash, vs.layout, bl_opaque_rgb, ds_3d_opaque, strip);
                    AddPso(vs.hash, lps.hash, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    if (lps.num_tex == 1 || lps.additive) AddPso(vs.hash, lps.hash, vs.layout, bl_additive, ds_3d_trans, strip);
                    if (lps.num_tex == 1 || lps.subtractive) AddPso(vs.hash, lps.hash, vs.layout, bl_subtractive, ds_3d_trans, strip);
                    // Depth-only Z-prepass (wmask=0) & character/prop shadow stencil clear pass
                    if (lps.num_tex <= 2) {
                        AddPso(vs.hash, lps.hash, vs.layout, bl_depth_only, ds_3d_opaque, strip);
                    }
                    if (lps.num_tex == 1) {
                        AddPso(vs.hash, lps.hash, vs.layout, bl_opaque_rgb, ds_3d_opaque_sten_zero, strip);
                        AddPso(vs.hash, lps.hash, vs.layout, bl_opaque_rgb, ds_3d_trans, strip);
                        AddPso(vs.hash, lps.hash, vs.layout, bl_alpha_rgb, ds_3d_opaque, strip);
                        AddPso(vs.hash, lps.hash, vs.layout, bl_alpha_rgb, ds_3d_shadow_test, strip);
                    }
                }
            }

            // 3. Shadow VS (shadow, shadowSkinned) x shadow.psh
            for (const auto& vs : shadow_vs) {
                for (uint64_t ps : shadow_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_3d_opaque, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_shadow_test, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_depth_only, ds_sten_incr, strip);
                }
            }

            // 4. Particles (ParticleSimple, ParticleDistortion)
            for (const auto& vs : psimple_vs) {
                for (uint64_t ps : psimple_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_2d_off, strip);
                }
            }
            for (const auto& vs : pdistort_vs) {
                for (uint64_t ps : pdistort_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                }
            }

            // 5. GenericMesh, GenericMesh2D, MotionBlurMesh, PerPixelFog
            for (const auto& vs : generic_vs) {
                for (uint64_t ps : generic_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_3d_opaque, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgba, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_depth_only, ds_3d_opaque, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_2d_off, strip);
                }
            }
            for (const auto& vs : generic2d_vs) {
                for (uint64_t ps : generic2d_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgba, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_sten_test, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_2d_off, strip);
                }
            }
            for (const auto& vs : mblur_vs) {
                for (uint64_t ps : mblur_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgba, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_sten_test, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_sten_test, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_subtractive, ds_2d_off, strip);
                }
            }
            for (const auto& vs : fog_vs) {
                for (uint64_t ps : fog_ps) {
                    AddPso(vs.hash, ps, vs.layout, bl_opaque_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_2d_nods, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_alpha_rgb, ds_3d_trans, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_2d_off, strip);
                    AddPso(vs.hash, ps, vs.layout, bl_additive, ds_3d_trans, strip);
                }
            }
        }
    }
};

}  // namespace

uint64_t ComputeShaderBlobHash(const std::string& src, const char* entry, const char* profile) {
    uint64_t profile_seed = Hash(profile, std::strlen(profile));
    uint64_t entry_seed = Hash(entry, std::strlen(entry), profile_seed);
    return Hash(src.data(), src.size(), entry_seed);
}

uint64_t ComputeAotContentSignature(const char* backend_tag) {
    uint64_t h = Hash(&kAotSchemaVersion, sizeof(kAotSchemaVersion));
    const char* sha = kImageSha1;
    h = Hash(sha, std::strlen(sha), h);
    if (backend_tag) h = Hash(backend_tag, std::strlen(backend_tag), h);
    uint32_t rev = g_reversed_depth ? 1u : 0u;
    h = Hash(&rev, sizeof(rev), h);
    if (const kernel::Disc* disc = kernel::MountedDisc()) {
        uint64_t dt = disc->Time();
        h = Hash(&dt, sizeof(dt), h);
    }
    return h;
}

fs::path AotCacheDir() { return app::ExeDir() / "cache"; }

fs::path AotRebuildFlagPath() { return AotCacheDir() / "aot_rebuild.flag"; }

fs::path AotStampPath(const char* backend_prefix, uint32_t vendor_id, uint32_t device_id) {
    char name[64];
    std::snprintf(name, sizeof(name), "%s_aot_stamp_%04X_%04X.bin", backend_prefix ? backend_prefix : "gpu", vendor_id,
                  device_id);
    return AotCacheDir() / name;
}

bool IsAotRebuildFlagSet() {
    std::error_code ec;
    return fs::exists(AotRebuildFlagPath(), ec);
}

bool ConsumeAotRebuildFlag() {
    std::error_code ec;
    fs::path p = AotRebuildFlagPath();
    if (!fs::exists(p, ec)) return false;
    fs::remove(p, ec);
    return true;
}

void ClearDiskCachesAndScheduleRebuild() {
    fs::path dir = AotCacheDir();
    std::error_code ec;
    fs::create_directories(dir, ec);
    for (auto& e : fs::directory_iterator(dir, ec)) {
        std::string fn = e.path().filename().string();
        if (fn == "shaders.bin" || fn == "shaders.bin.tmp" || fn == "vk_shaders.bin" || fn == "vk_shaders.bin.tmp" ||
            fn.rfind("psos_", 0) == 0 || fn.rfind("pso_meta_", 0) == 0 || fn.rfind("d3d12_aot_stamp_", 0) == 0 ||
            fn.rfind("vk_psos_", 0) == 0 || fn.rfind("vk_pso_meta_", 0) == 0 || fn.rfind("vk_aot_stamp_", 0) == 0) {
            fs::remove(e.path(), ec);
        }
    }
    if (FILE* f = OpenWrite(AotRebuildFlagPath())) {
        const char msg[] = "rebuild=1\n";
        std::fwrite(msg, 1, sizeof(msg) - 1, f);
        std::fclose(f);
    }
    LOGR("gpu: scheduled full AOT shader/PSO cache rebuild on next launch");
}

bool LoadAotStamp(const fs::path& path, uint32_t vendor_id, uint32_t device_id, uint32_t subsys_id, uint32_t revision,
                  uint64_t expected_sig, AotStamp& out) {
    FILE* f = OpenRead(path);
    if (!f) return false;
    AotStamp s{};
    bool ok = std::fread(&s, sizeof(s), 1, f) == 1;
    std::fclose(f);
    if (!ok) return false;
    if (s.magic != kAotStampMagic || s.version != kAotSchemaVersion) return false;
    if (s.vendor_id != vendor_id || s.device_id != device_id || s.subsys_id != subsys_id || s.revision != revision) {
        return false;
    }
    if (s.content_sig != expected_sig) return false;
    out = s;
    return true;
}

bool WriteAotStamp(const fs::path& path, const AotStamp& stamp) {
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    fs::path tmp = path;
    tmp += ".tmp";
    FILE* f = OpenWrite(tmp);
    if (!f) return false;
    bool ok = std::fwrite(&stamp, sizeof(stamp), 1, f) == 1;
    std::fflush(f);
    std::fclose(f);
    if (!ok) {
        fs::remove(tmp, ec);
        return false;
    }
    fs::rename(tmp, path, ec);
    if (ec) {
        fs::remove(path, ec);
        ec.clear();
        fs::rename(tmp, path, ec);
    }
    return !ec;
}

CacheStats InspectDiskCacheStats(bool is_vulkan) {
    CacheStats cs{};
    cs.enabled = true;
    cs.rebuild_pending = IsAotRebuildFlagSet();

    fs::path dir = AotCacheDir();
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return cs;

    const fs::path sh_path = dir / (is_vulkan ? "vk_shaders.bin" : "shaders.bin");
    if (auto sz = fs::file_size(sh_path, ec); !ec) {
        cs.disk_bytes += sz;
        if (FILE* f = OpenRead(sh_path)) {
            if (is_vulkan) {
                DiskVkShaderHeader hdr{};
                if (std::fread(&hdr, sizeof(hdr), 1, f) == 1 && std::memcmp(hdr.magic, "VKSC", 4) == 0 &&
                    hdr.version == 1 && hdr.abi == 1) {
                    while (true) {
                        uint64_t h = 0;
                        uint32_t wc = 0;
                        if (std::fread(&h, sizeof(h), 1, f) != 1 || std::fread(&wc, sizeof(wc), 1, f) != 1) break;
                        if (wc == 0 || wc > (4u << 20)) break;
                        if (std::fseek(f, long(wc * sizeof(uint32_t)), SEEK_CUR) != 0) break;
                        cs.shaders++;
                    }
                }
            } else {
                DiskD3D12ShaderHeader hdr{};
                if (std::fread(&hdr, sizeof(hdr), 1, f) == 1 && std::memcmp(hdr.magic, "XBSC", 4) == 0 &&
                    hdr.version == 2) {
                    while (true) {
                        uint64_t h = 0;
                        uint32_t len = 0;
                        if (std::fread(&h, sizeof(h), 1, f) != 1 || std::fread(&len, sizeof(len), 1, f) != 1) break;
                        if (len == 0 || len > (16u << 20)) break;
                        if (std::fseek(f, long(len), SEEK_CUR) != 0) break;
                        cs.shaders++;
                    }
                }
            }
            std::fclose(f);
        }
    }

    ec.clear();
    const char* pso_prefix = is_vulkan ? "vk_psos_" : "psos_";
    const char* meta_prefix = is_vulkan ? "vk_pso_meta_" : "pso_meta_";
    const char* stamp_prefix = is_vulkan ? "vk_aot_stamp_" : "d3d12_aot_stamp_";

    for (auto& e : fs::directory_iterator(dir, ec)) {
        if (!e.is_regular_file(ec)) continue;
        std::string fn = e.path().filename().string();
        std::error_code sz_ec;
        uint64_t fsz = e.file_size(sz_ec);
        if (sz_ec) continue;

        if (fn.rfind(pso_prefix, 0) == 0) {
            cs.disk_bytes += fsz;
        } else if (fn.rfind(meta_prefix, 0) == 0) {
            cs.disk_bytes += fsz;
            if (FILE* f = OpenRead(e.path())) {
                if (is_vulkan) {
                    DiskVkMetaHeader hdr{};
                    if (std::fread(&hdr, sizeof(hdr), 1, f) == 1 && hdr.magic == 0x50534F4Du && hdr.version == 1u) {
                        cs.psos = std::max(cs.psos, hdr.pso_count);
                    }
                } else {
                    DiskD3D12MetaHeader hdr{};
                    if (std::fread(&hdr, sizeof(hdr), 1, f) == 1 && hdr.magic == 0x50534F4Du && hdr.version == 1u) {
                        cs.psos = std::max(cs.psos, hdr.pso_count);
                    }
                }
                std::fclose(f);
            }
        } else if (fn.rfind(stamp_prefix, 0) == 0) {
            cs.disk_bytes += fsz;
            if (FILE* f = OpenRead(e.path())) {
                AotStamp s{};
                if (std::fread(&s, sizeof(s), 1, f) == 1 && s.magic == kAotStampMagic &&
                    s.version == kAotSchemaVersion) {
                    cs.aot_ready = true;
                    cs.psos = std::max(cs.psos, s.pso_count);
                    cs.shaders = std::max(cs.shaders, s.shader_count);
                }
                std::fclose(f);
            }
        }
    }

    return cs;
}

AotPlan BuildAotPrecompilePlan(const char* backend_tag) {
    PlanBuilder b{};
    b.is_vulkan = (backend_tag && std::strcmp(backend_tag, "vulkan") == 0);
    b.plan.content_sig = ComputeAotContentSignature(backend_tag);
    b.ScanMountedSources();
    b.EmitScannedProgrammableShaders();
    b.SeedFixedFunctionAndBuildPsos();
    LOGR("aot: scanned %u .xbox archives (%u unique .vsh, %u unique .psh) -> %zu shader jobs (%zu unique blobs), %zu PSO seeds",
         b.scanned_archives, b.plan.scanned_vs_programs, b.plan.scanned_ps_defs, b.plan.shaders.size(),
         b.seen_blob_hashes.size(), b.plan.psos.size());
    return std::move(b.plan);
}

void DrawPrecompileProgressUi(const char* stage_label, uint32_t done, uint32_t total, uint32_t shaders_done,
                              uint32_t shaders_total, uint32_t psos_done, uint32_t psos_total) {
    const ImGuiIO& io = ImGui::GetIO();
    const float w = std::clamp(io.DisplaySize.x * 0.46f, 440.0f, 640.0f);
    const float h = 176.0f;
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.0f, 20.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.085f, 0.125f, 0.96f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.22f, 0.78f, 0.94f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.18f, 0.78f, 0.95f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.11f, 0.15f, 0.21f, 1.0f));

    constexpr ImGuiWindowFlags kFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                        ImGuiWindowFlags_NoInputs;
    if (ImGui::Begin("##AotShaderPrecompileCard", nullptr, kFlags)) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.32f, 0.86f, 0.96f, 1.0f));
        ImGui::TextUnformatted("PSI-OPS: THE MINDGATE CONSPIRACY");
        ImGui::PopStyleColor();
        ImGui::Spacing();

        const uint32_t safe_total = std::max(total, 1u);
        const uint32_t clamped_done = std::min(done, safe_total);
        const float frac = float(clamped_done) / float(safe_total);

        ImGui::Text("Pre-compiling Shaders & Pipelines (%u / %u)...", clamped_done, safe_total);
        if (stage_label && *stage_label) {
            ImGui::TextDisabled("%s", stage_label);
        }
        ImGui::Spacing();

        char pct[32];
        std::snprintf(pct, sizeof(pct), "%u%%", uint32_t(frac * 100.0f + 0.5f));
        ImGui::ProgressBar(frac, ImVec2(-1.0f, 22.0f), pct);
        ImGui::Spacing();
        ImGui::TextDisabled("Shaders: %u / %u   |   Pipelines: %u / %u   |   Cached for instant future launches",
                            shaders_done, shaders_total, psos_done, psos_total);
    }
    ImGui::End();

    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(3);
}

}  // namespace gpu
