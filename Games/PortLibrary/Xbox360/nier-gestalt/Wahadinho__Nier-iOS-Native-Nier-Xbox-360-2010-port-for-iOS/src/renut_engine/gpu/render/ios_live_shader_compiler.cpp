#include <regex>
#include <sstream>
#include "renut_engine/gpu/render/ios_live_shader_compiler.h"
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <fmt/format.h>
#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>
#include <StandAlone/ResourceLimits.h>
#include "shader_recompiler.h"
#include "renut_engine/gpu/log.h"
#include "renut_engine/gpu/render/ios_shader_common_embed.h"

namespace renut::gpu {
static const bool g_ClearLogOnBoot = []() {
  if (const char *home = std::getenv("HOME")) {
    for (const char *sub : {"/Documents", "/Documents/logs"}) {
      std::error_code ec;
      std::filesystem::path dir = std::string(home) + sub;
      if (std::filesystem::exists(dir, ec)) {
        for (const auto &ent : std::filesystem::directory_iterator(dir, ec)) {
          if (ent.is_regular_file(ec) && ent.path().extension() == ".log") {
            if (FILE *f = std::fopen(ent.path().c_str(), "wb")) std::fclose(f);
          }
        }
      }
    }
  }
  return true;
}();
namespace {
struct RuntimeShaderRecord {
  ShaderCacheEntry entry{};
  std::vector<uint8_t> spirv;
  std::vector<ShaderVertexInput> vertex_inputs;
};
std::mutex g_rt_mutex;
std::unordered_map<uint64_t, RuntimeShaderRecord> g_rt_shaders;
std::unordered_set<uint64_t> g_rt_attempted;
bool g_glslang_ready = false;

std::filesystem::path RuntimeCacheDir() {
  const char *home = std::getenv("HOME");
  if (home && *home)
    return std::filesystem::path(home) / "Documents" / "shader_runtime_cache_v40";
  return std::filesystem::path("shader_runtime_cache_v40");
}


static void ReplaceAllStr(std::string &s, const std::string &a, const std::string &b) {
  size_t pos = 0;
  while ((pos = s.find(a, pos)) != std::string::npos) {
    s.replace(pos, a.size(), b);
    pos += b.size();
  }
}

std::string TranspileXenosHlslToGlsl450(const std::string &hlsl_text, bool is_ps) {
  const size_t main_pos = hlsl_text.find("void main(");
  if (main_pos == std::string::npos) return {};
  const std::string pre = hlsl_text.substr(0, main_pos);
  const std::string body_part = hlsl_text.substr(main_pos);

  std::ostringstream out;
  out << "#version 450\n";
  if (is_ps) {
    out << "#define FRAGMENT_STAGE 1\n"
        << "#define iFace gl_FrontFacing\n"
        << "#define g_C(i) (g_UboPixel.v[clamp(int(i), 0, 255)])\n";
  } else {
    out << "#define g_C(i) (g_UboVertex.v[clamp(int(i), 0, 255)])\n";
  }
  out << R"GLSL(
#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_samplerless_texture_functions : require

layout(set = 0, binding = 0) uniform texture2D g_Tex2D[16384];
layout(set = 1, binding = 0) uniform texture3D g_Tex3D[16384];
layout(set = 2, binding = 0) uniform textureCube g_TexCube[16384];
layout(set = 3, binding = 0) uniform sampler g_Samp[2048];

layout(set = 5, binding = 0) uniform UboV { vec4 v[256]; } g_UboVertex;
layout(set = 6, binding = 0) uniform UboP { vec4 v[256]; } g_UboPixel;
layout(set = 7, binding = 0) uniform UboS { uvec4 v[85]; } g_UboShared;

uint renutSharedUint(uint o) { return g_UboShared.v[o >> 4u][(o >> 2u) & 3u]; }
float renutSharedFloat(uint o) { return uintBitsToFloat(renutSharedUint(o)); }
vec2 renutSharedFloat2(uint o) { return vec2(renutSharedFloat(o), renutSharedFloat(o + 4u)); }
uvec4 renutSharedUint4(uint o) { return g_UboShared.v[o >> 4u]; }

#define BOOL_BIT(n) ((g_Booleans(uint(n) / 32u) & (1u << (uint(n) & 31u))) != 0u)

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2 saturate(vec2 x) { return clamp(x, 0.0, 1.0); }
vec3 saturate(vec3 x) { return clamp(x, 0.0, 1.0); }
vec4 saturate(vec4 x) { return clamp(x, 0.0, 1.0); }
float renutRsqrt(float x) { return inversesqrt(max(x, 1e-30)); }
vec2 renutRsqrt(vec2 x) { return inversesqrt(max(x, vec2(1e-30))); }
vec3 renutRsqrt(vec3 x) { return inversesqrt(max(x, vec3(1e-30))); }
vec4 renutRsqrt(vec4 x) { return inversesqrt(max(x, vec4(1e-30))); }
float rcp(float x) { return 1.0 / x; }
vec2 rcp(vec2 x) { return 1.0 / x; }
vec3 rcp(vec3 x) { return 1.0 / x; }
#define rsqrt renutRsqrt
vec4 rcp(vec4 x) { return 1.0 / x; }
float frac(float x) { return fract(x); }
vec2 frac(vec2 x) { return fract(x); }
vec3 frac(vec3 x) { return fract(x); }
vec4 frac(vec4 x) { return fract(x); }
float log2_(float x) { return log2(max(x, 1e-30)); }
float select(bool c, float a, float b) { return c ? a : b; }
vec2 select(bvec2 c, vec2 a, vec2 b) { return mix(b, a, c); }
vec3 select(bvec3 c, vec3 a, vec3 b) { return mix(b, a, c); }
vec4 select(bvec4 c, vec4 a, vec4 b) { return mix(b, a, c); }

struct CubeMapData { uint cubeMapIndex; vec3 cubeMapDirections[8]; };
vec4 cube(vec4 value, inout CubeMapData d) { uint i = d.cubeMapIndex; d.cubeMapDirections[i] = value.xyz; d.cubeMapIndex = i + 1u; return vec4(value.x, value.y, max(abs(value.z), 1.0), float(i)); }
vec4 dst(vec4 s0, vec4 s1) { return vec4(1.0, s0.y * s1.y, s0.z, s1.w); }

bool any(bool x) { return x; }
bool any(float x) { return x != 0.0; }
bool any(vec2 v) { return any(notEqual(v, vec2(0.0))); }
bool any(vec3 v) { return any(notEqual(v, vec3(0.0))); }
bool any(vec4 v) { return any(notEqual(v, vec4(0.0))); }

vec4 renutDegamma(vec4 c, uint desc) {
    vec3 x = c.rgb;
    vec3 l = mix(x * 2.0 - 1.0, x - 0.25, lessThan(x, vec3(0.75)));
    l = mix(l, x * 0.5 - 0.0625, lessThan(x, vec3(0.375)));
    l = mix(l, x * 0.25, lessThan(x, vec3(0.25)));
    return vec4(mix(x, l, bvec3((desc & 0x02000000u) != 0u)), c.a);
}
vec4 tfetch2D(uint t, uint s, vec2 uv, vec2 off) {
    return renutDegamma(texture(sampler2D(g_Tex2D[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), uv), t);
}
vec4 tfetch2DLevel(uint t, uint s, vec2 uv, vec2 off, float lod) {
    return renutDegamma(textureLod(sampler2D(g_Tex2D[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), uv, lod), t);
}
vec4 tfetch2DGrad(uint t, uint s, vec2 uv, vec2 off, vec2 dx, vec2 dy) {
    return renutDegamma(textureGrad(sampler2D(g_Tex2D[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), uv, dx, dy), t);
}
vec4 tfetch3D(uint t, uint s, vec3 uv, vec3 off) {
    return texture(sampler3D(g_Tex3D[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), uv);
}
vec4 tfetchCube(uint t, uint s, vec3 dir, CubeMapData d) {
    return renutDegamma(textureLod(samplerCube(g_TexCube[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), d.cubeMapDirections[min(uint(round(dir.z)), 7u)], 0.0), t);
}
vec4 tfetchCubeLevel(uint t, uint s, vec3 dir, CubeMapData d, float l) {
    return renutDegamma(textureLod(samplerCube(g_TexCube[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), d.cubeMapDirections[min(uint(round(dir.z)), 7u)], l), t);
}
#ifdef FRAGMENT_STAGE
vec4 tfetch2DBias(uint t, uint s, vec2 uv, vec2 off, float b) {
    return renutDegamma(texture(sampler2D(g_Tex2D[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), uv, b), t);
}
vec4 tfetchCubeBias(uint t, uint s, vec3 dir, CubeMapData d, float b) {
    return renutDegamma(texture(samplerCube(g_TexCube[min(t & 0x01FFFFFFu, 16383u)], g_Samp[min(s & 0x01FFFFFFu, 2047u)]), d.cubeMapDirections[min(uint(round(dir.z)), 7u)], b), t);
}
bool g_AlphaFailed = false;
void alphaTest(float a, uint fn, float thr) {
    if (fn == 0u) g_AlphaFailed = true;
    else if (fn == 1u && !(a < thr)) g_AlphaFailed = true;
    else if (fn == 2u && !(a == thr)) g_AlphaFailed = true;
    else if (fn == 3u && !(a <= thr)) g_AlphaFailed = true;
    else if (fn == 4u && !(a > thr)) g_AlphaFailed = true;
    else if (fn == 5u && !(a != thr)) g_AlphaFailed = true;
    else if (fn == 6u && !(a >= thr)) g_AlphaFailed = true;
}
void alphaTest(float a, uint fn, uint thr) { alphaTest(a, fn, uintBitsToFloat(thr)); }
void alphaTest(float a, int fn, float thr) { alphaTest(a, uint(fn), thr); }
#endif
void banjoBlendSkip(vec4 c) {}
vec4 banjoTrim(vec4 c, uint m) { return c; }
)GLSL";

  // Extract #define lines from pre
  std::unordered_set<std::string> seen_macros;
  std::istringstream pre_ss(pre);
  std::string line;
  while (std::getline(pre_ss, line)) {
    size_t st = line.find_first_not_of(" \t\r");
    if (st == std::string::npos) continue;
    std::string d = line.substr(st);
    if (d.rfind("#define ", 0) != 0) continue;
    if (!d.empty() && d.back() == '\\') continue;
    if (d.find("RawBufferLoad") != std::string::npos || d.find("uint64_t") != std::string::npos) continue;
    if (d.rfind("#define RENUT_SHARED_", 0) == 0 || d.rfind("#define FLT_", 0) == 0 || d.rfind("#define BOOL_BIT", 0) == 0) continue;

    if (d.find("g_C(") != std::string::npos) {
      ReplaceAllStr(d, "g_C(", is_ps ? "g_UboPixel.v[" : "g_UboVertex.v[");
      size_t vp = d.find(".v[");
      if (vp != std::string::npos) {
        int depth = 1;
        size_t j = vp + 3;
        while (j < d.size() && depth > 0) {
          if (d[j] == '(') ++depth;
          else if (d[j] == ')') --depth;
          ++j;
        }
        if (j > 0 && d[j - 1] == ')') d[j - 1] = ']';
      }
    }
    ReplaceAllStr(d, "RENUT_SHARED_UINT(", "renutSharedUint(");
    ReplaceAllStr(d, "RENUT_SHARED_FLOAT(", "renutSharedFloat(");
    ReplaceAllStr(d, "RENUT_SHARED_FLOAT2(", "renutSharedFloat2(");
    ReplaceAllStr(d, "RENUT_SHARED_UINT4(", "renutSharedUint4(");

    size_t nm_start = d.find_first_not_of(" \t", 8);
    if (nm_start == std::string::npos) continue;
    size_t nm_end = d.find_first_of(" \t(", nm_start);
    std::string mname = (nm_end == std::string::npos) ? d.substr(nm_start) : d.substr(nm_start, nm_end - nm_start);
    if (!seen_macros.insert(mname).second) continue;
    out << d << "\n";
  }

  // Parse main signature
  size_t sig_open = body_part.find('(');
  size_t brace_open = body_part.find('{', sig_open);
  if (sig_open == std::string::npos || brace_open == std::string::npos) return {};
  size_t sig_close = body_part.rfind(')', brace_open);
  std::string sig = body_part.substr(sig_open + 1, sig_close - (sig_open + 1));
  std::string code = body_part.substr(brace_open + 1);

  bool has_opos = false;
  std::regex re_loc(R"(\[\[vk::location\((\d+)\)\]\])");
  std::regex re_param(R"((in|out)\s+(\w+)\s+(\w+)\s*:\s*(\w+))");
  std::stringstream sig_ss(sig);
  std::string param;
  while (std::getline(sig_ss, param, ',')) {
    int loc = -1;
    std::smatch lm;
    if (std::regex_search(param, lm, re_loc)) loc = std::stoi(lm[1].str());
    std::string pclean = std::regex_replace(param, std::regex(R"(\[\[[^\]]+\]\])"), "");
    std::smatch pm;
    if (!std::regex_search(pclean, pm, re_param)) continue;
    std::string dir = pm[1].str(), ty = pm[2].str(), name = pm[3].str(), sem = pm[4].str();
    ReplaceAllStr(ty, "float", "vec");
    ReplaceAllStr(ty, "uint", "uvec");
    ReplaceAllStr(ty, "int", "ivec");
    if (sem == "SV_Position") {
      if (dir == "out") has_opos = true;
      else out << "#define " << name << " gl_FragCoord\n";
    } else if (sem == "SV_IsFrontFace") {
      out << "#define " << name << " gl_FrontFacing\n";
    } else if (sem == "SV_Depth") {
      out << "#define " << name << " gl_FragDepth\n";
    } else if (sem == "POINTCOORD") {
      if (is_ps) out << "#define " << name << " gl_PointCoord\n";
      else out << "vec2 " << name << " = vec2(0.0);\n";
    } else if (sem.rfind("SV_Target", 0) == 0) {
      int tidx = std::stoi(sem.substr(9));
      out << "layout(location = " << tidx << ") out " << ty << " " << name << ";\n";
    } else {
      if (loc < 0) {
        if (sem.rfind("TEXCOORD", 0) == 0) loc = std::stoi(sem.substr(8));
        else if (sem.rfind("COLOR", 0) == 0) loc = 16 + std::stoi(sem.substr(5));
        else if (sem.rfind("NORMAL", 0) == 0) loc = 22 + std::stoi(sem.substr(6));
        else if (sem == "TANGENT0") loc = 25;
        else if (sem == "BINORMAL0") loc = 26;
      }
      if (loc >= 0) {
        if (((is_ps && dir == "in") || (!is_ps && dir == "out")) && code.find(name) == std::string::npos) continue;
        out << "layout(location = " << loc << ") " << dir << " " << ty << " " << name << ";\n";
      }
    }
  }

  // Convert HLSL body statements to GLSL 450
  const std::pair<const char*, const char*> reps[] = {
      {"float4", "vec4"}, {"float3", "vec3"}, {"float2", "vec2"},
      {"uint4", "uvec4"}, {"uint3", "uvec3"}, {"uint2", "uvec2"},
      {"int4", "ivec4"}, {"int3", "ivec3"}, {"int2", "ivec2"},
      {"bool4", "bvec4"}, {"bool3", "bvec3"}, {"bool2", "bvec2"},
      {"asfloat(", "uintBitsToFloat("}, {"asuint(", "floatBitsToUint("},
      {"asint(", "floatBitsToInt("}, {"ddx(", "dFdx("}, {"ddy(", "dFdy("},
      {"FLT_MIN", "-3.4e38"}, {"FLT_MAX", "3.4e38"},
      {"g_RenutCustomScale = g_CustomScale;", ""},
      {"oPointCoord = 0.0;", "oPointCoord = vec2(0.0);"},
      {"(CubeMapData)0", "CubeMapData(0u, vec3[8](vec3(0.0),vec3(0.0),vec3(0.0),vec3(0.0),vec3(0.0),vec3(0.0),vec3(0.0),vec3(0.0)))"},
      {"RENUT_SHARED_UINT(", "renutSharedUint("}, {"RENUT_SHARED_FLOAT(", "renutSharedFloat("},
      {"RENUT_SHARED_FLOAT2(", "renutSharedFloat2("}, {"RENUT_SHARED_UINT4(", "renutSharedUint4("},
  };
  for (const auto &kv : reps) ReplaceAllStr(code, kv.first, kv.second);

  // Fast, stack-safe line-by-line HLSL->GLSL conversion (no std::regex recursion on iOS!)
  {
    std::istringstream css(code);
    std::ostringstream cout_ss;
    std::string cl;
    while (std::getline(css, cl)) {
      // 1. renutVertexRegisters(...) -> r0.x = gl_VertexIndex + g_Tessellation.w
      if (cl.find("renutVertexRegisters(") != std::string::npos) {
        cout_ss << "\tr0 = vec4(float(uint(gl_VertexIndex) + g_Tessellation.w), 0.0, 0.0, 0.0); r1 = vec4(0.0);\n";
        continue;
      }
      // 2. oPointSize = ... -> gl_PointSize = 1.0;
      if (cl.find("oPointSize") != std::string::npos && cl.find('=') != std::string::npos) {
        cout_ss << "\tgl_PointSize = 1.0;\n";
        continue;
      }
      // 3. Obelezi clip(expr) i obradi ga NAKON select(...) prevoda!
      // 4. C-style casts (int)expr; -> int(expr);
      for (const char *ct : {"int", "uint", "float", "bool"}) {
        std::string needle = std::string("(") + ct + ")";
        size_t cp = cl.find(needle);
        if (cp != std::string::npos) {
          size_t semi = cl.rfind(';');
          if (semi != std::string::npos && semi > cp + needle.size()) {
            std::string expr = cl.substr(cp + needle.size(), semi - (cp + needle.size()));
            size_t es = expr.find_first_not_of(" \t");
            if (es != std::string::npos) expr = expr.substr(es);
            cl = cl.substr(0, cp) + ct + "(" + expr + ");";
          }
        }
      }
      // 5. vec2/3/4 var = 0.0; -> vec2/3/4 var = vec2/3/4(0.0);
      for (const char *vt : {"vec2 ", "vec3 ", "vec4 "}) {
        size_t vp = cl.find(vt);
        size_t eq = cl.find('=', vp == std::string::npos ? 0 : vp);
        size_t semi = cl.rfind(';');
        if (vp != std::string::npos && eq != std::string::npos && semi != std::string::npos && semi > eq + 1) {
          std::string rhs = cl.substr(eq + 1, semi - (eq + 1));
          size_t rs = rhs.find_first_not_of(" \t"), re = rhs.find_last_not_of(" \t");
          if (rs != std::string::npos) {
            rhs = rhs.substr(rs, re - rs + 1);
            bool is_num = !rhs.empty();
            for (char ch : rhs) if (!std::isdigit(static_cast<unsigned char>(ch)) && ch != '.' && ch != '-') is_num = false;
            if (is_num) {
              std::string vname(vt, 4);
              cl = cl.substr(0, eq + 1) + " " + vname + "(" + rhs + ");";
            }
          }
        }
      }
      // 6. select(c, a, b) -> mix / ternary
      size_t sp = 0;
      while ((sp = cl.find("select(", sp)) != std::string::npos) {
        int depth = 1;
        size_t j = sp + 7, c1 = std::string::npos, c2 = std::string::npos;
        while (j < cl.size() && depth > 0) {
          if (cl[j] == '(') ++depth;
          else if (cl[j] == ')') { --depth; if (depth == 0) break; }
          else if (cl[j] == ',' && depth == 1) {
            if (c1 == std::string::npos) c1 = j;
            else if (c2 == std::string::npos) c2 = j;
          }
          ++j;
        }
        if (depth == 0 && c1 != std::string::npos && c2 != std::string::npos) {
          auto trim = [](std::string x) {
            size_t a = x.find_first_not_of(" \t"), b = x.find_last_not_of(" \t");
            return a == std::string::npos ? std::string() : x.substr(a, b - a + 1);
          };
          std::string c = trim(cl.substr(sp + 7, c1 - (sp + 7)));
          std::string a = trim(cl.substr(c1 + 1, c2 - (c1 + 1)));
          std::string b = trim(cl.substr(c2 + 1, j - (c2 + 1)));
          std::string repl;
          size_t op_pos = std::string::npos;
          const char *op_str = nullptr, *fn_str = nullptr;
          for (auto [op, fn] : {std::pair{"==","equal"}, {"!=","notEqual"}, {">=","greaterThanEqual"}, {"<=","lessThanEqual"}, {">","greaterThan"}, {"<","lessThan"}}) {
            size_t p_op = c.find(op);
            if (p_op != std::string::npos) { op_pos = p_op; op_str = op; fn_str = fn; break; }
          }
          if (op_pos != std::string::npos) {
            std::string lhs = trim(c.substr(0, op_pos));
            std::string rhs = trim(c.substr(op_pos + std::strlen(op_str)));
            size_t dot = lhs.find('.');
            size_t swiz = (dot != std::string::npos) ? (lhs.size() - dot - 1) : 1;
            if (swiz > 1 && swiz <= 4) {
              repl = "mix(" + b + ", " + a + ", " + fn_str + "(" + lhs + ", vec" + std::to_string(swiz) + "(" + rhs + ")))";
            }
          }
          if (repl.empty()) repl = "((" + c + ") ? (" + a + ") : (" + b + "))";
          cl.replace(sp, j - sp + 1, repl);
          sp += repl.size();
        } else {
          break;
        }
      }
      // 7. Scalar comparison assignment r0.x = a >= b; -> r0.x = float(a >= b);
      size_t eq = cl.find('=');
      size_t semi = cl.rfind(';');
      if (eq != std::string::npos && semi != std::string::npos && semi > eq + 1 && cl.find('?') == std::string::npos) {
        std::string lhs = cl.substr(0, eq);
        size_t ls = lhs.find_first_not_of(" \t"), le = lhs.find_last_not_of(" \t");
        if (ls != std::string::npos) lhs = lhs.substr(ls, le - ls + 1);
        std::string rhs = cl.substr(eq + 1, semi - (eq + 1));
        bool is_scalar_dst = (lhs == "ps" || (lhs.size() >= 3 && lhs[lhs.size()-2] == '.' && std::string("xyzw").find(lhs.back()) != std::string::npos));
        bool has_cmp = (rhs.find(">=") != std::string::npos || rhs.find("<=") != std::string::npos ||
                        rhs.find("==") != std::string::npos || rhs.find("!=") != std::string::npos ||
                        rhs.find('>') != std::string::npos || rhs.find('<') != std::string::npos);
        if (is_scalar_dst && has_cmp) {
          cl = cl.substr(0, eq + 1) + " float(" + rhs + ");";
        } else if (lhs.size() > 4 && (lhs.substr(lhs.size()-4) == ".xyz" || lhs.substr(lhs.size()-4) == ".rgb" ||
                                      lhs.substr(lhs.size()-4) == ".xyw" || lhs.substr(lhs.size()-4) == ".xzw" ||
                                      lhs.substr(lhs.size()-4) == ".yzw")) {
          cl = cl.substr(0, eq + 1) + " (" + rhs + ").xyz;";
        }
      }
      size_t clip_p = cl.find("clip(");
      if (clip_p != std::string::npos) {
        size_t semi = cl.rfind(';');
        if (semi != std::string::npos && semi > clip_p + 5) {
          std::string inner = cl.substr(clip_p + 5, semi - (clip_p + 6));
          cout_ss << cl.substr(0, clip_p) << "if ((" + inner + ") < 0.0) discard;\n";
          continue;
        }
      }
      cout_ss << cl << "\n";
    }
    code = cout_ss.str();
  }

  out << "void main() {\n";
  if (has_opos) {
    out << "vec4 oPos = vec4(0.0);\n";
    ReplaceAllStr(code, "return;", "gl_Position = vec4(oPos.x, -oPos.y, oPos.z, oPos.w);\nreturn;");
  } else if (is_ps && code.find("oDepth") == std::string::npos) {
    ReplaceAllStr(code, "return;", "if (g_AlphaFailed) oC0 = vec4(0.0);\nreturn;");
  } else if (is_ps) {
    ReplaceAllStr(code, "return;", "if (g_AlphaFailed) discard;\nreturn;");
  } else if (is_ps) {
    ReplaceAllStr(code, "return;", "return;");
  }
  out << code;
  return out.str();
}

bool CompileHlslToSpirv(const std::string &hlsl, bool pixel_shader, std::vector<uint8_t> &spirv_out) {
  setenv("MVK_CONFIG_LOG_LEVEL", "3", 1);
  if (!g_glslang_ready) {
    glslang::InitializeProcess();
    g_glslang_ready = true;
  }
  const std::string glsl = TranspileXenosHlslToGlsl450(hlsl, pixel_shader);
  if (glsl.empty()) return false;

  const EShLanguage stage = pixel_shader ? EShLangFragment : EShLangVertex;
  glslang::TShader shader(stage);
  const char *src = glsl.c_str();
  const int len = static_cast<int>(glsl.size());
  shader.setStringsWithLengths(&src, &len, 1);
  shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientVulkan, 450);
  shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_2);
  shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_3);

  const EShMessages messages = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
  if (!shader.parse(&glslang::DefaultTBuiltInResource, 450, false, messages)) {
    RGPU_WARN("[live-shader] glsl450 parse failed: {}", shader.getInfoLog());
    return false;
  }
  glslang::TProgram program;
  program.addShader(&shader);
  if (!program.link(messages)) {
    RGPU_WARN("[live-shader] glsl450 link failed: {}", program.getInfoLog());
    return false;
  }
  auto *intermediate = program.getIntermediate(stage);
  if (!intermediate) return false;
  std::vector<uint32_t> words;
  glslang::SpvOptions opts;
  opts.disableOptimizer = true;
  glslang::GlslangToSpv(*intermediate, words, &opts);
  if (words.empty()) return false;
  spirv_out.resize(words.size() * sizeof(uint32_t));
  std::memcpy(spirv_out.data(), words.data(), spirv_out.size());
  return true;
}
} // namespace

const ShaderCacheEntry *FindRuntimeShaderEntry(uint64_t hash) {
  std::lock_guard lock(g_rt_mutex);
  auto it = g_rt_shaders.find(hash);
  return it != g_rt_shaders.end() ? &it->second.entry : nullptr;
}

const ShaderVertexInput *GetShaderVertexInputs(const ShaderCacheEntry &entry) {
  {
    std::lock_guard lock(g_rt_mutex);
    auto it = g_rt_shaders.find(entry.hash);
    if (it != g_rt_shaders.end())
      return it->second.vertex_inputs.data();
  }
  return g_shaderVertexInputs + entry.vertexInputOffset;
}

bool LoadRuntimeVulkanSpirv(const ShaderCacheEntry &entry, std::vector<uint8_t> &spirv_out) {
  static bool tested = false;
  if (!tested) {
    tested = true;
    std::string probe = std::string(kEmbeddedShaderCommon) +
        "\nvoid main([[vk::location(0)]] in float4 p : POSITION0, out float4 o : SV_Position) { o = p + g_UboVertex.v[0] + asfloat(g_UboShared.v[0]); }\n";
    std::vector<uint8_t> spv;
    if (CompileHlslToSpirv(probe, false, spv)) {
      RGPU_INFO("[live-shader] SELF-TEST OK! Compiled {} bytes SPIR-V on device!", spv.size());
    } else {
      RGPU_ERROR("[live-shader] SELF-TEST FAILED!");
    }
  }
  std::lock_guard lock(g_rt_mutex);
  auto it = g_rt_shaders.find(entry.hash);
  if (it == g_rt_shaders.end() || it->second.spirv.empty())
    return false;
  spirv_out = it->second.spirv;
  return true;
}

void CompileMissingShaderOnDevice(const uint8_t *container, size_t container_size, bool pixel_shader, uint64_t hash) {
  {
    std::lock_guard lock(g_rt_mutex);
    if (!g_rt_attempted.insert(hash).second)
      return;
  }
  const std::filesystem::path dir = RuntimeCacheDir();
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  const std::filesystem::path spv_path = dir / fmt::format("{}_{:016x}.spv", pixel_shader ? "ps" : "vs", hash);
  const std::filesystem::path meta_path = dir / fmt::format("{}_{:016x}.meta", pixel_shader ? "ps" : "vs", hash);
  RuntimeShaderRecord rec;
  rec.entry.hash = hash;

  if (std::filesystem::exists(spv_path, ec) && std::filesystem::exists(meta_path, ec)) {
    std::ifstream in(spv_path, std::ios::binary | std::ios::ate);
    std::ifstream min(meta_path, std::ios::binary);
    if (in && min) {
      const auto sz = in.tellg();
      if (sz > 0) {
        rec.spirv.resize(static_cast<size_t>(sz));
        in.seekg(0);
        in.read(reinterpret_cast<char *>(rec.spirv.data()), sz);
        min.read(reinterpret_cast<char *>(&rec.entry), sizeof(ShaderCacheEntry));
        rec.entry.hash = hash;
        rec.entry.spirvSize = static_cast<uint32_t>(rec.spirv.size());
        if (rec.entry.vertexInputCount > 0) {
          rec.vertex_inputs.resize(rec.entry.vertexInputCount);
          min.read(reinterpret_cast<char *>(rec.vertex_inputs.data()),
                   static_cast<std::streamsize>(rec.vertex_inputs.size() * sizeof(ShaderVertexInput)));
        }
      }
    }
  }
  if (rec.spirv.empty() && container && container_size > 0) {
    setenv("BANJO_RENUT_LITERALS_CBUF", "0", 1);
    ShaderRecompiler recompiler;
    recompiler.recompile(container, kEmbeddedShaderCommon);
    if (!recompiler.out.empty() && CompileHlslToSpirv(recompiler.out, pixel_shader, rec.spirv)) {
      rec.entry.spirvSize = static_cast<uint32_t>(rec.spirv.size());
      rec.entry.vertexFetchMemoryMask = recompiler.vertexFetchMemoryMask;
      rec.entry.textureFetchMask = recompiler.textureFetchMask;
      rec.entry.shaderFlags = recompiler.shaderFlags;
      std::memcpy(rec.entry.memExportConstants, recompiler.memExportConstants, sizeof(rec.entry.memExportConstants));
      std::memcpy(rec.entry.floatConstants, recompiler.floatConstants, sizeof(rec.entry.floatConstants));
      rec.entry.vertexInputOffset = 0;
      rec.entry.vertexInputCount = static_cast<uint32_t>(recompiler.vertexInputs.size());
      rec.vertex_inputs.resize(recompiler.vertexInputs.size());
      for (size_t i = 0; i < recompiler.vertexInputs.size(); ++i) {
        const auto &src_in = recompiler.vertexInputs[i];
        rec.vertex_inputs[i] = ShaderVertexInput{
            src_in.usage, src_in.usageIndex, src_in.fetchIndex, src_in.format,
            src_in.flags, src_in.strideDwords, src_in.offsetDwords};
      }
      {
        std::ofstream gout(spv_path.string() + ".glsl", std::ios::binary);
        if (gout) gout.write(recompiler.out.data(), static_cast<std::streamsize>(recompiler.out.size()));
      }
      std::ofstream out(spv_path, std::ios::binary);
      if (out)
        out.write(reinterpret_cast<const char *>(rec.spirv.data()), static_cast<std::streamsize>(rec.spirv.size()));
      std::ofstream mout(meta_path, std::ios::binary);
      if (mout) {
        mout.write(reinterpret_cast<const char *>(&rec.entry), sizeof(ShaderCacheEntry));
        if (!rec.vertex_inputs.empty())
          mout.write(reinterpret_cast<const char *>(rec.vertex_inputs.data()),
                     static_cast<std::streamsize>(rec.vertex_inputs.size() * sizeof(ShaderVertexInput)));
      }
    }
  }
  if (rec.spirv.empty())
    return;
  std::lock_guard lock(g_rt_mutex);
  g_rt_shaders[hash] = std::move(rec);
  RGPU_INFO("[live-shader] Compiled & loaded {:016X} ({} bytes SPIR-V) on device!", hash, g_rt_shaders[hash].spirv.size());
}
} // namespace renut::gpu
