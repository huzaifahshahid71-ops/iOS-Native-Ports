#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDVIEWENTRY_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDVIEWENTRY_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/Vec3.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/zolddrawinfo.h"

class ZRoomDrawEntry;
class ZCameraDrawEntry;
class ZCameraSpace;
struct ZTextureViewEntry;
class ZOldDrawSortListBase;
class ZOldDrawBase;
class ZOldViewBase;
class ZBaseGeom;
class ZCAMERA;
class ZPostFilter;
struct ZPrimInstViewEntry;
struct ZPrimViewEntry;
class ZRender;
class ZTextureBase;
class ZTextureDrawEntry;
struct SRenderExit;

enum EDrawIdListIndex {
    DRAW_ID_LIST_COUNT = 16,
    DRAW_ID_LIST_VIEW = DRAW_ID_LIST_COUNT - 1,
    DRAW_ID_LIST_NONE = 0xff
};

struct ZSortEntry {
    enum {
        MATERIAL_MASK = 0xf,
        TEXTURE_SHIFT = 4,
        TEXTURE_MASK = 0x7ff,
        TEXTURE_PRIORITY_SHIFT = 15,
        TEXTURE_PRIORITY_MASK = 0x1f,
        USER_PRIORITY_SHIFT = 20,
        SUBLIST_SHIFT = 24,
        SUBLIST_MASK = 0xf,
        SUBLIST_NONE = 0xf,
        CAMERA_PRIORITY_SHIFT = 28,
        CAMERA_PRIORITY_MASK = 7
    };

    uint32 m_lValue;
    ZPrimInstViewEntry *m_pPrimInstViewEntry;
    uint64 m_Alignment[0];

    uint32 MaterialType() const { return m_lValue & MATERIAL_MASK; }
    uint32 Layer() const { return (m_lValue >> TEXTURE_PRIORITY_SHIFT) & TEXTURE_PRIORITY_MASK; }
    uint32 Texture() const { return (m_lValue >> TEXTURE_SHIFT) & TEXTURE_MASK; }
    uint32 CameraPriority() const { return (m_lValue >> CAMERA_PRIORITY_SHIFT) & CAMERA_PRIORITY_MASK; }
    uint32 SubListId() const {
        const uint32 lSubListId = (m_lValue >> SUBLIST_SHIFT) & SUBLIST_MASK;
        return lSubListId ? lSubListId : SUBLIST_NONE;
    }
    void Set(uint32 lMaterial, uint32 lTexture, uint32 lTexturePriority, uint32 lUserPriority, uint32 lSubListId, uint32 lCameraPriority) {
        m_lValue = lMaterial | (lTexture << TEXTURE_SHIFT) | (lTexturePriority << TEXTURE_PRIORITY_SHIFT) | (lUserPriority << USER_PRIORITY_SHIFT) | (lSubListId << SUBLIST_SHIFT) | (lCameraPriority << CAMERA_PRIORITY_SHIFT);
    }
};

typedef char check_zsortentry_size[(sizeof(void *) != 4 || (sizeof(ZSortEntry) == 0x8)) ? 1 : -1];

struct ZOldDrawResource {
    enum { NO_GARBAGE_INDEX = 0xffff };

    ZOldDrawResource() {
        m_lFrameStart = 0;
        m_lControl = 0x12;
        m_lGarbageIndex = NO_GARBAGE_INDEX;
    }

    ~ZOldDrawResource() { m_lControl &= 0xfd; }

    bool IsGarbage() const { return m_lGarbageIndex != NO_GARBAGE_INDEX; }
    bool IsLocal() {
        if (m_lControl & CONTROL_LOCAL) {
            return true;
        }
        return false;
    }
    void SetLocal() { m_lControl |= CONTROL_LOCAL; }
    void EnableEntryFrameUpdate() { m_lControl |= CONTROL_FRAMEUPDATE; }
    void EnableDrawUpdate() { m_lControl |= CONTROL_DRAWUPDATE; }
    bool HasDrawUpdate() {
        if (m_lControl & CONTROL_DRAWUPDATE) {
            return true;
        }
        return false;
    }
    bool IsActive() { return (m_lControl & CONTROL_ACTIVE) ? true : false; }
    void SetVisible() { m_lControl |= CONTROL_VISIBLE; }
    void SetInvisible() { m_lControl &= ~CONTROL_VISIBLE; }
    bool IsVisible() {
        if (m_lControl & CONTROL_VISIBLE) {
            return true;
        }
        return false;
    }
    void UserActivate() {
        m_lControl |= CONTROL_ACTIVE;
        m_lFrameStart = -1;
    }

    enum {
        CONTROL_ACTIVE = 0x1,
        CONTROL_LOCAL = 0x4,
        CONTROL_ANIMATED_TEXTURE = 0x8,
        CONTROL_VISIBLE = 0x10,
        CONTROL_DRAWUPDATE = 0x40,
        CONTROL_FRAMEUPDATE = 0x80
    };

    void EnterGarbage(uint32 lIndex) { m_lGarbageIndex = lIndex; }

    uint16 LeaveGarbage() {
        uint16 lGarbageIndex = m_lGarbageIndex;
        m_lGarbageIndex = NO_GARBAGE_INDEX;
        return lGarbageIndex;
    }

    void Leave();
    void Enter();

    int32 m_lFrameStart; // 0x0
    uint8 m_lType; // 0x4
    uint8 m_lControl; // 0x5
    uint16 m_lGarbageIndex; // 0x6
};

enum DRAWTYPE {
    DT_NONE = 0,
    DT_CAMERA = 1,
    DT_ROOM = 2,
    DT_GEOM = 3,
    DT_LIGHT = 4,
    DT_PRIM = 5,
    DT_PRIMINST = 6,
    DT_TEXTURE = 7
};

typedef float V4[4];

struct ZOldDrawEntryBase;

struct ZOldViewEntry : ZOldDrawResource {
    ZOldViewEntry() { m_pDrawEntry = 0; }

    ZOldDrawEntryBase *m_pDrawEntry; // 0x8
};

struct ZOldViewDrawEntry : ZOldViewEntry {
};

struct ZOldViewDrawEntryFrameTime : ZOldViewDrawEntry {
    ZOldViewDrawEntryFrameTime() { m_lFrameCount = 0; }

    uint32 m_lFrameCount; // 0xc
};

typedef char check_zoldviewentry_size[(sizeof(void *) != 4 || (sizeof(ZOldViewEntry) == 0xc)) ? 1 : -1];
typedef char check_zoldviewdrawentryframetime_size[(sizeof(void *) != 4 || (sizeof(ZOldViewDrawEntryFrameTime) == 0x10)) ? 1 : -1];

struct ScatterLight_t {
    int32 lNumLights; // 0x0
    ZBaseGeom *apLight[4]; // 0x4
};

class ZCameraViewEntry : public ZOldViewEntry {
public:
    ZCameraViewEntry() {
        m_lType = DT_CAMERA;
        m_lPriority = 0;
        m_lLastClearFrame = 0;
        m_ScatterLight.lNumLights = 0;
    }

    virtual void Update(ZOldViewBase *pViewBase);
    ZCameraDrawEntry *DrawEntry();
    ZCAMERA *Camera();
    void CalcCameraToView(float *mCameraToView44, const uint32 *pViewPort, const ZCameraSpace *pCameraSpace, uint32 lDrawX, uint32 lDrawY, uint32 lDisplayX, uint32 lDisplayY, uint32 lZBufferMin, uint32 lZBufferMax) const;

    ZMatrix m_RootToCamera; // 0x10
    ZMatrix m_CameraToRoot; // 0x40
    ScatterLight_t m_ScatterLight; // 0x70
    uint8 m_lPriority; // 0x84
    unsigned char m_Pad[0x3];
    uint32 m_lLastClearFrame; // 0x88
    unsigned char unknown_08c[0x4];
};

typedef char check_zcameraviewentry_size[(sizeof(void *) != 4 || (sizeof(ZCameraViewEntry) == 0x90)) ? 1 : -1];
struct ZMatrix;
struct SSpriteArray;
struct SBonesArray;

struct ZRoomViewEntry : ZOldViewDrawEntryFrameTime {
    ZRoomViewEntry() {
        m_lType = DT_ROOM;
        m_pCameraViewEntry = 0;
    }

    ZRoomDrawEntry *DrawEntry() const;

    ZCameraViewEntry *m_pCameraViewEntry; // 0x10
};

struct ZLightDrawEntry;

struct ZLightViewEntry : ZOldViewDrawEntryFrameTime {
    ZLightViewEntry() { m_lType = DT_LIGHT; }

    ZLightDrawEntry *DrawEntry() const;
    ZBaseGeom *BaseGeom();
};

struct ZGeomDrawEntry;
class ZGEOM;

struct ZGeomViewEntry : ZOldViewDrawEntryFrameTime {
    ZGeomDrawEntry *DrawEntry() const;
    ZBaseGeom *BaseGeom();
    ZGEOM *Geom();
    void EnableRealloc() {
        m_lLODLevelOld = (m_lLODLevelNew == 0x80) ? 0x40 : 0x80;
        m_lGeomViewControl &= ~GEOMVIEWCONTROL_HIDDEN;
    }

    enum {
        GEOMVIEWCONTROL_DRAW_ID_LIST = 0x1,
        GEOMVIEWCONTROL_HIDDEN = 0x2
    };

    ZGeomViewEntry() {
        m_lType = DT_GEOM;
        m_lLODLevelOld = 0;
        m_lLODLevelNew = 0;
        m_lSortPriority = 0;
        m_pRoomNext = 0;
        m_pFirstPrim = 0;
        m_lGeomViewControl = 0;
        m_pCameraViewEntry = 0;
    }

    uint8 m_lLODLevelOld; // 0x10
    uint8 m_lLODLevelNew; // 0x11
    uint8 m_lSortPriority; // 0x12
    uint8 m_lGeomViewControl; // 0x13
    ZGeomViewEntry *m_pRoomNext; // 0x14
    ZPrimInstViewEntry *m_pFirstPrim; // 0x18
    ZCameraViewEntry *m_pCameraViewEntry; // 0x1c
};

struct ZPrimInstDrawEntry;

struct ZPrimInstViewEntry : ZOldViewDrawEntry {
    ZPrimInstViewEntry() {
        m_lType = DT_PRIMINST;
        m_pGeomViewEntry = 0;
        m_pNextGeomPrim = 0;
        m_pNextFreePrimInst = 0;
        m_lSortPriority = 0;
        m_lActiveIdLists = 0;
        m_pOverrideMatrix = 0;
        m_lIdListIndex = DRAW_ID_LIST_NONE;
    }

    void GetDrawInfo(ZSortEntry *pDrawEntry, ZOldDrawInfo *pDrawInfo) const;
    ZPrimInstDrawEntry *DrawEntry() const;
    uint8 GetCameraPriority();

    uint16 m_lActiveIdLists; // 0xc
    uint8 m_lSortPriority; // 0xe
    uint8 m_lIdListIndex; // 0xf
    ZMatrix *m_pOverrideMatrix; // 0x10
    ZPrimInstViewEntry *m_pNextFreePrimInst; // 0x14
    ZGeomViewEntry *m_pGeomViewEntry; // 0x18
    union {
        ZPrimInstViewEntry *m_pNextGeomPrim; // 0x1c
        const SSpriteArray *m_pSpriteArray;
        const SBonesArray *m_pBonesArray;
    };
};

struct ZPrimDrawEntry;

struct ZPrimViewEntry : ZOldViewEntry {
    ZPrimViewEntry() {
        m_lType = DT_PRIM;
        m_lVisibleCount = 0;
        m_pFirstFreePrimInst = 0;
    }

    ZPrimDrawEntry *DrawEntry() const;

    uint32 m_lVisibleCount; // 0xc
    ZPrimInstViewEntry *m_pFirstFreePrimInst; // 0x10
};

struct ZTextureViewEntry : ZOldViewEntry {
    ZTextureViewEntry() {
        m_lType = DT_TEXTURE;
        m_lVisibleCount = 0;
    }

    ZTextureDrawEntry *DrawEntry() const;

    uint32 m_lVisibleCount; // 0xc
};

struct SRenderExit {
    Vec3 pl1; // 0x0
    Vec3 pl2; // 0xc
    Vec3 pl3; // 0x18
    Vec3 pl4; // 0x24
};

struct ZExitViewEntry {
    SRenderExit m_Exit; // 0x0
    ZExitViewEntry *m_pNext; // 0x30
};

typedef char check_zgeomviewentry_size[(sizeof(void *) != 4 || (sizeof(ZGeomViewEntry) == 0x20)) ? 1 : -1];
typedef char check_zprimviewentry_inst_size[(sizeof(void *) != 4 || (sizeof(ZPrimInstViewEntry) == 0x20)) ? 1 : -1];
typedef char check_zprimviewentry_size[(sizeof(void *) != 4 || (sizeof(ZPrimViewEntry) == 0x14)) ? 1 : -1];

#endif
