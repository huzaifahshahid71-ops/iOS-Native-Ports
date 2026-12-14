#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDDRAWBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDDRAWBASE_H

#include "engine/drawing/zbonemodifybase.h"
#include "openblood/engine_types.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/drawing/old/zoldgeometrydecal.h"
#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"

extern ZSysInterface *g_pSysInterface;

class ZBaseGeom;
class ZGeomDrawEntry;
class ZPrimDrawEntry;
class ZPrimInstDrawEntry;
class ZRender;
class ZRenderViewBase;
class ZRoomDrawEntry;
class ZTextureDrawEntry;
class ZOldDrawEntryBase;
class ZCameraDrawEntry;
class ZLightDrawEntry;
class ZMatrix;
template <class T> class ZOldDrawArrayBase;
class IView;
class ZOldDrawBase;
struct ZOldDrawInfo;
class ZTextureBase;
struct ZDecalCallBack;
class ZDrawBuffer;
class ZLNKOBJ;
class ZPostFilter;
struct SPrims;

// Virtual methods are listed in the original vtable order (81 slots, see
// tools/vtable_evidence.py ZOldDrawBase). Slots 0, 8, 9, 10, 36 and 42 are
// inherited from ZRenderDrawBase and not redeclared here. The view list is the
// base class's ZStackArrayInsert of ZRenderViewBase pointers; ZRenderViewBase
// is not virtual yet and ZOldViewBase does not derive from it, so GetOldView
// reads the entries as the ZOldViewBase objects NewView creates.
// The debug information gives 0xe040 bytes; regions whose members are not
// recovered yet are kept as padding of the original size.
class ZPackedTriangleListHeader;
struct ZActivePrimInstance;
class ZROOM;
class ZCAMERA;
class ZOldDrawBaseAllocator;

inline void ZOldDrawResource::Leave() {
    m_lControl &= ~CONTROL_ACTIVE;
    m_lFrameStart = g_pSysInterface->m_lFrameCount;
}

inline void ZOldDrawResource::Enter() {
    m_lControl |= CONTROL_ACTIVE;
    m_lFrameStart = g_pSysInterface->m_lFrameCount;
}

struct ZOldDrawEntryBase : public ZOldDrawResource {
};

struct ZOldDrawEntryMatrixPosition : public ZOldDrawEntryBase {
    ZOldDrawEntryMatrixPosition() { m_pBaseGeom = 0; }

    ZMatrix m_RootMatrix; // 0x10
    ZBaseGeom *m_pBaseGeom; // 0x40
};

struct ZCameraDrawEntry : public ZOldDrawEntryBase {
    ZCameraDrawEntry() {
        m_lType = DT_CAMERA;
        m_lCameraViewCount = 0;
        m_pCamera = 0;
    }

    uint8 m_lCameraViewCount; // 0x8
    uint8 m_Pad[3];
    ZCAMERA *m_pCamera; // 0xc
};

inline ZCameraDrawEntry *ZCameraViewEntry::DrawEntry() {
    return static_cast<ZCameraDrawEntry *>(m_pDrawEntry);
}

inline ZCAMERA *ZCameraViewEntry::Camera() {
    return DrawEntry()->m_pCamera;
}

inline ZCAMERA *ZOldViewBase::GetDefaultCamera() const {
    ZCameraViewEntry *pCameraViewEntry = m_DefaultGeomViewEntry.m_pCameraViewEntry;
    return pCameraViewEntry ? pCameraViewEntry->DrawEntry()->m_pCamera : 0;
}

struct ZTextureDrawEntry : public ZOldDrawEntryBase {
    ZTextureDrawEntry() {
        m_lType = DT_TEXTURE;
        m_lTextureViewCount = 0;
        m_pTexture = 0;
        m_lTextureFrameNr = 0;
    }

    uint8 m_lTextureViewCount; // 0x8
    uint8 m_Pad[1];
    uint16 m_lTextureFrameNr; // 0xa
    ZTextureBase *m_pTexture; // 0xc

    uint32 GetTextureNrFrames() const;
    ZTextureBase *GetTextureFrame(uint32 lTextureFrameNr) const;
};

struct ZPrimDrawEntry : public ZOldDrawEntryBase {
    ZPrimDrawEntry() {
        m_lType = DT_PRIM;
        m_pPrim = 0;
        m_lVisibleCount = 0;
        m_pTextureDrawEntry = 0;
        m_lChildViewId = 0;
    }

    const SPrims *m_pPrim; // 0x8
    uint16 m_lVisibleCount; // 0xc
    uint8 m_lChildViewId; // 0xe
    uint8 m_Pad;
    ZTextureDrawEntry *m_pTextureDrawEntry; // 0x10

    uint32 GetTextureNrFrames() const;
    ZTextureBase *GetTextureFrame(uint32 lTextureFrameNr) const;
    void GetDrawInfo(ZOldDrawInfo *pDrawInfo) const;
};

struct ZPrimInstDrawEntry : public ZOldDrawEntryBase {
    ZPrimInstDrawEntry() {
        m_lType = DT_PRIMINST;
        m_lActivePrimInstanceNr = 0;
        m_lPrimInstViewCount = 0;
        m_lPrimInstViewMask = 0;
        m_pGeomDrawEntry = 0;
        m_pPrimDrawEntry = 0;
    }

    uint8 m_lActivePrimInstanceNr; // 0x8
    uint8 m_lPrimInstViewCount; // 0x9
    ZGeomDrawEntry *m_pGeomDrawEntry; // 0xc
    ZPrimDrawEntry *m_pPrimDrawEntry; // 0x10
    uint32 m_lPrimInstViewMask; // 0x14

    ZTextureDrawEntry *TextureDrawEntry() const;
    void GetDrawInfo(ZOldDrawInfo *pDrawInfo) const;
};

struct ZLightDrawEntry : public ZOldDrawEntryMatrixPosition {
    ZLightDrawEntry() {
        m_lType = DT_LIGHT;
        m_lLightViewCount = 0;
        m_lEnvironmentCount = 0;
    }

    uint8 m_lLightViewCount; // 0x44
    uint8 m_Pad[2];
    uint16 m_lEnvironmentCount; // 0x48
};

struct SGeomBoneBuffer {
    float aBounds[8];
    SLightInfo DirectLights;
};

typedef char check_geom_bone_buffer_size[sizeof(SGeomBoneBuffer) == 0x90 ? 1 : -1];

struct ZGeomDrawEntry : public ZOldDrawEntryMatrixPosition {
    struct ZAttachedGeom {
        ZBaseGeom *m_pBaseGeom;
        uint32 m_lBoneId;
    };

    uint32 GetAttachedGeoms(ZAttachedGeom *pAttachedBaseGeoms, uint32 lMaxNrBaseGeoms);
    ZGeomDrawEntry() {
        m_lType = DT_GEOM;
        m_lGeomViewCount = 0;
        m_pEnvironment1 = 0;
        m_lNrActivePrimInstances = 0;
        m_pActivePrimInstances = 0;
        m_lGeomControl = 0;
        m_pBoneData = 0;
        m_lMirrorGroup = 0;
        m_lNumAllocatedBones = 0;
        m_pOverrideMatrix = 0;
    }

    enum {
        CONTROL_CUSTOMDRAW = 0x20,
        CONTROL_DRAWUPDATE = 0x40
    };

    enum {
        GEOMCONTROL_HAS_KEYS = 0x1,
        GEOMCONTROL_VIEW_HIDE_REQUEST = 0x2,
        GEOMCONTROL_HQLIGHTS = 0x4,
        GEOMCONTROL_ENVIRONMENT = 0x8,
        GEOMCONTROL_OWNER = 0x10,
        GEOMCONTROL_MIRROR = 0x20,
        GEOMCONTROL_HIDDEN_IN_VIEW = 0x40,
        GEOMCONTROL_HAS_LOD = 0x80,
        GEOMCONTROL_DOT3 = 0x100,
        GEOMCONTROL_DEFORMBONES = 0x200
    };

    uint32 HQLightsMaxByteSize();
    uint32 BonesSize(int modelSize);
    ZMatrix *DeformBones();
    ZMatrix *DeformBones2();
    ZBone *Bones();
    ZBone *Bones2();
    uint32 *HQLights();
    SLightInfo *DirectLights() { return &static_cast<SGeomBoneBuffer *>(m_pBoneData)->DirectLights; }
    float GetStaticShadowMultiplier() { return m_MulColor / 255.0f; }
    char *GetModelBuffer();
    void UpdateActiveNumBones();
    float *BoundingBox();
    ZLightDrawEntry *Environment() { return (m_lGeomControl & GEOMCONTROL_ENVIRONMENT) ? m_pEnvironment1 : 0; }
    ZGeomDrawEntry *Owner() { return (m_lGeomControl & GEOMCONTROL_OWNER) ? m_pOwner : 0; }
    void SetEnvironment(ZLightDrawEntry *pEnvironment);
    void SetOwner(ZGeomDrawEntry *pOwner);

    ZMatrix *m_pOverrideMatrix; // 0x44
    uint16 m_lGeomControl; // 0x48
    uint8 m_lGeomViewCount; // 0x4a
    uint8 m_lNumAllocatedBones; // 0x4b
    uint16 m_lNrActivePrimInstances; // 0x4c
    uint8 m_lMirrorGroup; // 0x4e
    uint8 m_MulColor; // 0x4f
    ZActivePrimInstance *m_pActivePrimInstances; // 0x50
    union {
        ZLightDrawEntry *m_pEnvironment1; // 0x54
        ZGeomDrawEntry *m_pOwner;
    };
    union {
        void *m_pBoneData; // 0x58
        float m_fFrameNr;
    };
};

inline ZPrimInstDrawEntry *ZPrimInstViewEntry::DrawEntry() const {
    return static_cast<ZPrimInstDrawEntry *>(m_pDrawEntry);
}

inline uint8 ZPrimInstViewEntry::GetCameraPriority() {
    return m_pGeomViewEntry->m_pCameraViewEntry ? m_pGeomViewEntry->m_pCameraViewEntry->m_lPriority : 0;
}

inline ZGeomDrawEntry *ZGeomViewEntry::DrawEntry() const {
    return static_cast<ZGeomDrawEntry *>(m_pDrawEntry);
}

struct ZRoomDrawEntry : public ZOldDrawEntryMatrixPosition {
    ZRoomDrawEntry() {
        m_lType = DT_ROOM;
        m_pRoom = 0;
        m_lRoomControl = 0;
        m_lRoomViewCount = 0;
        m_lNrMovingGeoms = 0;
        m_lNrLightGeoms = 0;
        m_lNrGeoms = 0;
        m_pGeomsArray = 0;
        m_pBoundArray = 0;
        m_pSplashSeeds = 0;
        m_pSplashTextures = 0;
        m_lSplashSeedsAllocSize = 0;
        m_lNrSplashTriangles = 0;
    }

    void EnableRealloc() { m_lRoomControl |= ROOMCONTROL_REALLOC; }
    uint32 GetSplashTextures(ZTextureBase **pSplashTextures, uint32 lMaxNrTextures) const;

    float *GetBoundArray() {
        uintptr lAddress = reinterpret_cast<uintptr>(m_pBoundArray) + 0x3f;
        return reinterpret_cast<float *>(lAddress & ~0x3f);
    }

    enum { ROOMCONTROL_REALLOC = 0x1 };

    ZROOM *m_pRoom; // 0x44
    uint16 m_lNrMovingGeoms; // 0x48
    uint16 m_lNrLightGeoms; // 0x4a
    uint16 m_lNrGeoms; // 0x4c
    uint8 m_lRoomControl; // 0x4e
    uint8 m_lRoomViewCount; // 0x4f
    float *m_pBoundArray; // 0x50
    ZBaseGeom **m_pGeomsArray; // 0x54
    ZPackedTriangleListHeader *m_pTriangleListHeader; // 0x58
    uint32 *m_pSplashSeeds; // 0x5c
    uint32 m_lSplashSeedsAllocSize; // 0x60
    uint32 m_lNrSplashTriangles; // 0x64
    ZTextureBase **m_pSplashTextures; // 0x68
    uint32 m_lNrSplashTextures; // 0x6c
};

inline ZBaseGeom *ZGeomViewEntry::BaseGeom() {
    return DrawEntry()->m_pBaseGeom;
}

inline ZGEOM *ZGeomViewEntry::Geom() {
    if (DrawEntry()->m_pBaseGeom) {
        return DrawEntry()->m_pBaseGeom->m_pExtraGeom;
    }
    return 0;
}

inline ZLightDrawEntry *ZLightViewEntry::DrawEntry() const {
    return static_cast<ZLightDrawEntry *>(m_pDrawEntry);
}

inline ZBaseGeom *ZLightViewEntry::BaseGeom() {
    return DrawEntry()->m_pBaseGeom;
}

inline ZPrimDrawEntry *ZPrimViewEntry::DrawEntry() const {
    return static_cast<ZPrimDrawEntry *>(m_pDrawEntry);
}

inline ZTextureDrawEntry *ZTextureViewEntry::DrawEntry() const {
    return static_cast<ZTextureDrawEntry *>(m_pDrawEntry);
}

inline ZRoomDrawEntry *ZRoomViewEntry::DrawEntry() const {
    return static_cast<ZRoomDrawEntry *>(m_pDrawEntry);
}

typedef char check_zoldoldentrymatrixposition_size[(sizeof(ZOldDrawEntryMatrixPosition) == 0x50) ? 1 : -1];
typedef char check_zcameradrawentry_size[(sizeof(void *) != 4 || (sizeof(ZCameraDrawEntry) == 0x10)) ? 1 : -1];
typedef char check_ztexturedrawentry_size[(sizeof(void *) != 4 || (sizeof(ZTextureDrawEntry) == 0x10)) ? 1 : -1];
typedef char check_zprimdrawentry_size[(sizeof(void *) != 4 || (sizeof(ZPrimDrawEntry) == 0x14)) ? 1 : -1];
typedef char check_zprimInstdrawentry_size[(sizeof(void *) != 4 || (sizeof(ZPrimInstDrawEntry) == 0x18)) ? 1 : -1];
typedef char check_zlightdrawentry_size[(sizeof(void *) != 4 || (sizeof(ZLightDrawEntry) == 0x50)) ? 1 : -1];
typedef char check_zgeomdrawentry_size[(sizeof(void *) != 4 || (sizeof(ZGeomDrawEntry) == 0x60)) ? 1 : -1];
typedef char check_zroomdrawentry_size[(sizeof(void *) != 4 || (sizeof(ZRoomDrawEntry) == 0x70)) ? 1 : -1];

struct ZActivePrimInstance {
    ZPrimInstDrawEntry *m_pPrimInstDrawEntry; // 0x0
    const SPrims *m_pPrim; // 0x4
};

struct SPrimBoneStripVariant : SPrimDrawSetup {
    uint32 lPrim; // 0x1c
};

typedef char check_sprimbonestripvariant_size[(sizeof(SPrimBoneStripVariant) == 0x20) ? 1 : -1];

template <class T, int N> class ZOldDrawGarbage {
public:
    ZOldDrawGarbage() {
        m_pWrite = m_Array;
        m_pRead = m_Array;
    }

    uint32 Count() const {
        if (m_pWrite < m_pRead) {
            return N - (m_pRead - m_pWrite);
        }
        return m_pWrite - m_pRead;
    }

    uint32 MaxNrElements() const { return N; }

    uint16 Add(T *pEntry) {
        pEntry->m_lFrameStart = g_pSysInterface->m_lFrameCount;
        uint16 lIndex = m_pWrite - m_Array;
        *m_pWrite++ = pEntry;
        if (m_pWrite == m_Array + N) {
            m_pWrite = m_Array;
        }
        if (m_pWrite == m_pRead) {
            ZDebugBreak();
        }
        return lIndex;
    }

    void Invalidate(uint16 lIndex) { *(lIndex + m_Array) = 0; }

    T *Get() {
        if (m_pRead == m_pWrite) {
            return 0;
        }
        return *m_pRead;
    }

    bool Next() {
        if (m_pRead == m_pWrite) {
            return false;
        }
        m_pRead++;
        if (m_pRead == m_Array + N) {
            m_pRead = m_Array;
        }
        return true;
    }

protected:
    T **m_pWrite; // 0x0
    T **m_pRead; // 0x4
    T *m_Array[N]; // 0x8
};

class ZOldDrawBaseAllocator : public ZOldDrawArrayAllocator {
public:
    void Init(ZOldDrawBase *pDrawBase, uint32 lBlockSize);
    virtual void *Alloc(int32 lSize);
    virtual void Free(void *pMemory, int32 lSize);

private:
    ZOldDrawBase *m_pDrawBase; // 0x4
    uint32 m_lBlockSize; // 0x8
    uint32 m_lNrBlocks; // 0xc
};

typedef char check_zolddrawbaseallocator_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawBaseAllocator) == 0x10)) ? 1 : -1];

class ZOldDrawBase : public ZRenderDrawBase {
    friend struct ZGeomDrawEntry;
    friend class ZOldViewBase;
    friend class ZOldViewPS2;
    friend class ZOldViewSDL;
    friend class ZOldDrawSDL;
    friend class ZOldDrawPS2;
    friend class ZShadowListBuild;

public:
    ZOldDrawBase();

    ZOldDrawEntryBase **GetDrawIdToPointer() const { return m_pDrawIdToPointer; }
    ZOldDrawEntryBase *GetDrawEntry(uint32 lDrawEntryId) const { return m_pDrawIdToPointer[lDrawEntryId & DRAW_ID_INDEX_MASK]; }

    virtual bool ShouldFlush() const;
    virtual void InitAllocation();
    virtual int32 GetLargestFreeBlock();
    virtual void *Alloc(int32 lSize, const char *pFile, uint32 lLine);
    virtual void Free(void *pMemory, int32 lSize);
    void Free(ZOldDrawResource *pDrawResource);
    virtual void *AllocSprites(int32 lSize);
    virtual void FreeSprites(void *pMemory, int32 lSize);
    virtual bool RemoveView(IView *pIView);
    virtual void RemoveViewsUsingRender(ZRender *pRender);
    virtual void Init();
    virtual void End();
    virtual void Flush();
    virtual void Update(ZRender *pUpdateRender);
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void Invalidate();
    virtual uintptr AddMark(const float *vPosition, const float *vDirection, uint32 lArrayIndex, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, bool bStoreUV, float fRotation);
    virtual void AddBoneMark(ZBaseGeom *pBaseGeom, const float *vPosition, const float *vDirection, float fRadius, uint32 lBoneId, uint32 lSourcePrim);
    virtual void RemoveMark(uintptr lHandle);
    virtual void ModifyMark(uintptr lHandle, float fOpacity);
    virtual void SetMarkCallBack(uintptr lHandle, void (*CallBackDecal)(ZDecalCallBack *, void *, uint32), void *pCallBackData, uint32 lCallBackValue);
    virtual uint32 GetVisibleBoneObjects(ZBaseGeom **pBoneObjects, int32 ArraySize);
    virtual void RemoveBaseGeom(ZBaseGeom *pBaseGeom, bool bRemoveDecals);
    virtual void UpdateBaseGeom(ZBaseGeom *pBaseGeom);
    virtual void ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim);
    virtual bool ValidateCaster(const ZBaseGeom *pCaster) const;
    virtual const ZBone *GetBaseGeomBones(const ZBaseGeom *pBaseGeom) const;
    virtual const ZBone *GetBaseGeomBones2(const ZBaseGeom *pBaseGeom) const;
    virtual bool ValidateReceiver(const ZBaseGeom *pReceiver) const;
    virtual void EnableOwnerDraw(const ZBaseGeom *pBaseGeom);
    virtual void DisableOwnerDraw(const ZBaseGeom *pBaseGeom);
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo);
    virtual ZPostFilter *FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const;
    virtual uint32 AddPrimArray(uint32 *pPrimArray, uint32 lNrPrims);
    virtual void UpdateRenderSize(ZRender *pRender, uint32 sx, uint32 sy);
    virtual void FreeDeviceBuffers();
    virtual void AllocateDeviceBuffers();
    virtual ZRenderViewBase *NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId);
    virtual void UpdateDynamic();
    virtual const ZDrawBuffer *FindDrawBufferForCamera(ZBaseGeom *pBaseCamera) const;
    virtual void SetMemorySize(uint32 lMemorySize);
    virtual void CreateDefaultBones(ZBone *pBones, ZLNKOBJ *pLnkObj, uint32 lFirstBoneNum);
    virtual void SetRainLevel(uint32 lLevel);
    virtual ~ZOldDrawBase();
    virtual void OutOfMemory();
    virtual void InitializeGlobalResources();
    virtual void CreateTables();
    virtual void GeomDrawEntryUpdate(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void NotifyGeomDrawEntryTransformUpdated(ZGeomDrawEntry *pGeomDrawEntry);
    void LightCreate(ZLightDrawEntry *pLightDrawEntry);
    virtual void RoomCreate(ZRoomDrawEntry *pRoomDrawEntry);
    virtual void RoomFree(ZRoomDrawEntry *pRoomDrawEntry);
    virtual bool GeomCreate(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void GeomFree(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void PrimFree(ZPrimDrawEntry *pPrimDrawEntry);
    virtual bool PrimCreate(ZPrimDrawEntry *pPrimDrawEntry);
    virtual void PrimInstanceEnter(ZPrimInstDrawEntry *pPrimInstDrawEntry);
    virtual void PrimInstanceLeave(ZPrimInstDrawEntry *pPrimInstDrawEntry);
    virtual bool PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry);
    virtual void PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry);
    virtual void FreePrimInstances(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void AllocatePrimInstances(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void TextureFree(ZTextureDrawEntry *pTextureDrawEntry);
    virtual void TextureCreate(ZTextureDrawEntry *pTextureDrawEntry);
    virtual void UpdateAnimatedTextures();
    virtual void UpdateLight();
    virtual void UpdateMovingMatrices();
    virtual void CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor, float *vDirection);
    virtual void CalcBoneLightSources(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void UpdateGeomWithKeys();
    virtual void UpdateBoneModifiers();
    virtual void CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum);
    virtual void BeginShadows();
    virtual void EndShadows();
    virtual void DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers);

    void Initialize();
    void RemoveTables();
    uint8 GetShadowLODLevel(uint32 lDrawEntryId) const;
    float GetNearestVisibleDistance(uint32 lDrawEntryId) const;
    uint32 GetRainLevel() const { return m_lRainLevel; }
    uint16 NewDrawId(ZOldDrawEntryBase *pEntry);
    void InvalidateId(uint32 lDrawEntryId);
    void FreeDrawId(uint16 lDrawId);
    void ReallocRoomAndNeighbors(ZROOM *pRoom);
    void Enter(ZOldDrawResource *pDrawResource);
    void Leave(ZOldDrawResource *pDrawResource);
    void CameraEnter(ZCameraDrawEntry *pCameraDrawEntry);
    void LightEnter(ZLightDrawEntry *pLightDrawEntry);
    void CameraLeave(ZCameraDrawEntry *pCameraDrawEntry);
    void LightLeave(ZLightDrawEntry *pLightDrawEntry);
    void GeomEnter(ZGeomDrawEntry *pGeomDrawEntry);
    void GeomLeave(ZGeomDrawEntry *pGeomDrawEntry);
    void RemoveAttachedGeoms(ZGeomDrawEntry *pGeomDrawEntry);
    ZBaseGeom *CalcBoneEnvironment(ZBaseGeom *pBaseGeom);
    float CalculateShadowIntensity(const ZBaseGeom *pLight, const ZBaseGeom *pCaster);
    void HandleShadows();
    void UpdateLightList();
    void GetGeomsInRoom(uint32 *pNrGeoms, uint32 *pNrMovingGeoms, uint32 *pNrLightGeoms, ZBaseGeom **pBaseGeoms, ZROOM *pRoom) const;
    void UpdateRoomGeomsArray(ZRoomDrawEntry *pRoomDrawEntry);
    void DepackRoomSplashTriangles(ZRoomDrawEntry *pRoomDrawEntry);
    void AttachPrim(ZBaseGeom *pBaseGeom, uint32 lPrim);
    void DetachPrim(ZBaseGeom *pBaseGeom, uint32 lPrim);
    void Draw(ZOldViewBase **pUpdateViews, uint32 lNrUpdateViews);

private:
    void Cleanup(uint32 lNrCycles, int32 lMaxFrameCount);
    void UpdateEnvLightChoice(ZGeomDrawEntry *pGeomDrawEntry);
    ZGeomDrawEntry *OnGeomNotify(ZBaseGeom *pBaseGeom);
    ZLightDrawEntry *OnLightNotify(ZBaseGeom *pBaseGeom);
    ZRoomDrawEntry *OnRoomNotify(ZROOM *pRoom);
    ZTextureDrawEntry *OnTextureNotify(ZTextureBase *pTexture);
    ZOldViewBase *GetOldView(uint32 lView) const { return static_cast<ZOldViewBase *>(m_Views.m_Array[lView]); }

    bool m_bInUpdate; // 0x12c
    bool m_bForceUpdateAllPositions; // 0x12d
    unsigned char unknown_12e[0x2];
    uint32 m_lRainLevel; // 0x130
    uint32 m_lNrShadowCasters; // 0x134
    uint32 m_lNrShadowRecievers; // 0x138
    uint32 m_lNrShadowCastersDrawn; // 0x13c
    uint32 m_lNrShadowRecieversDrawn; // 0x140
    uint32 m_lNrSpriteAllocs; // 0x144
    uint32 m_lSpriteAllocsSize; // 0x148
    uint32 m_lMemorySize; // 0x14c
    ZRoomDrawEntry m_DummyRoom; // 0x150
    ZOffsetAlloc *m_pAlloc; // 0x1c0
    char *m_pMemoryAlloc; // 0x1c4
    char *m_pMemory; // 0x1c8
    ZOldDrawEntryBase **m_pDrawIdToPointer; // 0x1cc
    ZStackArray<16, ZTextureDrawEntry *> m_ScrollTextures; // 0x1d0
    ZStackArray<16, ZTextureDrawEntry *> m_AnimTextures; // 0x214
    ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock> m_MovingGeoms; // 0x258
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock> m_ActiveBoneGeoms; // 0x26c
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock> m_GeomsWithKeys; // 0x280
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock> m_Geoms; // 0x294
    ZOldDrawList<ZLightDrawEntry *, ZArrayBlock> m_Lights; // 0x2a8
    ZOldDrawArrayBase<ZCameraDrawEntry> *m_pCameras; // 0x2bc
    ZOldDrawArrayBase<ZRoomDrawEntry> *m_pRooms; // 0x2c0
    ZOldDrawArrayBase<ZGeomDrawEntry> *m_pGeoms; // 0x2c4
    ZOldDrawArrayBase<ZPrimInstDrawEntry> *m_pPrimInsts; // 0x2c8
    ZOldDrawArrayBase<ZPrimDrawEntry> *m_pPrims; // 0x2cc
    ZOldDrawArrayBase<ZTextureDrawEntry> *m_pTextures; // 0x2d0
    ZOldDrawArrayBase<ZLightDrawEntry> *m_pLights; // 0x2d4
    ZOldDrawArrayBase<ZMatrix> *m_pMatrices; // 0x2d8
    ZOldDrawArrayBlocks<ZArrayBlock> m_Allocator; // 0x2dc
    ZOldDrawBaseAllocator m_GlobalAllocator; // 0x2fc
    ZOldDrawGarbage<ZOldDrawResource, 8192> m_Garbage; // 0x30c
    ZGeomDrawEntry m_DefaultGeomDrawEntry; // 0x8320
    ZAllocIndex m_AllocIndex; // 0x8380
    ZGeometryDecal m_GeometryDecal; // 0x8394
};

#if !defined(__wasm__)
typedef char check_zolddrawbase_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawBase) == 0xe040)) ? 1 : -1];
#endif

#endif
