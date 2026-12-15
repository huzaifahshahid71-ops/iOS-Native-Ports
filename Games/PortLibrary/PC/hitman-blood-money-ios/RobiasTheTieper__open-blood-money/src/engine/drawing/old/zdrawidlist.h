#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWIDLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWIDLIST_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/zstdlib/zstackarray.h"

class ZCameraSpace;
struct ZSortEntryControler;
class ZOldViewBase;

class ZOldDrawIdList {
public:
    enum DRAWLISTTYPE {
        BASE = 1,
        MIRROR = 2,
        MIRRORGROUP = 3
    };

    enum GEOMSTATUS {
        ENTER = 1,
        LEAVE = 2,
        NORMAL = 3,
        INVALID = 4
    };

    ZOldDrawIdList();
    ~ZOldDrawIdList();

    void Reset();
    virtual bool Valid() const { return true; }
    virtual void FrameUpdate();
    virtual void BeginVisible();
    virtual void EndVisible();
    virtual void UpdateCamera(ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry) {}
    virtual bool UpdateCameraSpace(ZCameraSpace *pCameraSpace) const { return false; }
    virtual void AddActivePrimitiveInstances(ZSortEntryControler *pEnterControler, ZOldViewBase *pViewBase, ZGeomViewEntry *pGeomViewEntry) const;
    virtual void SetViewEntry(ZOldViewEntry *pViewEntry) { m_pViewEntry = pViewEntry; }
    virtual ZGeomViewEntry *GetGeomViewEntry() const;

    ZOldViewEntry *GetViewEntry() const { return m_pViewEntry; }
    GEOMSTATUS GetIdStatus(uint16 lDrawEntryId) const;
    void ForceReenter(uint16 lDrawEntryId);
    void Enter(ZGeomViewEntry *pGeomViewEntry);
    void Leave(ZGeomViewEntry *pGeomViewEntry);
    int64 FindNextDiff();
    void InitDiffFinder();

    uint8 m_DrawIdStatus[512] __attribute__((aligned(16))); // 0x10
    uint8 m_RemStatus[512]; // 0x210
    uint32 m_lLastUpdateFrame; // 0x410
    DRAWLISTTYPE m_lType; // 0x414
    uint32 m_lDrawIdIndex; // 0x418
    const void *m_pPtr1; // 0x41c
    const void *m_pPtr2; // 0x420
    int64 m_nbits; // 0x428
    int32 m_quadnum; // 0x430
    int64 m_bitnum; // 0x438
    int32 m_stopquad; // 0x440

protected:
    ZOldViewEntry *m_pViewEntry; // 0x444
};

typedef char check_zolddrawidlist_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawIdList) == 0x450)) ? 1 : -1];

class ZOldDrawIdListMirror : public ZOldDrawIdList {
public:
    ZOldDrawIdListMirror();

    virtual void FrameUpdate();
    virtual bool Valid() const;
    virtual void UpdateCamera(ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry);
    virtual bool UpdateCameraSpace(ZCameraSpace *pCameraSpace) const;
    virtual void AddActivePrimitiveInstances(ZSortEntryControler *pEnterControler, ZOldViewBase *pViewBase, ZGeomViewEntry *pGeomViewEntry) const;
    virtual void GetMirrorPlane(float *vMirrorPlane) const;
    virtual void SetViewEntry(ZOldViewEntry *pViewEntry);
    bool OnlyCurrentRoom() const { return m_bOnlyCurrentRoom; }

protected:
    virtual bool OneSided();
    virtual void GetMirrorBound(float *m0, float *p0, float *s0);
    float *ClipAndGetTriangles(float *pClippedTriangles, const float *pPlanes, int iNumOfPlanes, float *pTriangle);
    float CalcPlanesAreal(float *pPlanes) const;

    V4 m_MirrorPlane; // 0x448
    ZMatrix m_MirrorCameraToRoot; // 0x460
    enum {
        MIRROR_LOWER_PLANE,
        MIRROR_UPPER_PLANE,
        MIRROR_RIGHT_PLANE,
        MIRROR_LEFT_PLANE,
        MIRROR_SIDE_PLANES
    };

    V4 m_Planes[MIRROR_SIDE_PLANES]; // 0x490
    bool m_bVisible; // 0x4d0
    bool m_bOnlyCurrentRoom; // 0x4d1
};

typedef char check_zolddrawidlistmirror_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawIdListMirror) == 0x4e0)) ? 1 : -1];

class ZOldDrawIdListMirrorGroup : public ZOldDrawIdListMirror {
public:
    ZOldDrawIdListMirrorGroup();

    virtual void FrameUpdate();
    virtual bool Valid() const;
    virtual void BeginVisible();
    virtual void EndVisible();
    virtual void SetViewEntry(ZOldViewEntry *pViewEntry);
    uint8 GetGroupId() const { return m_lMirrorGroup; }
    void SetGroupId(uint8 lMirrorGroup) { m_lMirrorGroup = lMirrorGroup; }
    bool AddViewEntry(ZGeomViewEntry *pViewEntry);
    void RemoveViewEntry(ZGeomViewEntry *pViewEntry);
    uint32 CountNumEntries() const { return m_ViewEntries.m_lNrEntries; }

protected:
    virtual void GetMirrorBound(float *m0, float *p0, float *s0);
    virtual bool OneSided();

    uint8 m_lMirrorGroup; // 0x4d2
    ZStackArray<64, ZGeomViewEntry *> m_ViewEntries; // 0x4d4
};

typedef char check_zolddrawidlistmirrorgroup_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawIdListMirrorGroup) == 0x5e0)) ? 1 : -1];

#endif
