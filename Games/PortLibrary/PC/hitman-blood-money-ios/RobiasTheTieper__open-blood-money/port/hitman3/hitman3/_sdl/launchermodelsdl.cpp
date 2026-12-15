// 3D rotating Dual Silverballers showcase on the launcher main screen.
//
// Extracts the Dual Silverballers pickup (Custom_Pistol_PICKUP: Ground01 and
// Ground02) and its stock bones (frame, slide, barrel, clip, hammer) directly
// from the user's Blood Money PC installation, uploads the
// decoded meshes and textures to the launcher's SDL_GPU device, and renders
// them with the port's pcmaterial shader and a White Room studio cubemap
// behind the ImGui home screen.

#include "hitman3/hitman3/_sdl/launchermodelsdl.h"
#include "engine/drawing/old/_sdl/drawlistsdl.h"
#include "engine/drawing/old/_sdl/enhancesdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pcdata/pcmaterialfx.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/zstdlib/zbasegeom.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include <SDL3/SDL.h>
#include <zlib.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

namespace {

static const float PI_F = 3.14159265358979323846f;
// The engine's prim handle table, which the launcher fills with its own scene's prims.
static const uint32 PRIM_HANDLE_COUNT = SDL_arraysize(g_apPrimHandleToPointerTable);

enum {
    MODEL_MAX_TEXTURES = 256,
    MODEL_MAX_SUBMESHES = 512,
    MODEL_MAX_INSTANCES = 2
};

struct SMat3 {
    float m[9]; // row-major 3x3
};

struct SPistolInstance {
    float vPos[3];
    SMat3 Rot;
};

struct SCpuTexture {
    uint16 usTexId;
    uint32 lWidth;
    uint32 lHeight;
    uint32 lMipCount;
    STextureMip aMips[TEXTURE_MAX_MIPS];
    uint8 *pPixels;
    uint32 lPixelBytes;
};

struct SCpuSubMesh {
    uint32 lFirstVertex;
    uint32 lNrVertices;
    uint32 lFirstIndex;
    uint32 lNrIndices;
    // Added to every index: the first vertex of the model it belongs to (the
    // armoury's weapons share one buffer; their indices are 16-bit).
    int32 lBaseVertex;
    // The rigid bone it hangs on (an armoury weapon's part), or -1.
    int16 sBone;
    uint16 usDiffuseId;
    uint16 usNormalId;
    uint16 usSpecId;
    uint16 usReflMaskId;
    bool bHasNormal;
    bool bHasSpec;
    bool bHasRefl;
    bool bTwoSided;
    float vDiffuseColor[4];
    float vSpecColor[4];
    float fSpecPower;
    float fSpecLevel;
    float vReflColor[4];
    float fReflLevel;
    float vBumpScale[2];
};

struct SCpuModelData {
    SDrawPcMaterialVertexSDL *pVertices;
    uint32 lNrVertices;
    uint16 *pIndices;
    uint32 lNrIndices;
    SCpuSubMesh aSubMeshes[MODEL_MAX_SUBMESHES];
    uint32 lNrSubMeshes;
    SCpuTexture aTextures[MODEL_MAX_TEXTURES];
    uint32 lNrTextures;
    float vCenter[3];
    float fRadius;
    bool bOk;
};

// The armoury: the loadout's weapons from the hideout's weapon library
// (AllLevels/equipment.zip/AllLevels/weapons.zip/Weapons/<group>/Ground01),
// each drawn once into a picture (LauncherModelWeaponPicture). The first five
// are the custom weapons, whose models hold every upgrade on its own bone.
static const char *const s_apszArmoury[] = {
    "Custom_Pistol", "Custom_ShotGun", "Custom_SubMachineGun", "Custom_AssaultRifle", "Custom_SniperRifle",
    "Gun_DesertEagle_01", "Gun_HKusp_01", "Gun_HKusp_Silenced_01", "Gun_Taurus_01", "Gun_SixShooter_01", "Gun_SnubNosed_01",
    "Gun_NailGun_01", "SMG_MP5_01", "SMG_MP7_01", "SMG_RugerMP9_01", "SMG_FamaeSAF_01", "SMG_SteyrTMP_01", "Rifle_Remington_01",
    "Rifle_Airrifle_Tranquilizer_01", "Rifle_Enfield_01", "Rifle_FN2000_01", "Rifle_M14_01", "Rifle_SG552_01",
    "SniperRifle_SakoTRG_01", "SniperRifle_Dragunov_01", "SniperRifle_Browning_01"
};

enum {
    ARMOURY_COUNT = sizeof(s_apszArmoury) / sizeof(s_apszArmoury[0]),
    ARMOURY_CUSTOM = 5,
    // Pictures are drawn at about twice the size they are shown at, then
    // filtered down through their mip chain: supersampled edges.
    PORTRAIT_WIDTH = 1536,
    PORTRAIT_MIPS = 6
};

// One weapon of the armoury: its submeshes (every part, the upgrades'
// too), its bones' names (a custom weapon's), and how far its parts reach
// from the stock weapon's centre once laid on its side (its length along x,
// its height along y), stock and with every part.
enum {
    ARMOURY_MAX_BONES = 64,
    PICTURE_SLOTS = 48
};

struct SArmouryWeapon {
    uint32 lFirstSub;
    uint32 lNrSubs;
    float vHalf[3];
    // How far each bone's parts reach from the centre along each axis; the
    // last row is the parts on no bone.
    float aBoneReach[ARMOURY_MAX_BONES + 1][3];
    uint32 lNrBones;
    char aszBones[ARMOURY_MAX_BONES][33];
    bool bOk;
};

// The hideout's scene ZIP and its members, read by the worker.
struct SLoadJob {
    char szHostZip[SETTINGS_PATH_MAX];
    uint8 *pGms;
    uint32 lGmsSize;
    uint8 *pBuf;
    uint32 lBufSize;
    uint8 *pPrm;
    uint32 lPrmSize;
    uint8 *pTex;
    uint32 lTexSize;
    uint8 *pMat;
    uint32 lMatSize;
    SCpuModelData Result;
    SCpuModelData Armoury;
    SArmouryWeapon aArmoury[ARMOURY_COUNT];
};

struct SGpuSubMesh {
    uint32 lFirstIndex;
    uint32 lNrIndices;
    int32 lBaseVertex;
    int16 sBone;
    int32 lDiffuseTex;
    int32 lNormalTex;
    int32 lSpecTex;
    int32 lReflMaskTex;
    bool bHasNormal;
    bool bHasSpec;
    bool bHasRefl;
    float vDiffuseColor[4];
    float vSpecColor[4];
    float fSpecPower;
    float fSpecLevel;
    float vReflColor[4];
    float fReflLevel;
    float vBumpScale[2];
    // Lies on another submesh's faces (the rear sight's dots on the slide's
    // sight): drawn after the rest, pulled towards the camera (AnalyseModel).
    bool bOverlay;
};

// The showcase's pose and lens: the guns lean by MODEL_TILT_Z and MODEL_TILT_X
// and turn about the vertical; the picture's centre moves right by
// MODEL_SHIFT_X and down by -MODEL_SHIFT_Y (in NDC) to clear the menu.
static const float MODEL_TILT_Z = -0.14f;
static const float MODEL_TILT_X = 0.22f;
static const float MODEL_FOV_Y = 34.0f * PI_F / 180.0f;
static const float MODEL_SHIFT_X = 0.34f;
static const float MODEL_SHIFT_Y = -0.01f;
// The camera's distance in model radii, nearer than which the guns may not
// come, and the NDC margin they keep from the picture's edges.
static const float MODEL_DIST = 2.48f;
static const float MODEL_EDGE_MARGIN = 0.03f;

// enhance.hlsl LAUNCHER_DOF_TILE: the DoF tile passes' block size in pixels.
static const uint32 DOF_TILE = 8;

// A weapon's picture (LauncherModelWeaponPicture): the weapon, the bones
// drawn, whether it turns; drawn once, or every frame while it turns, into a
// texture of its own, PORTRAIT_WIDTH across.
struct SWeaponPicture {
    bool bUsed;
    int32 lWeapon;
    uint64 lBones;
    bool bTurning;
    bool bDrawn;
    uint64 lLastUsed;
    SDL_GPUTexture *pTexture;
    uint32 lWidth;
    uint32 lHeight;
};

// A model on the GPU: one vertex and index buffer, its textures and its
// submeshes.
struct SGpuMesh {
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    SDL_GPUTexture *apTextures[MODEL_MAX_TEXTURES];
    uint32 lNrTextures;
    SGpuSubMesh aSubMeshes[MODEL_MAX_SUBMESHES];
    uint32 lNrSubMeshes;
};

struct SLauncherModelState {
    SDL_GPUDevice *pDevice;
    SDL_GPUTextureFormat SwapchainFormat;
    SDL_GPUTextureFormat DepthFormat;
    SDL_GPUSampleCount SampleCount;
    SDL_GPUGraphicsPipeline *pPipeline;
    SDL_GPUGraphicsPipeline *pDepthPipeline;
    SDL_GPUGraphicsPipeline *pDofGather;
    SDL_GPUGraphicsPipeline *pDofFinish;
    SDL_GPUGraphicsPipeline *pDofTile;
    SDL_GPUGraphicsPipeline *pDofTileReach;
    SDL_GPUSampler *pSampler;
    SDL_GPUSampler *pClampSampler;
    SDL_GPUSampler *pPointSampler;
    SDL_GPUTexture *pMsaaTarget;
    SDL_GPUTexture *pMsaaDepth;
    SDL_GPUTexture *pSceneColor;
    SDL_GPUTexture *pDepthSample;
    SDL_GPUTexture *pDofTemp;
    SDL_GPUTexture *pDofTiles; // PSLauncherDofTile
    SDL_GPUTexture *pDofReach; // PSLauncherDofTileReach
    uint32 lTargetW;
    uint32 lTargetH;
    bool bDofSupported;
    SDL_GPUGraphicsPipeline *pOverlayPipeline;

    SDL_GPUTexture *pWhiteTex;
    SDL_GPUTexture *pFlatNormalTex;
    SDL_GPUTexture *pDefaultSpecTex;
    SDL_GPUTexture *pFallOffTex;
    SDL_GPUTexture *pStudioCubeTex;

    // The Dual Silverballers, and the armoury with its pictures.
    SGpuMesh Mesh;
    SGpuMesh Armoury;
    SArmouryWeapon aArmoury[ARMOURY_COUNT];
    SWeaponPicture aPictures[PICTURE_SLOTS];
    uint64 lPictureFrame;
    float fPictureTime;
    float fRadius;
    // AnalyseModel: the camera distance that keeps every vertex within the
    // picture's height at any turn, and the largest distance from the axis
    // of the turn (for its width, which follows the window's aspect).
    float fFitDistY;
    float fSpinRadius;
    bool bGpuReady;

    char szLoadedPath[512];
    SDL_Thread *pWorker;
    SLoadJob *pJob;
    SDL_AtomicInt lWorkerDone;

    float fAngle;
    float fTime;
};

static SLauncherModelState s_Model;

static void FreeCpuModel(SCpuModelData *pData)
{
    free(pData->pVertices);
    free(pData->pIndices);
    for (uint32 i = 0; i != pData->lNrTextures; i++)
        free(pData->aTextures[i].pPixels);
    SDL_zerop(pData);
}

static void FreeLoadJob(SLoadJob *pJob)
{
    if (!pJob)
        return;
    SDL_free(pJob->pGms);
    SDL_free(pJob->pBuf);
    SDL_free(pJob->pPrm);
    SDL_free(pJob->pTex);
    SDL_free(pJob->pMat);
    FreeCpuModel(&pJob->Result);
    FreeCpuModel(&pJob->Armoury);
    free(pJob);
}

static void ReleaseMesh(SGpuMesh *pMesh)
{
    if (pMesh->pVertexBuffer)
        SDL_ReleaseGPUBuffer(s_Model.pDevice, pMesh->pVertexBuffer);
    if (pMesh->pIndexBuffer)
        SDL_ReleaseGPUBuffer(s_Model.pDevice, pMesh->pIndexBuffer);
    for (uint32 i = 0; i != pMesh->lNrTextures; i++) {
        if (pMesh->apTextures[i])
            SDL_ReleaseGPUTexture(s_Model.pDevice, pMesh->apTextures[i]);
    }
    SDL_zerop(pMesh);
}

static void ReleaseArmoury()
{
    if (!s_Model.pDevice)
        return;
    ReleaseMesh(&s_Model.Armoury);
    for (uint32 i = 0; i != PICTURE_SLOTS; i++) {
        if (s_Model.aPictures[i].pTexture)
            SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.aPictures[i].pTexture);
    }
    SDL_zero(s_Model.aPictures);
    SDL_zero(s_Model.aArmoury);
}

static void ReleaseModelGpuResources()
{
    if (!s_Model.pDevice)
        return;
    ReleaseMesh(&s_Model.Mesh);
    ReleaseArmoury();
    s_Model.bGpuReady = false;
}

// ---------------------------------------------------------------------------
// The scene ZIP's members (ZipArchiveOpen, pczip.h) and the GMS's own deflate

// A GMS member's payload, raw deflate (FindSilverballerInGms).
static bool InflateRaw(const uint8 *pSrc, uint32 lSrcSize, uint8 *pDst, uint32 lDstSize)
{
    z_stream Stream;
    SDL_zero(Stream);
    Stream.next_in = const_cast<Bytef *>(pSrc);
    Stream.avail_in = lSrcSize;
    Stream.next_out = pDst;
    Stream.avail_out = lDstSize;
    if (inflateInit2(&Stream, -15) != Z_OK)
        return false;
    const int iRes = inflate(&Stream, Z_FINISH);
    inflateEnd(&Stream);
    return iRes == Z_STREAM_END || (iRes == Z_OK && Stream.avail_out == 0);
}

// A GMS member unpacked (malloc'd, or 0): word 0 is its unpacked size, byte 8
// whether the payload from byte 9 is stored rather than deflated.
static uint8 *UnpackGms(const uint8 *pGmsRaw, uint32 lGmsRawSize, uint32 *plSize)
{
    if (lGmsRawSize < 16)
        return 0;
    const uint32 lRawLen = PortReadU32LE(pGmsRaw);
    if (lRawLen < 0x50 || lRawLen > 32 * 1024 * 1024)
        return 0;
    uint8 *pGms = static_cast<uint8 *>(malloc(lRawLen));
    if (!pGms)
        return 0;
    bool bOk = false;
    if (pGmsRaw[8]) {
        bOk = 9 + lRawLen <= lGmsRawSize;
        if (bOk)
            memcpy(pGms, pGmsRaw + 9, lRawLen);
    } else {
        bOk = InflateRaw(pGmsRaw + 9, lGmsRawSize - 9, pGms, lRawLen);
    }
    if (!bOk) {
        free(pGms);
        return 0;
    }
    *plSize = lRawLen;
    return pGms;
}

// Reads the first .GMS, .BUF, .PRM and .TEX of the scene ZIP, and its first
// .MAT when bNeedMat; free them with SDL_free.
static bool ExtractZipMembers(const char *pszZip, bool bNeedMat, SLoadJob *pJob)
{
    SZipArchive *pZip = ZipArchiveOpen(pszZip);
    if (!pZip)
        return false;
    struct SMember {
        const char *pszSuffix;
        uint8 **ppOut;
        uint32 *plOut;
    };
    const SMember aMembers[] = {
        { ".GMS", &pJob->pGms, &pJob->lGmsSize },
        { ".BUF", &pJob->pBuf, &pJob->lBufSize },
        { ".PRM", &pJob->pPrm, &pJob->lPrmSize },
        { ".TEX", &pJob->pTex, &pJob->lTexSize },
        { ".MAT", bNeedMat ? &pJob->pMat : 0, &pJob->lMatSize },
    };
    for (uint32 i = 0; i < SDL_arraysize(aMembers); i++) {
        const SMember &Member = aMembers[i];
        if (!Member.ppOut || *Member.ppOut)
            continue;
        const int32 lIndex = ZipArchiveFindSuffix(pZip, Member.pszSuffix);
        size_t lSize = 0;
        uint8 *pData = lIndex >= 0 ? static_cast<uint8 *>(ZipArchiveRead(pZip, static_cast<uint32>(lIndex), &lSize)) : 0;
        if (pData && lSize) {
            *Member.ppOut = pData;
            *Member.plOut = static_cast<uint32>(lSize);
        } else {
            SDL_free(pData);
        }
    }
    ZipArchiveClose(pZip);
    return pJob->pGms && pJob->pBuf && pJob->pPrm && pJob->pTex && (!bNeedMat || pJob->pMat);
}

// ---------------------------------------------------------------------------
// Find Hideout ZIP via DiscListDirectory

struct SHideoutSearch {
    char szZipName[128];
};

static void HideoutListCallback(void *pUserData, const char *pszName, bool bDirectory)
{
    SHideoutSearch *pSearch = static_cast<SHideoutSearch *>(pUserData);
    if (bDirectory || !pszName || !PortEndsWithNoCase(pszName, ".ZIP"))
        return;
    if (SDL_strcasestr(pszName, "loader"))
        return;
    if (!pSearch->szZipName[0] || SDL_strcasestr(pszName, "hideout"))
        SDL_strlcpy(pSearch->szZipName, pszName, sizeof(pSearch->szZipName));
}

// ---------------------------------------------------------------------------
// GMS parsing: locate Custom_Pistol_PICKUP (Ground01 & Ground02) or fallback

static bool FindSilverballerInGms(const uint8 *pGmsRaw, uint32 lGmsRawSize, const uint8 *pBuf, uint32 lBufSize,
    uint32 *plPrim, SPistolInstance aInstances[MODEL_MAX_INSTANCES], uint32 *plNrInstances)
{
    *plPrim = 0;
    *plNrInstances = 0;
    uint32 lRawLen = 0;
    uint8 *pGms = UnpackGms(pGmsRaw, lGmsRawSize, &lRawLen);
    if (!pGms)
        return false;

    const uint32 lTreeOff = PortReadU32LE(pGms);
    if (lTreeOff > lRawLen - 4) {
        free(pGms);
        return false;
    }
    const uint32 lNrGeoms = PortReadU32LE(pGms + lTreeOff);
    if (lTreeOff + 4 + static_cast<uint64>(lNrGeoms) * 8 > lRawLen) {
        free(pGms);
        return false;
    }

    const char *apszStack[32];
    int32 lDepth = 0;
    uint32 lFallbackPrim = 0;
    for (uint32 i = 0; i != lNrGeoms; i++) {
        const uint32 lWord = PortReadU32LE(pGms + lTreeOff + 4 + i * 8);
        const uint32 lGeomOff = (lWord & 0x00ffffffu) * 4u;
        const bool bOpens = ((lWord >> 24) & 1u) != 0;
        const uint32 lCloses = (lWord >> 25) & 0x7fu;
        for (uint32 c = 0; c != lCloses && lDepth > 0; c++)
            lDepth--;
        if (lGeomOff + 0x38 > lRawLen)
            break;

        const uint32 lNameOff = PortReadU32LE(pGms + lGeomOff + 0x00);
        const uint32 lMatOff = PortReadU32LE(pGms + lGeomOff + 0x04);
        const uint32 lPosOff = PortReadU32LE(pGms + lGeomOff + 0x08);
        const uint32 lPrim = PortReadU32LE(pGms + lGeomOff + 0x0c);
        const char *pszName = (lNameOff && lNameOff < lBufSize) ? reinterpret_cast<const char *>(pBuf + lNameOff) : "";
        const char *pszParent = lDepth > 0 ? apszStack[lDepth - 1] : "";

        if (lPrim && SDL_strcasecmp(pszParent, "Custom_Pistol_PICKUP") == 0 &&
            (SDL_strcasecmp(pszName, "Ground01") == 0 || SDL_strcasecmp(pszName, "Ground02") == 0)) {
            if (*plNrInstances < MODEL_MAX_INSTANCES && lPosOff + 12 <= lRawLen && lMatOff + 36 <= lRawLen) {
                SPistolInstance &Inst = aInstances[*plNrInstances];
                Inst.vPos[0] = PortReadF32LE(pGms + lPosOff + 0);
                Inst.vPos[1] = PortReadF32LE(pGms + lPosOff + 4);
                Inst.vPos[2] = PortReadF32LE(pGms + lPosOff + 8);
                for (int k = 0; k != 9; k++)
                    Inst.Rot.m[k] = PortReadF32LE(pGms + lMatOff + k * 4);
                (*plNrInstances)++;
                *plPrim = lPrim;
            }
        } else if (lPrim && !lFallbackPrim && SDL_strcasecmp(pszParent, "Custom_Pistol") == 0 &&
            SDL_strcasecmp(pszName, "Ground01") == 0) {
            lFallbackPrim = lPrim;
        }

        if (bOpens && lDepth < 32)
            apszStack[lDepth++] = pszName;
    }

    free(pGms);
    if (*plPrim == 0 && lFallbackPrim != 0) {
        *plPrim = lFallbackPrim;
        *plNrInstances = 0;
    }
    return *plPrim != 0;
}

static int32 DecodeAndStoreTexture(uint16 usTexId, const uint8 *pTexBuf, SCpuModelData *pOut)
{
    if (!usTexId || !pTexBuf)
        return -1;
    for (uint32 i = 0; i != pOut->lNrTextures; i++) {
        if (pOut->aTextures[i].usTexId == usTexId)
            return static_cast<int32>(i);
    }
    if (pOut->lNrTextures >= MODEL_MAX_TEXTURES)
        return -1;
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(pTexBuf);
    const uint32 *pTextureOffsets = reinterpret_cast<const uint32 *>(pTexBuf + pHeader->lTextureOffsets);
    const uint32 lNrTextures = *pTextureOffsets++;
    const STextureRecordPS2 *pRecord = 0;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureOffsets[i])
            continue;
        const STextureRecordPS2 *pCand = reinterpret_cast<const STextureRecordPS2 *>(pTexBuf + pTextureOffsets[i]);
        if (pCand->lTextureId == usTexId) {
            pRecord = pCand;
            break;
        }
    }
    if (!pRecord)
        return -1;
    const uint32 lSize = TextureDecodedSize(pRecord);
    if (!lSize)
        return -1;
    uint8 *pPixels = static_cast<uint8 *>(malloc(lSize));
    if (!pPixels)
        return -1;
    STextureDecoded Decoded;
    if (!DecodeTexture(pRecord, reinterpret_cast<const char *>(pTexBuf), &Decoded, pPixels)) {
        free(pPixels);
        return -1;
    }
    SCpuTexture &Tex = pOut->aTextures[pOut->lNrTextures];
    Tex.usTexId = usTexId;
    Tex.lWidth = Decoded.lWidth;
    Tex.lHeight = Decoded.lHeight;
    Tex.lMipCount = Decoded.lMipCount;
    for (uint32 m = 0; m != Decoded.lMipCount && m < TEXTURE_MAX_MIPS; m++)
        Tex.aMips[m] = Decoded.aMips[m];
    Tex.pPixels = pPixels;
    Tex.lPixelBytes = lSize;
    return static_cast<int32>(pOut->lNrTextures++);
}

static void Vec3Normalize(float v[3])
{
    const float fLen = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (fLen > 1e-6f) {
        const float fInv = 1.0f / fLen;
        v[0] *= fInv;
        v[1] *= fInv;
        v[2] *= fInv;
    }
}

static float Mat3Det(const SMat3 &M)
{
    return M.m[0] * (M.m[4] * M.m[8] - M.m[5] * M.m[7]) -
        M.m[1] * (M.m[3] * M.m[8] - M.m[5] * M.m[6]) +
        M.m[2] * (M.m[3] * M.m[7] - M.m[4] * M.m[6]);
}

static void TransformPoint(const float vIn[3], const SMat3 &R, const float vT[3], float vOut[3])
{
    vOut[0] = vIn[0] * R.m[0] + vIn[1] * R.m[3] + vIn[2] * R.m[6] + vT[0];
    vOut[1] = vIn[0] * R.m[1] + vIn[1] * R.m[4] + vIn[2] * R.m[7] + vT[1];
    vOut[2] = vIn[0] * R.m[2] + vIn[1] * R.m[5] + vIn[2] * R.m[8] + vT[2];
}

static void TransformDir(const float vIn[3], const SMat3 &R, float vOut[3])
{
    vOut[0] = vIn[0] * R.m[0] + vIn[1] * R.m[3] + vIn[2] * R.m[6];
    vOut[1] = vIn[0] * R.m[1] + vIn[1] * R.m[4] + vIn[2] * R.m[7];
    vOut[2] = vIn[0] * R.m[2] + vIn[1] * R.m[5] + vIn[2] * R.m[8];
    Vec3Normalize(vOut);
}

static const SPcMaterialExtension *FindPcMatExt(const void *pSubPrim, uint16 lType)
{
    if (!pSubPrim)
        return 0;
    uint32 lOff = 0;
    if (lType == 6)
        lOff = PCMATFX_OFFSET;
    else if (lType == 0)
        lOff = PCMATFX_STRIPS_OFFSET;
    else if (lType == 1)
        lOff = PCMATFX_BONE_OFFSET;
    else
        return 0;
    const SPcMaterialExtension *pExt = reinterpret_cast<const SPcMaterialExtension *>(static_cast<const uint8 *>(pSubPrim) + lOff);
    return pExt->lMagic == PCMATFX_MAGIC ? pExt : 0;
}

// A submesh's textures (decoded into pOut) and its studio material: the PC
// material extension's specular and reflection where it has them.
static void FillSubMaterial(const SPrimDecodeSubMesh &Sub, const SPcMaterialExtension *pExt, const uint8 *pPs2Tex, SCpuModelData *pOut,
    SCpuSubMesh *pDst)
{
    pDst->usDiffuseId = Sub.lTextureId;
    pDst->usNormalId = pExt && pExt->lNormalMap ? pExt->lNormalMap : Sub.lNormalMapId;
    pDst->usSpecId = pExt && pExt->lSpecularMap ? pExt->lSpecularMap : Sub.lSpecularMapId;
    pDst->usReflMaskId = pExt ? pExt->lReflectionMask : 0;
    pDst->bHasNormal = pDst->usNormalId != 0 && (!pExt || (pExt->lFlags & PCMATFX_BUMP) != 0);
    pDst->bHasSpec = true;
    pDst->bHasRefl = true;
    pDst->bTwoSided = true;

    // Decode material textures immediately into CPU cache.
    if (pDst->usDiffuseId)
        DecodeAndStoreTexture(pDst->usDiffuseId, pPs2Tex, pOut);
    if (pDst->bHasNormal && pDst->usNormalId)
        DecodeAndStoreTexture(pDst->usNormalId, pPs2Tex, pOut);
    if (pDst->usSpecId)
        DecodeAndStoreTexture(pDst->usSpecId, pPs2Tex, pOut);
    if (pDst->usReflMaskId)
        DecodeAndStoreTexture(pDst->usReflMaskId, pPs2Tex, pOut);

    const uint32 lDiff = Sub.lDiffuseColor ? Sub.lDiffuseColor : 0x80808080u;
    pDst->vDiffuseColor[0] = SDL_clamp((lDiff & 0xff) / 128.0f, 0.25f, 1.0f);
    pDst->vDiffuseColor[1] = SDL_clamp(((lDiff >> 8) & 0xff) / 128.0f, 0.25f, 1.0f);
    pDst->vDiffuseColor[2] = SDL_clamp(((lDiff >> 16) & 0xff) / 128.0f, 0.25f, 1.0f);
    pDst->vDiffuseColor[3] = 1.0f;

    if (pExt && (pExt->lFlags & PCMATFX_SPECULAR)) {
        pDst->vSpecColor[0] = SDL_clamp(pExt->vSpecularColor[0], 0.5f, 1.5f);
        pDst->vSpecColor[1] = SDL_clamp(pExt->vSpecularColor[1], 0.5f, 1.5f);
        pDst->vSpecColor[2] = SDL_clamp(pExt->vSpecularColor[2], 0.5f, 1.5f);
        pDst->vSpecColor[3] = 1.0f;
        pDst->fSpecPower = SDL_clamp(pExt->fSpecularPower, 12.0f, 64.0f);
        pDst->fSpecLevel = SDL_clamp(pExt->fSpecularLevel * 1.15f, 0.35f, 1.4f);
    } else {
        pDst->vSpecColor[0] = 1.0f;
        pDst->vSpecColor[1] = 0.99f;
        pDst->vSpecColor[2] = 0.97f;
        pDst->vSpecColor[3] = 1.0f;
        pDst->fSpecPower = 28.0f;
        pDst->fSpecLevel = 0.65f;
    }
    if (pExt && (pExt->lFlags & PCMATFX_REFLECTION)) {
        pDst->vReflColor[0] = SDL_clamp(pExt->vReflectionColor[0], 0.4f, 1.2f);
        pDst->vReflColor[1] = SDL_clamp(pExt->vReflectionColor[1], 0.4f, 1.2f);
        pDst->vReflColor[2] = SDL_clamp(pExt->vReflectionColor[2], 0.4f, 1.2f);
        pDst->vReflColor[3] = 1.0f;
        pDst->fReflLevel = SDL_clamp(pExt->fReflectionLevel * 1.1f, 0.2f, 0.85f);
    } else {
        pDst->vReflColor[0] = 0.95f;
        pDst->vReflColor[1] = 0.95f;
        pDst->vReflColor[2] = 0.96f;
        pDst->vReflColor[3] = 1.0f;
        pDst->fReflLevel = 0.32f;
    }
    pDst->vBumpScale[0] = (pExt && pExt->vBumpScale[0] > 0.01f) ? pExt->vBumpScale[0] : 1.0f;
    pDst->vBumpScale[1] = (pExt && pExt->vBumpScale[1] > 0.01f) ? pExt->vBumpScale[1] : 1.0f;
}
// ---------------------------------------------------------------------------
// The armoury's CPU build

// The Ground01 model of each armoury group in the scene's geometry tree.
static void FindArmouryInGms(const uint8 *pGmsRaw, uint32 lGmsRawSize, const uint8 *pBuf, uint32 lBufSize, uint32 alPrims[ARMOURY_COUNT])
{
    SDL_memset(alPrims, 0, ARMOURY_COUNT * sizeof(uint32));
    uint32 lRawLen = 0;
    uint8 *pGms = UnpackGms(pGmsRaw, lGmsRawSize, &lRawLen);
    if (!pGms)
        return;
    const uint32 lTreeOff = PortReadU32LE(pGms);
    const uint32 lNrGeoms = lTreeOff <= lRawLen - 4 ? PortReadU32LE(pGms + lTreeOff) : 0;
    if (lTreeOff + 4 + static_cast<uint64>(lNrGeoms) * 8 > lRawLen) {
        free(pGms);
        return;
    }
    const char *apszStack[32];
    int32 lDepth = 0;
    for (uint32 i = 0; i != lNrGeoms; i++) {
        const uint32 lWord = PortReadU32LE(pGms + lTreeOff + 4 + i * 8);
        const uint32 lGeomOff = (lWord & 0x00ffffffu) * 4u;
        const bool bOpens = ((lWord >> 24) & 1u) != 0;
        for (uint32 c = (lWord >> 25) & 0x7fu; c && lDepth > 0; c--)
            lDepth--;
        if (lGeomOff + 0x38 > lRawLen)
            break;
        const uint32 lNameOff = PortReadU32LE(pGms + lGeomOff);
        const uint32 lPrim = PortReadU32LE(pGms + lGeomOff + 0x0c);
        const char *pszName = (lNameOff && lNameOff < lBufSize) ? reinterpret_cast<const char *>(pBuf + lNameOff) : "";
        const char *pszParent = lDepth > 0 ? apszStack[lDepth - 1] : "";
        if (lPrim && SDL_strcasecmp(pszName, "Ground01") == 0) {
            for (uint32 w = 0; w != ARMOURY_COUNT; w++) {
                if (!alPrims[w] && SDL_strcasecmp(pszParent, s_apszArmoury[w]) == 0)
                    alPrims[w] = lPrim;
            }
        }
        if (bOpens && lDepth < 32)
            apszStack[lDepth++] = pszName;
    }
    free(pGms);
}

// The bones of a custom weapon without upgrades (its model has every upgrade
// on a bone of its own). Where an upgrade replaces a part, the stock part is
// the first: handguard_01 before the R.I.S. handguard_02, grip_01 (the M4's
// pistol grip) before the foregrip grip_02, buttstock_01, barrel_01, clip_01,
// slide_01. Stocks the upgrades add, rails, sights,
// silencers, lasers, larger clips, the shotgun's shell mount and the sniper
// rifle's other scopes are upgrades; the W2000 keeps its scope and bipod.
static bool IsStockBone(uint32 lWeapon, const char *pszName)
{
    static const char *const s_apszPistol[] = { "GROUND", "w_bone_frame", "w_bone_slide", "w_bone_barrel", "w_bone_clip", "w_bone_hammer", 0 };
    static const char *const s_apszShotgun[] = { "GROUND", "w_bone_frame", "w_bone_slide", "w_bone_barrel_01", 0 };
    static const char *const s_apszSmg[] = { "GROUND", "w_bone_frame", "w_bone_barrel_01", "w_bone_clip", "w_bone_slide", 0 };
    static const char *const s_apszAssault[] = { "GROUND", "w_bone_frame", "w_bone_buttstock_01", "w_bone_handguard_01", "w_bone_slide_01",
        "w_bone_barrel_01", "w_bone_handle_01", "w_bone_grip_01", "w_bone_clip", "w_bone_sight_01", 0 };
    static const char *const s_apszSniper[] = { "GROUND", "w_bone_frame", "w_bone_barrel_01", "w_bone_clip_01", "w_bone_slide_01",
        "w_bone_buttstock_01", "w_bone_semiauto_body", "w_bone_scope", "w_bone_scope_rings", "w_bone_bipod", "w_bone_bipod_joint",
        "w_bone_bipod_lleg", "w_bone_bipod_rleg", 0 };
    static const char *const *const s_appszStock[ARMOURY_CUSTOM] = { s_apszPistol, s_apszShotgun, s_apszSmg, s_apszAssault, s_apszSniper };
    if (lWeapon >= ARMOURY_CUSTOM)
        return true;
    for (const char *const *pp = s_appszStock[lWeapon]; *pp; pp++) {
        if (SDL_strcasecmp(pszName, *pp) == 0)
            return true;
    }
    return false;
}
// The parts an upgrade adds to a custom weapon and the stock parts it takes
// away (space-separated bone names), as the hideout shows them (the scene's
// ZHM3WeaponUpgrade bone includes and excludes, by eye). lWith and lWithout,
// when set, make the row apply only with or without another upgrade: the
// SMG's silencers and laser sit further back on its short barrel
// (ZHM3WeaponUpgradeControl::FixCustomSMGBones).
struct SUpgradeParts {
    uint32 lWeapon;
    int32 lUpgrade;
    int32 lWith;
    int32 lWithout;
    const char *pszAdd;
    const char *pszRemove;
};

static const SUpgradeParts s_aUpgradeParts[] = {
    { 0, UT_Silencer1, 0, 0, "w_bone_silencer_01", "" },
    { 0, UT_Silencer2, 0, 0, "w_bone_silencer_02", "" },
    { 0, UT_LaserSight, 0, 0, "w_bone_lasersight_01", "" },
    { 0, UT_RailMount, 0, 0, "w_bone_rail_mount", "" },
    { 0, UT_LongSlide, 0, 0, "w_bone_longslide w_bone_barrel_long", "w_bone_slide w_bone_barrel" },
    { 0, UT_DoubleCapMag, 0, 0, "w_bone_clip_large", "w_bone_clip" },
    { 0, UT_RedDotSight, 0, 0, "w_bone_reddot_sight", "" },
    { 0, UT_ScopeType1, 0, 0, "w_bone_scope_01", "" },
    { 1, UT_Buttstock, 0, 0, "w_bone_buttstock", "" },
    { 1, UT_ReloadBoost, 0, 0, "w_bone_shellmount w_bone_shell", "" },
    { 1, UT_RailMount, 0, 0, "w_bone_scopemount", "" },
    { 1, UT_ShortBarrel, 0, 0, "w_bone_barrel_short", "w_bone_barrel_01" },
    { 1, UT_Magazine, 0, 0, "w_bone_clip_large", "" },
    { 1, UT_LaserSight, 0, 0, "w_bone_laser_sight", "" },
    { 1, UT_Silencer1, 0, 0, "w_bone_silencer", "" },
    { 1, UT_RedDotSight, 0, 0, "w_bone_reddotsight", "" },
    { 2, UT_Buttstock, 0, 0, "w_bone_buttstock_02", "" },
    { 2, UT_DefaultButtStock, 0, 0, "w_bone_buttstock_01", "" },
    { 2, UT_RailMount, 0, 0, "w_bone_railmount", "" },
    { 2, UT_ShortBarrel, 0, 0, "w_bone_short_barrel", "w_bone_barrel_01" },
    { 2, UT_Silencer1, 0, UT_ShortBarrel, "w_bone_silencer_type1", "" },
    { 2, UT_Silencer1, UT_ShortBarrel, 0, "w_bone_silencer_type01_short", "" },
    { 2, UT_Silencer2, 0, UT_ShortBarrel, "w_bone_silencer_type2", "" },
    { 2, UT_Silencer2, UT_ShortBarrel, 0, "w_bone_silencer_type02_short", "" },
    { 2, UT_LaserSight, 0, UT_ShortBarrel, "w_bone_lasersight", "" },
    { 2, UT_LaserSight, UT_ShortBarrel, 0, "w_bone_lasersight01_shortbarrel", "" },
    { 2, UT_ReloadBoost, 0, 0, "w_bone_clip_dobble", "w_bone_clip" },
    { 2, UT_RedDotSight, 0, 0, "w_bone_reddotsight", "" },
    { 3, UT_Buttstock, 0, 0, "w_bone_buttstock_02", "w_bone_buttstock_01" },
    { 3, UT_HandGuard, 0, 0, "w_bone_handguard_02", "w_bone_handguard_01" },
    { 3, UT_LaserSight, 0, 0, "w_bone_lasersight", "" },
    { 3, UT_RailMount, 0, 0, "w_bone_scoperail_01", "w_bone_handle_01" },
    { 3, UT_Silencer1, 0, 0, "w_bone_silencer_01", "" },
    { 3, UT_Silencer2, 0, 0, "w_bone_silencer_02", "" },
    { 3, UT_PistolGrip, 0, 0, "w_bone_grip_02", "" },
    { 3, UT_ReloadBoost, 0, 0, "w_bone_clip_double", "w_bone_clip" },
    { 3, UT_BeltFeeding, 0, 0, "w_bone_clip_100rounds", "w_bone_clip" },
    { 3, UT_RedDotSight, 0, 0, "w_bone_reddotsight", "" },
    { 3, UT_ScopeType1, 0, 0, "w_bone_scope_01", "" },
    { 4, UT_DoubleCapMag, 0, 0, "w_bone_clip_02", "w_bone_clip_01" },
    { 4, UT_ScopeType1, 0, 0, "w_bone_scope_01", "w_bone_scope" },
    { 4, UT_ScopeType2, 0, 0, "w_bone_scope_02", "w_bone_scope" },
    { 4, UT_Silencer1, 0, 0, "w_bone_silencer_01", "" },
    { 4, UT_Silencer2, 0, 0, "w_bone_silencer_02", "" },
    { 4, UT_CarbonBarrel, 0, 0, "w_bone_barrel_02", "w_bone_barrel_01" },
    { 4, UT_BoltAction, 0, 0, "w_bone_boltaction_01 w_bone_slide_02", "w_bone_slide_01" },
};

static void SetBones(const SArmouryWeapon &W, const char *pszNames, bool bOn, uint64 *plMask)
{
    char szName[33];
    while (*pszNames) {
        size_t n = 0;
        while (pszNames[n] && pszNames[n] != ' ')
            n++;
        if (n && n < sizeof(szName)) {
            memcpy(szName, pszNames, n);
            szName[n] = 0;
            for (uint32 b = 0; b != W.lNrBones; b++) {
                if (SDL_strcasecmp(W.aszBones[b], szName) == 0)
                    *plMask = bOn ? (*plMask | (1ull << b)) : (*plMask & ~(1ull << b));
            }
        }
        pszNames += n;
        while (*pszNames == ' ')
            pszNames++;
    }
}

// The bones drawn for a weapon with the upgrades in lUpgrades (a mask of
// 1 << EUpgradeType): the stock ones, then each upgrade's parts.
static uint64 WeaponBoneMask(uint32 lWeapon, uint64 lUpgrades)
{
    if (lWeapon >= ARMOURY_CUSTOM)
        return ~0ull;
    const SArmouryWeapon &W = s_Model.aArmoury[lWeapon];
    uint64 lMask = 0;
    for (uint32 b = 0; b != W.lNrBones; b++) {
        if (IsStockBone(lWeapon, W.aszBones[b]))
            lMask |= 1ull << b;
    }
    for (uint32 i = 0; i != SDL_arraysize(s_aUpgradeParts); i++) {
        const SUpgradeParts &P = s_aUpgradeParts[i];
        if (P.lWeapon != lWeapon || !(lUpgrades & (1ull << P.lUpgrade)))
            continue;
        if ((P.lWith && !(lUpgrades & (1ull << P.lWith))) || (P.lWithout && (lUpgrades & (1ull << P.lWithout))))
            continue;
        SetBones(W, P.pszRemove, false, &lMask);
        SetBones(W, P.pszAdd, true, &lMask);
    }
    return lMask;
}

// The bone definitions of prim lPrim when it is a bone prim: their number (0
// for none) and the table (PrimBoneName). The prim handle table must be
// installed.
static uint32 PrimBoneDefinitions(uint32 lPrim, const uint8 **ppDefs)
{
    *ppDefs = 0;
    if (lPrim >= PRIM_HANDLE_COUNT || !g_apPrimHandleToPointerTable[lPrim])
        return 0;
    const SPrimStripsPS2 *pRoot = reinterpret_cast<const SPrimStripsPS2 *>(g_apPrimHandleToPointerTable[lPrim]);
    if (pRoot->lType != 1)
        return 0;
    const SPrimBoneStripsPS2 *pBones = static_cast<const SPrimBoneStripsPS2 *>(pRoot);
    if (pBones->lTotalNumBones == 0 || pBones->lTotalNumBones > 255 || pBones->lBoneDefinitions == 0 ||
        pBones->lBoneDefinitions >= PRIM_HANDLE_COUNT || !g_apPrimHandleToPointerTable[pBones->lBoneDefinitions])
        return 0;
    *ppDefs = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[pBones->lBoneDefinitions]);
    return pBones->lTotalNumBones;
}

// Bone lBone's name in a bone definition table.
static void PrimBoneName(const uint8 *pDefs, uint32 lBone, char szBone[33])
{
    memcpy(szBone, pDefs + lBone * 0x40 + 0x1c, 32);
    szBone[32] = 0;
}

// Appends one weapon to the armoury, laid on its side: its longest extent
// along x (the muzzle to the right), the next along y (up), the thinnest
// along z, towards the camera. The prim handle table must be installed.
static void BuildArmouryWeapon(uint32 lWeapon, uint32 lPrim, const uint8 *pPs2Tex, SCpuModelData *pOut, SArmouryWeapon *pWeapon)
{
    SDL_zerop(pWeapon);
    pWeapon->lFirstSub = pOut->lNrSubMeshes;
    if (!lPrim || lPrim >= PRIM_HANDLE_COUNT || !g_apPrimHandleToPointerTable[lPrim])
        return;
    bool abStockBone[256];
    memset(abStockBone, 1, sizeof(abStockBone));
    const uint8 *pDefs = 0;
    const uint32 lNrBones = lWeapon < ARMOURY_CUSTOM ? PrimBoneDefinitions(lPrim, &pDefs) : 0;
    for (uint32 b = 0; b != lNrBones; b++) {
        char szBone[33];
        PrimBoneName(pDefs, b, szBone);
        abStockBone[b] = IsStockBone(lWeapon, szBone);
        if (b < ARMOURY_MAX_BONES) {
            SDL_strlcpy(pWeapon->aszBones[b], szBone, sizeof(pWeapon->aszBones[b]));
            pWeapon->lNrBones = b + 1;
        }
        if (SDL_getenv("OPENBLOOD_LAUNCHER_ARMOURY_LOG"))
            SDL_Log("launcher armoury: %s bone %u %s%s", s_apszArmoury[lWeapon], b, szBone, abStockBone[b] ? "" : " (upgrade)");
    }
    SPrimDecodeSizes Sizes;
    SDL_zero(Sizes);
    if (!PrimDecodeQuery(lPrim, &Sizes) || !Sizes.lNrSubMeshes || !Sizes.lNrVertices || !Sizes.lNrIndices)
        return;
    SPrimDecodeMesh Decoded;
    SDL_zero(Decoded);
    Decoded.Capacity = Sizes;
    Decoded.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc(Sizes.lNrSubMeshes * sizeof(SPrimDecodeSubMesh)));
    Decoded.pVertices = static_cast<SPrimDecodeVertex *>(malloc(Sizes.lNrVertices * sizeof(SPrimDecodeVertex)));
    Decoded.pIndices = static_cast<uint16 *>(malloc(Sizes.lNrIndices * sizeof(uint16)));
    Decoded.pKeyVertices = Sizes.lNrKeyVertices ? static_cast<SPrimDecodeVertex *>(malloc(Sizes.lNrKeyVertices * sizeof(SPrimDecodeVertex))) : 0;
    if (Decoded.pSubMeshes && Decoded.pVertices && Decoded.pIndices && PrimDecode(lPrim, &Decoded)) {
        bool *pbKeep = static_cast<bool *>(calloc(Decoded.Used.lNrSubMeshes + 1, sizeof(bool)));
        float vMin[3] = { 1e9f, 1e9f, 1e9f };
        float vMax[3] = { -1e9f, -1e9f, -1e9f };
        uint32 lVerts = 0, lIndices = 0;
        for (uint32 s = 0; pbKeep && s != Decoded.Used.lNrSubMeshes; s++) {
            const SPrimDecodeSubMesh &Sub = Decoded.pSubMeshes[s];
            if ((Sub.lFlags & PRIMDECODE_HIDDEN) || !Sub.lNrIndices || (Sub.lLODControl & 1u) == 0)
                continue;
            const bool bStock = !(Sub.lFlags & PRIMDECODE_RIGID_BONE) || abStockBone[Sub.lRigidBoneId & 0xff];
            pbKeep[s] = true;
            lVerts += Sub.lNrVertices;
            lIndices += Sub.lNrIndices;
            for (uint32 v = 0; v != Sub.lNrVertices; v++) {
                const float *p = Decoded.pVertices[Sub.lFirstVertex + v].vPosition;
                for (int k = 0; k != 3; k++) {
                    const float c = k == 2 ? -p[k] : p[k];
                    if (bStock) {
                        vMin[k] = SDL_min(vMin[k], c);
                        vMax[k] = SDL_max(vMax[k], c);
                    }
                }
            }
        }
        // The axes by extent, longest first, as x, y and z of the picture.
        float vSpan[3];
        int aAxis[3] = { 0, 1, 2 };
        for (int k = 0; k != 3; k++)
            vSpan[k] = vMax[k] - vMin[k];
        for (int i = 0; i != 2; i++) {
            for (int j = i + 1; j != 3; j++) {
                if (vSpan[aAxis[j]] > vSpan[aAxis[i]]) {
                    const int lSwap = aAxis[i];
                    aAxis[i] = aAxis[j];
                    aAxis[j] = lSwap;
                }
            }
        }
        // The library's weapons all lie this way already: the muzzle along +x,
        // up along +y.
        const float vSign[3] = { 1.0f, 1.0f, 1.0f };
        // A permutation with an odd number of swaps or flips mirrors the
        // model: its triangles' winding turns over with it.
        const int lPerm = (aAxis[0] > aAxis[1]) + (aAxis[0] > aAxis[2]) + (aAxis[1] > aAxis[2]);
        const bool bMirror = ((lPerm & 1) != 0) != ((vSign[0] * vSign[1] * vSign[2]) < 0.0f);
        const float vCentre[3] = { (vMin[0] + vMax[0]) * 0.5f, (vMin[1] + vMax[1]) * 0.5f, (vMin[2] + vMax[2]) * 0.5f };
        if (SDL_getenv("OPENBLOOD_LAUNCHER_ARMOURY_LOG"))
            SDL_Log("launcher armoury: %s spans %.1f %.1f %.1f, axes %d %d %d", s_apszArmoury[lWeapon], vSpan[0], vSpan[1], vSpan[2], aAxis[0], aAxis[1],
                aAxis[2]);
        const uint32 lBase = pOut->lNrVertices;
        SDrawPcMaterialVertexSDL *pVerts = lVerts && lVerts < 65535
            ? static_cast<SDrawPcMaterialVertexSDL *>(realloc(pOut->pVertices, (lBase + lVerts) * sizeof(SDrawPcMaterialVertexSDL)))
            : 0;
        if (pVerts)
            pOut->pVertices = pVerts;
        uint16 *pIdx = pVerts ? static_cast<uint16 *>(realloc(pOut->pIndices, (pOut->lNrIndices + lIndices) * sizeof(uint16))) : 0;
        if (pIdx)
            pOut->pIndices = pIdx;
        // The studio key light: above, in front and to the left.
        const float vKeyDir[3] = { -0.40f, 0.70f, 0.60f };
        uint32 lLocal = 0;
        for (uint32 s = 0; pIdx && s != Decoded.Used.lNrSubMeshes && pOut->lNrSubMeshes < MODEL_MAX_SUBMESHES; s++) {
            if (!pbKeep[s])
                continue;
            const SPrimDecodeSubMesh &Sub = Decoded.pSubMeshes[s];
            const void *pSubRecord = Sub.lPrim < PRIM_HANDLE_COUNT ? g_apPrimHandleToPointerTable[Sub.lPrim] : 0;
            SCpuSubMesh &Dst = pOut->aSubMeshes[pOut->lNrSubMeshes++];
            SDL_zero(Dst);
            FillSubMaterial(Sub, FindPcMatExt(pSubRecord, Sub.lType), pPs2Tex, pOut, &Dst);
            Dst.lBaseVertex = static_cast<int32>(lBase);
            Dst.sBone = (Sub.lFlags & PRIMDECODE_RIGID_BONE) ? static_cast<int16>(Sub.lRigidBoneId & 0xff) : -1;
            Dst.lFirstVertex = lBase + lLocal;
            Dst.lFirstIndex = pOut->lNrIndices;
            const uint32 lFirstLocal = lLocal;
            for (uint32 v = 0; v != Sub.lNrVertices; v++) {
                const SPrimDecodeVertex &Src = Decoded.pVertices[Sub.lFirstVertex + v];
                const float vP[3] = { Src.vPosition[0] - vCentre[0], Src.vPosition[1] - vCentre[1], -Src.vPosition[2] - vCentre[2] };
                const float vN[3] = { Src.vNormal[0], Src.vNormal[1], -Src.vNormal[2] };
                const float vT[3] = { Src.vTangent[0], Src.vTangent[1], -Src.vTangent[2] };
                const float vB[3] = { Src.vBiNormal[0], Src.vBiNormal[1], -Src.vBiNormal[2] };
                SDrawPcMaterialVertexSDL &D = pOut->pVertices[lBase + lLocal++];
                SDL_zero(D);
                float *pReach = pWeapon->aBoneReach[Dst.sBone >= 0 && Dst.sBone < ARMOURY_MAX_BONES ? Dst.sBone : ARMOURY_MAX_BONES];
                for (int k = 0; k != 3; k++) {
                    D.Position[k] = vP[aAxis[k]] * vSign[k];
                    pReach[k] = SDL_max(pReach[k], SDL_fabsf(D.Position[k]));
                    D.Normal[k] = vN[aAxis[k]] * vSign[k];
                    if (Sub.lFlags & PRIMDECODE_TANGENTS) {
                        D.Tangent[k] = vT[aAxis[k]] * vSign[k];
                        D.Binormal[k] = vB[aAxis[k]] * vSign[k];
                    }
                    D.LightDir[k] = vKeyDir[k];
                }
                D.Position[3] = 1.0f;
                D.UV[0] = Src.vUV[0];
                D.UV[1] = Src.vUV[1];
                D.Color[0] = D.Color[1] = D.Color[2] = D.Color[3] = 0x80;
                D.Ambient[0] = 56;
                D.Ambient[1] = 56;
                D.Ambient[2] = 57;
                D.Ambient[3] = 128;
                D.LightColor[0] = 90;
                D.LightColor[1] = 89;
                D.LightColor[2] = 88;
                D.LightColor[3] = 128;
            }
            for (uint32 i = 0; i + 2 < Sub.lNrIndices; i += 3) {
                const uint16 i0 = static_cast<uint16>(lFirstLocal + Decoded.pIndices[Sub.lFirstIndex + i]);
                const uint16 i1 = static_cast<uint16>(lFirstLocal + Decoded.pIndices[Sub.lFirstIndex + i + 1]);
                const uint16 i2 = static_cast<uint16>(lFirstLocal + Decoded.pIndices[Sub.lFirstIndex + i + 2]);
                pOut->pIndices[pOut->lNrIndices++] = i0;
                pOut->pIndices[pOut->lNrIndices++] = bMirror ? i2 : i1;
                pOut->pIndices[pOut->lNrIndices++] = bMirror ? i1 : i2;
            }
            Dst.lNrVertices = Sub.lNrVertices;
            Dst.lNrIndices = pOut->lNrIndices - Dst.lFirstIndex;
        }
        if (pIdx) {
            pOut->lNrVertices = lBase + lLocal;
            pWeapon->lNrSubs = pOut->lNrSubMeshes - pWeapon->lFirstSub;
            for (int k = 0; k != 3; k++)
                pWeapon->vHalf[k] = vSpan[aAxis[k]] * 0.5f;
            pWeapon->bOk = pWeapon->lNrSubs > 0;
        }
        free(pbKeep);
    }
    free(Decoded.pSubMeshes);
    free(Decoded.pVertices);
    free(Decoded.pIndices);
    free(Decoded.pKeyVertices);
}

static void BuildArmoury(SLoadJob *pJob, const uint8 *pPs2Tex)
{
    uint32 alPrims[ARMOURY_COUNT];
    FindArmouryInGms(pJob->pGms, pJob->lGmsSize, pJob->pBuf, pJob->lBufSize, alPrims);
    uint32 lBuilt = 0;
    for (uint32 w = 0; w != ARMOURY_COUNT; w++) {
        BuildArmouryWeapon(w, alPrims[w], pPs2Tex, &pJob->Armoury, &pJob->aArmoury[w]);
        lBuilt += pJob->aArmoury[w].bOk ? 1 : 0;
    }
    pJob->Armoury.bOk = lBuilt > 0;
    SDL_Log("launcher armoury: %u of %u weapons (%u submeshes, %u textures, %u vertices)", lBuilt, static_cast<uint32>(ARMOURY_COUNT),
        pJob->Armoury.lNrSubMeshes, pJob->Armoury.lNrTextures, pJob->Armoury.lNrVertices);
}

// ---------------------------------------------------------------------------
// CPU-side build of the Dual Silverballers mesh & textures

static void RunLoadJob(SLoadJob *pJob)
{
    if (pJob->szHostZip[0]) {
        if (!ExtractZipMembers(pJob->szHostZip, true, pJob)) {
            SDL_Log("launcher model: missing scene members in %s", pJob->szHostZip);
            return;
        }
    }

    if (!pJob->pGms || !pJob->pBuf || !pJob->pPrm || !pJob->pTex)
        return;

    uint32 lPrim = 0;
    SPistolInstance aInstances[MODEL_MAX_INSTANCES];
    SDL_zero(aInstances);
    uint32 lNrInstances = 0;
    if (!FindSilverballerInGms(pJob->pGms, pJob->lGmsSize, pJob->pBuf, pJob->lBufSize, &lPrim, aInstances, &lNrInstances)) {
        SDL_Log("launcher model: Custom_Pistol_PICKUP not found");
        return;
    }

    // The PC scene's prims and textures, converted to the PS2 layouts the
    // decoders read.
    if (!pJob->pMat)
        return;
    PcPrimsSetPcShading(true);
    uint8 *pConvPrm = 0;
    size_t lConvPrmSize = 0;
    SPcPrimsReport PrimsRep;
    SDL_zero(PrimsRep);
    if (!PcConvertPrims(pJob->pPrm, pJob->lPrmSize, pJob->pMat, pJob->lMatSize, 0, 0, 0, 0, &pConvPrm, &lConvPrmSize, &PrimsRep)) {
        SDL_Log("launcher model: PcConvertPrims failed: %s", PrimsRep.szError);
        return;
    }
    uint8 *pConvTex = 0;
    size_t lConvTexSize = 0;
    SPcTexturesReport TexRep;
    SDL_zero(TexRep);
    if (!PcConvertTextures(pJob->pTex, pJob->lTexSize, &pConvTex, &lConvTexSize, &TexRep)) {
        SDL_Log("launcher model: PcConvertTextures failed: %s", TexRep.szError);
        free(pConvPrm);
        return;
    }
    uint8 *pPs2Prm = pConvPrm;
    uint8 *pPs2Tex = pConvTex;

    TextureBufferResolve(pPs2Tex);

    // Temporarily install the PRM handle table so PrimDecode can resolve handles.
    const uint32 lHtOff = PortReadU32LE(pPs2Prm + 0);
    const uint32 lNumHandles = PortReadU32LE(pPs2Prm + 4);
    const SHandleTableEntry *pEntries = reinterpret_cast<const SHandleTableEntry *>(pPs2Prm + lHtOff);
    void **pSavedTable = static_cast<void **>(malloc(sizeof(g_apPrimHandleToPointerTable)));
    if (!pSavedTable) {
        free(pConvPrm);
        free(pConvTex);
        return;
    }
    memcpy(pSavedTable, g_apPrimHandleToPointerTable, sizeof(g_apPrimHandleToPointerTable));
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    for (uint32 i = 1; i < lNumHandles && i < PRIM_HANDLE_COUNT; i++) {
        if (pEntries[i].lSize)
            g_apPrimHandleToPointerTable[i] = reinterpret_cast<SPrims *>(pPs2Prm + pEntries[i].lOffset);
    }

    // Build stock Silverballer bone filter (frame, slide, barrel, clip, hammer).
    bool abKeepBone[256];
    memset(abKeepBone, 1, sizeof(abKeepBone));
    const uint8 *pDefs = 0;
    const uint32 lNrBones = PrimBoneDefinitions(lPrim, &pDefs);
    if (lNrBones) {
        memset(abKeepBone, 0, sizeof(abKeepBone));
        for (uint32 b = 0; b != lNrBones; b++) {
            char szBone[33];
            PrimBoneName(pDefs, b, szBone);
            abKeepBone[b] = IsStockBone(0, szBone);
        }
    }

    SPrimDecodeSizes Sizes;
    SDL_zero(Sizes);
    if (!PrimDecodeQuery(lPrim, &Sizes) || !Sizes.lNrSubMeshes || !Sizes.lNrVertices || !Sizes.lNrIndices) {
        SDL_Log("launcher model: PrimDecodeQuery failed for 0x%x", lPrim);
        memcpy(g_apPrimHandleToPointerTable, pSavedTable, sizeof(g_apPrimHandleToPointerTable));
        free(pSavedTable);
        free(pConvPrm);
        free(pConvTex);
        return;
    }

    SPrimDecodeMesh Decoded;
    SDL_zero(Decoded);
    Decoded.Capacity = Sizes;
    Decoded.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc(Sizes.lNrSubMeshes * sizeof(SPrimDecodeSubMesh)));
    Decoded.pVertices = static_cast<SPrimDecodeVertex *>(malloc(Sizes.lNrVertices * sizeof(SPrimDecodeVertex)));
    Decoded.pIndices = static_cast<uint16 *>(malloc(Sizes.lNrIndices * sizeof(uint16)));
    Decoded.pKeyVertices = Sizes.lNrKeyVertices ? static_cast<SPrimDecodeVertex *>(malloc(Sizes.lNrKeyVertices * sizeof(SPrimDecodeVertex))) : 0;

    if (Decoded.pSubMeshes && Decoded.pVertices && Decoded.pIndices && PrimDecode(lPrim, &Decoded)) {
        // Compute single-pistol bounds first so we can compose an iconic Dual Silverballers pose.
        float vMin[3] = { 1e9f, 1e9f, 1e9f };
        float vMax[3] = { -1e9f, -1e9f, -1e9f };
        uint32 lKeptSub = 0;
        uint32 lKeptVerts = 0;
        uint32 lKeptIndices = 0;
        bool abKeepSub[MODEL_MAX_SUBMESHES];
        SDL_zero(abKeepSub);

        for (uint32 s = 0; s < Decoded.Used.lNrSubMeshes && s < MODEL_MAX_SUBMESHES; s++) {
            const SPrimDecodeSubMesh &Sub = Decoded.pSubMeshes[s];
            if ((Sub.lFlags & PRIMDECODE_HIDDEN) || Sub.lNrIndices == 0)
                continue;
            if ((Sub.lLODControl & 1u) == 0)
                continue;
            if ((Sub.lFlags & PRIMDECODE_RIGID_BONE) && !abKeepBone[Sub.lRigidBoneId])
                continue;
            abKeepSub[s] = true;
            lKeptSub++;
            lKeptVerts += Sub.lNrVertices;
            lKeptIndices += Sub.lNrIndices;
            for (uint32 v = 0; v != Sub.lNrVertices; v++) {
                const float *pP = Decoded.pVertices[Sub.lFirstVertex + v].vPosition;
                for (int k = 0; k != 3; k++) {
                    if (pP[k] < vMin[k])
                        vMin[k] = pP[k];
                    if (pP[k] > vMax[k])
                        vMax[k] = pP[k];
                }
            }
        }

        // Present the Dual Silverballers in an iconic paired showcase pose:
        // opposing directions, cleanly separated and staggered so both gleaming
        // stainless slides, iron sights, and Pachmayr grips read clearly.
        const float fSpanX = vMax[0] - vMin[0];
        const float fSpanY = vMax[1] - vMin[1];
        const float fSpanZ = vMax[2] - vMin[2];
        const float fMaxSpan = SDL_max(fSpanX, SDL_max(fSpanY, fSpanZ));
        const float fSep = fMaxSpan * 0.36f;
        const float fShiftLong = fMaxSpan * 0.14f;
        const float fShiftY = fSpanY * 0.16f;

        SPistolInstance aDual[2];
        SDL_zero(aDual);
        // Pistol 1 (front-left, pointing right, slight dynamic cant)
        const float c1 = cosf(0.12f), s1 = sinf(0.12f);
        aDual[0].Rot.m[0] = c1;
        aDual[0].Rot.m[1] = 0.0f;
        aDual[0].Rot.m[2] = s1;
        aDual[0].Rot.m[3] = 0.0f;
        aDual[0].Rot.m[4] = 1.0f;
        aDual[0].Rot.m[5] = 0.0f;
        aDual[0].Rot.m[6] = -s1;
        aDual[0].Rot.m[7] = 0.0f;
        aDual[0].Rot.m[8] = c1;
        aDual[0].vPos[0] = -fShiftLong;
        aDual[0].vPos[1] = -fShiftY;
        aDual[0].vPos[2] = fSep;

        // Pistol 2 (back-right, rotated 180 deg opposing + elevated slightly)
        const float c2 = cosf(PI_F + 0.12f), s2 = sinf(PI_F + 0.12f);
        aDual[1].Rot.m[0] = c2;
        aDual[1].Rot.m[1] = 0.0f;
        aDual[1].Rot.m[2] = s2;
        aDual[1].Rot.m[3] = 0.0f;
        aDual[1].Rot.m[4] = 1.0f;
        aDual[1].Rot.m[5] = 0.0f;
        aDual[1].Rot.m[6] = -s2;
        aDual[1].Rot.m[7] = 0.0f;
        aDual[1].Rot.m[8] = c2;
        aDual[1].vPos[0] = fShiftLong;
        aDual[1].vPos[1] = fShiftY;
        aDual[1].vPos[2] = -fSep;

        // Center each pistol around its own local centroid before placing.
        const float vLocalCenter[3] = {
            (vMin[0] + vMax[0]) * 0.5f,
            (vMin[1] + vMax[1]) * 0.5f,
            (vMin[2] + vMax[2]) * 0.5f
        };

        const uint32 lTotalVerts = lKeptVerts * 2;
        const uint32 lTotalIndices = lKeptIndices * 2;
        SCpuModelData &Out = pJob->Result;
        if (lKeptSub > 0 && lTotalVerts > 0 && lTotalVerts < 65535 && lTotalIndices > 0) {
            Out.pVertices = static_cast<SDrawPcMaterialVertexSDL *>(malloc(lTotalVerts * sizeof(SDrawPcMaterialVertexSDL)));
            Out.pIndices = static_cast<uint16 *>(malloc(lTotalIndices * sizeof(uint16)));
            if (Out.pVertices && Out.pIndices) {
                uint32 lVertCursor = 0;
                uint32 lIdxCursor = 0;
                float vAllMin[3] = { 1e9f, 1e9f, 1e9f };
                float vAllMax[3] = { -1e9f, -1e9f, -1e9f };

                // Studio key light direction in world/model space (normalized later in VS).
                // Upper-front-left studio softbox.
                const float vKeyDir[3] = { -0.45f, 0.72f, 0.53f };

                for (uint32 s = 0; s < Decoded.Used.lNrSubMeshes && s < MODEL_MAX_SUBMESHES; s++) {
                    if (!abKeepSub[s] || Out.lNrSubMeshes >= MODEL_MAX_SUBMESHES)
                        continue;
                    const SPrimDecodeSubMesh &Sub = Decoded.pSubMeshes[s];
                    const void *pSubRecord = (Sub.lPrim < PRIM_HANDLE_COUNT) ? g_apPrimHandleToPointerTable[Sub.lPrim] : 0;
                    const SPcMaterialExtension *pExt = FindPcMatExt(pSubRecord, Sub.lType);

                    SCpuSubMesh &DstSub = Out.aSubMeshes[Out.lNrSubMeshes++];
                    SDL_zero(DstSub);
                    DstSub.lFirstVertex = lVertCursor;
                    DstSub.lFirstIndex = lIdxCursor;
                    FillSubMaterial(Sub, pExt, pPs2Tex, &Out, &DstSub);
                    DstSub.sBone = -1;

                    // Emit both pistols of the Dual Silverballers into the combined buffers.
                    // Blood Money's object space is left-handed; mirror Z to convert into
                    // right-handed view space so slide engravings ("CUSTOM SLIDE", "CALIBER .45")
                    // read forward and not mirrored.
                    for (int p = 0; p != 2; p++) {
                        const uint32 lBaseV = lVertCursor;
                        const bool bFlipWinding = Mat3Det(aDual[p].Rot) > 0.0f;
                        for (uint32 v = 0; v != Sub.lNrVertices; v++) {
                            const SPrimDecodeVertex &Src = Decoded.pVertices[Sub.lFirstVertex + v];
                            float vCentered[3] = {
                                Src.vPosition[0] - vLocalCenter[0],
                                Src.vPosition[1] - vLocalCenter[1],
                                -(Src.vPosition[2] - vLocalCenter[2])
                            };
                            SDrawPcMaterialVertexSDL &Dst = Out.pVertices[lVertCursor++];
                            SDL_zero(Dst);
                            TransformPoint(vCentered, aDual[p].Rot, aDual[p].vPos, Dst.Position);
                            Dst.Position[3] = 1.0f;
                            for (int k = 0; k != 3; k++) {
                                if (Dst.Position[k] < vAllMin[k])
                                    vAllMin[k] = Dst.Position[k];
                                if (Dst.Position[k] > vAllMax[k])
                                    vAllMax[k] = Dst.Position[k];
                            }
                            Dst.UV[0] = Src.vUV[0];
                            Dst.UV[1] = Src.vUV[1];
                            Dst.Color[0] = 0x80;
                            Dst.Color[1] = 0x80;
                            Dst.Color[2] = 0x80;
                            Dst.Color[3] = 0x80;

                            float vNorm[3] = { Src.vNormal[0], Src.vNormal[1], -Src.vNormal[2] };
                            TransformDir(vNorm, aDual[p].Rot, Dst.Normal);
                            if (Sub.lFlags & PRIMDECODE_TANGENTS) {
                                float vTan[3] = { Src.vTangent[0], Src.vTangent[1], -Src.vTangent[2] };
                                float vBi[3] = { Src.vBiNormal[0], Src.vBiNormal[1], -Src.vBiNormal[2] };
                                TransformDir(vTan, aDual[p].Rot, Dst.Tangent);
                                TransformDir(vBi, aDual[p].Rot, Dst.Binormal);
                            }
                            Dst.LightDir[0] = vKeyDir[0];
                            Dst.LightDir[1] = vKeyDir[1];
                            Dst.LightDir[2] = vKeyDir[2];
                            // Crisp White Room studio lighting: rich metallic contrast so
                            // slide serrations and engravings stand out sharply on alabaster.
                            Dst.Ambient[0] = 50;
                            Dst.Ambient[1] = 50;
                            Dst.Ambient[2] = 51;
                            Dst.Ambient[3] = 128;
                            Dst.LightColor[0] = 86;
                            Dst.LightColor[1] = 85;
                            Dst.LightColor[2] = 84;
                            Dst.LightColor[3] = 128;
                        }
                        for (uint32 idx = 0; idx + 2 < Sub.lNrIndices; idx += 3) {
                            const uint16 i0 = static_cast<uint16>(lBaseV + Decoded.pIndices[Sub.lFirstIndex + idx + 0]);
                            const uint16 i1 = static_cast<uint16>(lBaseV + Decoded.pIndices[Sub.lFirstIndex + idx + 1]);
                            const uint16 i2 = static_cast<uint16>(lBaseV + Decoded.pIndices[Sub.lFirstIndex + idx + 2]);
                            Out.pIndices[lIdxCursor++] = i0;
                            Out.pIndices[lIdxCursor++] = bFlipWinding ? i2 : i1;
                            Out.pIndices[lIdxCursor++] = bFlipWinding ? i1 : i2;
                        }
                    }
                    DstSub.lNrVertices = lVertCursor - DstSub.lFirstVertex;
                    DstSub.lNrIndices = lIdxCursor - DstSub.lFirstIndex;
                }

                Out.lNrVertices = lVertCursor;
                Out.lNrIndices = lIdxCursor;
                Out.vCenter[0] = (vAllMin[0] + vAllMax[0]) * 0.5f;
                Out.vCenter[1] = (vAllMin[1] + vAllMax[1]) * 0.5f;
                Out.vCenter[2] = (vAllMin[2] + vAllMax[2]) * 0.5f;
                float fMaxR2 = 1e-4f;
                for (uint32 v = 0; v != Out.lNrVertices; v++) {
                    Out.pVertices[v].Position[0] -= Out.vCenter[0];
                    Out.pVertices[v].Position[1] -= Out.vCenter[1];
                    Out.pVertices[v].Position[2] -= Out.vCenter[2];
                    const float x = Out.pVertices[v].Position[0];
                    const float y = Out.pVertices[v].Position[1];
                    const float z = Out.pVertices[v].Position[2];
                    const float r2 = x * x + y * y + z * z;
                    if (r2 > fMaxR2)
                        fMaxR2 = r2;
                }
                Out.fRadius = sqrtf(fMaxR2);
                Out.bOk = Out.lNrSubMeshes > 0 && Out.lNrIndices > 0;
                SDL_Log("launcher model: loaded Dual Silverballers (%u submeshes, %u verts, %u tris, %u textures, span=%.2fx%.2fx%.2f, r=%.2f)",
                    Out.lNrSubMeshes, Out.lNrVertices, Out.lNrIndices / 3, Out.lNrTextures,
                    fSpanX, fSpanY, fSpanZ, Out.fRadius);
            }
        }
    }

    free(Decoded.pSubMeshes);
    free(Decoded.pVertices);
    free(Decoded.pIndices);
    free(Decoded.pKeyVertices);
    BuildArmoury(pJob, pPs2Tex);
    memcpy(g_apPrimHandleToPointerTable, pSavedTable, sizeof(g_apPrimHandleToPointerTable));
    free(pSavedTable);
    free(pConvPrm);
    free(pConvTex);
}

static int SDLCALL LoadWorkerThread(void *pArg)
{
    SLoadJob *pJob = static_cast<SLoadJob *>(pArg);
    RunLoadJob(pJob);
    SDL_SetAtomicInt(&s_Model.lWorkerDone, 1);
    return 0;
}

// ---------------------------------------------------------------------------
// GPU upload helpers (textures, White Room studio cubemap, vertex/index buffers)

static SDL_GPUTexture *Upload2DTexture(SDL_GPUDevice *pDevice, SDL_GPUCommandBuffer *pCmd,
    uint32 lWidth, uint32 lHeight, uint32 lMipCount, const STextureMip *pMips, const uint8 *pPixels, uint32 lTotalBytes)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    Info.width = lWidth;
    Info.height = lHeight;
    Info.layer_count_or_depth = 1;
    Info.num_levels = lMipCount ? lMipCount : 1;
    SDL_GPUTexture *pTex = SDL_CreateGPUTexture(pDevice, &Info);
    if (!pTex)
        return 0;

    SDL_GPUTransferBufferCreateInfo TbInfo;
    SDL_zero(TbInfo);
    TbInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TbInfo.size = lTotalBytes;
    SDL_GPUTransferBuffer *pTb = SDL_CreateGPUTransferBuffer(pDevice, &TbInfo);
    if (!pTb) {
        SDL_ReleaseGPUTexture(pDevice, pTex);
        return 0;
    }
    void *pMap = SDL_MapGPUTransferBuffer(pDevice, pTb, false);
    if (pMap) {
        memcpy(pMap, pPixels, lTotalBytes);
        SDL_UnmapGPUTransferBuffer(pDevice, pTb);
    }
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCmd);
    for (uint32 m = 0; m != Info.num_levels; m++) {
        SDL_GPUTextureTransferInfo Src;
        SDL_zero(Src);
        Src.transfer_buffer = pTb;
        Src.offset = pMips ? pMips[m].lOffset : 0;
        SDL_GPUTextureRegion Dst;
        SDL_zero(Dst);
        Dst.texture = pTex;
        Dst.mip_level = m;
        Dst.w = pMips ? pMips[m].lWidth : lWidth;
        Dst.h = pMips ? pMips[m].lHeight : lHeight;
        Dst.d = 1;
        SDL_UploadToGPUTexture(pCopy, &Src, &Dst, false);
    }
    SDL_EndGPUCopyPass(pCopy);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTb);
    return pTex;
}

static SDL_GPUTexture *CreateSolidTexture(SDL_GPUDevice *pDevice, SDL_GPUCommandBuffer *pCmd, uint8 r, uint8 g, uint8 b, uint8 a)
{
    uint8 aPixels[4 * 4 * 4];
    for (int i = 0; i != 16; i++) {
        aPixels[i * 4 + 0] = r;
        aPixels[i * 4 + 1] = g;
        aPixels[i * 4 + 2] = b;
        aPixels[i * 4 + 3] = a;
    }
    return Upload2DTexture(pDevice, pCmd, 4, 4, 1, 0, aPixels, sizeof(aPixels));
}

static SDL_GPUTexture *CreateFallOffTexture(SDL_GPUDevice *pDevice, SDL_GPUCommandBuffer *pCmd)
{
    uint8 aPixels[64 * 4 * 4];
    for (int y = 0; y != 4; y++) {
        for (int x = 0; x != 64; x++) {
            const float u = static_cast<float>(x) / 63.0f;
            // Schlick-like Fresnel ramp: 0.32 head-on up to 0.95 at grazing angles.
            const float f = 0.32f + 0.63f * (u * u * u);
            const uint8 v = static_cast<uint8>(SDL_clamp(f * 255.0f, 0.0f, 255.0f));
            const int i = (y * 64 + x) * 4;
            aPixels[i + 0] = v;
            aPixels[i + 1] = v;
            aPixels[i + 2] = v;
            aPixels[i + 3] = 255;
        }
    }
    return Upload2DTexture(pDevice, pCmd, 64, 4, 1, 0, aPixels, sizeof(aPixels));
}

// Procedural 64x64 White Room studio reflection cubemap so brushed stainless
// steel catches realistic studio softbox strips & architectural contrast.
static SDL_GPUTexture *CreateStudioCubeTexture(SDL_GPUDevice *pDevice, SDL_GPUCommandBuffer *pCmd)
{
    const uint32 S = 64;
    const uint32 lFaceBytes = S * S * 4;
    const uint32 lTotal = lFaceBytes * 6;
    uint8 *pPixels = static_cast<uint8 *>(malloc(lTotal));
    if (!pPixels)
        return 0;

    for (uint32 face = 0; face != 6; face++) {
        uint8 *pFace = pPixels + face * lFaceBytes;
        for (uint32 py = 0; py != S; py++) {
            for (uint32 px = 0; px != S; px++) {
                const float u = (static_cast<float>(px) + 0.5f) / static_cast<float>(S) * 2.0f - 1.0f;
                const float v = (static_cast<float>(py) + 0.5f) / static_cast<float>(S) * 2.0f - 1.0f;
                float dx = 0.0f, dy = 0.0f, dz = 0.0f;
                switch (face) {
                case 0:
                    dx = 1.0f;
                    dy = -v;
                    dz = -u;
                    break; // +X
                case 1:
                    dx = -1.0f;
                    dy = -v;
                    dz = u;
                    break; // -X
                case 2:
                    dx = u;
                    dy = 1.0f;
                    dz = v;
                    break; // +Y
                case 3:
                    dx = u;
                    dy = -1.0f;
                    dz = -v;
                    break; // -Y
                case 4:
                    dx = u;
                    dy = -v;
                    dz = 1.0f;
                    break; // +Z
                case 5:
                    dx = -u;
                    dy = -v;
                    dz = -1.0f;
                    break; // -Z
                }
                const float fInv = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
                dx *= fInv;
                dy *= fInv;
                dz *= fInv;

                // Base White Room alabaster gradient: bright studio ceiling -> darker architectural floor.
                float r = 0.72f, g = 0.71f, b = 0.69f;
                if (dy > 0.0f) {
                    const float t = SDL_clamp(dy, 0.0f, 1.0f);
                    r = 0.78f + 0.22f * t;
                    g = 0.77f + 0.23f * t;
                    b = 0.75f + 0.24f * t;
                } else {
                    const float t = SDL_clamp(-dy, 0.0f, 1.0f);
                    r = 0.50f - 0.34f * t;
                    g = 0.49f - 0.34f * t;
                    b = 0.48f - 0.33f * t;
                }
                // Crisp dark studio contrast band near horizon (makes chrome edges pop!).
                if (dy > -0.18f && dy < 0.08f) {
                    const float fBand = 1.0f - fabsf((dy + 0.05f) / 0.13f);
                    const float fDark = 1.0f - 0.62f * fBand * fBand;
                    r *= fDark;
                    g *= fDark;
                    b *= fDark;
                }
                // Two bright overhead studio softbox panels.
                if (dy > 0.48f && fabsf(dx) < 0.55f) {
                    r = 1.0f;
                    g = 0.99f;
                    b = 0.97f;
                }
                // Subtle Hitman crimson rim reflection accent low on one side.
                if (dx < -0.55f && dy > -0.35f && dy < 0.05f) {
                    const float fAccent = SDL_clamp((-dx - 0.55f) * 2.2f, 0.0f, 1.0f) * 0.25f;
                    r = r * (1.0f - fAccent) + 0.81f * fAccent;
                    g = g * (1.0f - fAccent) + 0.05f * fAccent;
                    b = b * (1.0f - fAccent) + 0.14f * fAccent;
                }

                const uint32 idx = (py * S + px) * 4;
                pFace[idx + 0] = static_cast<uint8>(SDL_clamp(r * 255.0f, 0.0f, 255.0f));
                pFace[idx + 1] = static_cast<uint8>(SDL_clamp(g * 255.0f, 0.0f, 255.0f));
                pFace[idx + 2] = static_cast<uint8>(SDL_clamp(b * 255.0f, 0.0f, 255.0f));
                pFace[idx + 3] = 255;
            }
        }
    }

    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_CUBE;
    Info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    Info.width = S;
    Info.height = S;
    Info.layer_count_or_depth = 6;
    Info.num_levels = 1;
    SDL_GPUTexture *pTex = SDL_CreateGPUTexture(pDevice, &Info);
    if (!pTex) {
        free(pPixels);
        return 0;
    }

    SDL_GPUTransferBufferCreateInfo TbInfo;
    SDL_zero(TbInfo);
    TbInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TbInfo.size = lTotal;
    SDL_GPUTransferBuffer *pTb = SDL_CreateGPUTransferBuffer(pDevice, &TbInfo);
    if (!pTb) {
        free(pPixels);
        SDL_ReleaseGPUTexture(pDevice, pTex);
        return 0;
    }
    void *pMap = SDL_MapGPUTransferBuffer(pDevice, pTb, false);
    if (pMap) {
        memcpy(pMap, pPixels, lTotal);
        SDL_UnmapGPUTransferBuffer(pDevice, pTb);
    }
    free(pPixels);

    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCmd);
    for (uint32 face = 0; face != 6; face++) {
        SDL_GPUTextureTransferInfo Src;
        SDL_zero(Src);
        Src.transfer_buffer = pTb;
        Src.offset = face * lFaceBytes;
        SDL_GPUTextureRegion Dst;
        SDL_zero(Dst);
        Dst.texture = pTex;
        Dst.layer = face;
        Dst.w = S;
        Dst.h = S;
        Dst.d = 1;
        SDL_UploadToGPUTexture(pCopy, &Src, &Dst, false);
    }
    SDL_EndGPUCopyPass(pCopy);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTb);
    return pTex;
}

static SDL_GPUBuffer *UploadBuffer(SDL_GPUDevice *pDevice, SDL_GPUCommandBuffer *pCmd, SDL_GPUBufferUsageFlags Usage,
    const void *pData, uint32 lSize)
{
    SDL_GPUBufferCreateInfo Info;
    SDL_zero(Info);
    Info.usage = Usage;
    Info.size = lSize;
    SDL_GPUBuffer *pBuf = SDL_CreateGPUBuffer(pDevice, &Info);
    if (!pBuf)
        return 0;
    SDL_GPUTransferBufferCreateInfo TbInfo;
    SDL_zero(TbInfo);
    TbInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TbInfo.size = lSize;
    SDL_GPUTransferBuffer *pTb = SDL_CreateGPUTransferBuffer(pDevice, &TbInfo);
    if (!pTb) {
        SDL_ReleaseGPUBuffer(pDevice, pBuf);
        return 0;
    }
    void *pMap = SDL_MapGPUTransferBuffer(pDevice, pTb, false);
    if (pMap) {
        memcpy(pMap, pData, lSize);
        SDL_UnmapGPUTransferBuffer(pDevice, pTb);
    }
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCmd);
    SDL_GPUTransferBufferLocation Src = { pTb, 0 };
    SDL_GPUBufferRegion Dst = { pBuf, 0, lSize };
    SDL_UploadToGPUBuffer(pCopy, &Src, &Dst, false);
    SDL_EndGPUCopyPass(pCopy);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTb);
    return pBuf;
}

static int32 FindTextureSlot(const SCpuModelData &Data, uint16 usTexId)
{
    if (!usTexId)
        return -1;
    for (uint32 i = 0; i != Data.lNrTextures; i++) {
        if (Data.aTextures[i].usTexId == usTexId)
            return static_cast<int32>(i);
    }
    return -1;
}

static void AnalyseModel(const SCpuModelData &Data);

// Uploads a CPU model into pMesh with pCmd. False, with pMesh released,
// when its buffers could not be made.
static bool UploadMesh(SDL_GPUCommandBuffer *pCmd, const SCpuModelData &Data, SGpuMesh *pMesh)
{
    pMesh->pVertexBuffer = UploadBuffer(s_Model.pDevice, pCmd, SDL_GPU_BUFFERUSAGE_VERTEX,
        Data.pVertices, Data.lNrVertices * static_cast<uint32>(sizeof(SDrawPcMaterialVertexSDL)));
    pMesh->pIndexBuffer = UploadBuffer(s_Model.pDevice, pCmd, SDL_GPU_BUFFERUSAGE_INDEX,
        Data.pIndices, Data.lNrIndices * static_cast<uint32>(sizeof(uint16)));
    pMesh->lNrTextures = Data.lNrTextures;
    for (uint32 i = 0; i != Data.lNrTextures; i++) {
        const SCpuTexture &T = Data.aTextures[i];
        pMesh->apTextures[i] = Upload2DTexture(s_Model.pDevice, pCmd, T.lWidth, T.lHeight, T.lMipCount, T.aMips, T.pPixels, T.lPixelBytes);
    }
    if (!pMesh->pVertexBuffer || !pMesh->pIndexBuffer) {
        ReleaseMesh(pMesh);
        return false;
    }
    pMesh->lNrSubMeshes = Data.lNrSubMeshes;
    for (uint32 i = 0; i != Data.lNrSubMeshes; i++) {
        const SCpuSubMesh &Src = Data.aSubMeshes[i];
        SGpuSubMesh &Dst = pMesh->aSubMeshes[i];
        Dst.lFirstIndex = Src.lFirstIndex;
        Dst.lNrIndices = Src.lNrIndices;
        Dst.lBaseVertex = Src.lBaseVertex;
        Dst.sBone = Src.sBone;
        Dst.lDiffuseTex = FindTextureSlot(Data, Src.usDiffuseId);
        Dst.lNormalTex = FindTextureSlot(Data, Src.usNormalId);
        Dst.lSpecTex = FindTextureSlot(Data, Src.usSpecId);
        Dst.lReflMaskTex = FindTextureSlot(Data, Src.usReflMaskId);
        Dst.bHasNormal = Src.bHasNormal && Dst.lNormalTex >= 0;
        Dst.bHasSpec = Src.bHasSpec;
        Dst.bHasRefl = Src.bHasRefl;
        memcpy(Dst.vDiffuseColor, Src.vDiffuseColor, sizeof(Dst.vDiffuseColor));
        memcpy(Dst.vSpecColor, Src.vSpecColor, sizeof(Dst.vSpecColor));
        Dst.fSpecPower = Src.fSpecPower;
        Dst.fSpecLevel = Src.fSpecLevel;
        memcpy(Dst.vReflColor, Src.vReflColor, sizeof(Dst.vReflColor));
        Dst.fReflLevel = Src.fReflLevel;
        memcpy(Dst.vBumpScale, Src.vBumpScale, sizeof(Dst.vBumpScale));
    }
    return true;
}

static void UploadCpuModelToGpu(const SCpuModelData &Data)
{
    ReleaseModelGpuResources();
    if (!Data.bOk || !s_Model.pDevice || !s_Model.pPipeline)
        return;
    SDL_GPUCommandBuffer *pCmd = SDL_AcquireGPUCommandBuffer(s_Model.pDevice);
    if (!pCmd)
        return;
    const bool bOk = UploadMesh(pCmd, Data, &s_Model.Mesh);
    SDL_SubmitGPUCommandBuffer(pCmd);
    if (!bOk)
        return;
    s_Model.fRadius = Data.fRadius;
    AnalyseModel(Data);
    s_Model.fAngle = 0.62f;
    s_Model.fTime = 0.0f;
    s_Model.bGpuReady = true;
}

static void UploadArmoury(const SLoadJob *pJob);

static void PollWorker()
{
    if (!s_Model.pWorker)
        return;
    if (!SDL_GetAtomicInt(&s_Model.lWorkerDone))
        return;
    SDL_WaitThread(s_Model.pWorker, 0);
    s_Model.pWorker = 0;
    if (s_Model.pJob) {
        if (s_Model.pJob->Result.bOk)
            UploadCpuModelToGpu(s_Model.pJob->Result);
        UploadArmoury(s_Model.pJob);
        FreeLoadJob(s_Model.pJob);
        s_Model.pJob = 0;
    }
}

static void WaitAndClearWorker()
{
    if (s_Model.pWorker) {
        SDL_WaitThread(s_Model.pWorker, 0);
        s_Model.pWorker = 0;
    }
    FreeLoadJob(s_Model.pJob);
    s_Model.pJob = 0;
    SDL_SetAtomicInt(&s_Model.lWorkerDone, 0);
}

// ---------------------------------------------------------------------------
// 4x4 row-major matrix math (matching pcmaterial.hlsl mul(v, M))

static void Mat4Identity(float m[16])
{
    memset(m, 0, 16 * sizeof(float));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

static void Mat4Mul(const float a[16], const float b[16], float out[16])
{
    float r[16];
    for (int i = 0; i != 4; i++) {
        for (int j = 0; j != 4; j++) {
            r[i * 4 + j] = a[i * 4 + 0] * b[0 * 4 + j] + a[i * 4 + 1] * b[1 * 4 + j] +
                a[i * 4 + 2] * b[2 * 4 + j] + a[i * 4 + 3] * b[3 * 4 + j];
        }
    }
    memcpy(out, r, sizeof(r));
}

static void Mat4RotX(float a, float m[16])
{
    Mat4Identity(m);
    const float c = cosf(a), s = sinf(a);
    m[5] = c;
    m[6] = s;
    m[9] = -s;
    m[10] = c;
}

static void Mat4RotY(float a, float m[16])
{
    Mat4Identity(m);
    const float c = cosf(a), s = sinf(a);
    m[0] = c;
    m[2] = -s;
    m[8] = s;
    m[10] = c;
}

static void Mat4RotZ(float a, float m[16])
{
    Mat4Identity(m);
    const float c = cosf(a), s = sinf(a);
    m[0] = c;
    m[1] = s;
    m[4] = -s;
    m[5] = c;
}

static void Mat4Translate(float tx, float ty, float tz, float m[16])
{
    Mat4Identity(m);
    m[12] = tx;
    m[13] = ty;
    m[14] = tz;
}

static void Mat4PerspectiveRH(float fFovY, float fAspect, float fNear, float fFar, float fShiftX, float fShiftY, float m[16])
{
    memset(m, 0, 16 * sizeof(float));
    const float fy = 1.0f / tanf(fFovY * 0.5f);
    const float fx = fy / fAspect;
    m[0] = fx;
    m[5] = fy;
    // Row 2 contributes z_view * m[8..11]; since w_clip = -z_view, m[8] = -fShiftX
    // shifts the vanishing center horizontally to NDC +fShiftX with zero distortion.
    m[8] = -fShiftX;
    m[9] = -fShiftY;
    m[10] = fFar / (fNear - fFar);
    m[11] = -1.0f;
    m[14] = (fNear * fFar) / (fNear - fFar);
}

struct SModelTri {
    float vNormal[3];
    float fPlane;
    float vCentroid[3];
    float vMin[3];
    float vMax[3];
    const float *apCorners[3];
    uint32 lSubMesh;
};

static void Sub3(const float *a, const float *b, float *out)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// Whether P, on the triangle's plane, lies within it.
static bool InTriangle(const SModelTri &T, const float *p)
{
    float e0[3], e1[3], e2[3];
    Sub3(T.apCorners[1], T.apCorners[0], e0);
    Sub3(T.apCorners[2], T.apCorners[0], e1);
    Sub3(p, T.apCorners[0], e2);
    const float d00 = Dot3(e0, e0), d01 = Dot3(e0, e1), d11 = Dot3(e1, e1);
    const float d20 = Dot3(e2, e0), d21 = Dot3(e2, e1);
    const float fDenom = d00 * d11 - d01 * d01;
    if (fDenom <= 0.0f)
        return false;
    const float u = (d11 * d20 - d01 * d21) / fDenom;
    const float v = (d00 * d21 - d01 * d20) / fDenom;
    return u >= 0.0f && v >= 0.0f && u + v <= 1.0f;
}

// Fits the camera to the model and finds its overlays.
static void AnalyseModel(const SCpuModelData &Data)
{
    // The fit: the turn about the vertical keeps each vertex's height and
    // takes it round the axis at its distance r from it, so the vertex stands
    // highest or lowest in the picture where it comes nearest the camera, at
    // the camera's distance less r.
    float mRotZ[16], mRotX[16], mTilt[16];
    Mat4RotZ(MODEL_TILT_Z, mRotZ);
    Mat4RotX(MODEL_TILT_X, mRotX);
    Mat4Mul(mRotZ, mRotX, mTilt);
    const float fy = 1.0f / tanf(MODEL_FOV_Y * 0.5f);
    const float fTop = 1.0f - MODEL_EDGE_MARGIN - MODEL_SHIFT_Y;
    const float fBottom = 1.0f - MODEL_EDGE_MARGIN + MODEL_SHIFT_Y;
    float fFit = 0.0f;
    float fSpin = 0.0f;
    for (uint32 v = 0; v != Data.lNrVertices; v++) {
        const float *p = Data.pVertices[v].Position;
        float q[3];
        for (int j = 0; j != 3; j++)
            q[j] = p[0] * mTilt[j] + p[1] * mTilt[4 + j] + p[2] * mTilt[8 + j];
        const float r = sqrtf(q[0] * q[0] + q[2] * q[2]);
        const float fNeed = r + fy * (q[1] > 0.0f ? q[1] / fTop : -q[1] / fBottom);
        fFit = SDL_max(fFit, fNeed);
        fSpin = SDL_max(fSpin, r);
    }
    s_Model.fFitDistY = fFit;
    s_Model.fSpinRadius = fSpin;

    // The overlays: a submesh with faces on a larger submesh's faces (the rear
    // sight with its dots sits on the slide's own sight). Both write the same
    // depths, so which shows flickered pixel by pixel as the guns turned.
    const uint32 lNrTris = Data.lNrIndices / 3;
    SModelTri *pTris = static_cast<SModelTri *>(malloc(SDL_max(lNrTris, 1u) * sizeof(SModelTri)));
    if (!pTris)
        return;
    uint32 aTris[MODEL_MAX_SUBMESHES] = {};
    uint32 lTri = 0;
    for (uint32 s = 0; s != Data.lNrSubMeshes; s++) {
        const SCpuSubMesh &Sub = Data.aSubMeshes[s];
        for (uint32 i = 0; i + 2 < Sub.lNrIndices; i += 3) {
            SModelTri &T = pTris[lTri];
            for (int k = 0; k != 3; k++)
                T.apCorners[k] = Data.pVertices[Data.pIndices[Sub.lFirstIndex + i + k]].Position;
            float e0[3], e1[3];
            Sub3(T.apCorners[1], T.apCorners[0], e0);
            Sub3(T.apCorners[2], T.apCorners[0], e1);
            T.vNormal[0] = e0[1] * e1[2] - e0[2] * e1[1];
            T.vNormal[1] = e0[2] * e1[0] - e0[0] * e1[2];
            T.vNormal[2] = e0[0] * e1[1] - e0[1] * e1[0];
            const float fLen = sqrtf(Dot3(T.vNormal, T.vNormal));
            if (fLen < 1e-12f)
                continue;
            for (int k = 0; k != 3; k++) {
                T.vNormal[k] /= fLen;
                T.vCentroid[k] = (T.apCorners[0][k] + T.apCorners[1][k] + T.apCorners[2][k]) / 3.0f;
                T.vMin[k] = SDL_min(SDL_min(T.apCorners[0][k], T.apCorners[1][k]), T.apCorners[2][k]);
                T.vMax[k] = SDL_max(SDL_max(T.apCorners[0][k], T.apCorners[1][k]), T.apCorners[2][k]);
            }
            T.fPlane = Dot3(T.vNormal, T.apCorners[0]);
            T.lSubMesh = s;
            aTris[s]++;
            lTri++;
        }
    }
    const float fEps = Data.fRadius * 1e-3f;
    for (uint32 s = 0; s != Data.lNrSubMeshes; s++)
        s_Model.Mesh.aSubMeshes[s].bOverlay = false;
    for (uint32 a = 0; a != lTri; a++) {
        const SModelTri &A = pTris[a];
        if (s_Model.Mesh.aSubMeshes[A.lSubMesh].bOverlay)
            continue;
        for (uint32 b = 0; b != lTri; b++) {
            const SModelTri &B = pTris[b];
            if (B.lSubMesh == A.lSubMesh)
                continue;
            // The smaller submesh is the overlay; of two the same, the later.
            if (aTris[B.lSubMesh] < aTris[A.lSubMesh] || (aTris[B.lSubMesh] == aTris[A.lSubMesh] && B.lSubMesh > A.lSubMesh))
                continue;
            const float *c = A.vCentroid;
            bool bOutside = false;
            for (int k = 0; k != 3; k++)
                bOutside = bOutside || c[k] < B.vMin[k] - fEps || c[k] > B.vMax[k] + fEps;
            if (bOutside)
                continue;
            if (SDL_fabsf(Dot3(A.vNormal, B.vNormal)) < 0.999f || SDL_fabsf(Dot3(B.vNormal, c) - B.fPlane) > fEps)
                continue;
            if (InTriangle(B, c)) {
                s_Model.Mesh.aSubMeshes[A.lSubMesh].bOverlay = true;
                SDL_Log("launcher model: submesh %u lies on submesh %u; drawn over it", A.lSubMesh, B.lSubMesh);
                break;
            }
        }
    }
    free(pTris);
    SDL_Log("launcher model: camera at least %.2f radii away to keep the picture's height", fFit / SDL_max(Data.fRadius, 1e-3f));
}

static void ReleaseRenderTargets()
{
    if (!s_Model.pDevice)
        return;
    if (s_Model.pMsaaTarget) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pMsaaTarget);
        s_Model.pMsaaTarget = 0;
    }
    if (s_Model.pMsaaDepth) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pMsaaDepth);
        s_Model.pMsaaDepth = 0;
    }
    if (s_Model.pSceneColor) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pSceneColor);
        s_Model.pSceneColor = 0;
    }
    if (s_Model.pDepthSample) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pDepthSample);
        s_Model.pDepthSample = 0;
    }
    if (s_Model.pDofTemp) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pDofTemp);
        s_Model.pDofTemp = 0;
    }
    if (s_Model.pDofTiles) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pDofTiles);
        s_Model.pDofTiles = 0;
    }
    if (s_Model.pDofReach) {
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pDofReach);
        s_Model.pDofReach = 0;
    }
    s_Model.lTargetW = 0;
    s_Model.lTargetH = 0;
}

static bool EnsureRenderTargets(uint32 lWidth, uint32 lHeight)
{
    if (s_Model.pMsaaDepth && s_Model.lTargetW == lWidth && s_Model.lTargetH == lHeight)
        return true;
    ReleaseRenderTargets();

    const bool bNeedMsaa = s_Model.SampleCount > SDL_GPU_SAMPLECOUNT_1;
    if (bNeedMsaa) {
        SDL_GPUTextureCreateInfo MsaaInfo;
        SDL_zero(MsaaInfo);
        MsaaInfo.type = SDL_GPU_TEXTURETYPE_2D;
        MsaaInfo.format = s_Model.SwapchainFormat;
        MsaaInfo.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
        MsaaInfo.width = lWidth;
        MsaaInfo.height = lHeight;
        MsaaInfo.layer_count_or_depth = 1;
        MsaaInfo.num_levels = 1;
        MsaaInfo.sample_count = s_Model.SampleCount;
        s_Model.pMsaaTarget = SDL_CreateGPUTexture(s_Model.pDevice, &MsaaInfo);
        if (!s_Model.pMsaaTarget)
            return false;
    }

    SDL_GPUTextureCreateInfo DepthInfo;
    SDL_zero(DepthInfo);
    DepthInfo.type = SDL_GPU_TEXTURETYPE_2D;
    DepthInfo.format = s_Model.DepthFormat;
    DepthInfo.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    DepthInfo.width = lWidth;
    DepthInfo.height = lHeight;
    DepthInfo.layer_count_or_depth = 1;
    DepthInfo.num_levels = 1;
    DepthInfo.sample_count = s_Model.SampleCount;
    s_Model.pMsaaDepth = SDL_CreateGPUTexture(s_Model.pDevice, &DepthInfo);
    if (!s_Model.pMsaaDepth)
        return false;

    if (s_Model.bDofSupported) {
        SDL_GPUTextureCreateInfo ColorInfo;
        SDL_zero(ColorInfo);
        ColorInfo.type = SDL_GPU_TEXTURETYPE_2D;
        ColorInfo.format = s_Model.SwapchainFormat;
        ColorInfo.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
        ColorInfo.width = lWidth;
        ColorInfo.height = lHeight;
        ColorInfo.layer_count_or_depth = 1;
        ColorInfo.num_levels = 1;
        s_Model.pSceneColor = SDL_CreateGPUTexture(s_Model.pDevice, &ColorInfo);
        s_Model.pDofTemp = SDL_CreateGPUTexture(s_Model.pDevice, &ColorInfo);

        SDL_GPUTextureCreateInfo SampleDepthInfo;
        SDL_zero(SampleDepthInfo);
        SampleDepthInfo.type = SDL_GPU_TEXTURETYPE_2D;
        SampleDepthInfo.format = s_Model.DepthFormat;
        SampleDepthInfo.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
        SampleDepthInfo.width = lWidth;
        SampleDepthInfo.height = lHeight;
        SampleDepthInfo.layer_count_or_depth = 1;
        SampleDepthInfo.num_levels = 1;
        s_Model.pDepthSample = SDL_CreateGPUTexture(s_Model.pDevice, &SampleDepthInfo);

        SDL_GPUTextureCreateInfo TileInfo;
        SDL_zero(TileInfo);
        TileInfo.type = SDL_GPU_TEXTURETYPE_2D;
        TileInfo.format = SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT;
        TileInfo.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
        TileInfo.width = (lWidth + DOF_TILE - 1) / DOF_TILE;
        TileInfo.height = (lHeight + DOF_TILE - 1) / DOF_TILE;
        TileInfo.layer_count_or_depth = 1;
        TileInfo.num_levels = 1;
        s_Model.pDofTiles = SDL_CreateGPUTexture(s_Model.pDevice, &TileInfo);
        s_Model.pDofReach = SDL_CreateGPUTexture(s_Model.pDevice, &TileInfo);
    }

    s_Model.lTargetW = lWidth;
    s_Model.lTargetH = lHeight;
    return true;
}

static SDL_GPUGraphicsPipeline *CreateFullscreenPipeline(SDL_GPUDevice *pDevice, const char *pszShaderName, SDL_GPUTextureFormat Format)
{
    const SShaderBlobSDL *pBlob = ShaderBlobSDL(pszShaderName);
    if (!pBlob)
        return 0;
    SDL_GPUShader *pVs = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
    SDL_GPUShader *pFs = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
    if (!pVs || !pFs) {
        if (pVs)
            SDL_ReleaseGPUShader(pDevice, pVs);
        if (pFs)
            SDL_ReleaseGPUShader(pDevice, pFs);
        return 0;
    }
    SDL_GPUColorTargetDescription ColorDesc;
    SDL_zero(ColorDesc);
    ColorDesc.format = Format;
    ColorDesc.blend_state.enable_color_write_mask = true;
    ColorDesc.blend_state.color_write_mask = 0xF;

    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = pVs;
    Info.fragment_shader = pFs;
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &ColorDesc;
    Info.target_info.num_color_targets = 1;
    SDL_GPUGraphicsPipeline *pPipe = SDL_CreateGPUGraphicsPipeline(pDevice, &Info);
    SDL_ReleaseGPUShader(pDevice, pVs);
    SDL_ReleaseGPUShader(pDevice, pFs);
    return pPipe;
}

// LauncherModelSetBackground's colour.
SDL_FColor s_Background = { 0.953f, 0.949f, 0.933f, 1.0f };

// A DoF pass over Scissor of the lW x lH target. bClear clears the rest of it
// to the background colour first (the finish pass, into the picture). The
// fragment shader reads pSrc, pDepth and, when given, pTiles (enhance.hlsl).
static void DrawDofPass(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget, SDL_GPUGraphicsPipeline *pPipe,
    uint32 lW, uint32 lH, SDL_GPUTexture *pSrc, SDL_GPUTexture *pDepth, SDL_GPUTexture *pTiles,
    const SEnhanceUniformsSDL &U, const SDL_Rect &Scissor, bool bClear)
{
    SDL_GPUColorTargetInfo ColorTarget;
    SDL_zero(ColorTarget);
    ColorTarget.texture = pTarget;
    ColorTarget.load_op = bClear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_DONT_CARE;
    ColorTarget.clear_color = s_Background;
    ColorTarget.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &ColorTarget, 1, 0);
    if (!pPass)
        return;
    SDL_GPUViewport Vp = { 0.0f, 0.0f, static_cast<float>(lW), static_cast<float>(lH), 0.0f, 1.0f };
    SDL_SetGPUViewport(pPass, &Vp);
    SDL_SetGPUScissor(pPass, &Scissor);
    SDL_BindGPUGraphicsPipeline(pPass, pPipe);
    SDL_PushGPUFragmentUniformData(pCommands, 0, &U, sizeof(U));
    SDL_GPUTextureSamplerBinding aSamp[3] = {
        { pSrc ? pSrc : s_Model.pWhiteTex, s_Model.pClampSampler },
        { pDepth ? pDepth : s_Model.pWhiteTex, s_Model.pPointSampler },
        { pTiles, s_Model.pPointSampler }
    };
    SDL_BindGPUFragmentSamplers(pPass, 0, aSamp, pTiles ? 3 : 2);
    SDL_DrawGPUPrimitives(pPass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pPass);
}

// The submeshes with pPipe, then the overlays with pOverlayPipe.
static void DrawModelSubmeshes(SDL_GPUCommandBuffer *pCommands, SDL_GPURenderPass *pPass, SDL_GPUGraphicsPipeline *pPipe,
    SDL_GPUGraphicsPipeline *pOverlayPipe, uint32 lWidth, uint32 lHeight, const float mModel[16], const float mMVP[16], float fDist,
    const SGpuMesh &Mesh, uint32 lFirstSub, uint32 lNrSubs, uint64 lBones = ~0ull)
{
    SDL_GPUViewport Viewport = { 0.0f, 0.0f, static_cast<float>(lWidth), static_cast<float>(lHeight), 0.0f, 1.0f };
    SDL_SetGPUViewport(pPass, &Viewport);
    SDL_BindGPUGraphicsPipeline(pPass, pPipe);
    if (!pOverlayPipe)
        pOverlayPipe = pPipe;

    SDL_GPUBufferBinding VbBind = { Mesh.pVertexBuffer, 0 };
    SDL_BindGPUVertexBuffers(pPass, 0, &VbBind, 1);
    SDL_GPUBufferBinding IbBind = { Mesh.pIndexBuffer, 0 };
    SDL_BindGPUIndexBuffer(pPass, &IbBind, SDL_GPU_INDEXELEMENTSIZE_16BIT);

    SDrawUniformsSDL VertU;
    SDL_zero(VertU);
    memcpy(VertU.ObjectToClip, mMVP, sizeof(float) * 16);
    VertU.ClipPlane[3] = 1.0f;
    memcpy(&VertU.Material[0][0], mModel, sizeof(float) * 16);
    VertU.Material[4][0] = 0.0f;
    VertU.Material[4][1] = 0.0f;
    VertU.Material[4][2] = fDist;
    VertU.Material[4][3] = 1.0f;

    for (uint32 n = 0; n != 2 * lNrSubs; n++) {
        const bool bOverlays = n >= lNrSubs;
        const SGpuSubMesh &Sub = Mesh.aSubMeshes[lFirstSub + n % lNrSubs];
        if (n == lNrSubs)
            SDL_BindGPUGraphicsPipeline(pPass, pOverlayPipe);
        if (Sub.bOverlay != bOverlays)
            continue;
        if (Sub.sBone >= 0 && Sub.sBone < 64 && !((lBones >> Sub.sBone) & 1u))
            continue;
        VertU.ColorScale[0] = Sub.vDiffuseColor[0];
        VertU.ColorScale[1] = Sub.vDiffuseColor[1];
        VertU.ColorScale[2] = Sub.vDiffuseColor[2];
        VertU.ColorScale[3] = 1.0f;

        SFragmentUniformsSDL FragU;
        SDL_zero(FragU);
        FragU.Modulate[0] = Sub.lDiffuseTex >= 0 ? 1.0f : 0.0f;
        FragU.Material[0][0] = Sub.vSpecColor[0];
        FragU.Material[0][1] = Sub.vSpecColor[1];
        FragU.Material[0][2] = Sub.vSpecColor[2];
        FragU.Material[0][3] = Sub.fSpecPower;
        FragU.Material[1][0] = Sub.vReflColor[0];
        FragU.Material[1][1] = Sub.vReflColor[1];
        FragU.Material[1][2] = Sub.vReflColor[2];
        FragU.Material[1][3] = Sub.fReflLevel;
        FragU.Material[3][0] = Sub.vBumpScale[0];
        FragU.Material[3][1] = Sub.vBumpScale[1];
        FragU.Material[5][0] = Sub.bHasNormal ? 1.0f : 0.0f;
        FragU.Material[5][1] = Sub.bHasSpec ? 1.0f : 0.0f;
        FragU.Material[5][2] = Sub.bHasRefl ? 1.0f : 0.0f;
        FragU.Material[5][3] = 0.0f;
        FragU.Material[6][3] = Sub.fSpecLevel;
        FragU.Material[7][1] = 1.0f;
        FragU.Material[7][2] = 0.28f;
        FragU.Material[7][3] = 1.0f;
        FragU.Material[8][0] = 1.0f;
        FragU.Material[8][1] = 0.99f;
        FragU.Material[8][2] = 0.97f;
        FragU.Material[8][3] = 3.0f;

        SDL_PushGPUVertexUniformData(pCommands, 0, &VertU, offsetof(SDrawUniformsSDL, ObjectToWorld));
        SDL_PushGPUFragmentUniformData(pCommands, 0, &FragU, sizeof(FragU));

        SDL_GPUTexture *pDiff = (Sub.lDiffuseTex >= 0 && Mesh.apTextures[Sub.lDiffuseTex]) ? Mesh.apTextures[Sub.lDiffuseTex] : s_Model.pWhiteTex;
        SDL_GPUTexture *pNorm = (Sub.bHasNormal && Sub.lNormalTex >= 0 && Mesh.apTextures[Sub.lNormalTex]) ? Mesh.apTextures[Sub.lNormalTex] : s_Model.pFlatNormalTex;
        SDL_GPUTexture *pSpec = (Sub.lSpecTex >= 0 && Mesh.apTextures[Sub.lSpecTex]) ? Mesh.apTextures[Sub.lSpecTex] : s_Model.pDefaultSpecTex;
        SDL_GPUTexture *pReflMask = (Sub.lReflMaskTex >= 0 && Mesh.apTextures[Sub.lReflMaskTex]) ? Mesh.apTextures[Sub.lReflMaskTex] : pSpec;

        SDL_GPUTextureSamplerBinding aBindings[9] = {
            { pDiff, s_Model.pSampler },
            { pNorm, s_Model.pSampler },
            { pSpec, s_Model.pSampler },
            { s_Model.pStudioCubeTex, s_Model.pClampSampler },
            { pReflMask, s_Model.pSampler },
            { s_Model.pFallOffTex, s_Model.pClampSampler },
            { s_Model.pWhiteTex, s_Model.pSampler },
            { s_Model.pWhiteTex, s_Model.pSampler },
            { s_Model.pFlatNormalTex, s_Model.pSampler }
        };
        SDL_BindGPUFragmentSamplers(pPass, 0, aBindings, 9);
        SDL_DrawGPUIndexedPrimitives(pPass, Sub.lNrIndices, 1, Sub.lFirstIndex, Sub.lBaseVertex, 0);
    }
}

static void Mat4OrthoRH(float fHalfW, float fHalfH, float fNear, float fFar, float m[16])
{
    memset(m, 0, 16 * sizeof(float));
    m[0] = 1.0f / fHalfW;
    m[5] = 1.0f / fHalfH;
    m[10] = 1.0f / (fNear - fFar);
    m[14] = fNear / (fNear - fFar);
    m[15] = 1.0f;
}

// The pictures' pose: a three-quarter view from a little above, turning
// about the vertical while turning.
static const float PICTURE_YAW = -0.50f;
static const float PICTURE_PITCH = 0.10f;
static const float PICTURE_TURN_SPEED = 0.70f;

// How far a weapon with lBones shown reaches from its centre along each axis.
static void BonesReach(const SArmouryWeapon &W, uint64 lBones, float vReach[3])
{
    for (int k = 0; k != 3; k++)
        vReach[k] = W.aBoneReach[ARMOURY_MAX_BONES][k];
    for (uint32 b = 0; b != ARMOURY_MAX_BONES; b++) {
        if ((lBones >> b) & 1u) {
            for (int k = 0; k != 3; k++)
                vReach[k] = SDL_max(vReach[k], W.aBoneReach[b][k]);
        }
    }
}

// How far a weapon with lBones shown reaches in its picture at any turn:
// across, its reach in any direction about the vertical; up and down, its
// height and depth tilted.
static void PictureHalfSize(const SArmouryWeapon &W, uint64 lBones, float *pfHalfW, float *pfHalfH, float *pfRadius)
{
    float v[3];
    BonesReach(W, lBones, v);
    const float r = sqrtf(v[0] * v[0] + v[2] * v[2]);
    *pfHalfW = r * 1.03f;
    *pfHalfH = (v[1] * cosf(PICTURE_PITCH) + r * sinf(PICTURE_PITCH)) * 1.03f;
    *pfRadius = SDL_max(sqrtf(r * r + v[1] * v[1]), 1e-3f);
}

// Draws one picture into its texture with pCmd.
static void DrawWeaponPicture(SDL_GPUCommandBuffer *pCmd, SWeaponPicture *pPicture)
{
    const SArmouryWeapon &W = s_Model.aArmoury[pPicture->lWeapon];
    float fHalfW, fHalfH, fRadius;
    PictureHalfSize(W, pPicture->lBones, &fHalfW, &fHalfH, &fRadius);
    if (!pPicture->pTexture) {
        pPicture->lWidth = PORTRAIT_WIDTH;
        pPicture->lHeight = SDL_max(static_cast<uint32>(static_cast<float>(PORTRAIT_WIDTH) * fHalfH / fHalfW) & ~1u, 32u);
        SDL_GPUTextureCreateInfo Info;
        SDL_zero(Info);
        Info.type = SDL_GPU_TEXTURETYPE_2D;
        Info.format = s_Model.SwapchainFormat;
        Info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
        Info.width = pPicture->lWidth;
        Info.height = pPicture->lHeight;
        Info.layer_count_or_depth = 1;
        Info.num_levels = PORTRAIT_MIPS;
        pPicture->pTexture = SDL_CreateGPUTexture(s_Model.pDevice, &Info);
        if (!pPicture->pTexture)
            return;
    }
    const uint32 lW = pPicture->lWidth;
    const uint32 lH = pPicture->lHeight;
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = s_Model.SwapchainFormat;
    Info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    Info.width = lW;
    Info.height = lH;
    Info.layer_count_or_depth = 1;
    Info.num_levels = 1;
    Info.sample_count = s_Model.SampleCount;
    SDL_GPUTexture *pMsaa = s_Model.SampleCount > SDL_GPU_SAMPLECOUNT_1 ? SDL_CreateGPUTexture(s_Model.pDevice, &Info) : 0;
    Info.format = s_Model.DepthFormat;
    Info.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    SDL_GPUTexture *pDepth = SDL_CreateGPUTexture(s_Model.pDevice, &Info);
    if (pDepth && (pMsaa || s_Model.SampleCount == SDL_GPU_SAMPLECOUNT_1)) {
        const float fDist = fRadius * 3.0f;
        const float fYaw = PICTURE_YAW + (pPicture->bTurning ? s_Model.fPictureTime * PICTURE_TURN_SPEED : 0.0f);
        float mYaw[16], mPitch[16], mModel[16], mView[16], mProj[16], mMV[16], mMVP[16];
        Mat4RotY(fYaw, mYaw);
        Mat4RotX(PICTURE_PITCH, mPitch);
        Mat4Mul(mYaw, mPitch, mModel);
        Mat4Translate(0.0f, 0.0f, -fDist, mView);
        Mat4OrthoRH(fHalfW, fHalfW * static_cast<float>(lH) / static_cast<float>(lW), fDist - fRadius * 1.1f, fDist + fRadius * 1.1f, mProj);
        Mat4Mul(mModel, mView, mMV);
        Mat4Mul(mMV, mProj, mMVP);
        SDL_GPUColorTargetInfo Color;
        SDL_zero(Color);
        Color.texture = pMsaa ? pMsaa : pPicture->pTexture;
        Color.resolve_texture = pMsaa ? pPicture->pTexture : 0;
        Color.store_op = pMsaa ? SDL_GPU_STOREOP_RESOLVE : SDL_GPU_STOREOP_STORE;
        Color.load_op = SDL_GPU_LOADOP_CLEAR;
        SDL_GPUDepthStencilTargetInfo Depth;
        SDL_zero(Depth);
        Depth.texture = pDepth;
        Depth.clear_depth = 1.0f;
        Depth.load_op = SDL_GPU_LOADOP_CLEAR;
        Depth.store_op = SDL_GPU_STOREOP_DONT_CARE;
        Depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        Depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCmd, &Color, 1, &Depth);
        if (pPass) {
            DrawModelSubmeshes(pCmd, pPass, s_Model.pPipeline, s_Model.pOverlayPipeline, lW, lH, mModel, mMVP, fDist, s_Model.Armoury, W.lFirstSub,
                W.lNrSubs, pPicture->lBones);
            SDL_EndGPURenderPass(pPass);
            SDL_GenerateMipmapsForGPUTexture(pCmd, pPicture->pTexture);
            pPicture->bDrawn = true;
        }
    }
    if (pMsaa)
        SDL_ReleaseGPUTexture(s_Model.pDevice, pMsaa);
    if (pDepth)
        SDL_ReleaseGPUTexture(s_Model.pDevice, pDepth);
}
static void UploadArmoury(const SLoadJob *pJob)
{
    ReleaseArmoury();
    if (!pJob->Armoury.bOk || !s_Model.pDevice || !s_Model.pPipeline)
        return;
    SDL_GPUCommandBuffer *pCmd = SDL_AcquireGPUCommandBuffer(s_Model.pDevice);
    if (!pCmd)
        return;
    const bool bOk = UploadMesh(pCmd, pJob->Armoury, &s_Model.Armoury);
    SDL_SubmitGPUCommandBuffer(pCmd);
    if (!bOk)
        return;
    memcpy(s_Model.aArmoury, pJob->aArmoury, sizeof(s_Model.aArmoury));
}

} // namespace

void LauncherModelSetBackground(float r, float g, float b)
{
    s_Background.r = r;
    s_Background.g = g;
    s_Background.b = b;
    s_Background.a = 1.0f;
}

void LauncherModelInit(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat SwapchainFormat)
{
    SDL_zero(s_Model);
    s_Model.pDevice = pDevice;
    s_Model.SwapchainFormat = SwapchainFormat;
    if (!pDevice)
        return;

    // Prefer a depth format that also supports sampling for optical DoF.
    static const SDL_GPUTextureFormat s_aDepths[] = {
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREFORMAT_D24_UNORM,
        SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT,
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT,
        SDL_GPU_TEXTUREFORMAT_D16_UNORM
    };
    s_Model.DepthFormat = SDL_GPU_TEXTUREFORMAT_INVALID;
    bool bDepthSampler = false;
    for (uint32 i = 0; i != SDL_arraysize(s_aDepths); i++) {
        if (SDL_GPUTextureSupportsFormat(pDevice, s_aDepths[i], SDL_GPU_TEXTURETYPE_2D,
                SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)) {
            s_Model.DepthFormat = s_aDepths[i];
            bDepthSampler = true;
            break;
        }
    }
    if (s_Model.DepthFormat == SDL_GPU_TEXTUREFORMAT_INVALID) {
        for (uint32 i = 0; i != SDL_arraysize(s_aDepths); i++) {
            if (SDL_GPUTextureSupportsFormat(pDevice, s_aDepths[i], SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)) {
                s_Model.DepthFormat = s_aDepths[i];
                break;
            }
        }
    }
    if (s_Model.DepthFormat == SDL_GPU_TEXTUREFORMAT_INVALID)
        return;

    s_Model.SampleCount = SDL_GPU_SAMPLECOUNT_1;
    if (SDL_GPUTextureSupportsSampleCount(pDevice, SwapchainFormat, SDL_GPU_SAMPLECOUNT_4) &&
        SDL_GPUTextureSupportsSampleCount(pDevice, s_Model.DepthFormat, SDL_GPU_SAMPLECOUNT_4))
        s_Model.SampleCount = SDL_GPU_SAMPLECOUNT_4;
    else if (SDL_GPUTextureSupportsSampleCount(pDevice, SwapchainFormat, SDL_GPU_SAMPLECOUNT_2) &&
        SDL_GPUTextureSupportsSampleCount(pDevice, s_Model.DepthFormat, SDL_GPU_SAMPLECOUNT_2))
        s_Model.SampleCount = SDL_GPU_SAMPLECOUNT_2;

    const SShaderBlobSDL *pBlob = ShaderBlobSDL("pcmaterial");
    if (!pBlob)
        return;
    SDL_GPUShader *pVs = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
    SDL_GPUShader *pFs = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
    if (!pVs || !pFs) {
        if (pVs)
            SDL_ReleaseGPUShader(pDevice, pVs);
        if (pFs)
            SDL_ReleaseGPUShader(pDevice, pFs);
        return;
    }

    SDL_GPUVertexBufferDescription VbDesc;
    SDL_zero(VbDesc);
    VbDesc.pitch = sizeof(SDrawPcMaterialVertexSDL);
    VbDesc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;

    SDL_GPUVertexAttribute Attrs[9];
    SDL_zero(Attrs);
    Attrs[0] = { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(SDrawPcMaterialVertexSDL, Position) };
    Attrs[1] = { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(SDrawPcMaterialVertexSDL, UV) };
    Attrs[2] = { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawPcMaterialVertexSDL, Color) };
    Attrs[3] = { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Tangent) };
    Attrs[4] = { 4, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Binormal) };
    Attrs[5] = { 5, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Normal) };
    Attrs[6] = { 6, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, LightDir) };
    Attrs[7] = { 7, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawPcMaterialVertexSDL, Ambient) };
    Attrs[8] = { 8, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawPcMaterialVertexSDL, LightColor) };

    SDL_GPUColorTargetDescription ColorDesc;
    SDL_zero(ColorDesc);
    ColorDesc.format = SwapchainFormat;
    ColorDesc.blend_state.enable_blend = false;
    ColorDesc.blend_state.color_write_mask = 0xF;

    SDL_GPUGraphicsPipelineCreateInfo PipeInfo;
    SDL_zero(PipeInfo);
    PipeInfo.vertex_shader = pVs;
    PipeInfo.fragment_shader = pFs;
    PipeInfo.vertex_input_state.vertex_buffer_descriptions = &VbDesc;
    PipeInfo.vertex_input_state.num_vertex_buffers = 1;
    PipeInfo.vertex_input_state.vertex_attributes = Attrs;
    PipeInfo.vertex_input_state.num_vertex_attributes = 9;
    PipeInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    PipeInfo.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    PipeInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    PipeInfo.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
    PipeInfo.multisample_state.sample_count = s_Model.SampleCount;
    PipeInfo.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    PipeInfo.depth_stencil_state.enable_depth_test = true;
    PipeInfo.depth_stencil_state.enable_depth_write = true;
    PipeInfo.target_info.color_target_descriptions = &ColorDesc;
    PipeInfo.target_info.num_color_targets = 1;
    PipeInfo.target_info.depth_stencil_format = s_Model.DepthFormat;
    PipeInfo.target_info.has_depth_stencil_target = true;
    s_Model.pPipeline = SDL_CreateGPUGraphicsPipeline(pDevice, &PipeInfo);
    // The overlays' (SGpuSubMesh::bOverlay): their depth pulled a little
    // towards the camera, so they win over the faces they lie on.
    PipeInfo.rasterizer_state.enable_depth_bias = true;
    PipeInfo.rasterizer_state.depth_bias_constant_factor = -8.0f;
    PipeInfo.rasterizer_state.depth_bias_slope_factor = -1.5f;
    s_Model.pOverlayPipeline = SDL_CreateGPUGraphicsPipeline(pDevice, &PipeInfo);
    PipeInfo.rasterizer_state.enable_depth_bias = false;
    PipeInfo.rasterizer_state.depth_bias_constant_factor = 0.0f;
    PipeInfo.rasterizer_state.depth_bias_slope_factor = 0.0f;

    // 1x depth-only pipeline for sampling depth in the DoF postfilter pass.
    if (bDepthSampler) {
        PipeInfo.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
        ColorDesc.blend_state.enable_color_write_mask = true;
        ColorDesc.blend_state.color_write_mask = 0;
        s_Model.pDepthPipeline = SDL_CreateGPUGraphicsPipeline(pDevice, &PipeInfo);
    }

    SDL_ReleaseGPUShader(pDevice, pVs);
    SDL_ReleaseGPUShader(pDevice, pFs);
    if (!s_Model.pPipeline) {
        SDL_Log("launcher model: pipeline failed: %s", SDL_GetError());
        return;
    }

    // Full-resolution circular-aperture bokeh DoF pipelines (enhance.hlsl).
    if (bDepthSampler && s_Model.pDepthPipeline) {
        s_Model.pDofGather = CreateFullscreenPipeline(pDevice, "launcherdof", SwapchainFormat);
        s_Model.pDofFinish = CreateFullscreenPipeline(pDevice, "launcherdoffinish", SwapchainFormat);
        if (SDL_GPUTextureSupportsFormat(pDevice, SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT, SDL_GPU_TEXTURETYPE_2D,
                SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)) {
            s_Model.pDofTile = CreateFullscreenPipeline(pDevice, "launcherdoftile", SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT);
            s_Model.pDofTileReach = CreateFullscreenPipeline(pDevice, "launcherdoftilereach", SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT);
        }
        s_Model.bDofSupported = s_Model.pDofGather && s_Model.pDofFinish && s_Model.pDofTile && s_Model.pDofTileReach;
    }

    SDL_GPUSamplerCreateInfo SampInfo;
    SDL_zero(SampInfo);
    SampInfo.min_filter = SDL_GPU_FILTER_LINEAR;
    SampInfo.mag_filter = SDL_GPU_FILTER_LINEAR;
    SampInfo.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
    SampInfo.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    SampInfo.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    SampInfo.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    SampInfo.max_anisotropy = 8.0f;
    SampInfo.enable_anisotropy = true;
    s_Model.pSampler = SDL_CreateGPUSampler(pDevice, &SampInfo);

    SampInfo.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    SampInfo.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    SampInfo.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    SampInfo.enable_anisotropy = false;
    s_Model.pClampSampler = SDL_CreateGPUSampler(pDevice, &SampInfo);

    SampInfo.min_filter = SDL_GPU_FILTER_NEAREST;
    SampInfo.mag_filter = SDL_GPU_FILTER_NEAREST;
    SampInfo.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    s_Model.pPointSampler = SDL_CreateGPUSampler(pDevice, &SampInfo);

    SDL_GPUCommandBuffer *pCmd = SDL_AcquireGPUCommandBuffer(pDevice);
    if (pCmd) {
        s_Model.pWhiteTex = CreateSolidTexture(pDevice, pCmd, 255, 255, 255, 255);
        s_Model.pFlatNormalTex = CreateSolidTexture(pDevice, pCmd, 128, 128, 255, 255);
        s_Model.pDefaultSpecTex = CreateSolidTexture(pDevice, pCmd, 190, 190, 190, 255);
        s_Model.pFallOffTex = CreateFallOffTexture(pDevice, pCmd);
        s_Model.pStudioCubeTex = CreateStudioCubeTexture(pDevice, pCmd);
        SDL_SubmitGPUCommandBuffer(pCmd);
    }
}

void LauncherModelShutdown()
{
    WaitAndClearWorker();
    ReleaseModelGpuResources();
    if (!s_Model.pDevice) {
        SDL_zero(s_Model);
        return;
    }
    ReleaseRenderTargets();
    if (s_Model.pWhiteTex)
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pWhiteTex);
    if (s_Model.pFlatNormalTex)
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pFlatNormalTex);
    if (s_Model.pDefaultSpecTex)
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pDefaultSpecTex);
    if (s_Model.pFallOffTex)
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pFallOffTex);
    if (s_Model.pStudioCubeTex)
        SDL_ReleaseGPUTexture(s_Model.pDevice, s_Model.pStudioCubeTex);
    if (s_Model.pSampler)
        SDL_ReleaseGPUSampler(s_Model.pDevice, s_Model.pSampler);
    if (s_Model.pClampSampler)
        SDL_ReleaseGPUSampler(s_Model.pDevice, s_Model.pClampSampler);
    if (s_Model.pPointSampler)
        SDL_ReleaseGPUSampler(s_Model.pDevice, s_Model.pPointSampler);
    if (s_Model.pPipeline)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pPipeline);
    if (s_Model.pOverlayPipeline)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pOverlayPipeline);
    if (s_Model.pDepthPipeline)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pDepthPipeline);
    if (s_Model.pDofGather)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pDofGather);
    if (s_Model.pDofFinish)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pDofFinish);
    if (s_Model.pDofTile)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pDofTile);
    if (s_Model.pDofTileReach)
        SDL_ReleaseGPUGraphicsPipeline(s_Model.pDevice, s_Model.pDofTileReach);
    SDL_zero(s_Model);
}

void LauncherModelEnsureLoaded(const char *pszGamePath, bool bSync)
{
    if (!s_Model.pDevice || !s_Model.pPipeline)
        return;
    PollWorker();
    if (!pszGamePath || !pszGamePath[0]) {
        if (s_Model.szLoadedPath[0]) {
            WaitAndClearWorker();
            ReleaseModelGpuResources();
            s_Model.szLoadedPath[0] = 0;
        }
        return;
    }
    if (SDL_strcmp(pszGamePath, s_Model.szLoadedPath) == 0)
        return;

    WaitAndClearWorker();
    ReleaseModelGpuResources();
    SDL_strlcpy(s_Model.szLoadedPath, pszGamePath, sizeof(s_Model.szLoadedPath));

    if (!DiscOpen(pszGamePath) || !DiscIsPcInstall() || !DiscDirectory()[0]) {
        DiscClose();
        return;
    }
    SHideoutSearch Search;
    SDL_zero(Search);
    DiscListDirectory("SCENES/HIDEOUT", HideoutListCallback, &Search);
    if (!Search.szZipName[0]) {
        DiscClose();
        return;
    }

    SLoadJob *pJob = static_cast<SLoadJob *>(calloc(1, sizeof(SLoadJob)));
    if (!pJob) {
        DiscClose();
        return;
    }
    char szScenes[SETTINGS_PATH_MAX];
    char szHideout[SETTINGS_PATH_MAX];
    const bool bPrepared = PcInstallFind(DiscDirectory(), "Scenes", szScenes, sizeof(szScenes)) &&
        PcInstallFind(szScenes, "hideout", szHideout, sizeof(szHideout)) &&
        PcInstallFind(szHideout, Search.szZipName, pJob->szHostZip, sizeof(pJob->szHostZip));
    DiscClose();

    if (!bPrepared) {
        FreeLoadJob(pJob);
        return;
    }

    if (bSync) {
        RunLoadJob(pJob);
        if (pJob->Result.bOk)
            UploadCpuModelToGpu(pJob->Result);
        UploadArmoury(pJob);
        FreeLoadJob(pJob);
    } else {
        s_Model.pJob = pJob;
        SDL_SetAtomicInt(&s_Model.lWorkerDone, 0);
        s_Model.pWorker = SDL_CreateThread(LoadWorkerThread, "obm_model", pJob);
        if (!s_Model.pWorker) {
            FreeLoadJob(pJob);
            s_Model.pJob = 0;
        }
    }
}

SDL_GPUTexture *LauncherModelWeaponPicture(const char *pszModel, uint64 lUpgrades, bool bTurning, float *pfAspect, float *pfLength)
{
    PollWorker();
    int32 lWeapon = -1;
    for (uint32 w = 0; pszModel && w != ARMOURY_COUNT; w++) {
        if (s_Model.aArmoury[w].bOk && SDL_strcasecmp(pszModel, s_apszArmoury[w]) == 0)
            lWeapon = static_cast<int32>(w);
    }
    if (lWeapon < 0)
        return 0;
    // Lengths on one scale, eased so the short guns stay readable.
    float fLongest = 0.0f;
    for (uint32 w = 0; w != ARMOURY_COUNT; w++)
        fLongest = SDL_max(fLongest, s_Model.aArmoury[w].vHalf[0]);
    const SArmouryWeapon &W = s_Model.aArmoury[lWeapon];
    const uint64 lBones = WeaponBoneMask(static_cast<uint32>(lWeapon), lUpgrades);
    float fHalfW, fHalfH, fRadius;
    PictureHalfSize(W, lBones, &fHalfW, &fHalfH, &fRadius);
    *pfAspect = fHalfW / fHalfH;
    // The picture spans the weapon's reach at any turn with these parts: its
    // share of the stock length keeps the weapon itself on the shared scale,
    // and a silencer or a scope makes the picture longer, not the gun smaller.
    *pfLength = fLongest > 0.0f ? SDL_powf(W.vHalf[0] / fLongest, 0.6f) * fHalfW / SDL_max(W.vHalf[0], 1e-3f) : 1.0f;

    // The picture with these bones and this turning, or a free (or the
    // longest unused) slot for it. Until it is drawn, any drawn picture of
    // the weapon stands in.
    // Frames count from 1, so an empty slot (0) is never this frame's.
    const uint64 lNow = s_Model.lPictureFrame + 1;
    SWeaponPicture *pFound = 0;
    SWeaponPicture *pStandIn = 0;
    SWeaponPicture *pFree = 0;
    for (uint32 i = 0; i != PICTURE_SLOTS; i++) {
        SWeaponPicture &P = s_Model.aPictures[i];
        if (P.bUsed && P.lWeapon == lWeapon) {
            if (P.lBones == lBones && P.bTurning == bTurning)
                pFound = &P;
            else if (P.bDrawn && P.pTexture && (!pStandIn || P.lLastUsed > pStandIn->lLastUsed))
                pStandIn = &P;
        }
        if (!P.bUsed && !pFree)
            pFree = &P;
    }
    if (!pFound) {
        if (!pFree) {
            for (uint32 i = 0; i != PICTURE_SLOTS; i++) {
                SWeaponPicture &P = s_Model.aPictures[i];
                if (P.lLastUsed + 1 < lNow && &P != pStandIn && (!pFree || P.lLastUsed < pFree->lLastUsed))
                    pFree = &P;
            }
            if (!pFree)
                return pStandIn ? pStandIn->pTexture : 0;
            if (pFree->pTexture)
                SDL_ReleaseGPUTexture(s_Model.pDevice, pFree->pTexture);
        }
        SDL_zerop(pFree);
        pFree->bUsed = true;
        pFree->lWeapon = lWeapon;
        pFree->lBones = lBones;
        pFree->bTurning = bTurning;
        pFound = pFree;
    }
    pFound->lLastUsed = lNow;
    if (pStandIn)
        pStandIn->lLastUsed = lNow;
    if (pFound->bDrawn)
        return pFound->pTexture;
    return pStandIn ? pStandIn->pTexture : 0;
}

void LauncherModelDrawPictures(SDL_GPUCommandBuffer *pCommands, float fDeltaSeconds)
{
    if (!s_Model.pDevice || !s_Model.pPipeline || !s_Model.Armoury.pVertexBuffer) {
        s_Model.lPictureFrame++;
        return;
    }
    s_Model.fPictureTime += fDeltaSeconds;
    const uint64 lNow = s_Model.lPictureFrame + 1;
    for (uint32 i = 0; i != PICTURE_SLOTS; i++) {
        SWeaponPicture &P = s_Model.aPictures[i];
        // Pictures not shown for about five seconds give their memory back.
        if (P.bUsed && P.lLastUsed + 300 < lNow) {
            if (P.pTexture)
                SDL_ReleaseGPUTexture(s_Model.pDevice, P.pTexture);
            SDL_zero(P);
            continue;
        }
        // The ones asked for this frame that are new or turning.
        if (P.lLastUsed != lNow || (P.bDrawn && !P.bTurning) || P.lWeapon < 0 || P.lWeapon >= ARMOURY_COUNT)
            continue;
        DrawWeaponPicture(pCommands, &P);
    }
    s_Model.lPictureFrame++;
}

bool LauncherModelReady()
{
    PollWorker();
    return s_Model.bGpuReady && s_Model.pPipeline && s_Model.Mesh.pVertexBuffer && s_Model.Mesh.pIndexBuffer;
}

void LauncherModelDraw(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pColorTarget,
    uint32 lWidth, uint32 lHeight, float fDeltaSeconds, bool bIcon)
{
    if (!LauncherModelReady() || !lWidth || !lHeight)
        return;
    if (!EnsureRenderTargets(lWidth, lHeight))
        return;

    s_Model.fTime += fDeltaSeconds;
    // Calm, steady rotation with no vertical bobbing.
    s_Model.fAngle += fDeltaSeconds * 0.10f;
    // OPENBLOOD_LAUNCHER_MODEL_ANGLE: hold the turn at that many radians (captures).
    if (const char *pszAngle = SDL_getenv("OPENBLOOD_LAUNCHER_MODEL_ANGLE"))
        s_Model.fAngle = static_cast<float>(SDL_atof(pszAngle));

    float mRotZ[16], mRotX[16], mRotY[16], mTmp[16], mModel[16];
    Mat4RotZ(MODEL_TILT_Z, mRotZ);
    Mat4RotX(MODEL_TILT_X, mRotX);
    Mat4RotY(s_Model.fAngle, mRotY);
    Mat4Mul(mRotZ, mRotX, mTmp);
    Mat4Mul(mTmp, mRotY, mModel);

    // Near enough to fill the picture, but never so near that the guns leave
    // it as they turn: at 2.48 radii their muzzles and grips crossed the top,
    // bottom and right edges for part of each turn. Across, a vertex circling
    // the axis at r reaches at most fx * r / sqrt(fDist^2 - r^2) from the
    // centre.
    const float fAspect = static_cast<float>(lWidth) / static_cast<float>(lHeight);
    float fDist = s_Model.fRadius * 3.65f;
    if (!bIcon) {
        const float fx = 1.0f / (tanf(MODEL_FOV_Y * 0.5f) * fAspect);
        const float fAcross = (1.0f - MODEL_EDGE_MARGIN - MODEL_SHIFT_X) / fx;
        const float fFitX = s_Model.fSpinRadius * sqrtf(1.0f + 1.0f / (fAcross * fAcross));
        fDist = SDL_max(SDL_max(s_Model.fRadius * MODEL_DIST, s_Model.fFitDistY), fFitX);
    }
    float mView[16];
    Mat4Translate(0.0f, 0.0f, -fDist, mView);

    const bool bUseDof = !bIcon && s_Model.bDofSupported && s_Model.pSceneColor && s_Model.pDepthSample && s_Model.pDofTemp && s_Model.pDofTiles && s_Model.pDofReach;
    const float fNear = fDist - s_Model.fRadius * 1.25f;
    const float fFar = fDist + s_Model.fRadius * 1.25f;
    float mProj[16];
    Mat4PerspectiveRH(MODEL_FOV_Y, fAspect, fNear, fFar, bIcon ? 0.0f : MODEL_SHIFT_X, bIcon ? 0.0f : MODEL_SHIFT_Y, mProj);

    float mMV[16], mMVP[16];
    Mat4Mul(mModel, mView, mMV);
    Mat4Mul(mMV, mProj, mMVP);

    // Pass 1: 4x MSAA Dual Silverballers color -> pSceneColor (or directly pColorTarget if no DoF).
    SDL_GPUTexture *pResolvedColor = bUseDof ? s_Model.pSceneColor : pColorTarget;
    {
        SDL_GPUColorTargetInfo ColorTarget;
        SDL_zero(ColorTarget);
        if (s_Model.SampleCount > SDL_GPU_SAMPLECOUNT_1 && s_Model.pMsaaTarget) {
            ColorTarget.texture = s_Model.pMsaaTarget;
            ColorTarget.resolve_texture = pResolvedColor;
            ColorTarget.store_op = SDL_GPU_STOREOP_RESOLVE;
        } else {
            ColorTarget.texture = pResolvedColor;
            ColorTarget.store_op = SDL_GPU_STOREOP_STORE;
        }
        ColorTarget.load_op = SDL_GPU_LOADOP_CLEAR;
        ColorTarget.clear_color = s_Background;
        // The icon is drawn on a transparent ground.
        if (bIcon)
            SDL_zero(ColorTarget.clear_color);

        SDL_GPUDepthStencilTargetInfo DepthTarget;
        SDL_zero(DepthTarget);
        DepthTarget.texture = s_Model.pMsaaDepth;
        DepthTarget.clear_depth = 1.0f;
        DepthTarget.load_op = SDL_GPU_LOADOP_CLEAR;
        DepthTarget.store_op = SDL_GPU_STOREOP_DONT_CARE;
        DepthTarget.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        DepthTarget.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;

        SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &ColorTarget, 1, &DepthTarget);
        if (pPass) {
            DrawModelSubmeshes(pCommands, pPass, s_Model.pPipeline, s_Model.pOverlayPipeline, lWidth, lHeight, mModel, mMVP, fDist, s_Model.Mesh, 0,
                s_Model.Mesh.lNrSubMeshes);
            SDL_EndGPURenderPass(pPass);
        }
    }

    if (!bUseDof)
        return;

    // Pass 2: 1x full-precision depth pass -> pDepthSample (color_write_mask = 0 preserves pSceneColor).
    {
        SDL_GPUColorTargetInfo ColorTarget;
        SDL_zero(ColorTarget);
        ColorTarget.texture = s_Model.pSceneColor;
        ColorTarget.load_op = SDL_GPU_LOADOP_LOAD;
        ColorTarget.store_op = SDL_GPU_STOREOP_STORE;

        SDL_GPUDepthStencilTargetInfo DepthTarget;
        SDL_zero(DepthTarget);
        DepthTarget.texture = s_Model.pDepthSample;
        DepthTarget.clear_depth = 1.0f;
        DepthTarget.load_op = SDL_GPU_LOADOP_CLEAR;
        DepthTarget.store_op = SDL_GPU_STOREOP_STORE;
        DepthTarget.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        DepthTarget.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;

        SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &ColorTarget, 1, &DepthTarget);
        if (pPass) {
            DrawModelSubmeshes(pCommands, pPass, s_Model.pDepthPipeline, 0, lWidth, lHeight, mModel, mMVP, fDist, s_Model.Mesh, 0,
                s_Model.Mesh.lNrSubMeshes);
            SDL_EndGPURenderPass(pPass);
        }
    }

    // Passes 3 to 6: the DoF tiles and their reach, full-resolution 64-tap
    // circular-aperture bokeh DoF where the tiles call for it, velvety finish.
    SEnhanceUniformsSDL DofU;
    SDL_zero(DofU);
    DofU.Target[0] = static_cast<float>(lWidth);
    DofU.Target[1] = static_cast<float>(lHeight);
    DofU.Target[2] = 1.0f / static_cast<float>(lWidth);
    DofU.Target[3] = 1.0f / static_cast<float>(lHeight);
    // Focus locked cleanly across the entire front Silverballer; rear Silverballer
    // smoothly falls off into velvety circular optical bokeh.
    DofU.Occlusion[0] = fNear;
    DofU.Occlusion[1] = fFar;
    DofU.Occlusion[2] = fDist - s_Model.fRadius * 0.50f;
    DofU.Occlusion[3] = s_Model.fRadius * 0.30f;
    const float fResScale = static_cast<float>(lHeight) / 1080.0f;
    DofU.Blur[0] = SDL_clamp(16.0f * fResScale, 8.0f, 32.0f);
    DofU.Blur[1] = s_Model.fRadius * 0.52f;
    DofU.Blur[2] = s_Model.fRadius * 0.50f;
    DofU.Blur[3] = 0.28f;

    // The passes cover only the model's part of the picture. Of every other
    // pixel no geometry is within the blur's reach, so the gather averaged the
    // background colour 65 times and the finish kept it: at 3840 x 2160 the two
    // full-picture passes took about 11 of the launcher's 12 ms a frame. The
    // model, centred on the origin, lies within fRadius of it, at least
    // fDist - fRadius in front of the camera: in NDC within the lens shift plus
    // or minus f * fRadius / (fDist - fRadius) (Mat4PerspectiveRH). The finish
    // pass reads 2 pixels around each, and the gather Blur.x around each.
    const float fNearest = SDL_max(fDist - s_Model.fRadius, 1e-3f);
    const float fHalfX = mProj[0] * s_Model.fRadius / fNearest;
    const float fHalfY = mProj[5] * s_Model.fRadius / fNearest;
    const float fShiftX = -mProj[8];
    const float fShiftY = -mProj[9];
    const float fW = static_cast<float>(lWidth);
    const float fH = static_cast<float>(lHeight);
    const float fMargin = 4.0f;
    const float fLeft = ((fShiftX - fHalfX) * 0.5f + 0.5f) * fW - fMargin;
    const float fRight = ((fShiftX + fHalfX) * 0.5f + 0.5f) * fW + fMargin;
    const float fTop = (0.5f - (fShiftY + fHalfY) * 0.5f) * fH - fMargin;
    const float fBottom = (0.5f - (fShiftY - fHalfY) * 0.5f) * fH + fMargin;
    const float fReach = SDL_ceilf(DofU.Blur[0]) + 2.0f;
    SDL_Rect Finish;
    Finish.x = static_cast<int>(SDL_clamp(SDL_floorf(fLeft - fReach), 0.0f, fW));
    Finish.y = static_cast<int>(SDL_clamp(SDL_floorf(fTop - fReach), 0.0f, fH));
    Finish.w = static_cast<int>(SDL_clamp(SDL_ceilf(fRight + fReach), 0.0f, fW)) - Finish.x;
    Finish.h = static_cast<int>(SDL_clamp(SDL_ceilf(fBottom + fReach), 0.0f, fH)) - Finish.y;
    SDL_Rect Gather;
    Gather.x = SDL_max(Finish.x - 3, 0);
    Gather.y = SDL_max(Finish.y - 3, 0);
    Gather.w = SDL_min(Finish.x + Finish.w + 3, static_cast<int>(lWidth)) - Gather.x;
    Gather.h = SDL_min(Finish.y + Finish.h + 3, static_cast<int>(lHeight)) - Gather.y;
    if (Finish.w <= 0 || Finish.h <= 0) {
        Finish.x = Finish.y = Gather.x = Gather.y = 0;
        Finish.w = Finish.h = Gather.w = Gather.h = 1;
    }

    // The tiles the gather reads, and the tiles within reach of those that
    // the reach pass reads (PSLauncherDofTileReach).
    const int lTilesW = static_cast<int>((lWidth + DOF_TILE - 1) / DOF_TILE);
    const int lTilesH = static_cast<int>((lHeight + DOF_TILE - 1) / DOF_TILE);
    const int lTileReach = static_cast<int>(SDL_ceilf((SDL_max(DofU.Blur[0], 1.0f) + 2.0f) / DOF_TILE));
    SDL_Rect ReachTiles;
    ReachTiles.x = Gather.x / static_cast<int>(DOF_TILE);
    ReachTiles.y = Gather.y / static_cast<int>(DOF_TILE);
    ReachTiles.w = (Gather.x + Gather.w + static_cast<int>(DOF_TILE) - 1) / static_cast<int>(DOF_TILE) - ReachTiles.x;
    ReachTiles.h = (Gather.y + Gather.h + static_cast<int>(DOF_TILE) - 1) / static_cast<int>(DOF_TILE) - ReachTiles.y;
    SDL_Rect Tiles;
    Tiles.x = SDL_max(ReachTiles.x - lTileReach, 0);
    Tiles.y = SDL_max(ReachTiles.y - lTileReach, 0);
    Tiles.w = SDL_min(ReachTiles.x + ReachTiles.w + lTileReach, lTilesW) - Tiles.x;
    Tiles.h = SDL_min(ReachTiles.y + ReachTiles.h + lTileReach, lTilesH) - Tiles.y;

    DrawDofPass(pCommands, s_Model.pDofTiles, s_Model.pDofTile, lTilesW, lTilesH,
        s_Model.pSceneColor, s_Model.pDepthSample, 0, DofU, Tiles, false);
    DrawDofPass(pCommands, s_Model.pDofReach, s_Model.pDofTileReach, lTilesW, lTilesH,
        s_Model.pSceneColor, s_Model.pDepthSample, s_Model.pDofTiles, DofU, ReachTiles, false);
    DrawDofPass(pCommands, s_Model.pDofTemp, s_Model.pDofGather, lWidth, lHeight,
        s_Model.pSceneColor, s_Model.pDepthSample, s_Model.pDofReach, DofU, Gather, false);
    DrawDofPass(pCommands, pColorTarget, s_Model.pDofFinish, lWidth, lHeight,
        s_Model.pDofTemp, 0, 0, DofU, Finish, true);
}
