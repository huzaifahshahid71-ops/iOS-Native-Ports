// Remake rooms, the room's render parameters (room_params.h): our own reader and blend. The settings files are
// room_set.cpp's (a set per name, each a list of "<key>:<value>" lines). Every key the files hold has a name: a key
// is the CRC-32 of "/" + its block (the environment, fog, bloom, a shadow, the paper shadow, an object's name...) +
// "/" + its name, so every key here is the file's own number for one named value, the constant named by the role we
// give that value (each checked against its name's CRC). The sub-params file holds twelve categories a set, the same
// names under "/C1/" .. "/C12/": the constants below are the first category's, and room_set.cpp's slot map finds the
// others by the same rule. How the values are used (the order of a load, what a category inherits,
// how each kind of value blends) follows our clean-room rendering behaviour notes, in our own words in the
// comments where it is done.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "room_params.h"
#include "room_set.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <map>
#include <string>

// the game's move-type curves (src/system.c): the remake keeps the GameCube's curve numbers for its ease ids
extern "C" float intplGetValue(intptr_t mode, float start, float end, int32_t step, int32_t steps);

#define RPLOG(...) (std::printf("[remake3d] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rprm {

namespace {

// ---- the keys (the files' own numbers), by role ----
// the room's switches
constexpr uint32_t kSwAfterRef = 0x9c500699u, kSwManualSun = 0x14b47e20u, kSwBakeSunMul = 0xa7c3cef7u;
constexpr uint32_t kSwProbeFollow = 0x18a9fb9bu, kSwProbeFollowCh = 0xbe50211eu, kSwDynShadow = 0xd185da40u;
// (the probe shadow's enhance pair in the room's own env block too: aaa_00's 2 / 2, eki_00's 1 / 2, before read only
// from a category)
constexpr uint32_t kEnvProbeEnhLo = 0xaf041ea5u, kEnvProbeEnhHi = 0xf655ac2au;
constexpr uint32_t kSwDiffIblWrap = 0x4adffd00u, kSwDiffIblExp = 0x06e9af0du; // env/dynShadowDiffIbl(Exponent)
constexpr uint32_t kSwDarkFlame = 0x920cf5b3u, kSwEvShadow = 0xa460313bu, kSwEvShadowAz = 0x64f10b14u;
constexpr uint32_t kSwEvShadowAlt = 0xae690303u, kSwEvShadowRgb = 0xce1a649du, kSwNoSil = 0x257cdaa7u;
constexpr uint32_t kSwFxBeforeModels = 0x1e13bb40u;
// the environment block
constexpr uint32_t kEnvAz = 0xdc24eacdu, kEnvAlt = 0x51debc92u, kEnvSun = 0x3708a746u, kEnvAmb = 0x5a3bec59u;
constexpr uint32_t kEnvSpecAmb = 0xa73ca83cu, kEnvSpecAmbMetal = 0x1f7f0728u, kEnvDiffIbl = 0x8b1d00f2u;
constexpr uint32_t kEnvSpecExp = 0x4ec6d284u, kEnvSpecExpMetal = 0x156c73b2u, kEnvDiffExp = 0x7c289a23u;
constexpr uint32_t kEnvRotH = 0x0090a093u, kEnvRotV = 0xfa9f9df0u, kEnvRotHMetal = 0x1ccf028au;
constexpr uint32_t kEnvRotVMetal = 0x2b2ee519u, kEnvIndirect = 0x5a2f08edu, kEnvIndirectSat = 0xea235c95u;
constexpr uint32_t kEnvAo = 0x2604e126u, kEnvExposure = 0x2caa701fu, kEnvClear = 0x3bf48e3cu;
constexpr uint32_t kEnvFxAz = 0x104655a3u, kEnvFxAlt = 0xfb189272u, kEnvFxRgb = 0xfc8cbd3au, kEnvFxAmb = 0x24d3e85du;
constexpr uint32_t kEnvIbl = 0x740edc05u, kEnvIblDiff = 0xc8327726u, kEnvIblMetal = 0xe5b5ac01u;
constexpr uint32_t kEnvSceneParams = 0x5d8ea5c4u, kEnvProbeShadow = 0x97aa61dbu, kEnvProbeShadowBright = 0xc0fa1a51u;
constexpr uint32_t kEnvHlIntensity = 0x0d858f46u, kEnvHlLevel = 0x15261b7au, kEnvDynMulBake = 0xc071cbd4u;
constexpr uint32_t kEnvSpecGroup0 = 0x3987c68au, kEnvSpecGroup1 = 0x4e80f61cu, kEnvSpecGroup2 = 0xd789a7a6u;
constexpr uint32_t kEnvSpecGroup3 = 0xa08e9730u, kEnvSpecGray0 = 0x3171fa86u, kEnvSpecGray1 = 0x4676ca10u;
constexpr uint32_t kEnvShCorrScale = 0x8d69ab80u, kEnvShCorrBegin = 0x1baa1b11u, kEnvSunShadow = 0xee69d8a5u;
// fog
constexpr uint32_t kFogVisible = 0xa058998bu, kFogRgb = 0xa70ec531u, kFogIntensity = 0x7dbe844du;
constexpr uint32_t kFogBlend = 0x6ac5fcf0u, kFogDistOn = 0x4baacaffu, kFogDistStart = 0x28de97b8u;
constexpr uint32_t kFogDistEnd = 0x442430a5u, kFogDistExp = 0x4266510fu, kFogHeightOn = 0xc38f41e8u;
constexpr uint32_t kFogHeightType = 0x96d0ad64u, kFogHeightStart = 0x6c80de13u, kFogHeightEnd = 0x2523475bu;
constexpr uint32_t kFogHeightExp = 0x236126f1u, kFogHeightFarZ = 0xae6764beu, kFogHeightAz = 0xbae41f0eu;
constexpr uint32_t kFogHeightAlt = 0x53d5ef6du;
// the screen-space occlusion
constexpr uint32_t kSsaoVisible = 0xd51bd952u, kSsaoRadius = 0x9a5629f3u, kSsaoBias = 0x421cae04u;
constexpr uint32_t kSsaoPower = 0x8db0ccf5u, kSsaoOnlyChara = 0xfa82757cu;
// bloom, the tone curve, the vignette
constexpr uint32_t kBloomVisible = 0x80dae758u, kBloomThreshold = 0x62defc2cu, kBloomPower = 0x2931d9f8u;
constexpr uint32_t kBloomMeshMask = 0x9aa92dc1u, kBloomBlend = 0x29e891abu, kBloomCustomCut = 0xf4d4720bu;
constexpr uint32_t kBloomCustomPow = 0xa69787eeu, kBloomExpensive = 0x5415cdfdu, kBloomFast = 0x73a3c37au;
constexpr uint32_t kBloomSmooth = 0x2397f591u, kBloomBinarize = 0x1d28e71du, kBloomEnable = 0xf8672879u;
constexpr uint32_t kToneP = 0xba7e08d9u, kToneA = 0xe755bc00u, kToneM = 0xd13f33d9u, kToneL = 0x833b2c15u;
constexpr uint32_t kToneC = 0x554972fdu, kToneB = 0x1bd2a69du, kToneExp = 0x4f05fe58u;
constexpr uint32_t kVigVisible = 0x54a61759u, kVigRadius = 0x998eef27u, kVigSoft = 0xb0294ae9u;
constexpr uint32_t kVigEllipse = 0x6215796au, kVigType = 0xc39bf6e1u, kVigFalloff = 0x617bd3f8u;
constexpr uint32_t kVigDither = 0x0e342479u; // (its ditherIntensity, Q24)
// the tracing-paper leaves' layer lights ("/layerLighting/<name>")
constexpr uint32_t kLayVisible = 0xcbda8815u, kLayFront = 0x7e342e70u, kLayFrontI = 0x1a186470u;
constexpr uint32_t kLayFrontA1 = 0xcae66198u, kLayFrontA2 = 0x53ef3022u, kLayFrontA3 = 0x24e800b4u;
constexpr uint32_t kLayAbsorb = 0x150d23c7u, kLayBack = 0x2d37e09du, kLayBackI = 0x05bf370du;
constexpr uint32_t kLayBackA1 = 0x4feba258u, kLayBackA2 = 0xd6e2f3e2u, kLayBackA3 = 0xa1e5c374u;
constexpr uint32_t kLayAbsorbPow = 0xbc946ff8u, kLayAlbedoMul = 0x0544778au, kLayAlphaScale = 0x6c733d78u;
constexpr uint32_t kLayMaxAlpha = 0xf4f487e0u, kLayAlphaTest = 0x7afa63aeu;
constexpr uint32_t kLayAdd[2] = {0x08496ab0u, 0x7f4e5a26u}, kLayAddI[2] = {0x60c6163au, 0x17c126acu};
constexpr uint32_t kLayAddOn[2] = {0x0a58eca9u, 0x7d5fdc3fu}, kLayAddOff[2] = {0x881eb641u, 0xff1986d7u};
constexpr uint32_t kLayAddF[2][3] = {{0xd324c6f3u, 0xd16278aau, 0xd0a0129du}, {0xa423f665u, 0xa665483cu, 0xa7a7220bu}};
// the sun shadow's distance fade (/depthShadow/depthDarkThreshMin, Max)
constexpr uint32_t kDsDiffMin = 0xa669cd05u, kDsDiffMax = 0x9a64f25cu;
// the sun cascades and the receiver
constexpr uint32_t kDsFar = 0xd06b32dcu, kDsFlags = 0xab390115u, kDsParams = 0xc9078ccau, kDsBias = 0x3115c122u;
constexpr uint32_t kDsBand = 0xd48421aau, kDsCount = 0x635e3a57u, kDsOwnDir = 0xcdcf68eau, kDsAz = 0x423932c3u;
constexpr uint32_t kDsAlt = 0xb6f88c4du, kDsVsm = 0x6ff7e444u;
// (/depthShadow/useMapAabbForSceneAabb, useFixedSceneAabb, fixedSceneAabbPreset, fixedShadowVolume_Center, _Size,
// extNewMethod, extShadowBias)
constexpr uint32_t kDsMapBox = 0x55914abcu, kDsFixedBox = 0x4ea44036u, kDsFixedPreset = 0x21ab20abu;
constexpr uint32_t kDsFixedCenter = 0x0ab8ae09u, kDsFixedSize = 0xc575c861u, kDsExtNew = 0xa8c5a850u;
constexpr uint32_t kDsExtBias = 0xe36d6ca0u;
constexpr uint32_t kDsMapSet = 0x74da528eu; // (/depthShadow/shadowMapSizeSet)
constexpr uint32_t kRsSunDark = 0x9a5c1f92u, kRsPointDark = 0xdac05e68u, kRsToOcclusion = 0xd404602fu;
constexpr uint32_t kRsOnBase = 0x1fc50ce3u, kRsNormalOffset = 0xc6756e63u, kRsReversePaper = 0x15a49dadu;
// the paper characters' shadow channel, caustics
constexpr uint32_t kPsVisible = 0x0d593a67u, kPsOwnDir = 0x672eb21eu, kPsAz = 0x6a93a177u, kPsAlt = 0x7adc514bu;
constexpr uint32_t kPsTowardEye = 0xe139cdbau, kPsLimit = 0x2c9cce2eu, kPsOwnDark = 0x529e5f55u, kPsDark = 0x03684970u;
constexpr uint32_t kPsDarkFadeOn = 0xe5cbe08au, kPsDarkMin = 0xf7abbe32u, kPsDarkMax = 0xf4585e7du;
constexpr uint32_t kPsBlurFadeOn = 0x0b466e18u, kPsBlurMin = 0x513e6476u, kPsBlurMax = 0x52cd8439u;
constexpr uint32_t kPsBlurTaps = 0x641b0851u, kPsBlurIntensity = 0x8b8cb716u, kPsBlurBias = 0x61e09fe3u;
constexpr uint32_t kPs2OwnDark = 0x01868529u, kPs2Dark = 0x4ad3a778u, kPs2DarkFadeOn = 0x175d1fd3u;
constexpr uint32_t kPs2DarkMin = 0xd2f54433u, kPs2DarkMax = 0x3495ebd2u, kPs2BlurFadeOn = 0x09b26035u;
constexpr uint32_t kPs2BlurMin = 0xa3e25460u, kPs2BlurMax = 0x4582fb81u;
constexpr uint32_t kDofNearStart = 0x27eb609au, kDofNearEnd = 0xff9a838du, kDofFarStart = 0x17861bbfu;
constexpr uint32_t kDofFarEnd = 0x767db625u, kDofBlur = 0x82202e4cu, kDofOnlyFar = 0xc68b6bbfu;
constexpr uint32_t kDofVisible = 0x39628752u;
constexpr uint32_t kSharpenLimit = 0x704a57f0u;
constexpr uint32_t kCauOn = 0x271b6714u, kCauSeaY = 0x97dbeeb0u, kCauIntensity = 0xd24ad89fu;
constexpr uint32_t kCauTenthDist = 0x271d7a2eu, kCauLodMaxDist = 0xce9cbc7eu, kCauTimeScale = 0xb6fe4424u;
constexpr uint32_t kCauAz = 0x1ed5cf52u, kCauAlt = 0x31acc362u, kCauLightDist = 0x5ef5f39au;
// the screen-space reflection's block, and the model reflection's under it. REMAKE_GAP(12.7): of these only the
// model reflection's colour strength at distance 0 is checked against a set's data; the others are built by the same
// rule from the names the behaviour notes give (the log's "reflection keys" says how many a set held)
constexpr uint32_t kSsrOn = 0xd299cc77u, kSsrOnlyIbl = 0x022fe1fcu, kSsrNy = 0x6ba6a5efu, kSsrNyAbs = 0xc9ab15fbu;
constexpr uint32_t kSsrRayZ = 0xf50cc9deu, kSsrDirect = 0xe81959a1u, kSsrRange = 0xd6854a2eu;
constexpr uint32_t kSsrCiBegin = 0x9548cebau, kSsrCiEnd = 0xfc3e0766u, kSsrCiDist = 0x722cbaa1u;
constexpr uint32_t kSsrModel = 0x7e72d79du, kMrCiBegin = 0x1384ff2fu, kMrCiEnd = 0xc5fcb9b5u, kMrCiDist = 0xdd7b4915u;
constexpr uint32_t kMrLength = 0x1bad5f2fu, kMrFade = 0x15d86433u, kMrAlpha = 0x20b32493u;
// (the reflection stage's: the trace's blur, its target's divisor, the edge fill)
constexpr uint32_t kSsrBlurMin = 0xefe52ae5u, kSsrBlurMax = 0xd3e815bcu, kSsrBlurInc = 0xe5dfde00u;
constexpr uint32_t kSsrBlurSize = 0xfd88218au, kSsrBlurCount = 0xeea2a3c4u, kSsrBufDiv = 0x5fe3265eu;
constexpr uint32_t kSsrFillEdge = 0x102b25d2u, kSsrFwd = 0x90731043u;
constexpr uint32_t kSsrRayShort = 0xdf19a05du, kSsrRayLong = 0x0fd66a18u, kSsrRaySide = 0x17c0d8c5u;
constexpr uint32_t kSsrThickShort = 0x53f72e46u, kSsrThickLong = 0x32248246u;
// (the deferred path's trace: Block::ssrNew, in its order)
constexpr uint32_t kSsrNewKeys[Block::kSnCount] = {0x4c399908u, 0x7e4d6063u, 0x8a852ab9u, 0x01a9191au, 0x29f8c8c1u,
                                                   0x3d57260cu, 0x9414ea11u, 0x0648613du, 0x51a17731u, 0xd7dfde2au,
                                                   0x943363f7u, 0xf6b97b11u, 0xa77ad9bbu, 0xf9b7b6aeu, 0xc0bba75du,
                                                   0x72112401u, 0xa43bed21u};
// (the reflection coating's resolve: /ssr/new/skipSunSpecular; /ssr/rmap_intensity, _v, bakeShadowIntensity,
// dynamicShadowIntensity, useDetailTex)
constexpr uint32_t kSnSkipSun = 0xe5637645u, kRmapI = 0x67f750b4u, kRmapIv = 0x2e5edad2u, kRmapBake = 0xb085acacu;
constexpr uint32_t kRmapDyn = 0x38e7db93u, kRmapDetail = 0x332a547eu;
constexpr uint32_t kCSsrOn = 0x4b24e2a5u, kCSsrOnlyIbl = 0x697aedb2u, kCSsrNy = 0xb57b0dcbu, kCSsrNyAbs = 0x7dd47df8u;
constexpr uint32_t kCSsrRayZ = 0x9ad4fa31u, kCSsrDirect = 0xba38adf2u, kCSsrRange = 0x62fa222du;
constexpr uint32_t kCSsrCiBegin = 0xf7c790c1u, kCSsrCiEnd = 0xd7786dd5u, kCSsrCiDist = 0x73b7d319u;
constexpr uint32_t kCSsrModel = 0x07212cd3u;
// a category's keys (its first slot's)
constexpr uint32_t kCSun = 0x8ae5cfb1u, kCAmb = 0x42afcfa4u, kCSpecAmb = 0xef7a49b7u, kCDiffIbl = 0x6f5f9353u;
constexpr uint32_t kCMetalIbl = 0xdc9ac1d7u, kCAz = 0x1cc45e25u, kCAlt = 0xffcf366cu, kCBakeSunMul = 0xeb9f647bu;
constexpr uint32_t kCIndirect = 0x794b823au, kCIndirectSat = 0xf2b77f68u, kCProbeShadow = 0x94df97cdu;
constexpr uint32_t kCProbeShadowBright = 0x61cfcbbcu, kCProbeEnhLo = 0xe742ff2eu, kCProbeEnhHi = 0x8c77b063u;
constexpr uint32_t kCSubProbe = 0x8dad29e1u, kCPlace = 0x56822107u, kCDynMulBake = 0xafdbb8fbu;
constexpr uint32_t kCShCorrScale = 0xb8d379a1u, kCShCorrBegin = 0x2e10c930u, kCSunShadow = 0xbef33355u;
constexpr uint32_t kCSunShadowDark = 0xec62c400u, kCHlIntensity = 0x77a7930fu, kCHlLevel = 0x209cc95bu;
constexpr uint32_t kCExposure = 0x60f1a557u, kCBloom = 0x1cbfeccbu, kCCBloomCut = 0x821faaf0u;
constexpr uint32_t kCCBloomPow = 0xc3772930u, kCCBloomOn = 0xd397eae1u;
constexpr uint32_t kCToneP = 0x3c402731u, kCToneA = 0xf0cc4151u, kCToneM = 0x72e6f7f8u, kCToneL = 0xcff1e58fu;
constexpr uint32_t kCToneC = 0xfb1e2698u, kCToneB = 0x9dec8975u, kCToneExp = 0x589c0309u;
constexpr uint32_t kCDistortion = 0xa0e52d65u, kCAo = 0x932d2cc8u;
constexpr uint32_t kCFogDistStart = 0x3c45c2b5u, kCFogDistEnd = 0xf2d59a24u, kCFogDistExp = 0x8928d66bu;
constexpr uint32_t kCFogHeightStart = 0xc22f11beu, kCFogHeightEnd = 0x31b81256u, kCFogHeightExp = 0x37e0abf3u;
constexpr uint32_t kCFogIntensity = 0xea393872u, kCFogRgb = 0xb998ef05u, kCFogVisible = 0xc0c9bd3cu;
constexpr uint32_t kCSpecExp = 0x1e5c3974u, kCDiffExp = 0x2cb271d3u, kCMetalExp = 0xd8a9bd1fu;
constexpr uint32_t kCRotH = 0xf9927f2eu, kCRotV = 0x039d424du, kCRotHMetal = 0xa1226a7du, kCRotVMetal = 0x96c38deeu;
constexpr uint32_t kCIblSpec = 0x99e7bbceu, kCIblDiff = 0x1c99eb5bu, kCIblMetal = 0x7d86ef79u;
constexpr uint32_t kCPeraIndirect = 0x60a387d4u, kCPeraProbeShadow = 0x0dc2e36au, kCPeraEmission = 0xdc24e713u;
constexpr uint32_t kCPeraHalfLambert = 0xf273a40cu, kCPeraRatio = 0xaf3230bcu, kCPeraDirect = 0xbc728ee0u;
constexpr uint32_t kCPsDark = 0x836172c7u, kCPsAz = 0x80eb6d6cu, kCPsAlt = 0xf053e06bu, kCPsLimit = 0x75443711u;
constexpr uint32_t kCPsOwnDir = 0x2e25b4f1u, kCPsOwnDark = 0x1b9559bau, kCPsTowardEye = 0xb8e13485u;
constexpr uint32_t kCPsBlurTaps = 0x3dc3f16eu, kCPsBlurBias = 0xeb6f2ec3u, kCPsBlurIntensity = 0xc4869d91u;
constexpr uint32_t kCPsDarkFadeOn = 0x53f4154eu, kCPsDarkMin = 0xc823325cu, kCPsDarkMax = 0xf42e0d05u;
constexpr uint32_t kCPsBlurFadeOn = 0x78d572b1u, kCPsBlurMin = 0x795b276au, kCPsBlurMax = 0x45561833u;
// the characters' and items' sets (their keys a name with no block: "/" + the name). REMAKE_GAP(1.5): the items'
// keys and the paper shadow's blur taps above are the two groups here not yet checked against their names
constexpr uint32_t kChUseSub = 0x865ad35au, kChIndirect = 0x05ba4124u, kChProbeShadow = 0xa80a5fccu;
constexpr uint32_t kChEmission = 0x3e17c777u, kChShading = 0xfcd12393u, kChRatio = 0x29d784a8u;
constexpr uint32_t kChAdd = 0x1588f5bcu, kChAddOn = 0xaa614455u, kChDirect = 0xdd91c2b1u;
constexpr uint32_t kItRatio = 0x034192eeu, kItUnlitEv = 0x1a3c3924u, kItMetalGray = 0x4b7b43b8u;
constexpr uint32_t kItCoatGray = 0xb7e89966u, kItMetalIbl = 0xf69318a7u, kItCoatIbl = 0x6355ef0au;
constexpr uint32_t kItStarIbl = 0x1fc92921u, kItReduceEv = 0x1284e07bu, kItUseSub = 0x40c9de69u;
// the fallback sets of the characters' and items' files (their names' CRC-32), and of the room file (the one a map
// without a set of its own loads)
constexpr uint32_t kCharaDefault = 0xa9d2528fu, kItemGlobal = 0x1e69b960u, kRoomDefault = 0xeb86e70au;

constexpr int kCats = 12;

// ---- values ----
float num(const std::string& v) { return rset::value(v); }
bool on(const std::string& v) { return rset::value(v) != 0.0f; }
void rgb(const std::string& v, float out[3]) {
  float c[3];
  if (rset::values(v, c, 3) == 3) {
    std::copy(c, c + 3, out);
  }
}
void vec4(const std::string& v, float out[4]) {
  float c[4];
  const int n = rset::values(v, c, 4);
  std::copy(c, c + n, out);
}
float srgbToLinear(float c) {
  c = std::clamp(c, 0.0f, 1.0f);
  return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

// ---- state ----
Room sRoom;
Chara sChara;
Item sItem;
Block sLive;        // what the renderer holds now (the blend's result)
Block sSnap;        // the snapshot the categories were laid over (the room's resting light)
Block sCat[kCats];
bool sCatHas[kCats] = {};
std::string sTarget = "default";
std::map<std::string, int> sPlaceState;
std::function<bool(const std::string&)> sHasProbes;
Events sEvents;
std::string sLoadedPlace; // the place whose probes the last probe event loaded ("": the set's own)
Probes sProbes;

struct Run {
  bool on = false;
  Block start, target;
  float frames = 0.0f, frame = 0.0f;
  int ease = 0;
  bool placeSwitch = false, placeDone = false, iblDone = false;
};
Run sRun;

bool hasProbes(const std::string& place) { return !place.empty() && sHasProbes && sHasProbes(place); }

// ---- reading ----
// the environment block's values a set leaves out take these (and the image-based colours the sun colour read)
void envDefaults(Block& b) {
  b.sunAz = 135.0f, b.sunAlt = 50.0f;
  std::fill(b.sunRgb, b.sunRgb + 3, 1.0f);
  std::fill(b.ambient, b.ambient + 3, 0.0f);
  b.specExp = b.diffExp = b.metalExp = 1.0f;
  b.rotH = b.rotV = b.rotHMetal = b.rotVMetal = 0.0f;
  b.indirect = 1.0f, b.indirectSat = 0.0f, b.ao = 0.5f, b.exposure = 0.0f;
  b.glowGain = 0.0f, b.hlLevel = 128.0f;
}

// the render objects' own values a set leaves out: each object starts again from its constants before it reads, so
// nothing carries over from the room before (a fresh block's, the height fog's range 0..0, the receiver's and the
// paper shadow channel's room defaults). $TTYD_REMAKE_SETRESET=0: kept from the room before, as it was
void roomDefaults(const Room& r, Block& b) {
  static const bool off = std::getenv("TTYD_REMAKE_SETRESET") != nullptr && std::getenv("TTYD_REMAKE_SETRESET")[0] == '0';
  if (off) {
    return;
  }
  b = Block{};
  b.fogHStart = b.fogHEnd = 0.0f;
  b.sunShadowDark = r.rsSunDark;
  b.psOwnDir = r.psOwnDir, b.psAz = r.psAz, b.psAlt = r.psAlt, b.psTowardEye = r.psTowardEye, b.psLimit = r.psLimit;
  b.psOwnDark = r.psOwnDark, b.psDark = r.psDark;
  b.psDarkFadeOn = r.psDarkFadeOn, b.psBlurFadeOn = r.psBlurFadeOn, b.psBlurIntensity = r.psBlurIntensity;
  b.psBlurTaps = r.psBlurTaps, b.psBlurBias = r.psBlurBias;
  std::copy(r.psDarkFade, r.psDarkFade + 2, b.psDarkFade), std::copy(r.psBlurFade, r.psBlurFade + 2, b.psBlurFade);
}

// the named keys' own rules: the paper shadow's light turned toward the eye by default, its own darkness read, and a
// render object whose block a set leaves out entirely is off (its visible switch missing). $TTYD_REMAKE_KEYRULES=0:
// none of them, as before
bool keyRules() {
  static const bool off = std::getenv("TTYD_REMAKE_KEYRULES") != nullptr && std::getenv("TTYD_REMAKE_KEYRULES")[0] == '0';
  return !off;
}

void readRoom(const rset::Entries& e, Room& r, Block& live) {
  if (!keyRules()) {
    r.psTowardEye = false;
  }
  roomDefaults(r, live);
  envDefaults(live);
  bool specSet = false, diffSet = false, metalSet = false;
  float metalAmb[3] = {1, 1, 1};
  for (const auto& [k, v] : e) {
    switch (k) {
    // switches
    case kSwAfterRef: r.afterRef = on(v); break;
    case kSwManualSun: r.manualSun = on(v); break;
    case kSwBakeSunMul: rgb(v, r.bakeSunMul); break;
    case kSwProbeFollow: r.probeFollow = int(num(v)); break;
    case kSwProbeFollowCh: r.probeFollowCh = int(num(v)); break;
    case kSwDynShadow: r.dynShadow = on(v); break;
    case kSwDiffIblWrap: r.diffIblWrap = num(v); break;
    case kSwDiffIblExp: r.diffIblExp = num(v); break;
    case kSwDarkFlame: r.darkFlame = on(v); break;
    case kSwEvShadow: r.evShadow = on(v); break;
    case kSwEvShadowAz: r.evShadowAz = num(v); break;
    case kSwEvShadowAlt: r.evShadowAlt = num(v); break;
    case kSwEvShadowRgb: rgb(v, r.evShadowRgb); break;
    case kSwNoSil: r.noSilhouette = on(v); break;
    case kSwFxBeforeModels: r.fxBeforeModels = on(v); break;
    // the environment
    case kEnvAz: live.sunAz = num(v); break;
    case kEnvAlt: live.sunAlt = num(v); break;
    case kEnvSun: rgb(v, live.sunRgb); break;
    case kEnvAmb: rgb(v, live.ambient); break;
    case kEnvSpecAmb: rgb(v, live.specAmb), specSet = true; break;
    case kEnvSpecAmbMetal: rgb(v, metalAmb), metalSet = true; break;
    case kEnvDiffIbl: rgb(v, live.diffIbl), diffSet = true; break;
    case kEnvSpecExp: live.specExp = num(v); break;
    case kEnvSpecExpMetal: live.metalExp = num(v); break;
    case kEnvDiffExp: live.diffExp = num(v); break;
    case kEnvRotH: live.rotH = num(v); break;
    case kEnvRotV: live.rotV = num(v); break;
    case kEnvRotHMetal: live.rotHMetal = num(v); break;
    case kEnvRotVMetal: live.rotVMetal = num(v); break;
    case kEnvIndirect: live.indirect = num(v); break;
    case kEnvIndirectSat: live.indirectSat = num(v); break;
    case kEnvSpecGroup0: live.specGroup[0] = num(v); break;
    case kEnvSpecGroup1: live.specGroup[1] = num(v); break;
    case kEnvSpecGroup2: live.specGroup[2] = num(v); break;
    case kEnvSpecGroup3: live.specGroup[3] = num(v); break;
    case kEnvSpecGray0: live.specGray[0] = num(v); break;
    case kEnvSpecGray1: live.specGray[1] = num(v); break;
    case kEnvAo: live.ao = num(v); break;
    case kEnvExposure: live.exposure = num(v); break;
    case kEnvClear: rgb(v, r.clearSrgb); break;
    case kEnvFxAz: r.fxAz = num(v); break;
    case kEnvFxAlt: r.fxAlt = num(v); break;
    case kEnvFxRgb: rgb(v, r.fxRgb); break;
    case kEnvFxAmb: rgb(v, r.fxAmb); break;
    case kEnvIbl: live.iblSpec = v; break;
    case kEnvIblDiff: live.iblDiff = v; break;
    case kEnvIblMetal: live.iblMetal = v; break;
    case kEnvSceneParams: vec4(v, r.sceneParams); break;
    case kEnvProbeShadow: live.bakedShade = num(v); break;
    case kEnvProbeShadowBright: live.probeShadowBright = on(v); break;
    case kEnvProbeEnhLo: live.probeEnhLo = num(v); break;
    case kEnvProbeEnhHi: live.probeEnhHi = num(v); break;
    case kEnvHlIntensity: live.glowGain = num(v); break;
    case kEnvHlLevel: live.hlLevel = std::clamp(num(v), 0.0f, 255.0f); break;
    case kEnvDynMulBake: live.dynMulBake = num(v); break;
    case kEnvShCorrScale: live.shCorrScale = num(v); break;
    case kEnvShCorrBegin: live.shCorrBegin = num(v); break;
    case kEnvSunShadow: live.sunShadow = on(v); break;
    // fog
    case kFogVisible: r.fogVisible = on(v), live.fogVisible = r.fogVisible; break;
    case kFogRgb: rgb(v, live.fogRgb); break;
    case kFogIntensity: live.fogIntensity = num(v); break;
    case kFogBlend: r.fogMode = num(v); break;
    case kFogDistOn: r.fogDistOn = on(v); break;
    case kFogDistStart: live.fogDistStart = num(v); break;
    case kFogDistEnd: live.fogDistEnd = num(v); break;
    case kFogDistExp: live.fogDistExp = num(v); break;
    case kFogHeightOn: r.fogHeightOn = on(v); break;
    case kFogHeightType: r.fogHeightType = int(num(v)); break;
    case kFogHeightStart: live.fogHStart = num(v); break;
    case kFogHeightEnd: live.fogHEnd = num(v); break;
    case kFogHeightExp: live.fogHExp = num(v); break;
    case kFogHeightFarZ: r.fogHeightFarZ = num(v); break;
    case kFogHeightAz: r.fogHeightAz = num(v); break;
    case kFogHeightAlt: r.fogHeightAlt = num(v); break;
    // the screen-space occlusion
    case kSsaoVisible: r.ssaoVisible = on(v); break;
    case kSsaoRadius: r.ssaoRadius = num(v); break;
    case kSsaoBias: r.ssaoBias = num(v); break;
    case kSsaoPower: r.ssaoPower = num(v); break;
    case kSsaoOnlyChara: r.ssaoOnlyChara = on(v); break;
    // bloom (the room's threshold and power are the live bloom's first two)
    case kBloomVisible: r.bloomVisible = on(v); break;
    case kBloomThreshold: r.bloomThreshold = num(v), live.bloom[0] = r.bloomThreshold; break;
    case kBloomPower: r.bloomPower = num(v), live.bloom[1] = r.bloomPower; break;
    case kBloomMeshMask: r.bloomMeshMask = on(v), live.customBloom = r.bloomMeshMask; break;
    case kBloomBlend: r.bloomBlend = num(v), live.bloom[2] = r.bloomBlend; break;
    case kBloomCustomCut: r.bloomCustomCut = num(v), live.cBloomCut = r.bloomCustomCut; break;
    case kBloomCustomPow: r.bloomCustomPow = num(v), live.cBloomPow = r.bloomCustomPow; break;
    case kBloomExpensive: r.bloomHighQuality = on(v); break;
    case kBloomFast: r.bloomFast = on(v); break;
    case kBloomSmooth: r.bloomSoft = on(v); break;
    case kBloomBinarize: r.bloomBinarize = on(v); break;
    case kBloomEnable: r.bloomOn = on(v); break;
    // the tone curve
    case kToneP: live.tone.maxBright = num(v); break;
    case kToneA: live.tone.contrast = num(v); break;
    case kToneM: live.tone.linStart = num(v); break;
    case kToneL: live.tone.linLength = num(v); break;
    case kToneC: live.tone.blackTight = num(v); break;
    case kToneB: live.tone.pedestal = num(v); break;
    case kToneExp: live.tone.exponent = num(v); break;
    // the leaves' layer lights
    case kLayVisible: r.layerVisible = on(v), r.layerSet = true; break;
    case kLayFront: rgb(v, r.layerFront), r.layerSet = true; break;
    case kLayFrontI: r.layerFrontI = num(v), r.layerSet = true; break;
    case kLayFrontA1: r.layerFrontAtt[0] = num(v); break;
    case kLayFrontA2: r.layerFrontAtt[1] = num(v); break;
    case kLayFrontA3: r.layerFrontAtt[2] = num(v); break;
    case kLayAbsorb: r.layerAbsorb = num(v); break;
    case kLayBack: rgb(v, r.layerBack), r.layerSet = true; break;
    case kLayBackI: r.layerBackI = num(v), r.layerSet = true; break;
    case kLayBackA1: r.layerBackAtt[0] = num(v); break;
    case kLayBackA2: r.layerBackAtt[1] = num(v); break;
    case kLayBackA3: r.layerBackAtt[2] = num(v); break;
    case kLayAbsorbPow: r.layerAbsorbPow = num(v); break;
    case kLayAlbedoMul:
      rgb(v, r.layerAlbedoMul);
      for (float& c : r.layerAlbedoMul) {
        c = srgbToLinear(c);
      }
      break;
    case kLayAlphaScale: r.layerAlphaScale = num(v); break;
    case kLayMaxAlpha: r.layerMaxAlpha = num(v); break;
    case kLayAlphaTest: r.layerAlphaTest = num(v); break;
    // the vignette
    case kVigVisible: r.vigVisible = on(v); break;
    case kVigRadius: r.vigRadius = num(v); break;
    case kVigSoft: r.vigSoft = num(v); break;
    case kVigEllipse: r.vigEllipse = on(v); break;
    case kVigType: r.vigKind = int(num(v)); break;
    case kVigFalloff: r.vigFalloff = num(v); break;
    case kVigDither: r.vigDither = num(v); break;
    // shadows
    case kDsDiffMin: r.ddStart = num(v); break;
    case kDsDiffMax: r.ddEnd = num(v), r.ddOn = r.ddEnd > 0.0f; break;
    case kDsFar: vec4(v, r.dsFar); break;
    case kDsFlags: vec4(v, r.dsFlags); break;
    case kDsParams: vec4(v, r.dsParams); break;
    case kDsBias: vec4(v, r.dsBias); break;
    case kDsBand: r.dsBand = num(v); break;
    case kDsCount: r.dsCount = int(num(v)); break;
    case kDsOwnDir: r.dsOwnDir = on(v); break;
    case kDsAz: r.dsAz = num(v); break;
    case kDsAlt: r.dsAlt = num(v); break;
    case kDsVsm: rset::values(v, r.dsVsm, 3); break;
    case kDsMapBox: r.dsMapBox = on(v); break;
    case kDsFixedBox: r.dsFixedBox = on(v); break;
    case kDsFixedPreset: r.dsFixedPreset = int(num(v)); break;
    case kDsFixedCenter: rset::values(v, r.dsFixedCenter, 3); break;
    case kDsFixedSize: rset::values(v, r.dsFixedSize, 3); break;
    case kDsExtNew: r.dsExtNew = num(v); break;
    case kDsExtBias: r.dsExtBias = num(v); break;
    case kDsMapSet: r.dsMapSet = int(num(v)); break;
    case kRsSunDark: r.rsSunDark = num(v), live.sunShadowDark = r.rsSunDark; break;
    case kRsPointDark: r.rsPointDark = num(v); break;
    case kRsToOcclusion: r.rsToOcclusion = num(v); break;
    case kRsOnBase: r.rsOnBase = on(v); break;
    case kRsNormalOffset: r.rsNormalOffset = on(v); break;
    case kRsReversePaper: r.rsReversePaper = on(v); break;
    case kPsVisible: r.psVisible = on(v); break;
    case kPsOwnDir: r.psOwnDir = on(v), live.psOwnDir = r.psOwnDir; break;
    case kPsAz: r.psAz = num(v), live.psAz = r.psAz; break;
    case kPsAlt: r.psAlt = num(v), live.psAlt = r.psAlt; break;
    case kPsTowardEye: r.psTowardEye = on(v), live.psTowardEye = r.psTowardEye; break;
    case kPsLimit: r.psLimit = num(v), live.psLimit = r.psLimit; break;
    case kPsOwnDark: r.psOwnDark = keyRules() && on(v), live.psOwnDark = r.psOwnDark; break;
    case kPsDark: r.psDark = keyRules() ? num(v) : r.psDark, live.psDark = r.psDark; break;
    case kPsDarkFadeOn: r.psDarkFadeOn = on(v), live.psDarkFadeOn = r.psDarkFadeOn; break;
    case kPsDarkMin: r.psDarkFade[0] = num(v), live.psDarkFade[0] = r.psDarkFade[0]; break;
    case kPsDarkMax: r.psDarkFade[1] = num(v), live.psDarkFade[1] = r.psDarkFade[1]; break;
    case kPsBlurFadeOn: r.psBlurFadeOn = on(v), live.psBlurFadeOn = r.psBlurFadeOn; break;
    case kPsBlurMin: r.psBlurFade[0] = num(v), live.psBlurFade[0] = r.psBlurFade[0]; break;
    case kPsBlurMax: r.psBlurFade[1] = num(v), live.psBlurFade[1] = r.psBlurFade[1]; break;
    case kPsBlurTaps: r.psBlurTaps = std::floor(num(v)), live.psBlurTaps = r.psBlurTaps; break;
    case kPsBlurIntensity: r.psBlurIntensity = num(v), live.psBlurIntensity = r.psBlurIntensity; break;
    case kPsBlurBias: r.psBlurBias = num(v), live.psBlurBias = r.psBlurBias; break;
    case kPs2OwnDark: r.ps2OwnDark = on(v); break;
    case kPs2Dark: r.ps2Dark = num(v); break;
    case kPs2DarkFadeOn: r.ps2DarkFadeOn = on(v); break;
    case kPs2DarkMin: r.ps2DarkFade[0] = num(v); break;
    case kPs2DarkMax: r.ps2DarkFade[1] = num(v); break;
    case kPs2BlurFadeOn: r.ps2BlurFadeOn = on(v); break;
    case kPs2BlurMin: r.ps2BlurFade[0] = num(v); break;
    case kPs2BlurMax: r.ps2BlurFade[1] = num(v); break;
    case kDofNearStart: r.dofNear[0] = num(v), r.dofSet = true; break;
    case kDofNearEnd: r.dofNear[1] = num(v), r.dofSet = true; break;
    case kDofFarStart: r.dofFar[0] = num(v), r.dofSet = true; break;
    case kDofFarEnd: r.dofFar[1] = num(v), r.dofSet = true; break;
    case kDofBlur: r.dofBlur = num(v), r.dofSet = true; break;
    case kDofOnlyFar: r.dofOnlyFar = on(v); break;
    case kDofVisible: r.dofVisible = on(v); break;
    case kSharpenLimit: r.sharpenLimit = num(v); break;
    case kCauOn: r.caustics = on(v); break;
    case kCauSeaY: r.causticsSeaY = num(v); break;
    case kCauIntensity: r.causticsIntensity = num(v); break;
    case kCauTenthDist: r.causticsTenthDist = num(v); break;
    case kCauLodMaxDist: r.causticsLodMaxDist = num(v); break;
    case kCauTimeScale: r.causticsTimeScale = num(v); break;
    case kCauAz: r.causticsAz = num(v); break;
    case kCauAlt: r.causticsAlt = num(v); break;
    case kCauLightDist: r.causticsLightDist = num(v); break;
    // the reflections (the colour strengths as the set gives them: a begin of 2..10 is the room's own)
    case kSsrOn: live.ssrOn = on(v), r.ssrKeys++; break;
    case kSsrOnlyIbl: live.ssrOnlyIbl = on(v), r.ssrKeys++; break;
    case kSsrNy: live.ssrNy = num(v), r.ssrKeys++; break;
    case kSsrNyAbs: live.ssrNyAbs = num(v), r.ssrKeys++; break;
    case kSsrRayZ: live.ssrRayZ = num(v), r.ssrKeys++; break;
    case kSsrDirect: live.ssrDirect = num(v), r.ssrKeys++; break;
    case kSsrRange: live.ssrRange = num(v), r.ssrKeys++; break;
    case kSsrCiBegin: live.ssrCi[0] = num(v), r.ssrKeys++; break;
    case kSsrCiEnd: live.ssrCi[1] = num(v), r.ssrKeys++; break;
    case kSsrCiDist: live.ssrCi[2] = num(v), r.ssrKeys++; break;
    case kSsrModel: live.ssrModel = on(v), r.ssrKeys++; break;
    case kSsrBlurMin: live.ssrBlur[0] = num(v), r.ssrKeys++; break;
    case kSsrBlurMax: live.ssrBlur[1] = num(v), r.ssrKeys++; break;
    case kSsrBlurInc: live.ssrBlur[2] = num(v), r.ssrKeys++; break;
    case kSsrBlurSize: live.ssrBlur[3] = num(v), r.ssrKeys++; break;
    case kSsrBlurCount: live.ssrBlur[4] = num(v), r.ssrKeys++; break;
    case kSsrBufDiv: live.ssrBufDiv = num(v), r.ssrKeys++; break;
    case kSsrFillEdge: live.ssrFillEdge = on(v), r.ssrKeys++; break;
    case kSsrFwd: live.ssrFwd = on(v), r.ssrKeys++; break;
    case kSsrRayShort: live.ssrRay[0] = std::max(num(v), 0.01f), r.ssrKeys++; break;
    case kSsrRayLong: live.ssrRay[1] = std::max(num(v), 0.01f), r.ssrKeys++; break;
    case kSsrRaySide: live.ssrRay[2] = std::max(num(v), 0.01f), r.ssrKeys++; break;
    case kSsrThickShort: live.ssrRay[3] = std::max(num(v), 0.01f), r.ssrKeys++; break;
    case kSsrThickLong: live.ssrRay[4] = std::max(num(v), 0.01f), r.ssrKeys++; break;
    case kMrCiBegin: live.mrCi[0] = num(v), r.ssrKeys++; break;
    case kMrCiEnd: live.mrCi[1] = num(v), r.ssrKeys++; break;
    case kMrCiDist: live.mrCi[2] = num(v), r.ssrKeys++; break;
    case kMrLength: live.mrLength = num(v), r.ssrKeys++; break;
    case kMrFade: live.mrFade = num(v), r.ssrKeys++; break;
    case kMrAlpha: live.mrAlpha = num(v), r.ssrKeys++; break;
    case kSnSkipSun: live.skipSun = on(v), r.ssrKeys++; break;
    case kRmapI: live.rmapI = num(v), r.ssrKeys++; break;
    case kRmapIv: rgb(v, live.rmapIv), r.ssrKeys++; break;
    case kRmapBake: live.rmapBake = num(v), r.ssrKeys++; break;
    case kRmapDyn: live.rmapDyn = num(v), r.ssrKeys++; break;
    case kRmapDetail: live.rmapDetail = num(v), r.ssrKeys++; break;
    default:
      for (int i = 0; i < Block::kSnCount; i++) {
        if (k == kSsrNewKeys[i]) {
          live.ssrNew[i] = num(v), r.ssrKeys++;
        }
      }
      for (int i = 0; i < 2; i++) {
        if (k == kLayAdd[i]) {
          rgb(v, r.layerAdd[i]);
        } else if (k == kLayAddI[i]) {
          r.layerAddI[i] = num(v);
        } else if (k == kLayAddOn[i]) {
          r.layerAddOn[i] = on(v);
        } else if (k == kLayAddOff[i]) {
          r.layerAddOff[i] = num(v);
        }
        for (int j = 0; j < 3; j++) {
          if (k == kLayAddF[i][j]) {
            r.layerAddAtt[i][j] = num(v);
          }
        }
      }
      break;
    }
  }
  // (a render object with none of its block in the set: off)
  if (keyRules()) {
    auto any = [&](std::initializer_list<uint32_t> keys) {
      for (const auto& kv : e) {
        if (std::find(keys.begin(), keys.end(), kv.first) != keys.end()) {
          return true;
        }
      }
      return false;
    };
    if (!any({kFogVisible, kFogRgb, kFogIntensity, kFogBlend, kFogDistOn, kFogDistStart, kFogDistEnd, kFogDistExp,
              kFogHeightOn, kFogHeightType, kFogHeightStart, kFogHeightEnd, kFogHeightExp, kFogHeightFarZ,
              kFogHeightAz, kFogHeightAlt})) {
      r.fogVisible = live.fogVisible = false;
    }
    if (!any({kBloomVisible, kBloomThreshold, kBloomPower, kBloomMeshMask, kBloomBlend, kBloomCustomCut,
              kBloomCustomPow})) {
      r.bloomVisible = false;
    }
    if (!any({kPsVisible, kPsOwnDir, kPsAz, kPsAlt, kPsTowardEye, kPsLimit, kPsOwnDark, kPsDark, kPsDarkFadeOn,
              kPsDarkMin, kPsDarkMax, kPsBlurFadeOn, kPsBlurMin, kPsBlurMax, kPsBlurTaps, kPsBlurIntensity,
              kPsBlurBias})) {
      r.psVisible = false;
    }
  }
  // (the image-based colours a set leaves out are the sun colour it read)
  for (int i = 0; i < 3; i++) {
    if (!specSet) {
      live.specAmb[i] = live.sunRgb[i];
    }
    if (!diffSet) {
      live.diffIbl[i] = live.sunRgb[i];
    }
    live.metalIbl[i] = metalSet ? metalAmb[i] : live.sunRgb[i];
  }
  // bloom: one "hidden" flag, set here from visible and by each category apply from its w (> 0: shown); a set that
  // hides it skips its other keys, which keep their constants (threshold, power, blend 1)
  if (!r.bloomVisible && keyRules()) {
    r.bloomThreshold = r.bloomPower = r.bloomBlend = r.bloomCustomCut = r.bloomCustomPow = 1.0f;
    live.bloom[0] = live.bloom[1] = live.bloom[2] = 1.0f;
    live.cBloomCut = live.cBloomPow = 1.0f;
    r.bloomMeshMask = live.customBloom = false; // (F16: the mesh mask read only while visible)
    r.bloomHighQuality = r.bloomFast = r.bloomSoft = r.bloomBinarize = false;
    r.bloomOn = true;
  }
  live.bloom[3] = r.bloomVisible ? 1.0f : 0.0f;
  std::copy(r.bakeSunMul, r.bakeSunMul + 3, live.bakeSunMul); // (the switch's multiplier, until a category gives one)
  // the clear colour: given in sRGB, made linear and divided by the exposure, so it is right once the exposure applies
  const float ex = std::exp2(live.exposure);
  for (int i = 0; i < 3; i++) {
    r.clear[i] = srgbToLinear(r.clearSrgb[i]) / ex;
  }
}

void readCategory(uint32_t key, const std::string& v, Block& b) {
  switch (key) {
  case kCSun: rgb(v, b.sunRgb); break;
  case kCAmb: rgb(v, b.ambient); break;
  case kCSpecAmb: rgb(v, b.specAmb); break;
  case kCDiffIbl: rgb(v, b.diffIbl); break;
  case kCMetalIbl: rgb(v, b.metalIbl); break;
  case kCAz: b.sunAz = num(v); break;
  case kCAlt: b.sunAlt = num(v); break;
  case kCBakeSunMul: rgb(v, b.bakeSunMul); break;
  case kCIndirect: b.indirect = num(v); break;
  case kCIndirectSat: b.indirectSat = num(v); break;
  case kCProbeShadow: b.bakedShade = num(v); break;
  case kCProbeShadowBright: b.probeShadowBright = on(v); break;
  case kCProbeEnhLo: b.probeEnhLo = num(v); break;
  case kCProbeEnhHi: b.probeEnhHi = num(v); break;
  case kCSubProbe: b.probeSub = v; break;
  case kCPlace: b.place = v; break;
  case kCDynMulBake: b.dynMulBake = num(v); break;
  case kCShCorrScale: b.shCorrScale = num(v); break;
  case kCShCorrBegin: b.shCorrBegin = num(v); break;
  case kCSunShadow: b.sunShadow = on(v); break;
  case kCSunShadowDark: b.sunShadowDark = num(v); break;
  case kCHlIntensity: b.glowGain = num(v); break;
  case kCHlLevel: b.hlLevel = std::clamp(num(v), 0.0f, 255.0f); break;
  case kCExposure: b.exposure = num(v); break;
  case kCBloom: vec4(v, b.bloom); break;
  case kCCBloomCut: b.cBloomCut = num(v); break;
  case kCCBloomPow: b.cBloomPow = num(v); break;
  case kCCBloomOn: b.customBloom = on(v); break;
  case kCToneP: b.tone.maxBright = num(v); break;
  case kCToneA: b.tone.contrast = num(v); break;
  case kCToneM: b.tone.linStart = num(v); break;
  case kCToneL: b.tone.linLength = num(v); break;
  case kCToneC: b.tone.blackTight = num(v); break;
  case kCToneB: b.tone.pedestal = num(v); break;
  case kCToneExp: b.tone.exponent = num(v); break;
  case kCDistortion: b.distortion = num(v); break;
  case kCAo: b.ao = num(v); break;
  case kCFogDistStart: b.fogDistStart = num(v); break;
  case kCFogDistEnd: b.fogDistEnd = num(v); break;
  case kCFogDistExp: b.fogDistExp = num(v); break;
  case kCFogHeightStart: b.fogHStart = num(v); break;
  case kCFogHeightEnd: b.fogHEnd = num(v); break;
  case kCFogHeightExp: b.fogHExp = num(v); break;
  case kCFogIntensity: b.fogIntensity = num(v); break;
  case kCFogRgb: rgb(v, b.fogRgb); break;
  case kCFogVisible: b.fogVisible = on(v); break;
  case kCSpecExp: b.specExp = num(v); break;
  case kCDiffExp: b.diffExp = num(v); break;
  case kCMetalExp: b.metalExp = num(v); break;
  case kCRotH: b.rotH = num(v); break;
  case kCRotV: b.rotV = num(v); break;
  case kCRotHMetal: b.rotHMetal = num(v); break;
  case kCRotVMetal: b.rotVMetal = num(v); break;
  case kCIblSpec: b.iblSpec = v.empty() ? b.iblSpec : v; break; // (Q12: an empty name keeps the cube)
  case kCIblDiff: b.iblDiff = v.empty() ? b.iblDiff : v; break; // (Q12: an empty name keeps the cube)
  case kCIblMetal: b.iblMetal = v.empty() ? b.iblMetal : v; break; // (Q12: an empty name keeps the cube)
  case kCPeraIndirect: b.peraIndirect = num(v), b.peraGiven |= 1u; break;
  case kCPeraProbeShadow: b.peraProbeShadow = num(v), b.peraGiven |= 2u; break;
  case kCPeraEmission: b.peraEmission = num(v), b.peraGiven |= 4u; break;
  case kCPeraHalfLambert: b.peraHalfLambert = num(v), b.peraGiven |= 8u; break;
  case kCPeraRatio: b.peraRatio = num(v), b.peraGiven |= 16u; break;
  case kCPeraDirect: b.peraDirect = num(v), b.peraGiven |= 32u; break;
  case kCPsDark: b.psDark = num(v); break;
  case kCPsAz: b.psAz = num(v); break;
  case kCPsAlt: b.psAlt = num(v); break;
  case kCPsLimit: b.psLimit = num(v); break;
  case kCPsOwnDir: b.psOwnDir = on(v); break;
  case kCPsOwnDark: b.psOwnDark = on(v); break;
  case kCPsTowardEye: b.psTowardEye = on(v); break;
  case kCPsBlurTaps: b.psBlurTaps = std::floor(num(v)); break;
  case kCPsBlurBias: b.psBlurBias = num(v); break;
  case kCPsBlurIntensity: b.psBlurIntensity = num(v); break;
  case kCPsDarkFadeOn: b.psDarkFadeOn = on(v); break;
  case kCPsDarkMin: b.psDarkFade[0] = num(v); break;
  case kCPsDarkMax: b.psDarkFade[1] = num(v); break;
  case kCPsBlurFadeOn: b.psBlurFadeOn = on(v); break;
  case kCPsBlurMin: b.psBlurFade[0] = num(v); break;
  case kCPsBlurMax: b.psBlurFade[1] = num(v); break;
  case kCSsrOn: b.ssrOn = on(v); break;
  case kCSsrOnlyIbl: b.ssrOnlyIbl = on(v); break;
  case kCSsrNy: b.ssrNy = num(v); break;
  case kCSsrNyAbs: b.ssrNyAbs = num(v); break;
  case kCSsrRayZ: b.ssrRayZ = num(v); break;
  case kCSsrDirect: b.ssrDirect = num(v); break;
  case kCSsrRange: b.ssrRange = num(v); break;
  case kCSsrCiBegin: b.ssrCi[0] = num(v); break;
  case kCSsrCiEnd: b.ssrCi[1] = num(v); break;
  case kCSsrCiDist: b.ssrCi[2] = num(v); break;
  case kCSsrModel: b.ssrModel = on(v); break;
  default: break;
  }
}

// ---- blending ----
float lerp(float a, float b, float t) { return a + (b - a) * t; }
// an azimuth the short way round, exactly the target's at the end
float lerpAngle(float a, float b, float t) {
  if (t >= 1.0f) {
    return b;
  }
  float d = std::fmod(b - a, 360.0f);
  d = d > 180.0f ? d - 360.0f : d < -180.0f ? d + 360.0f : d;
  return a + d * t;
}
// a switch blends as 0/1 and is on wherever the blend is not exactly 0: on at the first frame, off only at the end
bool lerpOn(bool a, bool b, float t) { return lerp(a ? 1.0f : 0.0f, b ? 1.0f : 0.0f, t) != 0.0f; }
void lerp3(float* o, const float* a, const float* b, float t) {
  for (int i = 0; i < 3; i++) {
    o[i] = lerp(a[i], b[i], t);
  }
}

// a's block t of the way to b's. Names: the sub probe is the target's from the start, the place and the cubes switch
// at the middle. dip: the two ends' places differ and one has probes: the indirect light falls to a fifth of a's by
// the middle, then rises from a fifth of b's to b's
Block mix(const Block& a, const Block& b, float t, bool dip) {
  if (t >= 1.0f) {
    return b;
  }
  if (t <= 0.0f && !dip) {
    Block o = a;
    o.probeSub = b.probeSub;
    return o;
  }
  Block o = b;
  o.sunAz = lerpAngle(a.sunAz, b.sunAz, t);
  o.sunAlt = lerp(a.sunAlt, b.sunAlt, t);
  lerp3(o.sunRgb, a.sunRgb, b.sunRgb, t);
  lerp3(o.ambient, a.ambient, b.ambient, t);
  lerp3(o.specAmb, a.specAmb, b.specAmb, t);
  lerp3(o.diffIbl, a.diffIbl, b.diffIbl, t);
  lerp3(o.metalIbl, a.metalIbl, b.metalIbl, t);
  lerp3(o.bakeSunMul, a.bakeSunMul, b.bakeSunMul, t);
  if (dip) {
    o.indirect = t < 0.5f ? lerp(a.indirect, 0.2f * a.indirect, t / 0.5f)
                          : lerp(0.2f * b.indirect, b.indirect, (t - 0.5f) / 0.5f);
  } else {
    o.indirect = lerp(a.indirect, b.indirect, t);
  }
  o.indirectSat = lerp(a.indirectSat, b.indirectSat, t);
  o.bakedShade = lerp(a.bakedShade, b.bakedShade, t);
  o.probeShadowBright = lerpOn(a.probeShadowBright, b.probeShadowBright, t);
  o.probeEnhLo = lerp(a.probeEnhLo, b.probeEnhLo, t);
  o.probeEnhHi = lerp(a.probeEnhHi, b.probeEnhHi, t);
  o.probeSub = b.probeSub;
  o.place = t < 0.5f ? a.place : b.place;
  o.dynMulBake = lerp(a.dynMulBake, b.dynMulBake, t);
  o.shCorrScale = lerp(a.shCorrScale, b.shCorrScale, t);
  o.shCorrBegin = lerp(a.shCorrBegin, b.shCorrBegin, t);
  o.sunShadow = lerpOn(a.sunShadow, b.sunShadow, t);
  o.sunShadowDark = lerp(a.sunShadowDark, b.sunShadowDark, t);
  o.glowGain = lerp(a.glowGain, b.glowGain, t);
  o.hlLevel = lerp(a.hlLevel, b.hlLevel, t);
  o.exposure = lerp(a.exposure, b.exposure, t);
  for (int i = 0; i < 4; i++) {
    o.bloom[i] = lerp(a.bloom[i], b.bloom[i], t);
  }
  o.cBloomCut = lerp(a.cBloomCut, b.cBloomCut, t);
  o.cBloomPow = lerp(a.cBloomPow, b.cBloomPow, t);
  o.customBloom = lerpOn(a.customBloom, b.customBloom, t);
  o.tone.maxBright = lerp(a.tone.maxBright, b.tone.maxBright, t);
  o.tone.contrast = lerp(a.tone.contrast, b.tone.contrast, t);
  o.tone.linStart = lerp(a.tone.linStart, b.tone.linStart, t);
  o.tone.linLength = lerp(a.tone.linLength, b.tone.linLength, t);
  o.tone.blackTight = lerp(a.tone.blackTight, b.tone.blackTight, t);
  o.tone.pedestal = lerp(a.tone.pedestal, b.tone.pedestal, t);
  o.tone.exponent = lerp(a.tone.exponent, b.tone.exponent, t);
  o.distortion = lerp(a.distortion, b.distortion, t);
  o.ao = lerp(a.ao, b.ao, t);
  o.fogDistStart = lerp(a.fogDistStart, b.fogDistStart, t);
  o.fogDistEnd = lerp(a.fogDistEnd, b.fogDistEnd, t);
  o.fogDistExp = lerp(a.fogDistExp, b.fogDistExp, t);
  o.fogHStart = lerp(a.fogHStart, b.fogHStart, t);
  o.fogHEnd = lerp(a.fogHEnd, b.fogHEnd, t);
  o.fogHExp = lerp(a.fogHExp, b.fogHExp, t);
  o.fogIntensity = lerp(a.fogIntensity, b.fogIntensity, t);
  lerp3(o.fogRgb, a.fogRgb, b.fogRgb, t);
  o.fogVisible = lerpOn(a.fogVisible, b.fogVisible, t);
  o.specExp = lerp(a.specExp, b.specExp, t);
  o.diffExp = lerp(a.diffExp, b.diffExp, t);
  o.metalExp = lerp(a.metalExp, b.metalExp, t);
  o.rotH = lerpAngle(a.rotH, b.rotH, t);
  o.rotV = lerpAngle(a.rotV, b.rotV, t);
  o.rotHMetal = lerpAngle(a.rotHMetal, b.rotHMetal, t);
  o.rotVMetal = lerpAngle(a.rotVMetal, b.rotVMetal, t);
  if (t < 0.5f) {
    o.iblSpec = a.iblSpec, o.iblDiff = a.iblDiff, o.iblMetal = a.iblMetal;
  }
  o.peraIndirect = lerp(a.peraIndirect, b.peraIndirect, t);
  o.peraProbeShadow = lerp(a.peraProbeShadow, b.peraProbeShadow, t);
  o.peraEmission = lerp(a.peraEmission, b.peraEmission, t);
  o.peraHalfLambert = lerp(a.peraHalfLambert, b.peraHalfLambert, t);
  o.peraRatio = lerp(a.peraRatio, b.peraRatio, t);
  o.peraDirect = lerp(a.peraDirect, b.peraDirect, t);
  o.psDark = lerp(a.psDark, b.psDark, t);
  o.psAz = lerpAngle(a.psAz, b.psAz, t);
  o.psAlt = lerp(a.psAlt, b.psAlt, t);
  o.psLimit = lerp(a.psLimit, b.psLimit, t);
  o.psBlurTaps = std::trunc(lerp(a.psBlurTaps, b.psBlurTaps, t)); // (a whole number: blended, then cut)
  o.psBlurBias = lerp(a.psBlurBias, b.psBlurBias, t);
  o.psBlurIntensity = lerp(a.psBlurIntensity, b.psBlurIntensity, t);
  for (int i = 0; i < 2; i++) {
    o.psDarkFade[i] = lerp(a.psDarkFade[i], b.psDarkFade[i], t), o.psBlurFade[i] = lerp(a.psBlurFade[i], b.psBlurFade[i], t);
  }
  o.psDarkFadeOn = lerpOn(a.psDarkFadeOn, b.psDarkFadeOn, t), o.psBlurFadeOn = lerpOn(a.psBlurFadeOn, b.psBlurFadeOn, t);
  o.psOwnDir = lerpOn(a.psOwnDir, b.psOwnDir, t);
  o.psOwnDark = lerpOn(a.psOwnDark, b.psOwnDark, t);
  o.psTowardEye = lerpOn(a.psTowardEye, b.psTowardEye, t);
  o.ssrOn = lerpOn(a.ssrOn, b.ssrOn, t);
  o.ssrOnlyIbl = lerpOn(a.ssrOnlyIbl, b.ssrOnlyIbl, t);
  o.ssrModel = lerpOn(a.ssrModel, b.ssrModel, t);
  o.ssrNy = lerp(a.ssrNy, b.ssrNy, t);
  o.ssrNyAbs = lerp(a.ssrNyAbs, b.ssrNyAbs, t);
  o.ssrRayZ = lerp(a.ssrRayZ, b.ssrRayZ, t);
  o.ssrDirect = lerp(a.ssrDirect, b.ssrDirect, t);
  o.ssrRange = lerp(a.ssrRange, b.ssrRange, t);
  lerp3(o.ssrCi, a.ssrCi, b.ssrCi, t);
  lerp3(o.mrCi, a.mrCi, b.mrCi, t);
  o.mrLength = lerp(a.mrLength, b.mrLength, t);
  o.mrFade = lerp(a.mrFade, b.mrFade, t);
  for (int i = 0; i < 5; i++) {
    o.ssrBlur[i] = lerp(a.ssrBlur[i], b.ssrBlur[i], t);
  }
  o.ssrBufDiv = lerp(a.ssrBufDiv, b.ssrBufDiv, t);
  for (int i = 0; i < 5; i++) {
    o.ssrRay[i] = lerp(a.ssrRay[i], b.ssrRay[i], t);
  }
  o.ssrFillEdge = lerpOn(a.ssrFillEdge, b.ssrFillEdge, t);
  for (int i = 0; i < Block::kSnCount; i++) {
    o.ssrNew[i] = lerp(a.ssrNew[i], b.ssrNew[i], t);
  }
  o.mrAlpha = lerp(a.mrAlpha, b.mrAlpha, t);
  o.skipSun = lerpOn(a.skipSun, b.skipSun, t);
  o.rmapI = lerp(a.rmapI, b.rmapI, t);
  lerp3(o.rmapIv, a.rmapIv, b.rmapIv, t);
  o.rmapBake = lerp(a.rmapBake, b.rmapBake, t);
  o.rmapDyn = lerp(a.rmapDyn, b.rmapDyn, t);
  o.rmapDetail = lerp(a.rmapDetail, b.rmapDetail, t);
  return o;
}

bool sameCubes(const Block& a, const Block& b) {
  return a.iblSpec == b.iblSpec && a.iblDiff == b.iblDiff && a.iblMetal == b.iblMetal;
}

const Block& blockOf(const std::string& name) {
  const int i = categoryIndex(name);
  return i >= 0 ? sCat[i] : sSnap;
}

// the change once it is whole: its place's probes (unless kept), its cubes; always its sub probe
void arrive(const Block& b, bool keepProbes, bool cubesChanged) {
  if (!keepProbes && !b.place.empty() && hasProbes(b.place)) {
    sEvents.probes = true;
    sEvents.probeSet = b.place;
    sLoadedPlace = b.place;
  } else if (!keepProbes && b.place.empty() && !sLoadedPlace.empty()) {
    // (back on a category with no place: the set's own probes again, as "default" remembers them, 1 step 5)
    sEvents.probes = true;
    sEvents.probeSet.clear();
    sLoadedPlace.clear();
  }
  if (cubesChanged) {
    sEvents.ibl = true;
  }
}

} // namespace

// ---- the probe header ----
bool parseProbes(const uint8_t* d, size_t n, Probes& p) {
  p = Probes{};
  if (d == nullptr || n < 0x60) {
    return false;
  }
  auto u32 = [&](size_t o) {
    uint32_t v = 0;
    if (o + 4 <= n) {
      std::memcpy(&v, d + o, 4);
    }
    return v;
  };
  auto f32 = [&](size_t o) {
    const uint32_t v = u32(o);
    float f;
    std::memcpy(&f, &v, 4);
    return std::isfinite(f) ? f : 0.0f;
  };
  // the header: version, basis count, entry count; the grid's cell counts, origin and cell size; the baked sun's
  // colour; the lamps' scale and reference; the baked sun's flag. Then one 0x50-byte entry a probe set: its name, the
  // baked sun's azimuth and altitude, whether it has one
  p.version = int(u32(0x00));
  p.basis = int(u32(0x04));
  p.count = int(u32(0x08));
  for (int k = 0; k < 3; k++) {
    p.n[k] = int(u32(0x0C + 4 * size_t(k)));
    p.origin[k] = f32(0x18 + 4 * size_t(k));
    p.cell[k] = f32(0x24 + 4 * size_t(k));
    p.sunRgb[k] = f32(0x30 + 4 * size_t(k));
  }
  p.scale = f32(0x40);
  p.reference = f32(0x44);
  p.sunFlag = f32(0x50);
  if (p.reference <= 0.0f) {
    p.scale = 1.0f, p.reference = 160.0f;
  }
  for (int i = 0; i < std::min(p.count, 64); i++) {
    const size_t o = 0x60 + size_t(i) * 0x50;
    if (o + 0x50 > n) {
      break;
    }
    Probes::Entry e;
    e.name.assign(reinterpret_cast<const char*>(d + o), strnlen(reinterpret_cast<const char*>(d + o), 0x40));
    e.az = f32(o + 0x44);
    e.alt = f32(o + 0x48);
    e.hasSun = (d[o + 0x4C] | d[o + 0x4D]) != 0;
    e.enabled = (d[o + 0x4E] | d[o + 0x4F]) != 0;
    p.entries.push_back(std::move(e));
  }
  p.ok = p.version > 0 && p.n[0] > 0 && p.n[1] > 0 && p.n[2] > 0;
  return p.ok;
}

void sunDir(float azDeg, float altDeg, float out[3]) {
  const float a = azDeg * 3.14159265f / 180.0f, e = altDeg * 3.14159265f / 180.0f;
  out[0] = -std::sin(a) * std::cos(e);
  out[1] = -std::sin(e);
  out[2] = std::cos(a) * std::cos(e);
  const float l = std::sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
  for (int k = 0; k < 3; k++) {
    out[k] = l > 0.0f ? out[k] / l : 0.0f;
  }
}

bool bakedSun(const Probes& p, float dir[3], float rgb[3]) {
  // (before: the word at +0x50 and the direction flag decided both, so bom_03's sun was lost and only the eight
  // headers with a direction had one)
  if (!p.ok || std::none_of(p.entries.begin(), p.entries.end(), [](const Probes::Entry& e) { return e.enabled; })) {
    return false;
  }
  sunDir(0.0f, 0.0f, dir);
  for (const Probes::Entry& e : p.entries) {
    if (e.hasSun) {
      sunDir(e.az, e.alt, dir);
      break;
    }
  }
  for (int k = 0; k < 3; k++) {
    rgb[k] = p.sunFlag != 0.0f ? p.sunRgb[k] : 0.0f;
  }
  return true;
}

void setProbes(const Probes& p) { sProbes = p; }
const Probes& probes() { return sProbes; }
float lampScale() { return sProbes.ok ? sProbes.scale / sProbes.reference : 1.0f / 160.0f; }

bool sunNow(float toward[3], float rgb[3]) {
  float travel[3];
  if (!sRoom.ok || sRoom.manualSun) {
    sunDir(sLive.sunAz, sLive.sunAlt, travel);
    std::copy(sLive.sunRgb, sLive.sunRgb + 3, rgb);
  } else if (bakedSun(sProbes, travel, rgb)) {
    for (int k = 0; k < 3; k++) {
      rgb[k] *= sLive.bakeSunMul[k];
    }
  } else {
    std::fill(rgb, rgb + 3, 0.0f);
    sunDir(sLive.sunAz, sLive.sunAlt, travel);
  }
  for (int k = 0; k < 3; k++) {
    toward[k] = -travel[k];
  }
  return rgb[0] > 0.0f || rgb[1] > 0.0f || rgb[2] > 0.0f;
}

// the published GT curve (2017), per channel: the exponent on the input when it is not 1, then the toe,
// linear part and shoulder, blended by the toe's smoothstep weight and the linear part's end
float shadeCurve(float s, bool has) {
  if (!has) {
    return 1.0f;
  }
  const Block& b = sLive;
  const float p = b.probeShadowBright ? -b.bakedShade : b.bakedShade;
  const float i = std::fabs(p);
  s = std::clamp(s, 0.0f, 1.0f);
  const float x = p >= 0.0f ? std::clamp(1.0f - i * (1.0f - s), 0.0f, 1.0f) : std::clamp(i * s, 0.0f, 1.0f);
  // (x at 0, x^2 at 1, x^4 at 2, linear between)
  auto lift = [](float v, float e) {
    const float v2 = v * v;
    return e <= 1.0f ? v + (v2 - v) * e : v2 + (v2 * v2 - v2) * (e - 1.0f);
  };
  const float el = std::clamp(b.probeEnhLo, 0.0f, 2.0f), eh = std::clamp(b.probeEnhHi, 0.0f, 2.0f);
  const float lo = lift(x, el), hi = lift(1.0f - x, eh);
  const float cl = 0.25f * std::clamp(el - 1.0f, 0.0f, 1.0f), ch = 0.25f * std::clamp(eh - 1.0f, 0.0f, 1.0f);
  const float u = std::clamp((x - cl) / std::max(1.0f - cl - ch, 1e-4f), 0.0f, 1.0f);
  const float t = u * u * (3.0f - 2.0f * u);
  return std::clamp(lo + t * (1.0f - lo - hi), 0.0f, 1.0f);
}

void giSaturate(float c[3]) {
  const float s = std::clamp(sLive.indirectSat, -1.0f, 1.0f);
  if (s == 0.0f) {
    return;
  }
  const float mx = std::max({c[0], c[1], c[2]});
  if (s < 0.0f) {
    for (int k = 0; k < 3; k++) {
      c[k] += (mx - c[k]) * -s; // (toward grey at the brightest channel)
    }
    return;
  }
  const float mn = std::min({c[0], c[1], c[2]});
  const float k = mx / std::max(mx - mn, 1e-4f);
  for (int q = 0; q < 3; q++) {
    c[q] += ((c[q] - mn) * k - c[q]) * s; // (toward full saturation, the brightest kept)
  }
}

float charaVis(float r) {
  return std::min(1.0f, 1.0f + charaNow().bakedShade * (r - 1.0f));
}

float tone(const Tone& t, float x) {
  x = std::max(x, 0.0f);
  if (std::fabs(t.exponent - 1.0f) >= 0.001f) {
    x = std::pow(x, t.exponent);
  }
  const float P = t.maxBright, a = t.contrast, m = std::max(t.linStart, 1e-4f), l = t.linLength;
  const float c = t.blackTight, b = t.pedestal;
  const float l0 = (P - m) * l / a;
  const float S0 = m + l0, S1 = m + a * l0, C2 = std::max(P - S1, 1e-6f);
  const float CP = -(a * P / C2) / P;
  const float T = m * std::pow(x / m, c) + b;
  const float L = m + a * (x - m);
  const float S = P - C2 * std::exp(CP * (x - S0));
  const float q = std::clamp(x / m, 0.0f, 1.0f);
  const float w0 = 1.0f - q * q * (3.0f - 2.0f * q);
  const float w2 = x >= S0 ? 1.0f : 0.0f;
  const float w1 = 1.0f - w0 - w2;
  return std::clamp(T * w0 + L * w1 + S * w2, 0.0f, 1.0f);
}

// ---- the room ----
bool load(const std::string& root, const std::string& name) {
  const rset::Entries* e = rset::raw(root, rset::Src::Room, rset::crc(name.c_str()));
  if (e == nullptr && rset::fallbackOn()) {
    e = rset::raw(root, rset::Src::Room, kRoomDefault); // (no set of its own: the default set, under its own name)
  }
  if (e == nullptr) {
    return false; // (no remake set: what is live stays)
  }
  // 1. the switches back to their defaults, then the room's; its blocks into the live light
  sRoom = Room{};
  sRoom.ok = true;
  sRoom.name = name;
  readRoom(*e, sRoom, sLive);
  // 2. every category starts as a snapshot of the live light (its place and sub probe cleared), 3. then takes the
  // keys its slot gives: a key a category leaves out keeps the value live at load
  sSnap = sLive;
  sSnap.place.clear();
  sSnap.probeSub.clear();
  for (int i = 0; i < kCats; i++) {
    sCat[i] = sSnap;
    sCatHas[i] = false;
  }
  if (const rset::Entries* sub = rset::raw(root, rset::Src::Sub, rset::crc((name + "_Sub").c_str())); sub != nullptr) {
    for (const auto& [k, v] : *sub) {
      uint32_t first = 0;
      int slot = -1;
      // (a "default" category's keys, slot kCats, are no C category's: REMAKE_GAP(1.5) the rest light stays the
      // set's own, as an event's "default" reads it)
      if (rset::slotKey(root, k, first, slot) && slot >= 0 && slot < kCats) {
        readCategory(first, v, sCat[slot]);
        sCatHas[slot] = true;
      }
    }
  }
  // 4. no blend running: both ends are the live light
  sRun = Run{};
  sLoadedPlace.clear();
  sEvents = Events{};
  sTarget = "default";
  sPlaceState.clear();
  int cats = 0;
  for (bool h : sCatHas) {
    cats += h ? 1 : 0;
  }
  RPLOG("render params %s: %d categories, sun %s %.0f/%.0f, exposure %+.2f, fog %s/%s, bloom %s, dark %.0f", name.c_str(),
        cats, sRoom.manualSun ? "own" : "baked", sLive.sunAz, sLive.sunAlt, sLive.exposure,
        sRoom.fogVisible ? "shown" : "hidden", sRoom.fogDistOn ? "dist" : "-", sRoom.bloomVisible ? "on" : "off",
        sRoom.rsSunDark);
  // (the fog's and the depth of field's values, for the look checks: what a room's darkness or blur comes from)
  if (sRoom.fogVisible) {
    RPLOG("render params %s: fog %s, dist %s %.1f..%.1f ^%.1f, height %s %.1f..%.1f ^%.1f (type %d, %.0f/%.0f), "
          "colour %.2f %.2f %.2f x %.2f",
          name.c_str(), sRoom.fogMode != 0.0f ? "laid over" : "added", sRoom.fogDistOn ? "on" : "off",
          sLive.fogDistStart, sLive.fogDistEnd, sLive.fogDistExp, sRoom.fogHeightOn ? "on" : "off", sLive.fogHStart,
          sLive.fogHEnd, sLive.fogHExp, sRoom.fogHeightType, sRoom.fogHeightAz, sRoom.fogHeightAlt, sLive.fogRgb[0],
          sLive.fogRgb[1], sLive.fogRgb[2], sLive.fogIntensity);
  }
  if (sRoom.ssrKeys > 0) {
    RPLOG("render params %s: reflection keys %d, traced %s, up %.2f (abs %.2f), ray z %.2f, mirror %.2f, strength "
          "%.2f -> %.2f over %.1f, models %s %.2f -> %.2f over %.1f",
          name.c_str(), sRoom.ssrKeys, sLive.ssrOn && !sLive.ssrOnlyIbl ? "yes" : "no", sLive.ssrNy, sLive.ssrNyAbs,
          sLive.ssrRayZ, sLive.ssrDirect, sLive.ssrCi[0], sLive.ssrCi[1], sLive.ssrCi[2], sLive.ssrModel ? "on" : "off",
          sLive.mrCi[0], sLive.mrCi[1], sLive.mrCi[2]);
  }
  if (sRoom.dofSet) {
    RPLOG("render params %s: depth of field %s, near %.1f..%.1f, far %.1f..%.1f, blur %.2f%s", name.c_str(),
          sRoom.dofVisible ? "shown" : "hidden", sRoom.dofNear[0], sRoom.dofNear[1], sRoom.dofFar[0], sRoom.dofFar[1],
          sRoom.dofBlur, sRoom.dofOnlyFar ? ", far only" : "");
  }
  return true;
}

std::string sCharaName; // (the chara set in force: the parity dump's)
const std::string& charaName() { return sCharaName; }
void loadChara(const std::string& root, const std::string& room) {
  sChara = Chara{};
  const rset::Entries* c = rset::raw(root, rset::Src::Chara, rset::crc(("P_" + room).c_str()));
  sCharaName = "P_" + room;
  // (a set a script reached, gor_00_afterSTG4: with no chara set of its own name the map's stays, as the call tries
  // the other sets only where they exist (6.1); before, Default)
  if (c == nullptr && room.size() > 6 && room[3] == '_' && room[6] == '_') {
    c = rset::raw(root, rset::Src::Chara, rset::crc(("P_" + room.substr(0, 6)).c_str()));
    sCharaName = "P_" + room.substr(0, 6);
  }
  if (c == nullptr) {
    c = rset::raw(root, rset::Src::Chara, kCharaDefault);
    sCharaName = "P_Default";
  }
  if (c == nullptr) {
    sCharaName.clear();
  }
  if (c != nullptr) {
    sChara.ok = true;
    for (const auto& [k, v] : *c) {
      switch (k) {
      case kChUseSub: sChara.useSub = on(v); break;
      case kChIndirect: sChara.indirect = num(v); break;
      case kChProbeShadow: sChara.bakedShade = num(v); break;
      case kChEmission: sChara.emission = num(v); break;
      case kChShading: sChara.shading = num(v); break;
      case kChRatio: sChara.ratio = num(v); break;
      case kChAdd: vec4(v, sChara.add); break;
      case kChAddOn: sChara.addOn = on(v); break;
      case kChDirect: sChara.direct = num(v); break;
      default: break;
      }
    }
  }
  // (use sub setting: the default category is fetched again once the chara set is in, so at rest the characters
  // take the chara set's values (6.1); the C categories keep their own pera* keys, or the entry constants where they
  // name none, and a blend into one never targets the chara set. Before, las_29 at rest lit its characters with the
  // entry constants, indirect 1, emission 0, shading 1)
  if (sChara.ok && sChara.useSub) {
    auto seed = [](Block& b) {
      const float v[6] = {sChara.indirect, sChara.bakedShade, sChara.emission, sChara.shading, sChara.ratio,
                          sChara.direct};
      float* f[6] = {&b.peraIndirect, &b.peraProbeShadow, &b.peraEmission, &b.peraHalfLambert, &b.peraRatio,
                     &b.peraDirect};
      for (int i = 0; i < 6; i++) {
        if ((b.peraGiven & (1u << i)) == 0) {
          *f[i] = v[i];
        }
      }
    };
    seed(sSnap);
    if (sTarget == "default") {
      seed(sLive);
      seed(sRun.start);
      seed(sRun.target);
    }
  }
  sItem = Item{};
  const rset::Entries* it = rset::raw(root, rset::Src::Item, rset::crc(room.c_str()));
  if (it == nullptr) {
    it = rset::raw(root, rset::Src::Item, kItemGlobal);
  }
  if (it != nullptr) {
    sItem.ok = true;
    for (const auto& [k, v] : *it) {
      switch (k) {
      case kItRatio: sItem.ratio = num(v); break;
      case kItUnlitEv: sItem.unlitEv = num(v); break;
      case kItMetalGray: sItem.metalGray = num(v); break;
      case kItCoatGray: sItem.coatGray = num(v); break;
      case kItMetalIbl: sItem.metalIbl = num(v); break;
      case kItCoatIbl: sItem.coatIbl = num(v); break;
      case kItStarIbl: sItem.starIbl = num(v); break;
      case kItReduceEv: sItem.reduceEv = on(v); break;
      case kItUseSub: sItem.useSub = on(v); break;
      default: break;
      }
    }
  }
  RPLOG("chara set %s: %s, indirect %.2f, emission %.2f, shading %.2f, direct %.2f%s", room.c_str(),
        sChara.ok ? "read" : "defaults", sChara.indirect, sChara.emission, sChara.shading, sChara.direct,
        sChara.useSub ? " (categories' own)" : "");
}

const Room& room() { return sRoom; }
const Chara& chara() { return sChara; }
const Item& item() { return sItem; }
const Block& live() { return sLive; }

Chara charaNow() {
  Chara c = sChara;
  if (c.useSub) {
    c.indirect = sLive.peraIndirect;
    c.bakedShade = sLive.peraProbeShadow;
    c.emission = sLive.peraEmission;
    c.shading = sLive.peraHalfLambert;
    c.ratio = sLive.peraRatio;
    c.direct = sLive.peraDirect;
  }
  return c;
}

int categoryIndex(const std::string& name) {
  if (name.size() < 2 || (name[0] != 'C' && name[0] != 'c')) {
    return -1;
  }
  const int n = std::atoi(name.c_str() + 1);
  return n >= 1 && n <= kCats && sCatHas[n - 1] ? n - 1 : -1;
}
const Block* category(int index) { return index >= 0 && index < kCats && sCatHas[index] ? &sCat[index] : nullptr; }
int categoryCount() {
  int n = 0;
  for (bool h : sCatHas) {
    n += h ? 1 : 0;
  }
  return n;
}
const std::string& target() { return sTarget; }

void setHasProbes(const std::function<bool(const std::string&)>& f) { sHasProbes = f; }

Events takeEvents() {
  Events e = std::move(sEvents);
  sEvents = Events{};
  return e;
}

void toCategory(const std::string& wanted, float seconds, int ease, bool keepProbes) {
  const std::string name = categoryIndex(wanted) >= 0 ? wanted : std::string("default");
  // the old target is the blend's start
  const Block start = sRun.on ? sRun.target : blockOf(sTarget);
  const Block& to = blockOf(name);
  sTarget = name;
  sRun = Run{};
  const float frames = seconds * 60.0f;
  // the target's sub probe is chosen inside the loaded set at once
  sEvents.probeSub = true;
  sEvents.subProbeName = to.probeSub;
  if (std::lround(frames) <= 0) {
    const bool cubes = !sameCubes(sLive, to);
    sLive = to;
    arrive(to, keepProbes, cubes);
    return;
  }
  sRun.on = true;
  sRun.start = start;
  sRun.target = to;
  sRun.frames = frames;
  sRun.ease = ease;
  sRun.placeSwitch = start.place != to.place && (hasProbes(start.place) || hasProbes(to.place));
}

void setPlaceState(const std::string& place, int state) { sPlaceState[place] = state; }

void toPlace(const std::string& place, float seconds) {
  const auto it = sPlaceState.find(place);
  const int want = it == sPlaceState.end() ? 0 : it->second;
  int seen = 0;
  for (int i = 0; i < kCats; i++) {
    if (sCatHas[i] && sCat[i].place == place) {
      if (seen++ == want) {
        toCategory("C" + std::to_string(i + 1), seconds, 0);
        return;
      }
    }
  }
}

void direct(const std::string& name, float rate, bool finish) {
  const Block& from = blockOf(sTarget);
  const Block& to = blockOf(name);
  const float r = std::clamp(rate, 0.0f, 1.0f);
  const bool cubesBefore = sameCubes(sLive, to);
  sLive = mix(from, to, r, false);
  if (r >= 0.5f) {
    sLive.iblSpec = to.iblSpec, sLive.iblDiff = to.iblDiff, sLive.iblMetal = to.iblMetal;
    if (!cubesBefore) {
      sEvents.ibl = true;
    }
  }
  if (r >= 1.0f && finish) {
    sTarget = categoryIndex(name) >= 0 ? name : std::string("default");
    sRun = Run{};
  }
}

float ease(int id, float u) {
  constexpr float kPi = 3.14159265f;
  if (u >= 1.0f) {
    return 1.0f;
  }
  u = std::max(u, 0.0f);
  const float v = 1.0f - u;
  // (the cosine ease in and out, once more for each nesting)
  auto inOut = [&](float x) { return (1.0f - std::cos(kPi * x)) * 0.5f; };
  switch (id) {
  case 0: return u;
  case 1: return u * u;
  case 2: return u * u * u;
  case 3: return u * u * u * u;
  case 4: return 1.0f - v * v;
  case 5: return 1.0f - v * v * v;
  case 6: return 1.0f - v * v * v * v;
  case 7: return 1.0f - std::cos(4.0f * kPi * u) * v * v;
  case 8: return 1.0f - std::cos(4.0f * kPi * u * u / 0.15f) * v * v;
  case 9: return 1.0f - std::cos(4.0f * kPi * u * u / 0.15f) * u * u;
  case 10: return 1.0f - std::fabs(std::cos(4.0f * kPi * u * u / 0.40f) * v * v);
  case 11: return inOut(u);
  case 12: return inOut(inOut(u));
  case 13: return inOut(inOut(inOut(u)));
  case 14: return std::sin(kPi * u * 0.5f);
  case 15: return 1.0f - std::cos(kPi * u * 0.5f);
  case 16: return inOut(u);
  default: return 0.0f; // (an id past the table: nothing until the end)
  }
}

void tick(float step) {
  if (!sRun.on) {
    return;
  }
  sRun.frame += step;
  float t = sRun.frames > 0.0f ? sRun.frame / sRun.frames : 1.0f;
  static const bool easeOld = std::getenv("TTYD_REMAKE_EASE") != nullptr && std::getenv("TTYD_REMAKE_EASE")[0] == '0';
  if (!easeOld && t < 1.0f) {
    // (the remake's own curves by id; REMAKE_GAP(1.1): the curves that overshoot past 1 are held at 1 here, as the
    // blend's ends are)
    t = ease(sRun.ease, t);
  } else if (sRun.ease != 0 && t < 1.0f) {
    // ($TTYD_REMAKE_EASE=0: the old way, the GameCube's move-type curves 1..13 by whole steps, else linear)
    if (sRun.ease > 0 && sRun.ease <= 13) {
      t = intplGetValue(intptr_t(sRun.ease), 0.0f, 1.0f, int32_t(std::lround(sRun.frame)),
                        std::max<int32_t>(1, int32_t(std::lround(sRun.frames))));
    }
  }
  if (sRun.frame >= sRun.frames) {
    t = 1.0f;
  }
  t = std::clamp(t, 0.0f, 1.0f);
  sLive = mix(sRun.start, sRun.target, t, sRun.placeSwitch);
  // the place's probes and the cubes change once, at the middle
  if (t >= 0.5f && !sRun.placeDone) {
    sRun.placeDone = true;
    if (sRun.placeSwitch) {
      sEvents.probes = true;
      sEvents.probeSet = hasProbes(sRun.target.place) ? sRun.target.place : std::string();
      sLoadedPlace = sEvents.probeSet;
    }
  }
  if (t >= 0.5f && !sRun.iblDone) {
    sRun.iblDone = true;
    if (!sameCubes(sRun.start, sRun.target)) {
      sEvents.ibl = true;
    }
  }
  if (t >= 1.0f) {
    sRun.on = false;
  }
}

bool blending() { return sRun.on; }

} // namespace rprm
