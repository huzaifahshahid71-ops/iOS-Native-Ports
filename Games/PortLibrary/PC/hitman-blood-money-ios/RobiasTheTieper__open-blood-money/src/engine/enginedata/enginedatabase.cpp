#include "engine/zstdlib/zhash.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysfile.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysmem.h"
#include "engine/system/mallocallocator.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/exchange_templates.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/listuser.h"
#include "engine/enginedata/static_game_level_data.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/actions_new.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/poolallocator.h"
#include "engine/enginedata/gamedata.h"
#include "engine/startup/_ps2/nukeandrestart.h"
#include "engine/drawing/renderbase.h"

#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/chunk.h"
#include "engine/serializerlib/crcstream.h"
#include "engine/serializerlib/compressed_stream.h"
#include "engine/serializerlib/zipstream.h"
#include "engine/serializerlib/packed_stream.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/drawing/_ps2/loader_sequence_player_ps2.h"
#include "engine/zstdlib/save_memory_manager.h"
#include "engine/zstdlib/zscriptc.h"
#include "engine/system/sysinput.h"
#include "hitman3/hitman3/requiredgamecalls.h"
#include "engine/enginedata/load_game_info_base.h"
#include "engine/drawing/watermanager.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/enginedata/enginedatacrcinputstream.h"
#include "engine/serializerlib/memorystream.h"
#include "engine/zstdlib/iozip.h"
#include "engine/system/cconfiguration.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

extern int32 g_lDemoTimeOutMS;
extern int32 g_lDemoGameplayTimeOutMS;
extern int32 g_lDemoFinalTimeOutMS;
static int32 g_iLoadPropertiesProgress;
static int32 g_iLoadPropertiesTotal;

#include "engine/system/_ps2/exit.h"
#include "engine/fysix/dynamicsextendruntime.h"

void SetupMemoryBuffers(const char *pSceneName);

ZTweak g_Tweak;
static uint32 DEBUG_WhenToPrintMemory = 0;

float g_fDisplayPercentTarget = 0.0f;

static const char *EngineDBMaps =
    "DebugKeys={Pause= tap(kb,pause);};";
Action::ZStaticBinds EngineDBBinding(EngineDBMaps);

// 0x00140360: ZEngineDataBase::ZEngineDataBase (132 bytes)
ZEngineDataBase::ZEngineDataBase(const char *pFileName)
    : m_rParticleControllerGeom(0), m_bPackTime(false), m_FileName(), m_SceneCom() {
    Initialize(pFileName);
}

// 0x001403e4: ZEngineDataBase::Initialize (420 bytes)
void ZEngineDataBase::Initialize(const char *pFileName) {
    char szDebugText[128];
    m_pPathfinder4Data = 0;
    m_pEntityTracker = 0;
    m_AnimationManager = 0;
    m_pOnlyEventUpdate = 0;
    g_pSysInterface->SRand(g_pSysInterface->TimeStampCounter(0, 0), 0, 0);
    m_lDisableResources = 0;
    m_lDontDrawFrame = 3;
    m_pRoomColiTreeData = 0;
    m_pRoomInsideTreeData = 0;
    m_AnimIdCount = 1;
    m_pListUser = 0;
    m_lNrEvents = 0;
    m_bRunTime = false;
    m_lLockMinMax = 0;
    m_FileName = MYSTR(pFileName);
    m_bPause = false;
    m_bFrozen = false;
    m_pGeomBuffer = 0;
    m_bInfAmmo = false;
    m_bLightDisplay = false;
    m_bCameraDisplay = false;
    m_bSoundDisplay = false;
    m_pPackedAnims = 0;
    m_lPackedAnimsLength = 0;
    m_pStaticBuffer = 0;
    m_lStaticBufferLength = 0;
    m_pPackedTreeData = 0;
    m_lPackedTreeDataLength = 0;
    m_lGlobalColiTreeLength = 0;
    m_pGlobalColiTreeData = 0;
    m_lGlobalStripColiTreeLength = 0;
    m_pGlobalStripColiTreeData = 0;
    m_pRoot = 0;
    m_iNumRegisteredMessages = 0;
    m_pZMessageHash = 0;
    m_lSceneDepth = 0;
    m_pScheduledUpdate = 0;
    m_pLocaleResources = new ResourceCollection();
    m_fEvenOutTimers = 0.0f;
    for (int32 i = 0; i < 5; i++) {
        m_bDrawGizmoEnabled[i] = true;
    }
    m_bWaterRenderingEnabled = true;
    m_iDrawColiMask = 0;
    m_bStripViewEnabled = false;
    m_pScene = new ZScene();
    m_SavingGame = false;
    m_LoadingGame = false;
    m_pLoadCallBack = 0;
}

// 0x00140588: ZEngineDataBase::~ZEngineDataBase (212 bytes)
ZEngineDataBase::~ZEngineDataBase() {
#if defined(OPENBLOOD_TARGET_PS2)
    ZDebugBreak();
#else
    delete m_pScene;
    m_pLocaleResources->~ResourceCollection();
    ::operator delete(m_pLocaleResources);
#endif
}

// 0x0014065c: ZEngineDataBase::~ZEngineDataBase (216 bytes)

// 0x00140734: ZEngineDataBase::GetStaticBuffer (8 bytes)
char *ZEngineDataBase::GetStaticBuffer() {
    return m_pStaticBuffer;
}

// 0x0014073c: ZEngineDataBase::GetAnimBuffer (8 bytes)
char *ZEngineDataBase::GetAnimBuffer() {
    return reinterpret_cast<char *>(m_pPackedAnims);
}

// 0x00140744: ZEngineDataBase::NewEventClass (16 bytes)
void ZEngineDataBase::NewEventClass(ZEventBase *pEventClass) { m_lNrEvents++; }

// 0x00140754: ZEngineDataBase::DeleteEventClass (16 bytes)
void ZEngineDataBase::DeleteEventClass(ZEventBase *pEventClass) { m_lNrEvents--; }

// 0x00140764: ZEngineDataBase::SetSaveObject (8 bytes)
void ZEngineDataBase::SetSaveObject(ZSaveClass *pSaveObject) { m_pSaveObject = pSaveObject; }

// 0x0014076c: ZEngineDataBase::PreSave (8 bytes)
void ZEngineDataBase::PreSave(ISerializerStream &stream) {}

// 0x00140774: ZEngineDataBase::PostSave (8 bytes)
void ZEngineDataBase::PostSave(ISerializerStream &stream) {}

// 0x0014077c: ZEngineDataBase::PreLoad (28 bytes)
void ZEngineDataBase::PreLoad(ISerializerStream &stream) { EngineGeomControl.Clear(); }

// 0x00140798: ZEngineDataBase::PostLoad (8 bytes)
// The data base has no serialized state of its own; its subsystems load
// individually.
bool ZEngineDataBase::PostLoad(ISerializerStream &stream) {
    return true;
}

// 0x001407a0: ZEngineDataBase::PostProcess (8 bytes)
bool ZEngineDataBase::PostProcess(const FILTER, const uint32 pass) { return true; }

// 0x001407a8: ZEngineDataBase::GetTypeID (12 bytes)
uint32 ZEngineDataBase::GetTypeID() {
    ZDebugBreak();
    return 0;
}

// 0x001407b4: ZEngineDataBase::ExchangeObject (184 bytes)
void ZEngineDataBase::ExchangeObject(ISerializerStream &stream) {
    g_pSysInterface->LoadSave(stream);
    ZDllSound *pSoundDll = g_pSysInterface->m_pSoundDll;
    if (pSoundDll) {
        stream.Exchange<ZSoundDllBase>("Sound", *pSoundDll);
    }
    stream.Exchange<ZGeomBuffer>("GeomBuffer", *m_pGeomBuffer);
    g_pRenderDll->ExchangeObject(stream);
    stream.Exchange<ZROOM>("Root", *m_pRoot);
    g_pGameData->LoadSave(stream, m_SavingGame);
}

// 0x0014086c: ZEngineDataBase::SaveGame (312 bytes)
bool ZEngineDataBase::SaveGame(IOutputStream &out_stream, IOutputStream &data_stream) {
    ZCRCOutputStream crc_stream(out_stream);
    ZCRCOutputStream crc_data_stream(data_stream);
    ZSaveMemoryManager memory_manager;
    ZCompressedOutputStream compressed_stream(crc_data_stream);
    m_SavingGame = true;
    m_pRoot->PreSaveGame();
    {
        ZPackedOutput packed_output(crc_stream, &compressed_stream, ISerializerStream::TYPE_StringTable,
            ISerializerStream::CONTENT_SavedGame, false);
        packed_output.Exchange<ZEngineDataBase>("EngineDataBase", *this);
        packed_output.End();
    }
    m_SavingGame = false;
    g_pSysInterface->ResetTime();
    return true;
}

// 0x001409a4: ZEngineDataBase::LoadGame (84 bytes)
bool ZEngineDataBase::LoadGame() {
    LoadScene(GetSceneName());
    ControlSceneChange();
    return true;
}

// 0x001409f8: ZEngineDataBase::UnloadScene (32 bytes)
void ZEngineDataBase::UnloadScene() {
    m_lDontDrawFrame = 2;
    m_pScene->Unload();
}

// 0x00140a18: ZEngineDataBase::LoadScene (24 bytes)
void ZEngineDataBase::LoadScene(const char *scene_name) { m_pScene->Load(scene_name); }

// 0x00140a30: ZEngineDataBase::LockMinMax (16 bytes)
void ZEngineDataBase::LockMinMax() { m_lLockMinMax++; }

// 0x00140a40: ZEngineDataBase::UnlockMinMax (16 bytes)
void ZEngineDataBase::UnlockMinMax() { m_lLockMinMax--; }

// 0x00140a50: ZEngineDataBase::MinMaxLocked (12 bytes)
bool ZEngineDataBase::MinMaxLocked() { return m_lLockMinMax > 0; }

// 0x00140a5c: ZEngineDataBase::CalcAllMinMax (68 bytes)
void ZEngineDataBase::CalcAllMinMax() {
    if (!m_lLockMinMax && g_pEngineData->m_pRoot)
        g_pEngineData->m_pRoot->CalcCenSizeRecur();
}

// 0x00140aa0: ZEngineDataBase::ClearSaveLoadFlags (104 bytes)
void ZEngineDataBase::ClearSaveLoadFlags() {
    const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom;
    while (pBaseGeom) {
        const_cast<ZBaseGeom *>(pBaseGeom)->m_lControl &= ~BASEGEOM_Changed;
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom);
    }
}

// 0x00140b08: ZEngineDataBase::GetSceneName (24 bytes)
const char *ZEngineDataBase::GetSceneName() {
    return m_FileName;
}

// 0x00140b20: ZEngineDataBase::CalcCacheFileName (132 bytes)
MYSTR ZEngineDataBase::CalcCacheFileName(const char *pExt) {
    return CalcCacheFileName(m_FileName, pExt);
}

// 0x00140ba4: ZEngineDataBase::CalcCacheFileName (504 bytes)
MYSTR ZEngineDataBase::CalcCacheFileName(MYSTR sFileName, const char *pExt) {
    char *szSlash = strrchr(sFileName, '\\');
    if (!szSlash) {
        szSlash = sFileName;
    }
    if (strlen(sFileName) && !strchr(szSlash, '.')) {
        sFileName += ".gms";
    }
    if (stricmpend(sFileName, ".gms")) {
        if (stricmpend(sFileName, ".zip")) {
            MYSTR sName("");
            return sName;
        }
        char *szNameSlash = strrchr(sFileName, '\\');
        if (!szNameSlash) {
            MYSTR sName("");
            return sName;
        }
        MYSTR sName = szNameSlash + 1;
        *szNameSlash = 0;
        sFileName += "\\";
        sFileName += sName;
    }
    if (pExt) {
        memcpy(strrchr(sFileName, '.') + 1, pExt, 3);
    }
    return sFileName;
}

// 0x00140d9c: ZEngineDataBase::GetRoomColiTreeSize (128 bytes)
uint32 ZEngineDataBase::GetRoomColiTreeSize() {
    MYSTR sCacheName = CalcCacheFileName("rmc");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00140e1c: ZEngineDataBase::GetRoomColiTreeData (160 bytes)
void ZEngineDataBase::GetRoomColiTreeData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("rmc");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x00140ebc: ZEngineDataBase::GetRoomInsideTreeSize (128 bytes)
uint32 ZEngineDataBase::GetRoomInsideTreeSize() {
    MYSTR sCacheName = CalcCacheFileName("rmi");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00140f3c: ZEngineDataBase::GetRoomInsideTreeData (160 bytes)
void ZEngineDataBase::GetRoomInsideTreeData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("rmi");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x00140fdc: ZEngineDataBase::GetTreesSize (128 bytes)
uint32 ZEngineDataBase::GetTreesSize() {
    MYSTR sCacheName = CalcCacheFileName("oct");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014105c: ZEngineDataBase::GetTreesData (160 bytes)
void ZEngineDataBase::GetTreesData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("oct");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x001410fc: ZEngineDataBase::GetGlobalColiTreeSize (128 bytes)
uint32 ZEngineDataBase::GetGlobalColiTreeSize() {
    MYSTR sCacheName = CalcCacheFileName("col");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014117c: ZEngineDataBase::GetGlobalColiTreeData (160 bytes)
void ZEngineDataBase::GetGlobalColiTreeData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("col");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x0014121c: ZEngineDataBase::GetGlobalStripColiTreeSize (128 bytes)
uint32 ZEngineDataBase::GetGlobalStripColiTreeSize() {
    MYSTR sCacheName = CalcCacheFileName("gst");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014129c: ZEngineDataBase::GetGlobalStripColiTreeData (160 bytes)
void ZEngineDataBase::GetGlobalStripColiTreeData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("gst");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x0014133c: ZEngineDataBase::InstallTextureBuffer (184 bytes)
void ZEngineDataBase::InstallTextureBuffer() {
    int32 lTextureSize = GetTextureSize();
    char *pTextureData = new char[lTextureSize];
    GetTextureData(pTextureData, lTextureSize);
    uint32 lNewSize = g_pRenderDll->CompactTextureBuffer(pTextureData, lTextureSize);
    ZSysMem *pSysMem =
        static_cast<ZSysMem *>(ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance);
    pSysMem->Shrink(pTextureData, lNewSize);
    g_pRenderDll->InstallTextureBuffer(pTextureData, lNewSize);
}

// 0x001413f4: ZEngineDataBase::GetStaticSize (128 bytes)
uint32 ZEngineDataBase::GetStaticSize() {
    MYSTR sCacheName = CalcCacheFileName("buf");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141474: ZEngineDataBase::GetStaticData (200 bytes)
void ZEngineDataBase::GetStaticData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("buf");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.0f);
}

// 0x0014153c: ZEngineDataBase::GetPrimsSize (128 bytes)
uint32 ZEngineDataBase::GetPrimsSize() {
    MYSTR sCacheName = CalcCacheFileName("prm");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x001415bc: ZEngineDataBase::GetPrimsData (208 bytes)
void ZEngineDataBase::GetPrimsData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("prm");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.14f);
}

// 0x0014168c: ZEngineDataBase::GetGeomsSize (128 bytes)
uint32 ZEngineDataBase::GetGeomsSize() {
    MYSTR sCacheName = CalcCacheFileName("gms");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014170c: ZEngineDataBase::GetGeomsData (208 bytes)
void ZEngineDataBase::GetGeomsData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("gms");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.56f);
}

// 0x001417dc: ZEngineDataBase::CreatePropertyInputStream (224 bytes)
IInputStream *ZEngineDataBase::CreatePropertyInputStream() {
    MYSTR property_full_file_name = CalcCacheFileName("prp");
    const char *property_file_name = g_pSysFile->RemoveSysPath(property_full_file_name);
    IOFilesystem_t *property_zipfile = g_pSysFile->GetZipFile(property_file_name);
    return new ZIOInputStream(property_zipfile, property_zipfile->open(property_file_name, IOFS_READ));
}

// 0x001418bc: ZEngineDataBase::GetTextureSize (128 bytes)
uint32 ZEngineDataBase::GetTextureSize() {
    MYSTR sCacheName = CalcCacheFileName("tex");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014193c: ZEngineDataBase::GetTextureData (240 bytes)
void ZEngineDataBase::GetTextureData(void *pData, uint32 lSize) {
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.84f);
    MYSTR sCacheName = CalcCacheFileName("tex");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 1.0f);
}

// 0x00141a2c: ZEngineDataBase::GetMaterialsSize (128 bytes)
uint32 ZEngineDataBase::GetMaterialsSize() {
    MYSTR sCacheName = CalcCacheFileName("mat");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141aac: ZEngineDataBase::GetMaterialsData (208 bytes)
void ZEngineDataBase::GetMaterialsData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("mat");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.25f);
}

// 0x00141b7c: ZEngineDataBase::GetSoundDataSize (128 bytes)
uint32 ZEngineDataBase::GetSoundDataSize() {
    MYSTR sCacheName = CalcCacheFileName("snd");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141bfc: ZEngineDataBase::GetSoundData (208 bytes)
void ZEngineDataBase::GetSoundData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("snd");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.28f);
}

// 0x00141ccc: ZEngineDataBase::GetWaveDataSize (128 bytes)
uint32 ZEngineDataBase::GetWaveDataSize() {
    MYSTR sCacheName = CalcCacheFileName("wav");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141d4c: ZEngineDataBase::GetWaveData (160 bytes)
void ZEngineDataBase::GetWaveData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("wav");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x00141dec: ZEngineDataBase::GetWaveHeaderDataSize (128 bytes)
uint32 ZEngineDataBase::GetWaveHeaderDataSize() {
    MYSTR sCacheName = CalcCacheFileName("whd");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141e6c: ZEngineDataBase::GetWaveHeaderData (160 bytes)
void ZEngineDataBase::GetWaveHeaderData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("whd");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x00141f0c: ZEngineDataBase::GetAnimsSize (128 bytes)
uint32 ZEngineDataBase::GetAnimsSize() {
    MYSTR sCacheName = CalcCacheFileName("anm");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x00141f8c: ZEngineDataBase::GetAnimsData (208 bytes)
void ZEngineDataBase::GetAnimsData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("anm");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.42f);
}

// 0x0014205c: ZEngineDataBase::GetGeomFilesSize (128 bytes)
uint32 ZEngineDataBase::GetGeomFilesSize() {
    MYSTR sCacheName = CalcCacheFileName("zgf");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x001420dc: ZEngineDataBase::GetGeomFilesData (208 bytes)
void ZEngineDataBase::GetGeomFilesData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("zgf");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
    SetAllocSequencePercent(AS_TEXTURE, 0, 0.7f);
}

// 0x001421ac: ZEngineDataBase::GetSoundGraphSize (128 bytes)
uint32 ZEngineDataBase::GetSoundGraphSize() {
    MYSTR sCacheName = CalcCacheFileName("sgp");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014222c: ZEngineDataBase::GetSoundGraphData (160 bytes)
void ZEngineDataBase::GetSoundGraphData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("sgp");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x001422cc: ZEngineDataBase::GetStaticGameLevelDataSize (128 bytes)
uint32 ZEngineDataBase::GetStaticGameLevelDataSize() {
    MYSTR sCacheName = CalcCacheFileName("sgd");
    return g_pSysFile->GetSize(sCacheName, false);
}

// 0x0014234c: ZEngineDataBase::GetStaticGameLevelData (160 bytes)
void ZEngineDataBase::GetStaticGameLevelData(void *pData, uint32 lSize) {
    MYSTR sCacheName = CalcCacheFileName("sgd");
    g_pSysFile->Load(sCacheName, pData, lSize, 0, false);
}

// 0x001423ec: ZEngineDataBase::AllocRootGroup (56 bytes)
ZROOM *ZEngineDataBase::AllocRootGroup() {
    ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->AllocGeom("ROOT", 0x100021, 0);
    return static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom);
}

// 0x00142424: ZEngineDataBase::CorrectEditorDestGroup (8 bytes)
ZGROUP *ZEngineDataBase::CorrectEditorDestGroup(SCompiledGeom *pCompiledGeom, ZGROUP *pCurrentDestGroup) {
    return pCurrentDestGroup;
}

// 0x0014242c: ValidateGeom (8 bytes)
void ValidateGeom(ZBaseGeom *pBaseGeom) {}

// 0x00142434: ZEngineDataBase::ForceExtraGeom (8 bytes)
bool ZEngineDataBase::ForceExtraGeom() {
    return true;
}

#if !defined(OPENBLOOD_TARGET_PS2)
enum { NATIVE_EVENT_GROWTH = 2 };
#endif

// 0x0014243c: ZEngineDataBase::CreateGeoms (3648 bytes)
void ZEngineDataBase::CreateGeoms(REFTAB *prtCreatedGeoms, MakeDynArray *pMakeDynArray, const char *pGeomsData, const char *pStaticBuffer, IInputStream &property_in_stream) {
    uint32 lGeomTypeCountOffset;
    SGeomTypeCount *pGeomTypeCount;
    endian_uint32 lNrGeomTypes;
    uint32 lNrBaseGeoms;
    uint32 lExtraGeomsSize;
    uint32 lEventLength;
    uint32 lOffsetPackedGeomsTree;
    char *pPackedGeomsTreeBuffer;
    SPackedGeomsTree *pPackedGeomsTree;
    uint32 lNrPackedGeoms;
    uint32 iRemapTableSize;
    uint32 *pRemaps;

    MarkNonRunTime();
    lGeomTypeCountOffset = reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->StartQuad[4];
    pGeomTypeCount = reinterpret_cast<SGeomTypeCount *>(const_cast<char *>(pGeomsData) + lGeomTypeCountOffset + sizeof(uint32));
    lNrGeomTypes = *reinterpret_cast<const endian_uint32 *>(pGeomsData + lGeomTypeCountOffset);
    lNrBaseGeoms = 0;
    lExtraGeomsSize = 0;
    CountNrGeoms(lNrBaseGeoms, lExtraGeomsSize, pGeomTypeCount, lNrGeomTypes);

    lEventLength = reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->StartQuad[7];
    lOffsetPackedGeomsTree = *reinterpret_cast<const uint32 *>(pGeomsData);
    pPackedGeomsTreeBuffer = const_cast<char *>(pGeomsData) + lOffsetPackedGeomsTree;
    pPackedGeomsTree = reinterpret_cast<SPackedGeomsTree *>(pPackedGeomsTreeBuffer + sizeof(uint32));
    lNrPackedGeoms = *reinterpret_cast<const uint32 *>(pPackedGeomsTreeBuffer);

    g_pSysInterface->GetOption("PrintEngineInfo", 0);

    iRemapTableSize = reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->m_iHighestGeomNr + 1;
    pRemaps = static_cast<uint32 *>(__builtin_alloca(iRemapTableSize * sizeof(uint32)));
    memset(pRemaps, 0, iRemapTableSize * sizeof(uint32));
    g_pSysInterface->GetOption("PrintEngineInfo", 0);

    ZBaseGeom *BaseGeoms[lNrPackedGeoms];

    uint32 lGroupInfoOffset;
    SGeomTypeCounters *pGeomCounterTable;
    SGeomTypeOffsets GeomTypeOffsets[256];
    SGeomTypeOffsets *pGeomTypeOffset;
    uint32 lGroupNr;
    bool bNewGroup;
    uint32 lGeomsSize;
    uint32 lEventsSize;
    ZGROUP *pZGroup;

    lGroupInfoOffset = reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->StartQuad[5];
    pGeomCounterTable = reinterpret_cast<SGeomTypeCounters *>(const_cast<char *>(pGeomsData) + lGroupInfoOffset + sizeof(uint32));

    pGeomTypeOffset = GeomTypeOffsets;
    lGroupNr = 1;
    bNewGroup = true;

    lGeomsSize = lNrBaseGeoms * sizeof(ZBaseGeom);
    lEventsSize = lEventLength + 0x57800;
    if (lGeomsSize < 0x40000) {
        lGeomsSize = 0x40000;
    }
    if (lExtraGeomsSize < 0x40000) {
        lExtraGeomsSize = 0x40000;
    }
    if (lEventsSize < 0x40000) {
        lEventsSize = 0x40000;
    }

    if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m10_main")) {
        lEventsSize = lEventLength + 0x70800;
    }
    if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m09_main")) {
        lEventsSize = lEventLength + 0x53000;
    }
#if !defined(OPENBLOOD_TARGET_PS2)
    lEventsSize *= NATIVE_EVENT_GROWTH;
#endif

    if (!m_pGeomBuffer) {
        m_pGeomBuffer = new ZGeomBuffer(lGeomsSize, lExtraGeomsSize, 0x5000 * sizeof(uintptr), lEventsSize);
    }
    if (!m_pRoot) {
        m_pRoot = AllocRootGroup();
        if (m_pRoot) {
            m_pRoot->MakeDynamicContainer(true);
        }
    }

    pZGroup = m_pRoot;

    for (uint32 a = 0; a != lNrPackedGeoms; a++) {
        if ((a & 0x1f) == 0) {
            SetAllocSequencePercent(AS_GEOMS, 0, static_cast<float>(a) * 0.2f / static_cast<float>(lNrPackedGeoms));
        }

        uint32 lOffset = pPackedGeomsTree[a].lCompiledGeomOffset;
        uint32 lNrParents = lOffset >> 25;
        while (lNrParents--) {
            pGeomTypeOffset--;
            pZGroup = pZGroup->Parent();
        }

        if (bNewGroup) {
            uint32 lNrGeomsInGroup = 0;
            uint32 i;
            for (i = 0; i != GEOM_TYPE_LISTS; i++) {
                lNrGeomsInGroup += pGeomCounterTable[lGroupNr - 1].m_lTypeCounters[i];
            }
            if (lNrGeomsInGroup) {
                ZBaseGeom *pBaseGeomList = new ZBaseGeom;
                if (!pBaseGeomList) {
                    ZDebugBreak();
                }
                for (uint32 c = lNrGeomsInGroup - 1; c--;) {
                    new ZBaseGeom;
                }

                for (i = 0; i != GEOM_TYPE_LISTS; i++) {
                    if (pGeomCounterTable[lGroupNr - 1].m_lTypeCounters[i]) {
                        pGeomTypeOffset->GeomTypeBasePtrs[i] = pBaseGeomList;
                        pBaseGeomList += pGeomCounterTable[lGroupNr - 1].m_lTypeCounters[i];
                    } else {
                        pGeomTypeOffset->GeomTypeBasePtrs[i] = 0;
                    }
                }
            } else {
                for (i = 0; i != GEOM_TYPE_LISTS; i++) {
                    pGeomTypeOffset->GeomTypeBasePtrs[i] = 0;
                }
            }
            bNewGroup = false;
        }

        SCompiledGeom *pCompiledGeom = reinterpret_cast<SCompiledGeom *>(const_cast<char *>(pGeomsData) + (lOffset & 0x00ffffff) * sizeof(uint32));
        const char *pGeomName = pStaticBuffer + pCompiledGeom->lOffsetName;
        uint32 eListType = GetBaseGeomListType(pCompiledGeom);
        eListType += pCompiledGeom->cAssumedGeomDrawList * BGLT_SIZE;
        ZBaseGeom *pBaseGeom = pGeomTypeOffset->GeomTypeBasePtrs[eListType]++;

        bool bAllocGeom = true;
        if (!ForceExtraGeom()) {
            bAllocGeom = !pCompiledGeom->CanExtraGeomBeZero();
        }
        if (bAllocGeom) {
            ZGeomBuffer::Instance().AllocGeom(pGeomName, pCompiledGeom->lGeomType, pBaseGeom);
            if (pBaseGeom->GetGeom()) {
                pBaseGeom->GetGeom()->RegisterInstance(pBaseGeom->GetGeom()->GetOldClassInfo()->m_lSceneInstanceCount++);
            }
        }
        ZGeomBuffer::Instance().LockGeomCreation();
        prtCreatedGeoms->Add(pBaseGeom->GetRef());

        ZGEOM *pGeom = pBaseGeom->GetGeom();
        if (pGeom && pCompiledGeom->lExData) {
            CHUNKFILE *pExData = reinterpret_cast<CHUNKFILE *>(const_cast<char *>(pStaticBuffer) + pCompiledGeom->lExData);
            pGeom->CreateExData();
            if (g_pEngineData->IsInStaticBuffer(pExData)) {
                pGeom->pExData->_ExtraInitData = pExData;
            } else {
                uint32 lSize = pExData->GetSize();
                pGeom->pExData->_ExtraInitData = reinterpret_cast<CHUNKFILE *>(new char[lSize]);
                memcpy(pGeom->pExData->_ExtraInitData, pExData, lSize);
            }
        }

        pBaseGeom->m_uListID = pPackedGeomsTree[a].lLightListID;
        pZGroup = CorrectEditorDestGroup(pCompiledGeom, pZGroup);

        uint32 lControl = (pCompiledGeom->lGeomAndGroupCon & 0xfffff) | pBaseGeom->Control();
        if (lControl & 0x8080) {
            lControl |= 0x8080;
        } else {
            pBaseGeom->m_uListID = 0;
        }

        if (pMakeDynArray && (lControl & BASEGEOM_Dynamic)) {
            SMakeGeomDynamic DynGeom = { pBaseGeom->GetRef(), lControl };
            pMakeDynArray->Add(DynGeom);
            lControl &= ~(BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign);
        }

        pBaseGeom->SetControl(lControl, ~lControl);
        pZGroup->AttachGeom(pBaseGeom, false);
        pBaseGeom->SetControl(pBaseGeom->Control(), ~pBaseGeom->Control());

        if (pCompiledGeom->lGeomType & 0x100000) {
            lGroupNr++;
        }

        if (lOffset & 0x1000000) {
            pZGroup = static_cast<ZGROUP *>(pBaseGeom->GetGeom());
            bNewGroup = true;
            pGeomTypeOffset++;
        }

        if (IsGeomType<ZGROUP>(pBaseGeom)) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->GetGeom());
            uint32 lGroupControl = (pCompiledGeom->lGeomAndGroupCon & 0xff000000) | pGroup->GroupControl();
            pGroup->SetGroupControl(lGroupControl, ~lGroupControl);
        }

        pRemaps[pCompiledGeom->m_iGeomNr - 1] = pBaseGeom->GetRef();
        ZGeomBuffer::Instance().UnlockGeomCreation();
        BaseGeoms[a] = pBaseGeom;
    }

    ZInputStream in_stream(property_in_stream);
    ZPackedInput in(in_stream, 0);
    LoadZDefines(in);

    if (m_pPathfinder4Data) {
        m_pPathfinder4Data->RemapDoorRefs(pRemaps, iRemapTableSize);
    }
    g_pGameData->RemapRefs(pRemaps, iRemapTableSize);
    ZMessageResolver::GetResolvers().ResolveAll();

    g_iLoadPropertiesProgress = 0;
    g_iLoadPropertiesTotal = lNrPackedGeoms;
    LoadProperties(lNrPackedGeoms, BaseGeoms, in);

    bool simple_repack_flag;
    if (lNrPackedGeoms) {
        in.Exchange("SimpleRepack", simple_repack_flag);
    }
    in.End();

    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->BaseGeom(); pBaseGeom;
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (IsGeomType<ZROOM>(pBaseGeom)) {
            static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom)->RemapRefs(pRemaps, iRemapTableSize);
        }
    }

    if (!g_pSysInterface->m_bDisableLight && reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->StartQuad[6]) {
        const char *pLightTableData = pGeomsData + reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)->StartQuad[6];
        uint32 lLightTableSize = *reinterpret_cast<const uint32 *>(pLightTableData);
        char *pLightTable = new char[lLightTableSize];
        memcpy(pLightTable, pLightTableData + sizeof(uint32), lLightTableSize);
        m_pListUser = new CListUser(pLightTable);
        m_pListUser->ConvertOffsetsToRefs(pRemaps);
    }

    m_pGeomBuffer->InitResourceGeoms(const_cast<SPackedGeomsHeader *>(reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData)));
    BS_Runtime::ZMaterialDescriptionDB::Instance().RemapGeoms(pRemaps);
}

// 0x0014327c: ZEngineDataBase::LoadZDefines (880 bytes)
void ZEngineDataBase::LoadZDefines(IInputSerializerStream &in) {
    uint32 number_of_z_defines;
    in.ExchangeContainer("ZDefines", number_of_z_defines);
    while (number_of_z_defines--) {
        const char *name;
        in.Exchange("Name", name);
        uint32 type;
        in.Exchange("Type", type);
        switch (type) {
        case CCOM_TYPE_INT32: {
            uint32 size;
            in.Exchange("Size", size);
            int32 data[size];
            in.ExchangeArray("Data", data, size);
            g_pEngineData->GetSceneCom()->SetVal(name, data, size, CCOM_TYPE_INT32);
            break;
        }
        case CCOM_TYPE_FLOAT: {
            uint32 size;
            in.Exchange("Size", size);
            float data[size];
            in.ExchangeArray("Data", data, size);
            g_pEngineData->GetSceneCom()->SetVal(name, data, size, CCOM_TYPE_FLOAT);
            break;
        }
        case CCOM_TYPE_STRING: {
            const char *data;
            in.Exchange("Data", data);
            g_pEngineData->GetSceneCom()->SetVal(name, data, CCOM_TYPE_STRING);
            break;
        }
        case CCOM_TYPE_FILE: {
            const char *data;
            in.Exchange("Data", data);
            g_pEngineData->GetSceneCom()->SetVal(name, data, CCOM_TYPE_FILE);
            break;
        }
        case CCOM_TYPE_GEOMREF: {
            const char *id;
            in.Exchange("Data", id);
            REF data = GetREFByName(id);
            g_pEngineData->GetSceneCom()->SetVal(name, data, CCOM_TYPE_GEOMREF);
            break;
        }
        case CCOM_TYPE_GEOMREFTAB: {
            REFTAB32 data;
            uint32 size;
            in.ExchangeContainer(name, size);
            while (size--) {
                const char *id;
                in.Exchange(ZToken::Void, id);
                data.Add(GetREFByName(id));
            }
            g_pEngineData->GetSceneCom()->SetVal(name, &data, CCOM_TYPE_GEOMREFTAB);
            break;
        }
        default:
            ZDebugBreak();
            break;
        }
    }
}

// 0x001435ec: ZEngineDataBase::LoadProperties (52 bytes)
void ZEngineDataBase::LoadProperties(const uint32 lNrPackedGeoms, ZBaseGeom **BaseGeoms, IInputSerializerStream &in) {
    if (lNrPackedGeoms != 0) {
        LoadPropertiesRecursive(in, BaseGeoms, *m_pRoot->m_pBaseGeom);
    }
}

// 0x00143620: ZEngineDataBase::LoadPropertiesRecursive (756 bytes)
void ZEngineDataBase::LoadPropertiesRecursive(IInputSerializerStream &in, ZBaseGeom **&BaseGeoms, ZBaseGeom &object) {
    g_iLoadPropertiesProgress++;
    if ((g_iLoadPropertiesProgress & 0x1f) == 0) {
        if (g_iLoadPropertiesTotal > 0) {
            float pct = static_cast<float>(g_iLoadPropertiesProgress) * 0.7f / static_cast<float>(g_iLoadPropertiesTotal) + 0.2f;
            if (pct > 1.0f) {
                pct = 1.0f;
            }
            SetAllocSequencePercent(AS_GEOMS, 0, pct);
        }
    }
    ZGEOM *pExtraGeom = object.m_pExtraGeom;
    in.Exchange(pExtraGeom->Name(), *pExtraGeom);
    static ZTokenCache ControllerToken("Controllers");
    uint32 n_controllers;
    in.ExchangeContainer(ControllerToken, n_controllers);
    while (n_controllers--) {
        static ZTokenCache ControllerNameToken("ControllerName");
        const char *controller_name;
        in.Exchange(ControllerNameToken, controller_name);
        ZBaseConRout *event = object.m_pExtraGeom->AddEvent(controller_name);
        if (event) {
            in.Exchange(ZToken::Void, *event);
            event->RegisterInstance(event->m_pRoutClassInfo->m_lSceneInstanceCount++);
        } else {
            in.SkipObject();
        }
    }
    ValidateGeom(&object);
    uint32 number_of_geoms;
    in.ExchangeContainer("Children", number_of_geoms);
    if (number_of_geoms) {
        while (number_of_geoms--) {
            ZBaseGeom &base_geom = **BaseGeoms++;
            LoadPropertiesRecursive(in, BaseGeoms, base_geom);
        }
    }
}

// 0x00143914: ZEngineDataBase::CountNrGeoms (520 bytes)
void ZEngineDataBase::CountNrGeoms(uint32 &lNrBaseGeoms, uint32 &lExtraGeomsSize, SGeomTypeCount *pGeomTypeCount, endian_uint32 lNrGeomTypes) {
    if (!m_pRoot) {
        lNrBaseGeoms++;
        lExtraGeomsSize += 0x50;
    }
    for (uint32 i = 0; i != lNrGeomTypes; i++) {
        lNrBaseGeoms += pGeomTypeCount[i].m_lGeomCount;
        ZGEOMCLASSINFO *pGeomClassInfo = g_pEngineData->GetGeomClassInfo(pGeomTypeCount[i].m_lGeomType);
        uint32 lExtraGeomSize;
        if (pGeomClassInfo) {
            lExtraGeomSize = pGeomClassInfo->m_lSize;
        } else {
            lExtraGeomSize = 0x10;
        }
        lExtraGeomsSize += pGeomTypeCount[i].m_lGeomCount * lExtraGeomSize;
        if (!ForceExtraGeom()) {
            lExtraGeomsSize -= lExtraGeomSize * pGeomTypeCount[i].m_lNoNeedExtraGeom;
        }
    }
    lExtraGeomsSize += 0x7800;
    lNrBaseGeoms += 0x112;
    if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "_main")) {
        if (!stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m00")) {
            if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m10")) {
                lExtraGeomsSize += 0xFFFB5000;
                lNrBaseGeoms -= 0x76C;
            } else if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m09")) {
                lExtraGeomsSize += 0xFFFB5000;
                lNrBaseGeoms -= 0x8FC;
            } else {
                lExtraGeomsSize += 0xFFFCE000;
                lNrBaseGeoms -= 0x708;
            }
        }
    }
}

// 0x00143b1c: ZEngineDataBase::CreateDefaultCam (408 bytes)
ZCAMERA *ZEngineDataBase::CreateDefaultCam(ZCAMERA *pCamera) {
    M33 m0;
    V3 p0;
    zmath::vset(p0, 0.0f, 50.0f, -200.0f);
    if (!pCamera) {
        pCamera = static_cast<ZCAMERA *>(g_pEngineData->m_pRoot->CreateGeom("DefaultCam", GEOMCLASS_Camera, true));
    }
    pCamera->CameraCon |= CAMERA_HM3_CLASS | CAMERA_HM3_MAIN_CLASS;
    uint32 lRoomCount = 0;
    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pBaseGeom;
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (IsGeomType<ZROOM>(pBaseGeom)) {
            lRoomCount++;
        }
    }
    if (lRoomCount == 1) {
        pCamera->CameraCon |= CAMERA_DISABLE_GATES;
    }
    pCamera->BackCol = 0x404040;
    mreset(m0);
    pCamera->SetMatPos(m0, p0);
    pCamera->AddEvent("ZCAMERA_PreviewCamera");
    pCamera->CameraListPri = 0x40000000;
    return pCamera;
}

// 0x00143cb4: ZEngineDataBase::InitPathfinder4Data (144 bytes)
void ZEngineDataBase::InitPathfinder4Data(const char *pPathfinder4Data) {
    const uint32 lLength = *reinterpret_cast<const uint32 *>(pPathfinder4Data);
    const char *pData = pPathfinder4Data + sizeof(uint32);
    if (pData && lLength) {
        char *pCopy = new char[lLength];
        memcpy(pCopy, pData, lLength);
        m_pPathfinder4Data = PF4::CreatePathFinder(pCopy);
        m_pEntityTracker = new ZEntityTracker(m_pPathfinder4Data);
    }
}

// 0x00143d44: ZEngineDataBase::AllocSequence (5788 bytes)
void ZEngineDataBase::AllocSequence(ZSWScene *pSceneWrapper) {
    g_pSysInterface->ResetClassInstanceCount();
    g_pSysInterface->Reset_TimeMultiplier_Lock();
    g_pSysInterface->Set_TimeMultiplier(1.0f);
    if (g_pGameData)
        g_pGameData->OnLevelChangeBegin();
    char *control_buffer;
    char *data_buffer;
    size_t control_length;
    size_t data_length;
    IInputStream *control_stream = ZLoadGameInfoBase::CreateControlStream();
    IInputStream *data_stream = ZLoadGameInfoBase::CreateDataStream();
    if (control_stream) {
        static const int SAVE_GAME_SIZE_CONTROL = 0x6400;
        static const int SAVE_GAME_SIZE_DATA = 0xa8400;
        m_LoadingGame = true;
        ZEngineDataCRCInputStream crc_data_stream(*data_stream);
        ZEngineDataCRCInputStream crc_control_stream(*control_stream);
        ISysMem::Instance().GetAllocator(DEFAULT_MEM)->SetAllocDirection(ISysMem::AD_BACKWARD);
        control_buffer = new char[SAVE_GAME_SIZE_CONTROL];
        data_buffer = new char[SAVE_GAME_SIZE_DATA];
        ISysMem::Instance().GetAllocator(DEFAULT_MEM)->SetAllocDirection(ISysMem::AD_FORWARD);
        control_length = crc_control_stream.Read(control_buffer, SAVE_GAME_SIZE_CONTROL);
        data_length = crc_data_stream.Read(data_buffer, SAVE_GAME_SIZE_DATA);
        delete control_stream;
        control_stream = 0;
        delete data_stream;
        data_stream = 0;
        if (control_length == static_cast<size_t>(-1) || data_length == static_cast<size_t>(-1)) {
            g_pEngineData->GetGlobalCom()->SetVal("bLoadGameFailed", true, CCOM_TYPE_BOOL);
            m_LoadingGame = false;
            delete[] control_buffer;
            delete[] data_buffer;
        }
    }
    PauseScene(false);
    g_pSysInterface->InitActionMap();
    g_pSysInterface->GetConfiguration()->Apply();
    EngineGeomControl.SetChangeDetection(false);
    ZCollisionBase::InitCollision(false);
    int32 lPrimsSize = GetPrimsSize();
    int32 lTextureSize = GetTextureSize();
    int32 lStaticSize = GetStaticSize();
    SetAllocSequencePercent(AS_DLCLOAD, 0, 0.0f);
    if (lTextureSize < 0 || lPrimsSize < 0 || lStaticSize < 0) {
        const int32 lSize = lTextureSize;
        if (lSize >= 0) {
            if (lPrimsSize < 0 || lStaticSize < 0)
                ZDebugBreak();
        } else {
            ZDebugBreak();
        }
    }
    SetupMemoryBuffers(m_FileName);
    int32 lPrimBufferPadding = 0x10000;
    char *pPrimsData = new char[lPrimsSize + lPrimBufferPadding];
    char *pStaticBuffer = new char[lStaticSize];
    GetStaticData(pStaticBuffer, lStaticSize);
    m_pStaticBuffer = pStaticBuffer;
    m_lStaticBufferLength = lStaticSize;
    GetPrimsData(pPrimsData, lPrimsSize);
    if (m_pLocaleResources)
        m_pLocaleResources->LoadFile(CalcCacheFileName("loc"));
    char *pSoundData = 0;
    uint32 iSoundDataSize = 0;
    if (g_pSysInterface->m_pSoundDll) {
        iSoundDataSize = GetSoundDataSize();
        if (iSoundDataSize != 0xffffffff) {
            pSoundData = new char[iSoundDataSize];
            GetSoundData(pSoundData, iSoundDataSize);
        }
    }
    int32 lAnimsSize = GetAnimsSize();
    if (lAnimsSize > 0) {
        m_pPackedAnims = reinterpret_cast<CHUNKFILE *>(new char[lAnimsSize]);
        m_lPackedAnimsLength = lAnimsSize;
        GetAnimsData(m_pPackedAnims, lAnimsSize);
    }
    LoadRoomTrees();
    LoadBoundTrees();
    LoadSoundGraph();
    LoadPackedStaticGameLevelData();
    uint32 lGeomsSize = GetGeomsSize();
    char *pGeomsData = new char[(lGeomsSize + 15) & 0xfffffff0];
    GetGeomsData(pGeomsData, lGeomsSize);
    int32 lGeomFilesSize = GetGeomFilesSize();
    ZPackedDataChunk pdc;
    CHUNKFILE *pGeomFiles = 0;
    uint32 lGeomFilesAllocSize = 0;
    if (lGeomFilesSize > 0) {
        char *pTempFiles = new char[(lGeomFilesSize + 15) & 0xfffffff0];
        GetGeomFilesData(pTempFiles, lGeomFilesSize);
        pdc.setCustomBuffer(pTempFiles);
        int32 lUnpackedLength = pdc.unpackedLength();
        lGeomFilesAllocSize = (lUnpackedLength + 15) & 0xfffffff0;
        IDraw::Instance().InitAllocation();
        pGeomFiles = static_cast<CHUNKFILE *>(IDraw::Instance().Alloc(lGeomFilesAllocSize, 0, 0));
        pdc.unzip(pGeomFiles, lUnpackedLength);
        delete pTempFiles;
        g_pSysFile->UseBig(pGeomFiles, "GeomFiles");
    } else {
        g_pSysFile->RemoveAllBigs();
        IDraw::Instance().InitAllocation();
    }
    if (g_pSysInterface->m_pSoundDll) {
        if (pSoundData)
            g_pSysInterface->m_pSoundDll->InstallSounds(pSoundData, iSoundDataSize);
        zstring filename;
        g_pSysInterface->m_pSoundDll->GetStreamFilename(filename);
        g_pSysInterface->m_pSoundDll->InstallStreamWaves(0, filename.c_str());
        g_pSysInterface->m_pSoundDll->InstallWaveHeaders(GetWaveHeaderDataSize(), CalcCacheFileName("whd"));
        g_pSysInterface->m_pSoundDll->InstallWaves(GetWaveDataSize(), CalcCacheFileName("wav"));
    }
    bool bAllocatedInVisibleBuffer = false;
    int iAlignedUnpackedGeomsSize;
    {
        pdc.setCustomBuffer(pGeomsData);
        int32 lUnpackedLength = pdc.unpackedLength();
        if (ISysMem::Exists())
            ISysMem::Instance().SetAllocDirection(ISysMem::AD_BACKWARD);
        iAlignedUnpackedGeomsSize = (lUnpackedLength + 15) & 0xfffffff0;
        char *pHighGeomsData;
        if (iAlignedUnpackedGeomsSize < IDraw::Instance().GetLargestFreeBlock()) {
            bAllocatedInVisibleBuffer = true;
            pHighGeomsData = static_cast<char *>(IDraw::Instance().Alloc(iAlignedUnpackedGeomsSize, 0, 0));
        } else {
            ZDebugBreak();
            pHighGeomsData = new char[iAlignedUnpackedGeomsSize];
        }
        if (ISysMem::Exists())
            ISysMem::Instance().SetAllocDirection(ISysMem::AD_FORWARD);
        pdc.unzip(pHighGeomsData, lUnpackedLength);
        delete pGeomsData;
        pGeomsData = pHighGeomsData;
    }
    const SPackedGeomsHeader *pHeader = reinterpret_cast<const SPackedGeomsHeader *>(pGeomsData);
    if (pHeader->m_iWeaponPrimsOffset)
        if (g_pGameData)
            g_pGameData->InitWeaponHandles(reinterpret_cast<uint32 *>(pStaticBuffer + pHeader->m_iWeaponPrimsOffset));
    g_pRenderDll->CreatePrimControl();
    if (pHeader->m_iWeaponPrimsOffset && stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "_main"))
        PurgePrimBuffer();
    uint32 lNewSize = g_pRenderDll->CompactPrimBuffer(pPrimsData, lPrimsSize) + lPrimBufferPadding;
    g_pRenderDll->InstallPrimBuffer(pPrimsData, lNewSize);
    static_cast<ZSysMem &>(ISysMem::Instance()).Shrink(pPrimsData, lNewSize);
    InstallTextureBuffer();
    BS_Runtime::ZMaterialDescriptionDB::Create(reinterpret_cast<unsigned char *>(pStaticBuffer),
        pHeader->m_iMaterialDescOffset);
    if (m_pPackedAnims) {
        CHUNKFILE *pAnimationData = m_pPackedAnims->FindChild(ANIMCHUNK_MANAGER_DATA);
        if (pAnimationData) {
            m_AnimationManager = new Animation::Manager();
            m_AnimationManager->LoadDataBlock(pAnimationData->Data(), pAnimationData->GetFileLen());
        }
    }
    uint32 iOffsetPathfinder4Data = pHeader->m_lOffsetPathfinder4Data;
    if (iOffsetPathfinder4Data) {
        char *pPathfinder4Data = pGeomsData + iOffsetPathfinder4Data;
        InitPathfinder4Data(pPathfinder4Data);
    }
    if (pHeader->m_lPhysicsDataOffset != 0xffffffff) {
        if (!InitPhysicsData(reinterpret_cast<const unsigned char *>(pStaticBuffer + pHeader->m_lPhysicsDataOffset)))
            ZDebugBreak();
    }
    g_pSysInterface->UnlockRefs();
    LockMinMax();
    CreatePackedStaticGameLevelData();
    if (pHeader->m_iWeaponPrimsOffset)
        if (g_pGameData)
            g_pGameData->InitWeaponHandles(reinterpret_cast<uint32 *>(pStaticBuffer + pHeader->m_iWeaponPrimsOffset));
    REFTAB32 rtCreatedGeoms;
    MakeDynArray MakeDynArray;
    IInputStream *property_in_stream = CreatePropertyInputStream();
    CreateGeoms(&rtCreatedGeoms, &MakeDynArray, pGeomsData, pStaticBuffer, *property_in_stream);
    delete property_in_stream;
    CleanupPropertyData();
    g_pSysFile->RemoveAllBigs();
    if (bAllocatedInVisibleBuffer)
        IDraw::Instance().Free(pGeomsData, iAlignedUnpackedGeomsSize);
    else
        delete pGeomsData;
    if (!g_pSysInterface->WindowFirst->GetCamera(0)) {
        ZCAMERA *pZCamera = CreateDefaultCam(0);
        if (pZCamera)
            g_pSysInterface->WindowFirst->AddCamera(pZCamera, 0, 0.0f);
    }
    int iTotalWaterPatches = 0;
    CheckAndMakeStaticContainer();
    g_pSysInterface->ClearTime();
    UnlockMinMax();
    CalcAllMinMax();
    g_pEngineData->m_pRoot->CalcRoomCenSizeRecur();
    MakeDynamicGeomsDynamic(&MakeDynArray);
    CreateRoomTrees();
    CreateBoundTrees();
    m_pRoot->CreateDynamicTrees();
    MakeAutoAssignGeomsAutoAssign(&MakeDynArray);
    PackHookMissingOnlyInitialize();
    m_pStaticBuffer = pStaticBuffer;
    m_lStaticBufferLength = lStaticSize;
    ClearSaveLoadFlags();
    g_pWaterManager = 0;
    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pBaseGeom;
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (IsGeomType<ZSTDOBJ>(pBaseGeom)) {
            const SPrims *pPrim = ResolvePrim(pBaseGeom->GetPrimHandle());
            if (pPrim && pPrim->lType == PRIMTYPE_WATER_PATCH)
                iTotalWaterPatches++;
        }
    }
    if (iTotalWaterPatches > 0)
        g_pWaterManager = new ZWaterManager(iTotalWaterPatches);
    MarkRunTime();
    EngineGeomControl.SetChangeDetection(true);
    if (g_pGameData)
        g_pGameData->OnLevelChangeLoadDone();
    CreateSoundGraph();
    if (g_pSysInterface->GetOption("ShowPackStatistics", 0))
        DumpUsedResources();
    if (lGeomFilesSize > 0) {
        g_pSysFile->RemoveBig("GeomFiles");
        IDraw::Instance().Free(pGeomFiles, lGeomFilesAllocSize);
    }
    Init();
    float pct = 0.9499999f;
    SetAllocSequencePercent(AS_GEOMS, 0, pct);
    if (m_LoadingGame) {
        ZSaveMemoryManagerFake save_memory_manager;
        ZMemoryInputStream control_stream1(control_buffer, control_length);
        ZMemoryInputStream data_stream1(data_buffer, data_length);
        IInputStream &control_stream2 = control_stream1;
        ZCompressedInputStream data_stream2(data_stream1);
        ZInputStream control_stream3(control_stream2);
        ZInputStream data_stream3(data_stream2);
        ZPackedInput input(control_stream3, &data_stream3);
        EngineGeomControl.UpdateMovedGeoms();
        EngineGeomControl.SetChangeDetection(false);
        input.Exchange<ZEngineDataBase>("EngineDataBase", *this);
        input.End();
        EngineGeomControl.SetChangeDetection(true);
        for (const ZBaseGeom *pBaseGeom = m_pRoot->m_pBaseGeom; pBaseGeom; m_pRoot->RecurGetNext(&pBaseGeom)) {
            if (strcmp(pBaseGeom->Name(), "MOVETOCREATION"))
                const_cast<ZBaseGeom *>(pBaseGeom)->UpdateMovedGeom();
        }
        delete[] data_buffer;
        delete[] control_buffer;
        delete control_stream;
        delete data_stream;
    }
    ZLoadGameInfoBase::Destroy();
    for (ZRender *pWindow = g_pSysInterface->WindowFirst; pWindow; pWindow = pWindow->Nxt)
        pWindow->AllocateDrawBuffers();
    pct = 0.99999994f;
    SetAllocSequencePercent(AS_GEOMS, 0, pct);
    PostInit();
    LockMinMax();
    PostInit2();
    bool bStartMoviesNotPlaying = m_LoadingGame;
    m_LoadingGame = false;
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Init2();
    g_pSysInterface->LockRefs();
    if (!bStartMoviesNotPlaying) {
        if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "M00_main")
            || stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "M01_main")
            || stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "M06_main")
            || stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "M11_main"))
            SysInput::instance->IsDialogAllowed(false);
    }
    SysInput::instance->ResetTables(true);
    if (g_pGameData)
        g_pGameData->OnLevelChangeFinish();
    DEBUG_WhenToPrintMemory = g_pSysInterface->m_lFrameCount + 10;
}

// 0x001453e0: ZEngineDataBase::PurgePrimBuffer (1016 bytes)
OBM_FN void ZEngineDataBase::PurgePrimBuffer() {
    SWeaponPrimRecord *pTotalPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetTotalWeaponPrims());
    SWeaponPrimRecord *pUsedPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetUsedWeaponPrims());
    SWeaponPrimRecord *pBigPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetBigWeaponPrims());
    int32 lTotalCount = g_pGameData->GetTotalWeaponPrimsCount();
    int32 lUsedCount = g_pGameData->GetUsedWeaponPrimsCount();
    int32 lBigCount = g_pGameData->GetBigWeaponPrimsCount();
    SWeaponPathHash aWeaponHashes[WEAPON_HASH_WORD_CAPACITY / WEAPON_HASH_WORDS];
    uint32 aKeptPrimHandles[WEAPON_HASH_WORD_CAPACITY];
    int lWeaponHashWords = CComRead(g_pEngineData->GetGlobalCom(), "WeaponHashesCount");
    if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m00_main")) {
        lWeaponHashWords = 0;
    }
    if (lWeaponHashWords) {
        g_pEngineData->GetGlobalCom()->GetVal("WeaponHashes", reinterpret_cast<char *>(aWeaponHashes));
    }
    if (lTotalCount) {
        for (int i = 0; i < lWeaponHashWords / WEAPON_HASH_WORDS; i++) {
            for (int j = 0; j < lTotalCount; j++) {
                if (aWeaponHashes[i].lLow == pTotalPrims[j].PathHash.lLow
                    && aWeaponHashes[i].lHigh == pTotalPrims[j].PathHash.lHigh) {
                    aKeptPrimHandles[i] = pTotalPrims[j].lPrimHandle;
                    break;
                }
            }
        }
    }
    if (g_pSysInterface->GetOption("NoHitmanBigWeaponsPurge", 0)) {
        for (int i = 0; i < lBigCount; i++) {
            for (int j = 0; j < lTotalCount; j++) {
                if (pBigPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                    pTotalPrims[j].lPrimHandle = 0;
                }
            }
        }
    }
    for (int i = 0; i < lUsedCount; i++) {
        for (int j = 0; j < lTotalCount; j++) {
            if (pUsedPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lWeaponHashWords / WEAPON_HASH_WORDS; i++) {
        for (int j = 0; j < lTotalCount; j++) {
            if (aKeptPrimHandles[i] == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lTotalCount - 1; i++) {
        for (int j = i + 1; j < lTotalCount; j++) {
            if (pTotalPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lTotalCount; i++) {
        g_pRenderDll->m_pPrimControl->FreePrimData(pTotalPrims[i].lPrimHandle);
    }
}

// 0x001457d8: ZEngineDataBase::PackHookMissingOnlyInitialize (8 bytes)
void ZEngineDataBase::PackHookMissingOnlyInitialize() {
}

// 0x001457e0: ZEngineDataBase::CreatePackedStaticGameLevelData (8 bytes)
void ZEngineDataBase::CreatePackedStaticGameLevelData() {
}

// 0x001457e8: ZEngineDataBase::LoadPackedStaticGameLevelData (144 bytes)
void ZEngineDataBase::LoadPackedStaticGameLevelData() {
    ZStaticGameLevelData::Create();
    uint32 lSize = GetStaticGameLevelDataSize();
    if (lSize != 0xffffffff) {
        char *pData = new char[lSize];
        GetStaticGameLevelData(pData, lSize);
        ZStaticGameLevelData::Instance()->Load(pData);
    }
}

// 0x00145878: ZEngineDataBase::MakeDynamicGeomsDynamic (112 bytes)
void ZEngineDataBase::MakeDynamicGeomsDynamic(MakeDynArray *pMakeDynArray) {
    for (uint32 i = 0; i != pMakeDynArray->m_lNrEntries; i++) {
        ZGeomBuffer::m_Instance->GeomRefToBasePtr(pMakeDynArray->m_Array[i].rGeom)->MakeDynamic(true);
    }
}

// 0x001458e8: ZEngineDataBase::MakeAutoAssignGeomsAutoAssign (128 bytes)
void ZEngineDataBase::MakeAutoAssignGeomsAutoAssign(MakeDynArray *pMakeDynArray) {
    for (uint32 i = 0; i != pMakeDynArray->m_lNrEntries; i++) {
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pMakeDynArray->m_Array[i].rGeom);
        if (pMakeDynArray->m_Array[i].lControl & BASEGEOM_AutoRoomAssign) {
            pBaseGeom->SetAutoRoomAssign(true);
        }
    }
}

// 0x00145968: ZEngineDataBase::MarkRunTime (24 bytes)
void ZEngineDataBase::MarkRunTime() {
    if (!m_bRunTime) {
        m_bRunTime = true;
    }
}

// 0x00145980: ZEngineDataBase::MarkNonRunTime (20 bytes)
void ZEngineDataBase::MarkNonRunTime() {
    if (m_bRunTime) {
        m_bRunTime = false;
    }
}

// 0x00145994: ZEngineDataBase::RunTime (8 bytes)
bool ZEngineDataBase::RunTime() {
    return m_bRunTime;
}

// 0x0014599c: ZEngineDataBase::GeomPtrToRef (24 bytes)
REF ZEngineDataBase::GeomPtrToRef(const ZGEOM *pExtraGeom) {
    return m_pGeomBuffer->GeomPtrToRef(pExtraGeom);
}

// 0x001459b4: ZEngineDataBase::GeomRefToPtr (24 bytes)
ZGEOM *ZEngineDataBase::GeomRefToPtr(REF GeomRef) { return m_pGeomBuffer->GeomRefToPtr(GeomRef); }

// 0x001459cc: ZEngineDataBase::CheckAndMakeStaticContainer (8 bytes)
void ZEngineDataBase::CheckAndMakeStaticContainer() {
}

// 0x001459d4: ZEngineDataBase::DeleteAllGeoms (88 bytes)
void ZEngineDataBase::DeleteAllGeoms() {
    if (m_pRoot) {
        m_pRoot->Delete();
        m_pRoot = 0;
    }
    if (m_pGeomBuffer) {
        delete m_pGeomBuffer;
        m_pGeomBuffer = 0;
    }
}

// 0x00145a2c: ZEngineDataBase::FreeLightTable (72 bytes)
void ZEngineDataBase::FreeLightTable() {
    if (m_pListUser) {
        delete m_pListUser;
        m_pListUser = 0;
    }
}

// 0x00145a74: ZEngineDataBase::CreateRoomTrees (8 bytes)
void ZEngineDataBase::CreateRoomTrees() {
}

// 0x00145a7c: ZEngineDataBase::LoadRoomTrees (232 bytes)
void ZEngineDataBase::LoadRoomTrees() {
    int32 lCollisionDataSize = GetRoomColiTreeSize();
    if (lCollisionDataSize != -1) {
        m_pRoomColiTreeData = new char[lCollisionDataSize];
        GetRoomColiTreeData(m_pRoomColiTreeData, lCollisionDataSize);
        ZCollisionBase::s_pCollisionBase->InstallCollisionBuffer(m_pRoomColiTreeData, lCollisionDataSize);
    }
    int32 lInsideDataSize = GetRoomInsideTreeSize();
    if (lInsideDataSize != -1) {
        m_pRoomInsideTreeData = new char[lInsideDataSize];
        GetRoomInsideTreeData(m_pRoomInsideTreeData, lInsideDataSize);
        ZCollisionBase::s_pCollisionBase->InstallInsideBuffer(m_pRoomInsideTreeData, lInsideDataSize);
    }
}

// 0x00145b64: ZEngineDataBase::CreateBoundTrees (476 bytes)
void ZEngineDataBase::CreateBoundTrees() {
    if (!m_pPackedTreeData) {
        return;
    }
    char *pOctreeBuffer = static_cast<char *>(m_pPackedTreeData);
    if (*reinterpret_cast<uint32 *>(pOctreeBuffer)) {
        g_pEngineData->m_pRoot->MakeStaticContainer(true);
    }
    pOctreeBuffer += 0x10;
    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pBaseGeom;
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (IsGeomType<ZGROUP>(pBaseGeom) && IsGeomType<ZTreeGroup>(pBaseGeom)) {
            ZTreeGroup *pTreeGroup = static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom);
            if (pTreeGroup->IsStaticContainer()) {
                pOctreeBuffer = pTreeGroup->LoadBoundTrees(pOctreeBuffer);
            }
        }
    }
    for (;;) {
        endian_uint32 lTotalSize = *reinterpret_cast<endian_uint32 *>(pOctreeBuffer);
        if (lTotalSize == 0xffffffff) {
            break;
        }
        pOctreeBuffer = ZCollisionBase::s_pCollisionBase->LoadInternColiTree(pOctreeBuffer);
    }
    pOctreeBuffer += 4;
    ZCollisionBase::s_pCollisionBase->LoadUniqueSubStripInfo(
        pOctreeBuffer, m_lPackedTreeDataLength - (pOctreeBuffer - static_cast<char *>(m_pPackedTreeData)));
}

// 0x00145d40: ZEngineDataBase::LoadBoundTrees (124 bytes)
void ZEngineDataBase::LoadBoundTrees() {
    if (!m_lPackedTreeDataLength) {
        m_lPackedTreeDataLength = GetTreesSize();
        if (!m_lPackedTreeDataLength || m_lPackedTreeDataLength == 0xffffffff) {
            m_lPackedTreeDataLength = 0;
            return;
        }
    }
    if (!m_pPackedTreeData) {
        m_pPackedTreeData = new char[m_lPackedTreeDataLength];
        GetTreesData(m_pPackedTreeData, m_lPackedTreeDataLength);
    }
}

// 0x00145dbc: ZEngineDataBase::DeleteBoundTrees (60 bytes)
void ZEngineDataBase::DeleteBoundTrees() {
    if (m_pPackedTreeData) {
        delete static_cast<char *>(m_pPackedTreeData);
        m_pPackedTreeData = 0;
    }
    m_lPackedTreeDataLength = 0;
}

// 0x00145df8: ZEngineDataBase::LoadSoundGraph (148 bytes)
void ZEngineDataBase::LoadSoundGraph() {
    if (g_pSysInterface->m_pSoundDll) {
        int32 lDataSize = GetSoundGraphSize();
        if (lDataSize > 0) {
            char *pData = new char[lDataSize];
            GetSoundGraphData(pData, lDataSize);
            g_pSysInterface->m_pSoundDll->InstallSoundGraph(pData, lDataSize);
        }
    }
}

// 0x00145e8c: ZEngineDataBase::CreateSoundGraph (56 bytes)
void ZEngineDataBase::CreateSoundGraph() {
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->InitializeSoundGraph();
    }
}

// 0x00145ec4: ZEngineDataBase::Init (232 bytes)
void ZEngineDataBase::Init() {
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_Init;
    g_pEngineData->m_pRoot->DoInit();
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_Init;
    m_EventList.DoInit();
    if (g_pGameData) {
        g_pGameData->Init();
    }
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_Init2;
    g_pEngineData->m_pRoot->DoInit();
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_Init2;
    m_EventList.DoInit();
    if (g_pGameData) {
        g_pGameData->Init2();
    }
}

// 0x00145fac: ZEngineDataBase::PostInit (92 bytes)
void ZEngineDataBase::PostInit() {
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_PostInit;
    g_pEngineData->m_pRoot->DoInit();
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_PostInit;
    m_EventList.DoInit();
}

// 0x00146008: ZEngineDataBase::PostInit2 (92 bytes)
void ZEngineDataBase::PostInit2() {
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_PostInit2;
    g_pEngineData->m_pRoot->DoInit();
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_PostInit2;
    m_EventList.DoInit();
}

// 0x00146064: ZEngineDataBase::GetZMsgName (60 bytes)
const char *ZEngineDataBase::GetZMsgName(ZMSG lMsgNumber) {
    if (lMsgNumber == 0) {
        return 0;
    }
    if (lMsgNumber >= 1024) {
        return "";
    }
    return m_pZMsgStrings[lMsgNumber];
}

// 0x001460a0: ZEngineDataBase::RegisterZDefine (8 bytes)
void ZEngineDataBase::RegisterZDefine(const char *pName, char *pFile, int32 Line) {}

// 0x001460a8: ZEngineDataBase::RegisterZMsg (536 bytes)
ZMSG ZEngineDataBase::RegisterZMsg(const char *pMsgName, uint32 lForcedValue, char *pFile, int32 Line) {
    if (!m_pZMessageHash) {
        m_pZMessageHash = new ZPStrHash<unsigned int>(1024);
    }
    MYSTR sLower = pMsgName;
    sLower.ToLower();
    ZMSG lMsgId = ScriptEngine::GetRegisterZMessageID(sLower);
    if (lMsgId) {
        return lMsgId;
    }
    uint32 *pMsg = m_pZMessageHash->Get(sLower);
    if (pMsg) {
        return *pMsg;
    }
    int32 lMsgNumber = lForcedValue;
    if (!lMsgNumber) {
        lMsgNumber = ++m_iNumRegisteredMessages;
    }
    m_pZMsgStrings[lMsgNumber] = sLower;
    m_pZMessageHash->Put(m_pZMsgStrings[lMsgNumber], lMsgNumber, true);
    return lMsgNumber;
}

// 0x001462c0: ZEngineDataBase::FreeMsgValues (320 bytes)
void ZEngineDataBase::FreeMsgValues() {
    for (int32 i = 1023; i != -1; i--) {
        m_pZMsgStrings[i] = 0;
    }
    if (m_pZMessageHash) {
        delete m_pZMessageHash;
    }
    m_pZMessageHash = 0;
    m_iNumRegisteredMessages = 0;
    ZMessageResolver::GetResolvers().ClearAll();
}

// 0x00146400: ZEngineDataBase::StartUp (248 bytes)
void ZEngineDataBase::StartUp() {
    g_pRenderDll->SetupWindow(g_pSysInterface->MainhWnd);
    MYSTR sSceneName = m_FileName;
    char *pSemi = strchr(sSceneName, ';');
    if (pSemi) {
        strcpy(m_FileName, pSemi + 1);
        *pSemi = 0;
    }
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->Initialize();
    }
    LoadScene(sSceneName);
    ControlSceneChange();
}

// 0x001464f8: ZEngineDataBase::CloseDown (12 bytes)
void ZEngineDataBase::CloseDown() {
    ZDebugBreak();
}

// 0x00146504: ZEngineDataBase::DeleteCheck (96 bytes)
void ZEngineDataBase::DeleteCheck(void *pMemory) {
    if (pMemory) {
        if (!IsInStaticBuffer(pMemory)) {
            delete static_cast<char *>(pMemory);
        }
    }
}

// 0x00146564: ZEngineDataBase::GetGlobalCom (12 bytes)
// The COM store is process-wide rather than part of the database instance.
CGlobalCom *ZEngineDataBase::GetGlobalCom() {
    return static_cast<CGlobalCom *>(g_pGlobalCom);
}

// 0x00146570: ZEngineDataBase::GetSceneCom (12 bytes)
CCom *ZEngineDataBase::GetSceneCom() { return &m_SceneCom; }

// 0x0014657c: ZEngineDataBase::AllocGeomCallEvent (96 bytes)
ZEventBase *ZEngineDataBase::AllocGeomCallEvent(ZGEOM *pGeom) {
    ZEventBufferTag eventBuffer;
    ZEventBase *pEvent = new (eventBuffer) ZEventBase;
    pEvent->m_fTimePassed = g_pSysInterface->FrameTime;
    pEvent->m_ClassCall = 1;
    return pEvent;
}

// 0x001465dc: ZEngineDataBase::GetGeomClassInfo (84 bytes)
ZGEOMCLASSINFO *ZEngineDataBase::GetGeomClassInfo(uint32 lType) {
    return ZGEOM::GetFactory().Find(lType);
}

// 0x00146630: ZEngineDataBase::InitAllocSequencePercent (16 bytes)
void ZEngineDataBase::InitAllocSequencePercent(ZSWScene *pSceneWrapper, bool bPacked) {
    m_fDisplayPercent = 0.0f;
    g_fDisplayPercentTarget = 0.0f;
}

// 0x00146640: ZEngineDataBase::EndAllocSequencePercent (8 bytes)
void ZEngineDataBase::EndAllocSequencePercent(ZSWScene *pSceneWrapper) {
    m_fDisplayPercent = 0.0f;
}

// 0x00146648: ZEngineDataBase::SetAllocSequencePercent (188 bytes)
V1 ZEngineDataBase::SetAllocSequencePercent(ALLOCSEQUENCESTATUS Status, const char *pText, float fPercent) {
    if (Status == AS_INCLUDESCENE) {
        return 0;
    }
    const float fStatusStart[7] = { 0.0f, 0.1f, 0.2f, 0.45f, 0.99f, 0.995f, 1.0f };
    const float fThreshold = m_fDisplayPercent + 0.002f;
    const float fStart = fStatusStart[Status];
    const float fEnd = fStatusStart[Status + 1];
    g_fDisplayPercentTarget = fEnd;
    const float fNewPercent = (fEnd - fStart) * fPercent + fStart;
    if (fThreshold < fNewPercent) {
        m_fDisplayPercent = fNewPercent;
        ZLoader_Sequence_Player::Set_Progress(fNewPercent);
    }
    return m_fDisplayPercent;
}

// 0x00146704: ZEngineDataBase::FreeScheduledUpdate (72 bytes)
void ZEngineDataBase::FreeScheduledUpdate() {
    if (m_pScheduledUpdate) {
        delete m_pScheduledUpdate;
        m_pScheduledUpdate = 0;
    }
}

// 0x0014674c: ZEngineDataBase::FreeRoutsLists (24 bytes)
void ZEngineDataBase::FreeRoutsLists() { m_EventList.Clear(); }

// 0x00146764: ZEngineDataBase::FreeSceneMemory (620 bytes)
void ZEngineDataBase::FreeSceneMemory() {
    g_pSysInterface->UnlockRefs();
    if (g_pSysInterface->WindowFirst) {
        IDraw::Instance().Flush();
    }
    if (ZCollisionBase::s_pCollisionBase) {
        ZCollisionBase::s_pCollisionBase->FreeSceneMemory();
    }
    BS_Runtime::ZMaterialDescriptionDB::Destroy();
    if (m_pRoomColiTreeData) {
        delete m_pRoomColiTreeData;
        m_pRoomColiTreeData = 0;
    }
    if (m_pRoomInsideTreeData) {
        delete m_pRoomInsideTreeData;
        m_pRoomInsideTreeData = 0;
    }
    if (m_pGlobalColiTreeData) {
        delete m_pGlobalColiTreeData;
        m_pGlobalColiTreeData = 0;
    }
    if (m_pEntityTracker) {
        delete m_pEntityTracker;
    }
    m_pEntityTracker = 0;
    if (m_pPathfinder4Data) {
        delete m_pPathfinder4Data;
    }
    m_pPathfinder4Data = 0;
    Animation::Manager *pManager = m_AnimationManager;
    if (pManager) {
        pManager->Clear();
        Animation::manager = 0;
        delete pManager;
    }
    m_AnimationManager = 0;
    DeleteBoundTrees();
    DeleteAllGeoms();
    FreeRoutsLists();
    FreeScheduledUpdate();
    if (ZStaticGameLevelData::Instance()) {
        ZStaticGameLevelData::Instance()->Destroy();
    }
    EngineGeomControl.Clear();
    FreeLightTable();
    m_SceneCom.Clear();
    if (m_pStaticBuffer) {
        char *pStaticBuffer = m_pStaticBuffer;
        m_pStaticBuffer = 0;
        m_lStaticBufferLength = 0;
        delete pStaticBuffer;
    }
    if (m_pPackedAnims) {
        delete m_pPackedAnims;
        m_pPackedAnims = 0;
        m_lPackedAnimsLength = 0;
    }
    for (ZRender *pWindow = g_pSysInterface->WindowFirst; pWindow; pWindow = pWindow->Nxt) {
        pWindow->RemoveCameras();
        pWindow->FreeDrawBuffers();
    }
    g_pSysInterface->FreeActionMap();
    FreeMsgValues();
    UnlockMinMax();
    g_pSysInterface->LockRefs();
    if (g_pGameDataFactory) {
        g_pGameDataFactory->DestroyGameData();
    }
}

// 0x001469d0: ZEngineDataBase::PushValues (580 bytes)
void ZEngineDataBase::PushValues(ZScene *pNewScene) {
    m_rParticleControllerGeom = 0;
    pNewScene->_lLockMinMax = m_lLockMinMax;
    m_lLockMinMax = 0;
    m_lSceneDepth++;
    if (g_pRenderDll) {
        g_pRenderDll->PushScene("");
    }
    if (m_pRoot) {
        pNewScene->_pBigFiles = 0;
        pNewScene->_pStaticBuffer = m_pStaticBuffer;
        pNewScene->_lStaticBufferLength = m_lStaticBufferLength;
        m_pStaticBuffer = 0;
        m_lStaticBufferLength = 0;
        pNewScene->_pPackedAnims = m_pPackedAnims;
        pNewScene->_lPackedAnimsLength = m_lPackedAnimsLength;
        m_pPackedAnims = 0;
        m_lPackedAnimsLength = 0;
        pNewScene->_pGeomBuffer = m_pGeomBuffer;
        m_pGeomBuffer = 0;
        pNewScene->_pPackedTreeData = m_pPackedTreeData;
        m_pPackedTreeData = 0;
        pNewScene->_pRoot = m_pRoot;
        g_pSysInterface->WindowFirst->RemoveCameras();
        m_pRoot = 0;
        pNewScene->_FrameTime = g_pSysInterface->FrameTime;
        pNewScene->_PreFrameTime = g_pSysInterface->PreFrameTime;
        pNewScene->_ActTime = g_pSysInterface->m_fActualTime;
        g_pSysInterface->ResetTime();
        for (uint32 c = 1023; c != -1; c--) {
            m_pZMsgStrings[c] = 0;
        }
        m_iNumRegisteredMessages = 0;
        m_pZMessageHash = 0;
        FreeMsgValues();
    }
}

// 0x00146c14: ZEngineDataBase::ControlSceneChange (256 bytes)
void ZEngineDataBase::ControlSceneChange() {
    const EToDo todo = m_pScene->GetToDo();
    if (todo == TODO_Nothing) {
        return;
    }
    // The original performs the unload step twice for both unload transitions;
    // the restart block sits between the two calls.
    if (todo == TODO_Unload || todo == TODO_UnloadAndLoad) {
        DoUnloadScene();
        MYSTR sUseName = m_pScene->GetSceneName();
        g_lDemoTimeOutMS = 0;
        NukeAndRestart(sUseName);
    }
    if (todo == TODO_Unload || todo == TODO_UnloadAndLoad) {
        DoUnloadScene();
    }
    if (todo == TODO_Unload) {
        g_pSysInterface->CloseDown();
        return;
    }
    if (todo == TODO_Load || todo == TODO_UnloadAndLoad) {
        DoLoadScene();
    }
}

// 0x00146d14: ZEngineDataBase::DoLoadScene (1864 bytes)
void ZEngineDataBase::DoLoadScene() {
    if (g_pGameDataFactory) {
        g_pGameDataFactory->CreateGameData();
    }
    PushValues(m_pScene);
    MYSTR sUseName = m_pScene->GetSceneName();
    MYSTR sScenesPath = g_pSysInterface->ScenesPath();
    if (!strchr(sUseName, '.')) {
        if (stricmpend(g_pSysInterface->m_sDefaultScene, ".zip") == 0) {
            sUseName += ".zip";
        } else {
            sUseName += ".gms";
        }
    }
    if (stricmpend(sUseName, ".gms") == 0) {
        if (stristr(sUseName, "Cache") != 0) {
            if (stristr(sUseName, "Cache") == 0) {
                char *pCacheDir = strrchr(sUseName, '\\');
                MYSTR sName = pCacheDir;
                *pCacheDir = 0;
                sUseName += "\\Cache\\";
                sUseName += sName;
            }
        }
        if (!strchr(sUseName, ':') && sScenesPath[0]) {
            if (memicmp(sUseName, sScenesPath, sScenesPath.Length()) == 0) {
                m_FileName = sUseName;
            } else if (sScenesPath[sScenesPath.Length() - 1] != ':') {
                m_FileName = sScenesPath + "\\" + sUseName;
            } else {
                m_FileName = sScenesPath + sUseName;
            }
            sUseName = m_FileName;
        } else {
            m_FileName = sUseName;
        }
    } else {
        if (sUseName.Length() != 0) {
            if (!strchr(sUseName, ':')) {
                m_FileName = sScenesPath + "\\" + sUseName;
                sUseName = m_FileName;
            }
            if (!strchr(sUseName, '.')) {
                sUseName += ".gms";
            }
            m_FileName = sUseName;
        }
    }
    sUseName = g_pSysFile->ConvertFilename(sUseName);
    g_pSysInterface->m_sDefaultScene = sUseName;
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->PushScene(sUseName);
    }
    g_pSysFile->RemoveAllBigs();
    MYSTR sZipName = CalcCacheFileName("zip");
    ZLoader_Sequence_Player::Begin();
    InitAllocSequencePercent(0, false);
    SetAllocSequencePercent(AS_ZIPLOAD, sUseName, 0.0f);
    g_pSysFile->LoadWholeSceneZip(sZipName);
    SetAllocSequencePercent(AS_ZIPLOAD, sUseName, 1.0f);
    MYSTR sFileName = CalcCacheFileName("sup");
    int32 lSceneFileSize = g_pSysFile->GetSize(sFileName, false);
    if (lSceneFileSize < 0) {
        ZDebugBreak();
    }
    if (ISysMem::m_pInstance) {
        ISysMem::m_pInstance->SetAllocDirection(ISysMem::AD_BACKWARD);
    }
    CHUNKFILE *pChunkFile = reinterpret_cast<CHUNKFILE *>(new char[lSceneFileSize]);
    if (ISysMem::m_pInstance) {
        ISysMem::m_pInstance->SetAllocDirection(ISysMem::AD_FORWARD);
    }
    if (lSceneFileSize != g_pSysFile->Load(sFileName, pChunkFile, lSceneFileSize, 0, false)) {
        ZDebugBreak();
    }
    SetAllocSequencePercent(AS_INCLUDESCENE, sUseName, 0.0f);
    AllocSequence(0);
    g_pSysFile->RemoveAllBigs();
    m_pScene->LoadDoneNotify(0);
    g_pSysInterface->UnlockRefs();
    ZLoader_Sequence_Player::End();
    g_pSysInterface->ResetTime();
    g_lDemoTimeOutMS = 0;
    g_lDemoGameplayTimeOutMS = 0;
    g_lDemoFinalTimeOutMS = 0;
}

// 0x0014745c: ZEngineDataBase::DoUnloadScene (272 bytes)
void ZEngineDataBase::DoUnloadScene() {
    g_pSysInterface->WindowFirst->Flip();
    g_pSysInterface->WindowFirst->InvalidateDraw();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->MuteAllWaves(1.0f);
    }
    if (g_pRenderDll) {
        g_pRenderDll->PopScene();
    }
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->PopScene();
    }
    EngineGeomControl.Clear();
    m_pScene->UnloadDoneNotify();
    g_pSysInterface->LockRefs();
    ZPoolAllocator::ReportHighWaterMarks();
    ZPoolAllocator::ResetAll();
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_New;
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_New;
}

// 0x0014756c: ZEngineDataBase::GetEventScheduler (80 bytes)
ZScheduledUpdate *ZEngineDataBase::GetEventScheduler() {
    if (!m_pScheduledUpdate) {
        m_pScheduledUpdate = new ZScheduledUpdate;
    }
    return m_pScheduledUpdate;
}

// 0x001475bc: ZEngineDataBase::ScheduledUpdate (44 bytes)
void ZEngineDataBase::ScheduledUpdate() {
    if (m_pScheduledUpdate) {
        m_pScheduledUpdate->ScheduleEvents();
    }
}

// 0x001475e8: ZEngineDataBase::FrameUpdate (116 bytes)
void ZEngineDataBase::FrameUpdate() {
    if (g_pGameData) {
        g_pGameData->PreFrameUpdate();
    }
    ZPoolAllocator::CheckAllPools();
    m_EventList.FrameUpdate();
    if (g_pGameData) {
        g_pGameData->PostFrameUpdate();
    }
}

// 0x0014765c: ZEngineDataBase::SoundUpdate (112 bytes)
void ZEngineDataBase::SoundUpdate() {
    if (g_pSysInterface->m_pSoundDll) {
        if (!m_bPause && !m_pOnlyEventUpdate) {
            g_pSysInterface->m_pSoundDll->DispatchSoundEvents();
        }
        g_pSysInterface->m_pSoundDll->RenderFrame();
    }
}

// 0x001476cc: ZEngineDataBase::MainLoop (612 bytes)
void ZEngineDataBase::MainLoop(bool bUpdateViews) {
    if (SysInput::instance && m_lDontDrawFrame == 0) {
        SysInput::instance->Update();
    }
    g_pSysInterface->UnlockRefs();
    static Action::ZHandle a_Pause("Pause");
    if (a_Pause.Digital()) {
        m_bPause = !m_bPause;
    }
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->InitFrame();
    }
    if (!m_bFrozen) {
        EngineGeomControl.UpdateMovedGeoms();
        SetSaveObject(0);
        ScheduledUpdate();
        FrameUpdate();
    }
    if (m_lDontDrawFrame > 0) {
        m_lDontDrawFrame--;
        bUpdateViews = false;
    }
    if (m_lDontDrawFrame == 0) {
        m_lDontDrawFrame = -1;
        EngineNotifyGameFirstFrameUpdate();
    }
    if (bUpdateViews) {
        for (ZRender *pWindow = g_pSysInterface->WindowFirst; pWindow; pWindow = pWindow->Nxt) {
            pWindow->Update();
        }
    }
    if (SysInput::instance) {
        SysInput::instance->Update();
    }
    SoundUpdate();
    g_pSysInterface->LockRefs();
    if (m_pLoadCallBack) {
        m_pLoadCallBack->LoadDone();
        m_pLoadCallBack = 0;
    }
    ControlSceneChange();
    if (SysInput::instance) {
        SysInput::instance->Update();
    }
    if (g_pSysInterface->m_fAutoExitTime != 0.0f) {
        TIMETYPE tTime = g_pSysInterface->m_fActualTime;
        if (tTime > g_pSysInterface->m_fAutoExitTime) {
            g_pSysInterface->m_fAutoExitTime = 0.0f;
            ZJumpToExit();
        }
    }
}

// 0x00147930: ZEngineDataBase::SRefToPtr (60 bytes)
ZSoundObject *ZEngineDataBase::SRefToPtr(SREF rSRef) {
    ZSoundObject *pObject = 0;
    if (g_pSysInterface->m_pSoundDll) {
        pObject = g_pSysInterface->m_pSoundDll->SRefToPtr(rSRef);
    }
    return pObject;
}

// 0x0014796c: ZEngineDataBase::SPtrToRef (60 bytes)
SREF ZEngineDataBase::SPtrToRef(ZSoundObject *pObj) {
    SREF rSRef = 0;
    if (g_pSysInterface->m_pSoundDll) {
        rSRef = g_pSysInterface->m_pSoundDll->SPtrToRef(pObj);
    }
    return rSRef;
}

// 0x001479a8: ZEngineDataBase::GetNextAnimId (32 bytes)
uint32 ZEngineDataBase::GetNextAnimId() {
    uint32 id = m_AnimIdCount++;
    if (m_AnimIdCount == 0) {
        m_AnimIdCount = 1;
    }
    return id;
}

// 0x001479c8: ZEngineDataBase::InitPhysicsData (28 bytes)
// The data base owns no physics parser; it forwards the serialized buffer to
// the fysix runtime and reports whether the runtime accepted it.
bool ZEngineDataBase::InitPhysicsData(const unsigned char *data) {
    return ZDynamicsExtendRuntime::ReadDataBuffer(data);
}

// 0x001479e4: ZEngineDataBase::EnableResources (24 bytes)
void ZEngineDataBase::EnableResources() {
    if (m_lDisableResources) {
        m_lDisableResources--;
    }
}

// 0x001479fc: ZEngineDataBase::DisableResources (16 bytes)
void ZEngineDataBase::DisableResources() { m_lDisableResources++; }

// 0x00147a0c: ZEngineDataBase::ResourcesDisabled (12 bytes)
bool ZEngineDataBase::ResourcesDisabled() { return m_lDisableResources != 0; }

// 0x00147a18: ZEngineDataBase::DumpUsedResources (8 bytes)
void ZEngineDataBase::DumpUsedResources() {
}

// 0x00147a20: ZEngineDataBase::GetREFByName (80 bytes)
REF ZEngineDataBase::GetREFByName(const char *path) {
    if (*path) {
        ZGEOM *pGeom = m_pRoot->FindGeom(path, 0);
        if (pGeom)
            return pGeom->GetRef();
    }
    return 0;
}

// 0x00147a70: __static_initialization_and_destruction_0 (64 bytes)

// 0x00147ab0: __tcf_1 (28 bytes)

// 0x00147acc: __tcf_5 (32 bytes)

// 0x00147aec: __tcf_6 (32 bytes)

// 0x00147b28: global constructors keyed to g_Tweak (28 bytes)

// 0x0043bae4: ISerializerStream::Exchange<char const*> (100 bytes)
template void ISerializerStream::Exchange<const char *>(ZToken, const char *&);

// 0x0043bb48: ISerializerStream::Exchange<ZSoundDllBase> (72 bytes)
template void ISerializerStream::Exchange<ZSoundDllBase>(const char *, ZSoundDllBase &);

// 0x0043bb90: ISerializerStream::Exchange<ZGeomBuffer> (72 bytes)
template void ISerializerStream::Exchange<ZGeomBuffer>(const char *, ZGeomBuffer &);

// 0x0043bbd8: ISerializerStream::Exchange<ZROOM> (72 bytes)
template void ISerializerStream::Exchange<ZROOM>(const char *, ZROOM &);

// 0x0043bc20: ISerializerStream::Exchange<ZEngineDataBase> (72 bytes)
template void ISerializerStream::Exchange<ZEngineDataBase>(const char *, ZEngineDataBase &);

// 0x0043bc68: ISerializerStream::Exchange<char const*> (72 bytes)
template void ISerializerStream::Exchange<const char *>(const char *, const char *&);

// 0x0043bcb0: ISerializerStream::ExchangeArray<int> (88 bytes)
template void ISerializerStream::ExchangeArray<int>(const char *, int *, uint32);

// 0x0043bd08: ISerializerStream::Exchange<ZGEOM> (72 bytes)
template void ISerializerStream::Exchange<ZGEOM>(const char *, ZGEOM &);

// 0x0043bd50: ISerializerStream::Exchange<char const*> (64 bytes)
template void ISerializerStream::Exchange<const char *>(ZTokenCache &, const char *&);

// 0x0043bd90: ISerializerStream::Exchange<ZBaseConRout> (100 bytes)
template void ISerializerStream::Exchange<ZBaseConRout>(ZToken, ZBaseConRout &);

// 0x0043bdf4: ZHash<char const*, unsigned int>::Get (40 bytes)
template uint32 *ZHash<const char *, uint32>::Get(const char *const &) const;

// 0x0043be1c: ZHash<char const*, unsigned int>::Put (564 bytes)
template bool ZHash<const char *, uint32>::Put(const char *const &, uint32, bool);

// 0x0043c050: ZHash<char const*, unsigned int>::ZHash (60 bytes)
template ZHash<const char *, uint32>::ZHash(uint32);

// 0x0043c08c: ISerializerStream::Exchange<ZSoundDllBase> (100 bytes)
template void ISerializerStream::Exchange<ZSoundDllBase>(ZToken, ZSoundDllBase &);

// 0x0043c0f0: ISerializerStream::Exchange<ZGeomBuffer> (100 bytes)
template void ISerializerStream::Exchange<ZGeomBuffer>(ZToken, ZGeomBuffer &);

// 0x0043c154: ISerializerStream::Exchange<ZROOM> (100 bytes)
template void ISerializerStream::Exchange<ZROOM>(ZToken, ZROOM &);

// 0x0043c1b8: ISerializerStream::Exchange<ZEngineDataBase> (100 bytes)
template void ISerializerStream::Exchange<ZEngineDataBase>(ZToken, ZEngineDataBase &);

// 0x0043c21c: ISerializerStream::ExchangeArray<int> (164 bytes)
template void ISerializerStream::ExchangeArray<int>(ZToken, int *, uint32);

// 0x0043c2c0: ISerializerStream::Exchange<ZGEOM> (100 bytes)
template void ISerializerStream::Exchange<ZGEOM>(ZToken, ZGEOM &);

// 0x0043c324: ZHash<char const*, unsigned int>::Find (388 bytes)
template _SHashNode<const char *, uint32> *ZHash<const char *, uint32>::Find(const char *const &) const;

// 0x0043c4a8: ZHash<char const*, unsigned int>::Clear (184 bytes)
template void ZHash<const char *, uint32>::Clear();

// 0x0043c570: ZEngineDataBase::CreateObjectFactories (8 bytes)
void ZEngineDataBase::CreateObjectFactories() {
}

// 0x0043c578: ZEngineDataBase::CleanupPropertyData (8 bytes)
void ZEngineDataBase::CleanupPropertyData() {
}

// 0x0043c580: Animation::Manager::Clear (216 bytes)
int Animation::Manager::Clear() {
    if (m_OwnsBuffers) {
        delete[] m_Headers;
        delete[] m_Data;
        delete[] m_BoneNames.m_Names;
        delete[] m_AnimNames.m_Names;
        delete[] m_PoseNames.m_Names;
    }
    if (m_Cache) {
        delete m_Cache;
    }
    m_Cache = 0;
    m_Animcount = 0;
    m_Data = 0;
    m_Pos = 0;
    m_Headers = 0;
    m_BoneNames.m_Names = 0;
    m_AnimNames.m_Names = 0;
    m_PoseNames.m_Names = 0;
    m_OwnsBuffers = 0;
    return 0;
}

// 0x0043c658: ZSaveMemoryManagerFake::AllocMemory (24 bytes)
void *ZSaveMemoryManagerFake::AllocMemory(int size) {
    return new char[size];
}

// 0x0043c670: ZSaveMemoryManagerFake::FreeMemory (40 bytes)
void ZSaveMemoryManagerFake::FreeMemory(void *address) {
    if (address) {
        delete[] static_cast<char *>(address);
    }
}

// 0x0043c698: IInputStream::~IInputStream (16 bytes)

// 0x0043c6a8: IInputStream::~IInputStream (32 bytes)

// 0x0043c6c8: ZInputStreamBase::~ZInputStreamBase (16 bytes)

// 0x0043c6d8: ZInputStreamBase::~ZInputStreamBase (32 bytes)

// 0x0043c6f8: ZScene::GetToDo (48 bytes)
EToDo ZScene::GetToDo() const {
    if (!m_Changing) {
        return TODO_Nothing;
    }
    return m_Loaded ? (m_SceneName[0] ? TODO_UnloadAndLoad : TODO_Unload) : TODO_Load;
}

// 0x0043c728: ZPStrHash<unsigned int>::~ZPStrHash (52 bytes)
template ZPStrHash<uint32>::~ZPStrHash();

// 0x0043c75c: ZPStrHash<unsigned int>::~ZPStrHash (36 bytes)

// 0x0043c780: ZHash<char const*, unsigned int>::~ZHash (72 bytes)
template ZHash<const char *, uint32>::~ZHash();

// 0x0043c7c8: ZHash<char const*, unsigned int>::~ZHash (72 bytes)

// 0x0043c810: ZHash<char const*, unsigned int>::~ZHash (76 bytes)

// 0x0043c85c: ZHash<char const*, unsigned int>::Equals (20 bytes)
template bool ZHash<const char *, uint32>::Equals(const char *const &, const char *const &) const;

// 0x0043c870: ZHash<char const*, unsigned int>::SetSize (352 bytes)
template void ZHash<const char *, uint32>::SetSize(uint32);

// 0x0043c9d0: ZHash<char const*, unsigned int>::GetArray (8 bytes)
template const void *ZHash<const char *, uint32>::GetArray() const;

// 0x0043c9d8: ZHash<char const*, unsigned int>::NodeSize (8 bytes)
template uint32 ZHash<const char *, uint32>::NodeSize();

// 0x0043c9e0: ZPStrHash<unsigned int>::IntValue (32 bytes)
template void ZPStrHash<uint32>::IntValue(const char *const &, uint32 &, uint32 &) const;

// 0x0043ca00: ZPStrHash<unsigned int>::Equals (36 bytes)
template bool ZPStrHash<uint32>::Equals(const char *const &, const char *const &) const;

