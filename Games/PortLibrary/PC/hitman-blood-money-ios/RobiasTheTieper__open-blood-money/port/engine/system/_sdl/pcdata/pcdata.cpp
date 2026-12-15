#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcanimations.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/system/_sdl/pcdata/pcmaterials.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/pcdata/pccollision.h"
#include "engine/system/_sdl/pcdata/pcdecals.h"
#include "engine/system/_sdl/pcdata/pcpadglyphs.h"
#include "engine/system/_sdl/pcdata/pcpadbindings.h"
#include "engine/system/_sdl/pcdata/pcmenus.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/zstdlib/filesystem.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stdlib.h>

// The PS2 disc's MAIN.INI starts at the boot menu, which only the PS2 has.
// The PC installation starts at HitmanBloodMoney.gms, as its own
// HitmanBloodMoney.ini does. No demo timeouts: there is no attract mode scene.
static const char s_szPcMainIni[] =
    "ProjectPath host0:\r\n"
    "DefaultScene=HitmanBloodMoney.gms\r\n"
    "ConfigFile=hm3gpad.cfg\r\n"
    "\r\n"
    "PS2VideoConfigPAL 1\r\n";

// One converter per member extension. pRead reads a sibling member of the
// same archive by extension ("MAT"); the returned buffer is malloc'd and
// owned by the caller. A converter returns its result with malloc too.
typedef uint8 *(*PcReadSibling)(void *pContext, const char *pszExtension, size_t *plSize);
typedef bool (*PcConvertMember)(const uint8 *pData, size_t lSize, PcReadSibling pRead, void *pContext, uint8 **ppOut, size_t *plOut);

struct SPcConverter {
    const char *pszExtension;
    PcConvertMember pConvert;
};

// The PC animations have the PS2 layout; the conversion checks every offset
// the engine follows and copies the member.
static bool ConvertAnimations(const uint8 *pData, size_t lSize, PcReadSibling, void *, uint8 **ppOut, size_t *plOut)
{
    SPcAnimationsReport Report;
    SDL_zero(Report);
    if (PcConvertAnimations(pData, lSize, 0, 0, ppOut, plOut, &Report))
        return true;
    SDL_Log("pc data: animations rejected: %s", Report.szError);
    return false;
}

// Copies each material's collision/footstep surface id (+0x18 in .MAT, PC
// ZCollisionBase::FindMaterialDescriptor 0x004bba00) onto its diffuse texture's
// PS2 record (m_lMaterialDescription at +0x50), which the PS2 FindMaterialDescriptor
// reads. When several materials share a diffuse texture, the most frequent
// non-default (> 1) surface id wins so default shadows/helpers never overwrite
// real ground/wall materials.
static void ApplyPcTextureMaterials(uint8 *pTexBuf, size_t lTexSize, const uint8 *pMatData, size_t lMatSize)
{
    if (!pTexBuf || !pMatData || !lMatSize)
        return;
    SPcMaterials Materials;
    char szError[128];
    szError[0] = 0;
    if (!PcParseMaterials(pMatData, lMatSize, &Materials, szError, sizeof(szError)))
        return;
    uint32 alChosen[PCTEXTURE_MAX_ID];
    uint16 alBestCount[PCTEXTURE_MAX_ID];
    SDL_zero(alChosen);
    SDL_zero(alBestCount);
    // Count how often each (texture, desc) pair appears across materials.
    // Most scenes have <= 800 materials, so a compact scan per texture or
    // per-material frequency lookup is tiny and fast.
    for (uint32 i = 0; i < Materials.lCount; i++) {
        const SPcMaterial &M = Materials.aMaterials[i];
        if (!M.bPresent || !M.lDiffuseMap || M.lDiffuseMap >= PCTEXTURE_MAX_ID)
            continue;
        const uint32 lDesc = M.lMaterialDescription;
        if (lDesc <= 1)
            continue;
        uint16 lFreq = 0;
        for (uint32 j = 0; j < Materials.lCount; j++) {
            const SPcMaterial &O = Materials.aMaterials[j];
            if (O.bPresent && O.lDiffuseMap == M.lDiffuseMap && O.lMaterialDescription == lDesc)
                lFreq++;
        }
        if (lFreq > alBestCount[M.lDiffuseMap]) {
            alBestCount[M.lDiffuseMap] = lFreq;
            alChosen[M.lDiffuseMap] = lDesc;
        }
    }
    uint32 lApplied = 0;
    for (uint32 lTexId = 1; lTexId < PCTEXTURE_MAX_ID; lTexId++) {
        if (alChosen[lTexId] <= 1)
            continue;
        uint8 *pRec = PcTexturesFindRecord(pTexBuf, lTexSize, lTexId);
        if (pRec) {
            uint32 lDesc = alChosen[lTexId];
            SDL_memcpy(pRec + 0x50, &lDesc, 4);
            lApplied++;
        }
    }
    if (lApplied)
        SDL_Log("pc data: applied %u surface material descriptors from .MAT to textures", lApplied);
    PcFreeMaterials(&Materials);
}

// PC textures keep their compressed texels inside PS2-layout records, which
// DecodeTexture recognises (docs/internals/formats/tex.md, "PC version").
// Every scene also gets the pad button icons the PC fonts lack
// (pcpadglyphs.h), and each diffuse texture receives its .MAT surface material
// description so footsteps and impacts sound right on grass, wood, metal, etc.
static bool ConvertTextures(const uint8 *pData, size_t lSize, PcReadSibling pRead, void *pContext, uint8 **ppOut, size_t *plOut)
{
    SPcTexturesReport Report;
    SDL_zero(Report);
    if (PcConvertTextures(pData, lSize, ppOut, plOut, &Report)) {
        size_t lMatSize = 0;
        uint8 *pMat = pRead(pContext, "MAT", &lMatSize);
        if (pMat) {
            ApplyPcTextureMaterials(*ppOut, *plOut, pMat, lMatSize);
            free(pMat);
        }
        if (!PcPadGlyphsAddTexture(ppOut, plOut))
            SDL_Log("pc data: the pad button icons were not added to the textures");
        return true;
    }
    SDL_Log("pc data: textures rejected: %s", Report.szError);
    return false;
}

// PC meshes become PS2 strip records at the same handles; their materials
// come from the scene's .MAT (docs/internals/formats/prm.md, "PC version").
// The collision trees are rebuilt from the same strips, so each root's
// lColiId points into the converted .OCT: both read the raw PC members and
// convert them the same way.
static bool ConvertPrims(const uint8 *pData, size_t lSize, PcReadSibling pRead, void *pContext, uint8 **ppOut, size_t *plOut)
{
    size_t lMatSize = 0;
    size_t lOctSize = 0;
    size_t lPrpSize = 0;
    uint8 *pMat = pRead(pContext, "MAT", &lMatSize);
    uint8 *pOct = pRead(pContext, "OCT", &lOctSize);
    uint8 *pPrp = pRead(pContext, "PRP", &lPrpSize);
    bool bConverted = false;
    if (!pMat || !pOct) {
        SDL_Log("pc data: prims rejected: the scene has no %s", pMat ? ".OCT" : ".MAT");
    } else {
        SPcPrimsReport Report;
        SDL_zero(Report);
        bConverted = PcConvertPrims(pData, lSize, pMat, lMatSize, pOct, lOctSize, pPrp, lPrpSize, ppOut, plOut, &Report);
        if (!bConverted)
            SDL_Log("pc data: prims rejected: %s", Report.szError);
    }
    free(pMat);
    free(pOct);
    free(pPrp);
    return bConverted;
}

// The collision trees' leaves name triangle windows of the converted strips
// (docs/internals/formats/oct.md, "PC version").
static bool ConvertCollision(const uint8 *pData, size_t lSize, PcReadSibling pRead, void *pContext, uint8 **ppOut, size_t *plOut)
{
    size_t lPrmSize = 0;
    size_t lMatSize = 0;
    size_t lPrpSize = 0;
    uint8 *pPrm = pRead(pContext, "PRM", &lPrmSize);
    uint8 *pMat = pRead(pContext, "MAT", &lMatSize);
    uint8 *pPrp = pRead(pContext, "PRP", &lPrpSize);
    bool bConverted = false;
    if (!pPrm || !pMat) {
        SDL_Log("pc data: collision rejected: the scene has no %s", pPrm ? ".MAT" : ".PRM");
    } else {
        SPcCollisionReport Report;
        SDL_zero(Report);
        bConverted = PcConvertCollision(pData, lSize, pPrm, lPrmSize, pMat, lMatSize, pPrp, lPrpSize, ppOut, plOut, &Report);
        if (!bConverted)
            SDL_Log("pc data: collision rejected: %s", Report.szError);
    }
    free(pPrm);
    free(pMat);
    free(pPrp);
    return bConverted;
}

// The decal systems name the decal prims the prim conversion appends
// (pcdecals.h); only the .PRM's handle count is read.
static bool ConvertProperties(const uint8 *pData, size_t lSize, PcReadSibling pRead, void *pContext, uint8 **ppOut, size_t *plOut)
{
    size_t lPrmSize = 0;
    uint8 *pPrm = pRead(pContext, "PRM", &lPrmSize);
    SPcPropertiesReport Report;
    SDL_zero(Report);
    bool bConverted = PcConvertProperties(pData, lSize, pPrm, lPrmSize, ppOut, plOut, &Report);
    if (!bConverted)
        SDL_Log("pc data: properties rejected: %s", Report.szError);
    free(pPrm);
    return bConverted;
}

// The menu XML keeps the PS2 layout in its PS2 blocks, but some shared parts
// were changed for the PC in ways the PS2 menu code cannot build (pcmenus.h).
static bool ConvertMenus(const uint8 *pData, size_t lSize, PcReadSibling, void *, uint8 **ppOut, size_t *plOut)
{
    SPcMenusReport Report;
    SDL_zero(Report);
    if (!PcConvertMenuXml(pData, lSize, ppOut, plOut, &Report))
        return false;
    if (Report.lCheckBoxes || Report.lRestored)
        SDL_Log("pc data: menu XML: %u check boxes made toggles, %u entries restored", Report.lCheckBoxes, Report.lRestored);
    return true;
}

// Validates a ZRawBonesHeader block at lOffset inside a PC .BUF static buffer
// and returns its byte size (0 if lOffset is not a ZRawBonesHeader).
static size_t RawBonesHeaderSize(const uint8 *pData, size_t lSize, size_t lOffset)
{
    enum {
        HEADER_SIZE = 0x2c,
        ANIM_HEADER_SIZE = 0x1c,
        PACK_BONE_SIZE = 14
    };
    if (lOffset + HEADER_SIZE > lSize)
        return 0;
    const uint8 lNumAnims = pData[lOffset];
    const uint8 lRunTimeIndex = pData[lOffset + 1];
    const uint16 lVersion = PortReadU16LE(pData + lOffset + 2);
    if (lNumAnims == 0 || lNumAnims > 64 || lRunTimeIndex != 0 || lVersion != 1)
        return 0;
    for (uint32 i = 0; i != 10; i++) {
        if (PortReadU32LE(pData + lOffset + 4 + i * 4) != 0)
            return 0;
    }
    const size_t lHeaderEnd = HEADER_SIZE + static_cast<size_t>(lNumAnims) * 4;
    if (lOffset + lHeaderEnd + ANIM_HEADER_SIZE > lSize)
        return 0;
    size_t lExpected = lHeaderEnd;
    for (uint32 a = 0; a != lNumAnims; a++) {
        const size_t lAnimOff = PortReadU32LE(pData + lOffset + HEADER_SIZE + a * 4);
        if (lAnimOff != lExpected || lOffset + lAnimOff + ANIM_HEADER_SIZE > lSize)
            return 0;
        const uint8 *pAnim = pData + lOffset + lAnimOff;
        uint32 lNameLen = 0;
        while (lNameLen < 16 && pAnim[lNameLen] != 0) {
            if (pAnim[lNameLen] < 32 || pAnim[lNameLen] >= 127)
                return 0;
            lNameLen++;
        }
        if (lNameLen == 0 || lNameLen == 16)
            return 0;
        const uint16 lNumFrames = PortReadU16LE(pAnim + 0x10);
        const int8 lNumBones = static_cast<int8>(pAnim[0x12]);
        const int8 bLoop = static_cast<int8>(pAnim[0x13]);
        const float fFps = PortReadF32LE(pAnim + 0x14);
        if (lNumFrames == 0 || lNumFrames > 2000 || lNumBones <= 0 || lNumBones > 32 || (bLoop != 0 && bLoop != 1))
            return 0;
        if (!(fFps >= 0.001f && fFps <= 1.0f))
            return 0;
        const size_t lAnimEnd = lAnimOff + ANIM_HEADER_SIZE + static_cast<size_t>(lNumFrames) * static_cast<size_t>(lNumBones) * PACK_BONE_SIZE;
        if (lOffset + lAnimEnd > lSize)
            return 0;
        lExpected = lAnimEnd;
    }
    return lExpected;
}

// Validates a ZFlowData block at lOffset inside a PC .BUF static buffer and
// returns its LightInfo[256] byte offset and total byte size (0 if not ZFlowData).
static size_t FlowDataLightOffset(const uint8 *pData, size_t lSize, size_t lOffset, size_t *plBlockSize)
{
    enum {
        FLOW_HEADER_SIZE = 0x10,
        LIGHT_INFO_COUNT = 256,
        LIGHT_INFO_SIZE = 0x70,
        OBSTACLE_SIZE = 0x34
    };
    if (lOffset + FLOW_HEADER_SIZE + LIGHT_INFO_COUNT * LIGHT_INFO_SIZE > lSize)
        return 0;
    const uint32 lVersion = PortReadU32LE(pData + lOffset);
    const uint32 lDataSize = PortReadU32LE(pData + lOffset + 4);
    const uint32 lPad0 = PortReadU32LE(pData + lOffset + 8);
    const uint32 lPad1 = PortReadU32LE(pData + lOffset + 12);
    if (lVersion != 1 || lPad0 != 0 || lPad1 != 0 || lDataSize < LIGHT_INFO_COUNT * LIGHT_INFO_SIZE || lOffset + lDataSize > lSize)
        return 0;
    const size_t lEnd = lOffset + lDataSize;
    size_t lCur = lOffset + FLOW_HEADER_SIZE;
    // DistancePlane (ZFlow32Plane)
    if (lCur + 8 > lEnd)
        return 0;
    const int32 lDx = PortReadS32LE(pData + lCur);
    const int32 lDy = PortReadS32LE(pData + lCur + 4);
    if (lDx < 4 || lDx > 512 || lDy < 4 || lDy > 512)
        return 0;
    lCur += 8 + static_cast<size_t>(lDx) * static_cast<size_t>(lDy) * 4;
    // ColiBitPlane (ZFlowBitPlane)
    if (lCur + 8 > lEnd)
        return 0;
    const int32 lCx = PortReadS32LE(pData + lCur);
    const int32 lCy = PortReadS32LE(pData + lCur + 4);
    if (lCx < 8 || lCx > 2048 || lCy < 8 || lCy > 2048 || (lCx & 7) != 0)
        return 0;
    lCur += 8 + static_cast<size_t>(lCx >> 3) * static_cast<size_t>(lCy);
    // LightBytePlane (ZFlowBytePlane: map + 256*uint32 palette)
    if (lCur + 8 > lEnd)
        return 0;
    const int32 lLx = PortReadS32LE(pData + lCur);
    const int32 lLy = PortReadS32LE(pData + lCur + 4);
    if (lLx < 4 || lLx > 512 || lLy < 4 || lLy > 512)
        return 0;
    lCur += 8 + static_cast<size_t>(lLx) * static_cast<size_t>(lLy) + 256 * 4;
    // DirectionPlane (ZFlowBytePlane: map + 256*uint32 palette)
    if (lCur + 8 > lEnd)
        return 0;
    const int32 lRx = PortReadS32LE(pData + lCur);
    const int32 lRy = PortReadS32LE(pData + lCur + 4);
    if (lRx < 4 || lRx > 512 || lRy < 4 || lRy > 512)
        return 0;
    lCur += 8 + static_cast<size_t>(lRx) * static_cast<size_t>(lRy) + 256 * 4;
    // SLightInfo[256] + ZFlowObstacleList
    const size_t lLightOff = lCur;
    lCur += LIGHT_INFO_COUNT * LIGHT_INFO_SIZE;
    if (lCur + 4 > lEnd)
        return 0;
    const uint32 lNumObstacles = PortReadU32LE(pData + lCur);
    if (lNumObstacles > 4096 || lCur + 4 + static_cast<size_t>(lNumObstacles) * OBSTACLE_SIZE != lEnd)
        return 0;
    *plBlockSize = lDataSize;
    return lLightOff;
}

// Scene static buffers (.BUF): converts PC crowd data (ZHFlow in M06/M11) into
// the PS2 engine's conventions:
//  1. ZRawBonesHeader (ZPackRawBone): PC CalculateInterpolatedBones (0x005acfe0)
//     writes row-major 3x4 D3D9 matrices, whereas PS2 (0x002bf68c) writes
//     column-major ZMatrix bones; conjugating the packed quaternions (negating
//     qx/qy/qz) transposes quattomat(q) so SkinVertex, GetLocalBone,
//     InterpolateBones, DelayedAttach and crowd collision all get PS2 bones.
//  2. ZFlowData::LightInfo()[256] (SLightInfo): PC CalcBoneLightSources
//     (0x004af470) stores light colours in (c/2)/255 units (0..0.5 for mul=1)
//     with ambient.a = 0, whereas PS2 (0x00275c70) stores (c/2) (0..127.5)
//     with ambient.a = 64.0f.
static bool ConvertStaticBuffer(const uint8 *pData, size_t lSize, PcReadSibling, void *, uint8 **ppOut, size_t *plOut)
{
    uint8 *pOut = static_cast<uint8 *>(malloc(lSize));
    if (!pOut)
        return false;
    SDL_memcpy(pOut, pData, lSize);
    uint32 lRawBoneBlocks = 0;
    uint32 lQuaternions = 0;
    uint32 lFlowBlocks = 0;
    for (size_t lOff = 0; lOff + 0x40 <= lSize;) {
        const size_t lRawSize = RawBonesHeaderSize(pOut, lSize, lOff);
        if (lRawSize) {
            const uint8 lNumAnims = pOut[lOff];
            for (uint32 a = 0; a != lNumAnims; a++) {
                const size_t lAnimOff = lOff + PortReadU32LE(pOut + lOff + 0x2c + a * 4);
                const uint16 lNumFrames = PortReadU16LE(pOut + lAnimOff + 0x10);
                const uint32 lNumBones = static_cast<uint32>(pOut[lAnimOff + 0x12]);
                const uint32 lCount = static_cast<uint32>(lNumFrames) * lNumBones;
                uint8 *pBone = pOut + lAnimOff + 0x1c;
                for (uint32 b = 0; b != lCount; b++, pBone += 14) {
                    for (uint32 c = 3; c != 6; c++) {
                        const int16 lVal = static_cast<int16>(PortReadU16LE(pBone + c * 2));
                        PortWriteU16LE(pBone + c * 2, lVal == -32768 ? 32767 : static_cast<uint16>(-lVal));
                    }
                }
                lQuaternions += lCount;
            }
            lRawBoneBlocks++;
            lOff = (lOff + lRawSize + 3) & ~static_cast<size_t>(3);
            continue;
        }
        size_t lFlowSize = 0;
        const size_t lLightOff = FlowDataLightOffset(pOut, lSize, lOff, &lFlowSize);
        if (lLightOff) {
            static const uint32 s_aColorOffsets[4] = { 0x10, 0x30, 0x50, 0x60 };
            for (uint32 i = 0; i != 256; i++) {
                uint8 *pInfo = pOut + lLightOff + static_cast<size_t>(i) * 0x70;
                for (uint32 k = 0; k != 4; k++) {
                    uint8 *pColor = pInfo + s_aColorOffsets[k];
                    for (uint32 c = 0; c != 3; c++)
                        PortWriteF32LE(pColor + c * 4, PortReadF32LE(pColor + c * 4) * 255.0f);
                }
                PortWriteF32LE(pInfo + 0x6c, 64.0f);
            }
            lFlowBlocks++;
            lOff = (lOff + lFlowSize + 3) & ~static_cast<size_t>(3);
            continue;
        }
        lOff += 4;
    }
    if (lRawBoneBlocks || lFlowBlocks)
        SDL_Log("pc data: crowd static buffer: %u raw-bone blocks (%u quaternions), %u flow light tables", lRawBoneBlocks, lQuaternions, lFlowBlocks);
    *ppOut = pOut;
    *plOut = lSize;
    return true;
}

struct SPcSiblingContext {
    IOLegacyFilesystem_t *pFs;
    const char *pszName;
};

// pc_animations on the PS2 disc: the PC scene's animations merged into the
// PS2 member, which keeps every PS2 animation index and template id
// (pcanimations.h, PcMergeAnimations). pData is the PS2 member.
static bool MergePcAnimations(const uint8 *pData, size_t lSize, PcReadSibling, void *pContext, uint8 **ppOut, size_t *plOut)
{
    const char *pszName = static_cast<const SPcSiblingContext *>(pContext)->pszName;
    char szZip[SETTINGS_PATH_MAX + 260];
    if (!PcSceneZipPath(pszName, szZip, sizeof(szZip))) {
        SDL_Log("pc animations: no PC scene for %s", pszName);
        return false;
    }
    uint32 lPcSize = 0;
    uint8 *pPc = PcSceneZipMember(szZip, ".anm", &lPcSize);
    if (!pPc) {
        SDL_Log("pc animations: %s has no animations", szZip);
        return false;
    }
    SPcAnimMergeReport Report;
    const bool bMerged = PcMergeAnimations(pData, lSize, pPc, lPcSize, ppOut, plOut, &Report);
    SDL_free(pPc);
    if (!bMerged) {
        SDL_Log("pc animations: %s not merged: %s", pszName, Report.szError);
        return false;
    }
    SDL_Log("pc animations: %s: %u PS2 animations (%u with the PC state channels), %u added, %u left out; %u templates and %u "
            "variation lists added; appended sounds %u mapped, %u dropped",
        pszName, Report.lPs2Animations, Report.lStatesReplaced, Report.lAdded, Report.lSkipped, Report.lTemplatesAdded,
        Report.lListsAdded, Report.lSoundsMapped, Report.lSoundsDropped);
    return true;
}

// The members the PS2 disc takes from the PC installation, each behind its
// launcher setting.
static const SPcConverter s_aDiscConverters[] = {
    { "ANM", MergePcAnimations },
};

static bool DiscConverterEnabled(const SPcConverter &Converter)
{
    const SSettingsSDL &S = Settings();
    return SettingsPcInstall()[0] && Converter.pConvert == MergePcAnimations && S.bPcAnimations;
}

// The members a PC-data run converts; every other member is the engine's
// layout already and is read as it is.
static const SPcConverter s_aConverters[] = {
    { "PRM", ConvertPrims },
    { "TEX", ConvertTextures },
    { "ANM", ConvertAnimations },
    { "OCT", ConvertCollision },
    { "PRP", ConvertProperties },
    { "XML", ConvertMenus },
    { "BUF", ConvertStaticBuffer },
};

enum {
    PC_CACHE_ENTRIES = 8,
    PC_MAX_NAME = 256
};

struct SPcCacheEntry {
    IOLegacyFilesystem_t *pFs;
    char szName[PC_MAX_NAME];
    uint8 *pData;
    size_t lSize;
    uint32 lAge;
};

static SPcCacheEntry s_aCache[PC_CACHE_ENTRIES];
static uint32 s_lCacheAge;
static SDL_Mutex *s_pCacheMutex;

bool PcDataActive()
{
    return DiscIsPcInstall();
}

void PcDataStart(const char *pszSource)
{
    if (!s_pCacheMutex)
        s_pCacheMutex = SDL_CreateMutex();
    if (!PcDataActive())
        return;
    DiscAddMemoryFile("MAIN.INI", s_szPcMainIni, sizeof(s_szPcMainIni) - 1);
    // The PS2 controller layout, which the disc keeps in HM3GPAD.CFG
    // (pcpadbindings.h); the port adds its keyboard layout on top.
    size_t lBindings = 0;
    const char *pszBindings = PcPadBindingsText(&lBindings);
    DiscAddMemoryFile("HM3GPAD.CFG", pszBindings, static_cast<uint32>(lBindings));
    // The launcher is the only writer of the settings file, so this stays in
    // memory: movies, streams and room reverb come from the installation.
    SSettingsSDL &S = Settings();
    if (pszSource != S.szPcInstallPath)
        SDL_strlcpy(S.szPcInstallPath, pszSource, sizeof(S.szPcInstallPath));
    // The PC version is played (also when the installation was given on the
    // command line); its options stay as the settings made them.
    S.lVersion = GAME_VERSION_PC;
    S.bPcAudio = true;
    // pc_shading: the PC material terms in the converted prims
    // (pcmaterialfx.h); read once, so the prim and collision conversions agree.
    PcPrimsSetPcShading(S.bPcShading);
    SDL_Log("pc data: playing from the PC installation at %s", pszSource);
}

const char *PcDataSaveFolder()
{
    return PcDataActive() ? "pc/" : "";
}

static const char *Extension(const char *pszName)
{
    const char *pszDot = strrchr(pszName, '.');
    return pszDot ? pszDot + 1 : "";
}

static void NormaliseName(const char *pszName, char *pszOut)
{
    uint32 i = 0;
    for (; pszName[i] && i + 1 < PC_MAX_NAME; i++)
        pszOut[i] = pszName[i] == '/' ? '\\' : static_cast<char>(SDL_tolower(pszName[i]));
    pszOut[i] = 0;
}

static uint8 *ReadMember(IOLegacyFilesystem_t *pFs, const char *pszName, size_t *plSize)
{
    const long int lSize = pFs->GetSize(pszName);
    if (lSize <= 0)
        return 0;
    uint8 *pData = static_cast<uint8 *>(malloc(static_cast<size_t>(lSize)));
    if (!pData)
        return 0;
    if (pFs->Load(pszName, pData, lSize, 0) != lSize) {
        free(pData);
        return 0;
    }
    *plSize = static_cast<size_t>(lSize);
    return pData;
}

static uint8 *ReadSibling(void *pContext, const char *pszExtension, size_t *plSize)
{
    const SPcSiblingContext *pSibling = static_cast<const SPcSiblingContext *>(pContext);
    char szName[PC_MAX_NAME];
    SDL_strlcpy(szName, pSibling->pszName, sizeof(szName));
    char *pszDot = strrchr(szName, '.');
    if (!pszDot)
        return 0;
    pszDot[1] = 0;
    SDL_strlcat(szName, pszExtension, sizeof(szName));
    return ReadMember(pSibling->pFs, szName, plSize);
}

static SPcCacheEntry *CacheFind(IOLegacyFilesystem_t *pFs, const char *pszKey)
{
    for (uint32 i = 0; i < PC_CACHE_ENTRIES; i++) {
        if (s_aCache[i].pData && s_aCache[i].pFs == pFs && SDL_strcmp(s_aCache[i].szName, pszKey) == 0)
            return &s_aCache[i];
    }
    return 0;
}

static SPcCacheEntry *CacheSlot()
{
    SPcCacheEntry *pOldest = &s_aCache[0];
    for (uint32 i = 0; i < PC_CACHE_ENTRIES; i++) {
        if (!s_aCache[i].pData)
            return &s_aCache[i];
        if (s_aCache[i].lAge < pOldest->lAge)
            pOldest = &s_aCache[i];
    }
    free(pOldest->pData);
    SDL_zerop(pOldest);
    return pOldest;
}

static const uint8 *ConvertedMember(IOLegacyFilesystem_t *pFs, const char *pszName, const SPcConverter &Converter, size_t *plSize);

const uint8 *PcDataMember(IOLegacyFilesystem_t *pFs, const char *pszName, size_t *plSize)
{
    if (!pFs || !pszName)
        return 0;
    const char *pszExtension = Extension(pszName);
    if (!PcDataActive()) {
        uint32 lDisc = 0;
        while (lDisc < SDL_arraysize(s_aDiscConverters) &&
            (SDL_strcasecmp(s_aDiscConverters[lDisc].pszExtension, pszExtension) != 0 || !DiscConverterEnabled(s_aDiscConverters[lDisc])))
            lDisc++;
        return lDisc < SDL_arraysize(s_aDiscConverters) ? ConvertedMember(pFs, pszName, s_aDiscConverters[lDisc], plSize) : 0;
    }
    uint32 lConverter = 0;
    while (lConverter < SDL_arraysize(s_aConverters) && SDL_strcasecmp(s_aConverters[lConverter].pszExtension, pszExtension) != 0)
        lConverter++;
    if (lConverter == SDL_arraysize(s_aConverters))
        return 0;
    return ConvertedMember(pFs, pszName, s_aConverters[lConverter], plSize);
}

// The member converted by Converter, from the cache or converted now.
static const uint8 *ConvertedMember(IOLegacyFilesystem_t *pFs, const char *pszName, const SPcConverter &Converter, size_t *plSize)
{
    char szKey[PC_MAX_NAME];
    NormaliseName(pszName, szKey);
    SDL_LockMutex(s_pCacheMutex);
    SPcCacheEntry *pEntry = CacheFind(pFs, szKey);
    if (!pEntry) {
        size_t lRawSize = 0;
        uint8 *pRaw = ReadMember(pFs, pszName, &lRawSize);
        uint8 *pOut = 0;
        size_t lOutSize = 0;
        if (pRaw) {
            SPcSiblingContext Context = { pFs, pszName };
            const uint64 lStart = SDL_GetTicksNS();
            if (Converter.pConvert(pRaw, lRawSize, ReadSibling, &Context, &pOut, &lOutSize))
                SDL_Log("pc data: converted %s (%u to %u bytes, %.0f ms)", pszName, static_cast<uint32>(lRawSize),
                    static_cast<uint32>(lOutSize), (SDL_GetTicksNS() - lStart) / 1e6);
            else
                SDL_Log("pc data: cannot convert %s; the member is used as it is", pszName);
            free(pRaw);
        }
        if (pOut) {
            pEntry = CacheSlot();
            pEntry->pFs = pFs;
            SDL_strlcpy(pEntry->szName, szKey, sizeof(pEntry->szName));
            pEntry->pData = pOut;
            pEntry->lSize = lOutSize;
        }
    }
    const uint8 *pData = 0;
    if (pEntry) {
        pEntry->lAge = ++s_lCacheAge;
        pData = pEntry->pData;
        *plSize = pEntry->lSize;
    }
    SDL_UnlockMutex(s_pCacheMutex);
    return pData;
}

void PcDataReleaseMember(IOLegacyFilesystem_t *pFs, const char *pszName)
{
    char szKey[PC_MAX_NAME];
    NormaliseName(pszName, szKey);
    SDL_LockMutex(s_pCacheMutex);
    SPcCacheEntry *pEntry = CacheFind(pFs, szKey);
    if (pEntry) {
        free(pEntry->pData);
        SDL_zerop(pEntry);
    }
    SDL_UnlockMutex(s_pCacheMutex);
}

void PcDataReleaseArchive(IOLegacyFilesystem_t *pFs)
{
    SDL_LockMutex(s_pCacheMutex);
    for (uint32 i = 0; i < PC_CACHE_ENTRIES; i++) {
        if (s_aCache[i].pData && (!pFs || s_aCache[i].pFs == pFs)) {
            free(s_aCache[i].pData);
            SDL_zero(s_aCache[i]);
        }
    }
    SDL_UnlockMutex(s_pCacheMutex);
}
