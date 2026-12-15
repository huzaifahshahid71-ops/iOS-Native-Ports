#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDGEOMETRYDECAL_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDGEOMETRYDECAL_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"

class ZHandle {
public:
    ZHandle() {}
    ZHandle(uint32 lHandleValue) : m_lHandleValue(lHandleValue) {}
    bool IsValid() const { return static_cast<int32>(m_lHandleValue) >= 0; }
    void SetHandleValue(uint32 lHandleValue) { m_lHandleValue = lHandleValue; }
    uint32 GetHandleValue() const { return m_lHandleValue; }
    bool operator==(const ZHandle &other) const { return m_lHandleValue == other.m_lHandleValue; }
    bool operator!=(const ZHandle &other) const { return m_lHandleValue != other.m_lHandleValue; }
protected:
    endian_uint32 m_lHandleValue;
};

typedef char check_zhandle_size[(sizeof(ZHandle) == 0x4) ? 1 : -1];

class ZPrimHandle : public ZHandle {
public:
    ZPrimHandle() {}
    ZPrimHandle(uint32 lHandleValue) : ZHandle(lHandleValue) {}
    const SPrims *GetPrim() const {
        uint32 lHandleValue = m_lHandleValue;
        if (static_cast<int32>(lHandleValue) < 0)
            return reinterpret_cast<const SPrims *>(lHandleValue & 0x7fffffff);
        return g_apPrimHandleToPointerTable[lHandleValue];
    }
    ZPrimHandle &operator=(const ZPrimHandle &other) {
        m_lHandleValue = other.m_lHandleValue;
        return *this;
    }
};

typedef char check_zprimhandle_size[(sizeof(ZPrimHandle) == 0x4) ? 1 : -1];

struct ZMarkEntry {
    REF m_rBaseGeom;
    uint32 m_lPrim;
};

struct SDecalWorkIn {
    float fRadiusX;
    float fRadiusY;
    V3 vShootDir;
    V3 vColiPoint;
    V3 vColiVect;
    V3 vGlobalUp;
};

typedef char check_sdecalworkin_size[(sizeof(SDecalWorkIn) == 0x38) ? 1 : -1];

struct SDecalWorkOut {
    uint32 lNrTrisInMark;
    float FaceVerts[9];
    float *pTriangleUVCds;
    float *pTriangleVertices;
    float *pTriangleNormals;
};

typedef char check_sdecalworkout_size[(sizeof(void *) != 4 || (sizeof(SDecalWorkOut) == 0x34)) ? 1 : -1];

struct ZDecalCallBack {
    float *m_pStoredUV;
    uint32 m_lNumEntries;
    ZMarkEntry m_Entries[8];
};

typedef void (*DECALCALLBACK)(ZDecalCallBack *, void *, uint32);

enum DECALMARKCONTROL {
    DECALMARK_OpacityChanged = 0x1,
    DECALMARK_Create = 0x2,
    DECALMARK_DeferredCreate = 0x4,
    DECALMARK_StoreUV = 0x20,
    DECALMARK_Removed = 0x8,
    DECALMARK_CallBackChanged = 0x10
};

struct ZDecalMark : ZDecalCallBack {
    V3 m_vPosition;
    V3 m_vDirection;
    float m_fRotation;
    uint32 m_lArrayIndex;
    uint32 m_lSourcePrim;
    uint32 m_lControl;
    float m_fRadius[2];
    float m_fExtraTextureSize[4];
    float m_fOpacity;
    uint32 m_lStoredUVSize;
    DECALCALLBACK m_CallBackDecal;
    void *m_pCallBackData;
    uint32 m_lCallBackValue;
};

void AddSingleDecal(ZDecalMark *pDecalMark, const SDecalWorkIn *pIn, SDecalWorkOut *pOut);

typedef char check_zdecalmark_size[(sizeof(void *) != 4 || (sizeof(ZDecalMark) == 0x9c)) ? 1 : -1];

class ZArrayPrimAlloc {
public:
    ZArrayPrimAlloc();
    ~ZArrayPrimAlloc();
    void Flush();
    ZPrimHandle New();
    void Free(const ZPrimHandle &hPrim);
    void Create(uint32 *pPrimArray, uint32 lNrPrims);
    void Destroy();

private:
    ZPrimHandle *m_pWaitPrimArray;
    uint32 m_lWaitNrPrims;
    ZPrimHandle *m_pFreePrimArray;
    uint32 m_lFreeNrPrims;
    ZPrimHandle *m_pFlushPrimArray;
    uint32 m_lFlushNrPrims;
};

typedef char check_zarrayprimalloc_size[(sizeof(void *) != 4 || (sizeof(ZArrayPrimAlloc) == 0x18)) ? 1 : -1];

extern template class ZFixedArray<ZDecalMark, 128>;

extern uint16 g_zoffset;
extern uint8 g_bias;

class ZGeometryDecal : public ZDecalMarkControllerBase {
public:
    ZGeometryDecal();
    virtual ~ZGeometryDecal();
    void Flush();
    void Init();
    void End();
    void Update();
    uintptr Add(const float *vPosition, const float *vDirection, uint32 lArrayIndex, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, bool bStoreUV, float fRotation);
    void Modify(uintptr lHandle, float fOpacity);
    void Remove(uintptr lHandle);
    void SetCallBack(uintptr lHandle, DECALCALLBACK CallBackDecal, void *pCallBackData, uint32 lCallBackValue);
    uint32 AddPrimArray(uint32 *pPrimArray, uint32 lNrPrims);

private:
    void SetOpacity(ZDecalMark *pDecalMark);
    void Destroy(ZDecalMark *pDecalMark);
    void Create(ZDecalMark *pDecalMark);
    ZArrayPrimAlloc *GetPrimArray(uint32 lIndex);

    ZArrayPrimAlloc m_PrimArrays[16];
    uint32 m_lNrPrimArrays;
    int32 m_lMaxCreatedPerFrame;
    ZStackArray<128, ZDecalMark *> m_Active;
    ZFixedArray<ZDecalMark, 128> m_DecalMarks;
    uint32 m_lTotalDrawBaseAlloc;
};

#if !defined(__wasm__)
typedef char check_zgeometrydecal_size[(sizeof(void *) != 4 || (sizeof(ZGeometryDecal) == 0x5ca4)) ? 1 : -1];
#endif

#endif
