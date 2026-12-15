#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ENGINEDATABASE_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_ENGINEDATABASE_H

#include "openblood/engine_types.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginegeomcontrol.h"
#include "engine/zstdlib/save_memory_manager.h"

struct CHUNKFILE;
class ISerializerStream;
struct CGlobalCom;
class ILoadCallBack {
public:
    virtual void LoadDone() = 0;
};
namespace PF4 {
class ZInterface;
ZInterface *CreatePathFinder(void *data);
}

#include "engine/pathfinder4/tracker.h"
class ResourceCollection;
class CListUser;
struct ZROOM;
struct LINKREFTAB;
class ZGeomBuffer;
template <class T> class ZPStrHash;
namespace Animation { class Manager; }

#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/ccom.h"

// The process-wide COM store is created during start-up and shared by every
// engine database. The globals unit keeps the store as an opaque pointer.
extern void *g_pGlobalCom;

struct ZEngineDataBaseLayoutCheck;

// Save-memory manager backed by the global heap.
class ZSaveMemoryManagerFake : public ISaveMemoryManager {
private:
    virtual void *AllocMemory(int size);
    virtual void FreeMemory(void *address);
};

struct ZSaveClass;

class ZGROUP;
class SCompiledGeom;
class ZSWScene;
struct SGeomTypeCount {
    endian_uint32 m_lGeomType;                    // 0x0
    endian_uint32 m_lGeomCount;                   // 0x4
    endian_uint32 m_lNoNeedExtraGeom;             // 0x8
};

// Per nesting depth of the geometry tree, the base-geom allocation cursor of
// every geometry list type and the number of geoms the packed data holds.
enum { GEOM_TYPE_LISTS = 24 };

struct SGeomTypeOffsets {
    ZBaseGeom *GeomTypeBasePtrs[GEOM_TYPE_LISTS];  // 0x00
};

struct SGeomTypeCounters {
    endian_uint32 m_lTypeCounters[GEOM_TYPE_LISTS]; // 0x00
};
struct IInputStream;
class ZCAMERA;
class ZEventBase;
class ZBaseGeom;
class ZSoundObject;

#include "engine/enginedata/scene.h"

class ZGEOM;

#include "engine/enginedata/scheduledevent.h"

struct SMakeGeomDynamic {
    REF rGeom;
    uint32 lControl;
};

#include "engine/zstdlib/zstackarray.h"

typedef ZStackArray<1000, SMakeGeomDynamic> MakeDynArray;

#include "engine/enginedata/eventlist.h"

extern float g_fDisplayPercentTarget;

void ValidateGeom(ZBaseGeom *pBaseGeom);

enum ALLOCSEQUENCESTATUS {
    AS_ZIPLOAD = 0,
    AS_DLCLOAD = 1,
    AS_TEXTURE = 2,
    AS_GEOMS = 3,
    AS_DATABLOCKS = 4,
    AS_INIT = 5,
    AS_INCLUDESCENE = 6
};

#include "engine/drawing/loader_sequence_player_base.h"
#include "engine/enginedata/zserializable.h"
#include "engine/serializerlib/streambase.h"

class ZGEOMCLASSINFO;

class ZEngineDataBase : public ZSerializable {
    friend struct ZEngineDataBaseLayoutCheck;

public:
    ZEngineDataBase(const char *pFileName);
    void Initialize(const char *pFileName);
    ZGEOMCLASSINFO *GetGeomClassInfo(uint32 lType);
    ZEventBase *AllocGeomCallEvent(ZGEOM *pGeom);
    void LoadProperties(const uint32 lNrPackedGeoms, ZBaseGeom **BaseGeoms, IInputSerializerStream &in);
    void CreateGeoms(REFTAB *prtCreatedGeoms, MakeDynArray *pMakeDynArray, const char *pGeomsData, const char *pStaticBuffer, IInputStream &property_in_stream);
    void LoadPropertiesRecursive(IInputSerializerStream &in, ZBaseGeom **&BaseGeoms, ZBaseGeom &object);
    void LoadZDefines(IInputSerializerStream &in);
    virtual ~ZEngineDataBase();
    virtual void PreSave(ISerializerStream &stream);
    virtual void PostSave(ISerializerStream &stream);
    virtual void PreLoad(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool PostProcess(const FILTER filter, const uint32 pass);
    virtual void ExchangeObject(ISerializerStream &stream);
    virtual uint32 GetTypeID();
    virtual void InitAllocSequencePercent(ZSWScene *pSceneWrapper, bool bPacked);
    virtual void EndAllocSequencePercent(ZSWScene *pSceneWrapper);
    virtual V1 SetAllocSequencePercent(ALLOCSEQUENCESTATUS Status, const char *pText, float fPercent);
    virtual void SoundUpdate();
    void FrameUpdate();
    virtual void MainLoop(bool bUpdateViews);
    virtual const char *GetSceneName();
    virtual ZROOM *AllocRootGroup();
    virtual void AllocSequence(ZSWScene *pSceneWrapper);
    virtual bool ForceExtraGeom();
    bool IsPaused() const { return m_bPause; }
    void PauseScene(bool bPause) { m_bPause = bPause; }
    virtual void CountNrGeoms(uint32 &lNrBaseGeoms, uint32 &lExtraGeomsSize, SGeomTypeCount *pGeomTypeCount, endian_uint32 lNrGeomTypes);
    virtual void DeleteAllGeoms();
    virtual void LoadBoundTrees();
    virtual void CreateBoundTrees();
    virtual void CreateRoomTrees();
    virtual void LoadRoomTrees();
    virtual void CreateSoundGraph();
    virtual void LoadSoundGraph();
    virtual void RegisterZDefine(const char *pName, char *pFile, int32 Line);
    virtual ZMSG RegisterZMsg(const char *pMsgName, uint32 lForcedValue, char *pFile, int32 Line);
    virtual const char *GetZMsgName(ZMSG lMsgNumber);
    virtual void CreateObjectFactories();
    virtual void StartUp();
    virtual void CloseDown();
    virtual void ControlSceneChange();
    void DoLoadScene();
    void DoUnloadScene();
    virtual void UnloadScene();
    virtual void LoadScene(const char *scene_name);
    virtual void CheckAndMakeStaticContainer();
    virtual void FreeSceneMemory();
    virtual void PushValues(ZScene *pNewScene);
    virtual void InstallTextureBuffer();
    virtual uint32 GetPrimsSize();
    virtual void GetPrimsData(void *pData, uint32 lSize);
    virtual uint32 GetGeomsSize();
    virtual void GetGeomsData(void *pData, uint32 lSize);
    virtual IInputStream *CreatePropertyInputStream();
    virtual void CleanupPropertyData();
    virtual uint32 GetStaticSize();
    virtual void GetStaticData(void *pData, uint32 lSize);
    virtual uint32 GetTextureSize();
    virtual void GetTextureData(void *pData, uint32 lSize);
    virtual uint32 GetMaterialsSize();
    virtual void GetMaterialsData(void *pData, uint32 lSize);
    virtual uint32 GetSoundDataSize();
    virtual void GetSoundData(void *pData, uint32 lSize);
    virtual uint32 GetWaveDataSize();
    virtual void GetWaveData(void *pData, uint32 lSize);
    virtual uint32 GetWaveHeaderDataSize();
    virtual void GetWaveHeaderData(void *pData, uint32 lSize);
    virtual uint32 GetAnimsSize();
    virtual void GetAnimsData(void *pData, uint32 lSize);
    virtual uint32 GetGeomFilesSize();
    virtual void GetGeomFilesData(void *pData, uint32 lSize);
    virtual uint32 GetRoomColiTreeSize();
    virtual void GetRoomColiTreeData(void *pData, uint32 lSize);
    virtual uint32 GetRoomInsideTreeSize();
    virtual void GetRoomInsideTreeData(void *pData, uint32 lSize);
    virtual uint32 GetGlobalColiTreeSize();
    virtual void GetGlobalColiTreeData(void *pData, uint32 lSize);
    virtual uint32 GetGlobalStripColiTreeSize();
    virtual void GetGlobalStripColiTreeData(void *pData, uint32 lSize);
    virtual ZCAMERA *CreateDefaultCam(ZCAMERA *pCamera);
    virtual ZGROUP *CorrectEditorDestGroup(SCompiledGeom *pCompiledGeom, ZGROUP *pCurrentDestGroup);
    virtual void PackHookMissingOnlyInitialize();
    virtual void CreatePackedStaticGameLevelData();
    virtual void LoadPackedStaticGameLevelData();
    void CalcAllMinMax();
    bool LoadGame();
    bool SaveGame(IOutputStream &out_stream, IOutputStream &data_stream);
    void ClearSaveLoadFlags();
    REF GetREFByName(const char *path);
    MYSTR CalcCacheFileName(const char *pExt);
    MYSTR CalcCacheFileName(MYSTR sFileName, const char *pExt);
    void SetSaveObject(ZSaveClass *pSaveObject);
    char *GetStaticBuffer();
    char *GetAnimBuffer();
    CGlobalCom *GetGlobalCom();
    bool RunTime();
    void DumpUsedResources();
    bool InitPhysicsData(const unsigned char *data);
    void NewEventClass(ZEventBase *pEventClass);
    void DeleteEventClass(ZEventBase *pEventClass);
    CListUser *GetListUser() { return m_pListUser; }
    void LockMinMax();
    void UnlockMinMax();
    bool MinMaxLocked();
    void MarkRunTime();
    void MarkNonRunTime();
    ZGEOM *GeomRefToPtr(REF GeomRef);
    CCom *GetSceneCom();
    void EnableResources();
    void DisableResources();
    bool ResourcesDisabled();
    uint32 GetNextAnimId();
    REF GeomPtrToRef(const ZGEOM *pExtraGeom);
    uint32 GetTreesSize();
    void GetTreesData(void *pData, uint32 lSize);
    uint32 GetSoundGraphSize();
    void GetSoundGraphData(void *pData, uint32 lSize);
    uint32 GetStaticGameLevelDataSize();
    void GetStaticGameLevelData(void *pData, uint32 lSize);
    void InitPathfinder4Data(const char *pPathfinder4Data);
    void MakeDynamicGeomsDynamic(MakeDynArray *pMakeDynArray);
    void MakeAutoAssignGeomsAutoAssign(MakeDynArray *pMakeDynArray);
    void DeleteBoundTrees();
    void DeleteCheck(void *pMemory);
    void PurgePrimBuffer();
    void FreeScheduledUpdate();
    ZScheduledUpdate *GetEventScheduler();
    void FreeRoutsLists();
    void FreeMsgValues();
    void ScheduledUpdate();
    ZSoundObject *SRefToPtr(unsigned int ref);
    unsigned int SPtrToRef(ZSoundObject *pObj);
    void Init();
    void PostInit();
    void PostInit2();
    void FreeLightTable();
    void SetOnlyEventUpdate(ZEventBase *pEvent) { m_pOnlyEventUpdate = pEvent; }
    ZEventBase *GetOnlyEventUpdate() { return m_pOnlyEventUpdate; }

    bool IsInStaticBuffer(const void *pMemory) const {
        if (pMemory >= m_pStaticBuffer && m_pStaticBuffer && pMemory < m_pStaticBuffer + m_lStaticBufferLength) {
            return true;
        }
        return false;
    }

    bool m_SavingGame;                            // 0x4
    bool m_LoadingGame;                           // 0x5
    unsigned char unknown_006[0x2];
    ILoadCallBack *m_pLoadCallBack;               // 0x8
    ZSaveClass *m_pSaveObject;                    // 0xc
    ZGeomBuffer *m_pGeomBuffer;                   // 0x10
    PF4::ZInterface *m_pPathfinder4Data;               // 0x14
    Animation::Manager *m_AnimationManager;       // 0x18
    ZEntityTracker *m_pEntityTracker;             // 0x1c
    REF m_rParticleControllerGeom;                // 0x20
    ZScene *m_pScene;                             // 0x24
    CHUNKFILE *m_pPackedAnims;                    // 0x28
    uint32 m_lPackedAnimsLength;                  // 0x2c
    ZEventList m_EventList;                       // 0x30
    ZScheduledUpdate *m_pScheduledUpdate;         // 0x8c
    ZROOM *m_pRoot;                               // 0x90
    float m_fEvenOutTimers;                       // 0x94
    ResourceCollection *m_pLocaleResources;       // 0x98
    uint32 m_lPackedTreeDataLength;               // 0x9c
    void *m_pPackedTreeData;                      // 0xa0
    uint32 m_lGlobalColiTreeLength;               // 0xa4
    void *m_pGlobalColiTreeData;                  // 0xa8
    uint32 m_lGlobalStripColiTreeLength;          // 0xac
    void *m_pGlobalStripColiTreeData;             // 0xb0
    bool m_bInfAmmo;                              // 0xb4
    bool m_bLightDisplay;                         // 0xb5
    bool m_bCameraDisplay;                        // 0xb6
    bool m_bSoundDisplay;                         // 0xb7
    int32 m_lDontDrawFrame;                       // 0xb8
    bool m_bPause;                                // 0xbc
    bool m_bFrozen;                               // 0xbd
    unsigned char unknown_0be[0x2];
    char *m_pRoomColiTreeData;                    // 0xc0
    char *m_pRoomInsideTreeData;                  // 0xc4
    bool m_bRunTime;                              // 0xc8
    bool m_bPackTime;                             // 0xc9
    unsigned char unknown_0ca[0x2];
    float m_fDisplayPercent;                      // 0xcc
    int32 m_lLockMinMax;                          // 0xd0
    MYSTR m_FileName;                             // 0xd4
    ZRTString m_pZMsgStrings[1024];               // 0x154
    ZPStrHash<unsigned int> *m_pZMessageHash;     // 0x1154
    uint32 m_iNumRegisteredMessages;              // 0x1158
    char *m_pStaticBuffer;                        // 0x115c
    uint32 m_lStaticBufferLength;                 // 0x1160
    CCom m_SceneCom;                              // 0x1164
    int32 m_lSceneDepth;                          // 0x52ac
    uint32 m_lNrEvents;                           // 0x52b0
    bool m_bDrawGizmoEnabled[5];                  // 0x52b4
    unsigned char unknown_52b9[0x3];
    int m_iDrawColiMask;                          // 0x52bc
    bool m_bStripViewEnabled;                     // 0x52c0
    bool m_bWaterRenderingEnabled;                // 0x52c1
    unsigned char unknown_52c2[0x2];
    CListUser *m_pListUser;                       // 0x52c4
    uint32 m_lDisableResources;                   // 0x52c8
    uint32 m_AnimIdCount;                         // 0x52cc
    ZEventBase *m_pOnlyEventUpdate;               // 0x52d0
};

typedef char check_enginedatabase_size[(sizeof(void *) != 4 || (sizeof(ZEngineDataBase) == 0x52d4)) ? 1 : -1];
typedef char check_enginedatabase_align[(sizeof(void *) != 4 || (__alignof__(ZEngineDataBase) == 4)) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
// The field is private, so the probe struct is a friend of the class.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZEngineDataBaseLayoutCheck {
    typedef char check_enginedatabase_runtime_offset[(OPENBLOOD_MEMBER_OFFSET(ZEngineDataBase, m_bRunTime) == 0xc8) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

struct ZTweak {
};

extern ZTweak g_Tweak;

extern ZEngineDataBase *g_pEngineData;

#endif
