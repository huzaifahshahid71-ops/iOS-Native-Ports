#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERVIEWBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERVIEWBASE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/system/debugbreak.h"

class IDraw;
class ZBaseGeom;
class ZCAMERA;
class ZPostFilter;
class ZRender;
struct ZOldDrawInfo;

template <int N, class T, class S>
inline uint32 AddSortedEntry(ZStackArrayInsert<N, T, S> &array, const T &value, S sortValue) {
    if (array.m_lNrEntries == N) {
        ZDebugBreak();
    }
    int32 index;
    for (index = 0; index != static_cast<int32>(array.m_lNrEntries); index++) {
        if (array.m_SortValues[index] < sortValue) {
            for (int32 i = array.m_lNrEntries; i != index - 1 && i > 0; i--) {
                array.m_SortValues[i] = array.m_SortValues[i - 1];
                array.m_Array[i] = array.m_Array[i - 1];
            }
            break;
        }
    }
    array.m_SortValues[index] = sortValue;
    array.m_Array[index] = value;
    array.m_lNrEntries++;
    return index;
}

template <int N, class T, class S>
inline T GetEntry(ZStackArrayInsert<N, T, S> *array, int32 index) {
    T entry = 0;
    if (index >= 0 && static_cast<uint32>(index) < array->m_lNrEntries) {
        T *slot = &array->m_Array[index];
        entry = *slot;
    }
    return entry;
}

class ZDrawSurface {
public:
    enum TARGET {
        TEXTURE = 0,
        SCREEN = 1
    };

    ZDrawSurface(TARGET lTarget) : m_lTarget(lTarget) {}
    virtual ~ZDrawSurface();
    virtual void Begin();
    virtual void End();
    virtual void SetViewport(uint32 x, uint32 y, uint32 w, uint32 h);

    friend class ZOldViewPS2;
private:
    TARGET m_lTarget; // 0x4
};

class IView {
public:
    virtual ZRender *Render() const = 0;
    virtual void Init() = 0;
    virtual void End() = 0;
    virtual const uint32 *Viewport() const = 0;
    virtual void EnablePostfilter() = 0;
    virtual void RemoveCameras() = 0;
    virtual void SetViewport(const uint32 *View) = 0;
    virtual void SetOverrideScissor(const uint32 *Scissor) = 0;
    virtual void AddCamera(ZCAMERA *pCamera) = 0;
    virtual void RemoveCamera(ZCAMERA *pCamera) = 0;
    virtual ZCAMERA *GetCamera(int32 iIndex) = 0;
    virtual void CreateSurface(ZDrawSurface::TARGET lTarget) = 0;
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo) = 0;
    virtual bool IsCameraInView(ZBaseGeom *pBaseCamera) const = 0;
};

class ZRenderViewBase : public IView {
public:
    ZRenderViewBase(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId);
    ~ZRenderViewBase();

    virtual ZRender *Render() const { return m_pRender; }
    virtual void Init();
    virtual void End();
    virtual const uint32 *Viewport() const { return m_lViewPort; }
    virtual void EnablePostfilter();
    virtual void RemoveCameras();
    virtual void SetViewport(const uint32 *View);
    virtual void SetOverrideScissor(const uint32 *Scissor);
    virtual void AddCamera(ZCAMERA *pCamera);
    virtual void RemoveCamera(ZCAMERA *pCamera);
    virtual ZCAMERA *GetCamera(int32 iIndex);
    virtual void CreateSurface(ZDrawSurface::TARGET lTarget);
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo);
    virtual bool IsCameraInView(ZBaseGeom *pBaseCamera) const;
    virtual void FreeDeviceBuffers();
    virtual void AllocateDeviceBuffers();
    virtual void CreatePostfilter();
    virtual ZPostFilter *GetPostfilter() const { return m_pPostFilter; }
    // The scissor override is a viewport rectangle in the same layout as
    // Viewport(); a non-degenerate one replaces the viewport for clipping.
    const uint32 *GetScissorOverride() const { return m_lScissorOverride; }
    uint32 GetViewNumber() const { return m_lViewNumber; }
    bool GetOwnerDraw() const { return m_bOwnerDraw; }
    virtual ZPostFilter *FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const;

protected:
    friend class ZRenderDrawBase;
    friend class ZOldDrawBase;
    friend class ZCameraViewEntryPS2;
    uint32 m_alNumTriangles[4]; // 0x04
    uint32 m_alNumPrimitives[4]; // 0x14
    uint32 m_alNumDrawCalls[4]; // 0x24
    ZRender *m_pRender; // 0x34
    uint32 m_lViewPort[4]; // 0x38
    uint32 m_lScissorOverride[4]; // 0x48
    uint32 m_lViewNumber; // 0x58
    uint32 m_lViewId; // 0x5c
    ZStackArrayInsert<16, ZCAMERA *, int> m_Cameras; // 0x60
    bool m_bPostfilterEnabled; // 0xe4
    ZPostFilter *m_pPostFilter; // 0xe8
    bool m_bOwnerDraw; // 0xec
    ZDrawSurface *m_pDrawSurface; // 0xf0
};

typedef char check_zrenderviewbase_size[(sizeof(void *) != 4 || (sizeof(ZRenderViewBase) == 0xf4)) ? 1 : -1];

#endif
