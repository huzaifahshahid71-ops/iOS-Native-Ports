#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERDRAWBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERDRAWBASE_H

class ZLNKOBJ;
class ZRenderViewBase;
#include "engine/drawing/renderviewbase.h"
#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/zstdlib/zfixedarray.h"

struct ZBone;
struct ZDecalCallBack;
struct ZOldDrawInfo;
class ZBaseGeom;
class ZPostFilter;
class ZRender;
class IView;

class IDraw {
public:
    static IDraw &Instance();
    virtual bool IsValid() const = 0;
    virtual bool ShouldFlush() const = 0;
    virtual void InitAllocation() = 0;
    virtual int32 GetLargestFreeBlock() = 0;
    virtual void *Alloc(int32 lSize, const char *pFile, uint32 lLine) = 0;
    virtual void Free(void *pMemory, int32 lSize) = 0;
    virtual void *AllocSprites(int32 lSize) = 0;
    virtual void FreeSprites(void *pMemory, int32 lSize) = 0;
    virtual IView *CreateView(ZRender *pRender, uint32 lViewId, ZDrawSurface::TARGET lTarget) = 0;
    virtual IView *FindView(uint32 lViewId) = 0;
    virtual IView *GetViewByIndex(int32 iViewIndex) = 0;
    virtual bool RemoveView(IView *pView) = 0;
    virtual void RemoveViewsUsingRender(ZRender *pRender) = 0;
    virtual void Init() = 0;
    virtual void End() = 0;
    virtual void Flush() = 0;
    virtual void Update(ZRender *pUpdateRender) = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void Invalidate() = 0;
    virtual uintptr AddMark(const float *vPosition, const float *vDirection, uint32 lPrim, uint32 lTexture, float fSize, float fAngle, const float *vColor, bool bFade, float fFadeTime) = 0;
    virtual void AddBoneMark(ZBaseGeom *pBaseGeom, const float *vPosition, const float *vDirection, float fRadius, uint32 lBoneId, uint32 lSourcePrim) {}
    virtual void RemoveMark(uintptr lMark) = 0;
    virtual void ModifyMark(uintptr lMark, float fValue) = 0;
    virtual void SetMarkCallBack(uintptr lHandle, void (*CallBackDecal)(ZDecalCallBack *, void *, uint32), void *pCallBackData, uint32 lCallBackValue) = 0;
    virtual uint32 GetVisibleBoneObjects(ZBaseGeom **ppBaseGeoms, int32 lMaxCount) = 0;
    virtual void RemoveBaseGeom(ZBaseGeom *pBaseGeom, bool bFlag) = 0;
    virtual void UpdateBaseGeom(ZBaseGeom *pBaseGeom) = 0;
    virtual void ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim) = 0;
    virtual bool ValidateCaster(const ZBaseGeom *pCaster) const = 0;
    virtual const ZBone *GetBaseGeomBones(const ZBaseGeom *pBaseGeom) const = 0;
    virtual const ZBone *GetBaseGeomBones2(const ZBaseGeom *pBaseGeom) const { return 0; }
    virtual bool ValidateReceiver(const ZBaseGeom *pReceiver) const = 0;
    virtual void EnableOwnerDraw(const ZBaseGeom *pBaseGeom) = 0;
    virtual void DisableOwnerDraw(const ZBaseGeom *pBaseGeom) = 0;
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo) = 0;
    virtual void CreateDefaultBones(ZBone *pBones, ZLNKOBJ *pLnkObj) = 0;
    virtual ZPostFilter *FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const = 0;
    virtual uint32 AddPrimArray(uint32 *pPrimArray, uint32 lNrPrims) { return 0; }
};

class ZRenderDrawBase : public IDraw {
public:
    ZRenderDrawBase();
    virtual bool IsValid() const { return m_bValid; }
    virtual void InitAllocation();
    virtual int32 GetLargestFreeBlock();
    virtual void *Alloc(int32 lSize, const char *pFile, uint32 lLine);
    virtual void Free(void *pMemory, int32 lSize);
    virtual void *AllocSprites(int32 lSize);
    virtual void FreeSprites(void *pMemory, int32 lSize);
    virtual void Init();
    virtual void End();
    virtual IView *CreateView(ZRender *pRender, uint32 lViewId, ZDrawSurface::TARGET lTarget);
    virtual IView *FindView(uint32 lViewId);
    virtual IView *GetViewByIndex(int32 iViewIndex);
    virtual bool RemoveView(IView *pView);
    virtual void RemoveViewsUsingRender(ZRender *pRender);
    virtual bool ShouldFlush() const;
    virtual void Flush();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void Update(ZRender *pUpdateRender);
    virtual void Invalidate() { m_bValid = false; }
    virtual void UpdateBaseGeom(ZBaseGeom *pBaseGeom);
    virtual void ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim);
    virtual bool ValidateCaster(const ZBaseGeom *pCaster) const;
    virtual const ZBone *GetBaseGeomBones(const ZBaseGeom *pBaseGeom) const;
    virtual bool ValidateReceiver(const ZBaseGeom *pReceiver) const;
    virtual void EnableOwnerDraw(const ZBaseGeom *pBaseGeom);
    virtual void DisableOwnerDraw(const ZBaseGeom *pBaseGeom);
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo);
    virtual void CreateDefaultBones(ZBone *pBones, ZLNKOBJ *pLnkObj);
    virtual void UpdateRenderSize(ZRender *pRender, uint32 sx, uint32 sy);
    virtual void FreeDeviceBuffers();
    virtual void AllocateDeviceBuffers();
    virtual ZPostFilter *FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const;
    virtual ZStackArrayInsert<32, ZRenderViewBase *, uint8> &GetViewList();

    bool m_bValid;
    bool m_bInitialized;

protected:
    virtual ZRenderViewBase *NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId) = 0;

    IView *m_ViewNumberToPointer[32];
    ZStackArrayInsert<32, ZRenderViewBase *, uint8> m_Views;
};

class ZDecalMarkControllerBase {
public:
    struct ZBonesDecal {
        ZLNKOBJ *m_pLnkObj; // 0x00
        V3 m_vPosition; // 0x04
        V3 m_vDirection; // 0x10
        float m_fRadius; // 0x1c
        float m_fRandomAngle; // 0x20
        uint32 m_lBoneId; // 0x24
        uint32 m_lSourcePrim; // 0x28
        ZBonesDecal *m_pNextSameLookup; // 0x2c
        ZBonesDecal *m_pNext; // 0x30
        ZBonesDecal *m_pPrev; // 0x34
#if !defined(OPENBLOOD_TARGET_PS2)
        REF ownerRef;
        uint8 lookup;
#endif
    };

    enum { BoneDecalControl = 0x400000 };
    ZDecalMarkControllerBase();
#if !defined(OPENBLOOD_TARGET_PS2)
    void ClearBoneDecals();
    const ZBonesDecal *BoneDecals(uint8 lookup) const { return m_BoneDecalsLookup[lookup]; }
#endif
    ZBonesDecal *GetAvailBoneDecal();
    void AddBoneDecal(ZLNKOBJ *pLnkObj, const float *vPosition, const float *vDirection, float fRadius, uint32 lBoneId, uint32 lSourcePrim);

protected:
    ZBonesDecal *m_pBonesFirst; // 0x000
    ZBonesDecal *m_pBonesLast; // 0x004
    ZBonesDecal *m_BoneDecalsLookup[256]; // 0x008
    ZFixedArray<ZBonesDecal, 32> m_BoneDecals; // 0x408
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zdecalmarkcontrollerbase_size[(sizeof(ZDecalMarkControllerBase) == 0xb0c) ? 1 : -1];

typedef char check_render_draw_base_size[(sizeof(ZRenderDrawBase) == 0x12c) ? 1 : -1];
typedef char check_render_draw_base_align[(__alignof__(ZRenderDrawBase) == 4) ? 1 : -1];
typedef char check_render_draw_base_valid_offset[((unsigned int)&((ZRenderDrawBase *)0)->m_bValid == 0x4) ? 1 : -1];
#endif

#endif
