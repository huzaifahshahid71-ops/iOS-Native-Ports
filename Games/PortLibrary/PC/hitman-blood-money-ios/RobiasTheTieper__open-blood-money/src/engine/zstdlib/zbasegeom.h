#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZBASEGEOM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZBASEGEOM_H

#include "openblood/engine_types.h"
#include "openblood/eglobaltreetype.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"

struct ZBaseGeomLayoutCheck;

class ZGEOM;
class ZGROUP;
class ZTreeGroup;

float vdist(const float *p0, const float *p1);
void mcpy(float *mres, const float *m0);
void mreset(float *m0);
void vmmul(float *v0, const float *m0);
void mmtmul(float *m0, const float *m1);
void vmtmul(float *v0, const float *m0);
void TransformBox(const float *m0, float *size);

enum ECollisionMask {
    COLIMASK_All = 1,
    COLIMASK_Background = 2,
    COLIMASK_Shot = 4,
    COLIMASK_WaterGlass = 8,
    COLIMASK_NoWalk = 16,
    COLIMASK_Sight = 32,
    COLIMASK_Hero = 64,
    COLIMASK_Camera = 128,
    COLIMASK_NPC = 256
};

// Bits of ZBaseGeom::m_lControl above the collision byte. Names follow the
// operations that set them: the Simple setters mark the geometry as changed,
// and MakeInactive, Hide, MakeDynamic and SetOwnerDraw add or remove one bit.
enum EBaseGeomControl {
    BASEGEOM_ColiBits = 0xff,
    BASEGEOM_Stairs = 0x100,
    BASEGEOM_Bit9 = 0x200,
    BASEGEOM_Inactive = 0x400,
    BASEGEOM_Hidden = 0x800,
    BASEGEOM_InDrawList = 0x1000,
    BASEGEOM_NoDraw = 0x2000,
    BASEGEOM_AutoRoomAssign = 0x4000,
    BASEGEOM_DynamicLit = 0x8000,
    BASEGEOM_CastShadow = 0x10000,
    BASEGEOM_ReceiveShadow = 0x20000,
    BASEGEOM_Dynamic = 0x40000,
    BASEGEOM_Bit19 = 0x80000,
    BASEGEOM_Changed = 0x100000,
    BASEGEOM_OwnerDraw = 0x200000,
    BASEGEOM_LightDirty = 0x1000000,
    BASEGEOM_UpdateLight = 0x2000000,
    BASEGEOM_StaticLevelGeom = 0x8000000,
    BASEGEOM_Visited = 0x10000000,
    BASEGEOM_InMovedList = 0x20000000,
    BASEGEOM_HasDynamicParent = 0x40000000,
    BASEGEOM_Destroyed = 0x80000000,
    BASEGEOM_UncopiedControl = BASEGEOM_HasDynamicParent | BASEGEOM_StaticLevelGeom | BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign | BASEGEOM_InDrawList | BASEGEOM_Hidden | BASEGEOM_Inactive
};

enum {
    GEOMCLASS_StdObjMask = 0x200000,
    GEOMCLASS_StdObj = 0x200002
};

struct ZROOM;
class CQuadtreeObj;

struct ZBaseGeomRoomList {
    static const uint32 MaxRooms = 6;

    void Remove(ZROOM *pRoom);
    bool Exists(ZROOM *pRoom) const;

    ZROOM *GetRoom(uint32 index) const {
        ZROOM *pRoom = index < m_cNrRooms ? m_pRooms[index] : 0;
        return pRoom;
    }

    uint32 Count() const { return m_cNrRooms; }

    ZROOM **GetRoomList() { return m_pRooms; }

    ZROOM *GetRoomNr(uint32 nr) const {
        if (nr < Count())
            return m_pRooms[nr];
        return 0;
    }

    bool AddRoom(ZROOM *pRoom) {
        if (m_cNrRooms >= MaxRooms)
            return false;
        m_pRooms[m_cNrRooms] = pRoom;
        m_cNrRooms++;
        return true;
    }

    ZROOM *m_pRooms[MaxRooms]; // 0x00
    unsigned char m_cNrRooms; // 0x18
    unsigned char unknown_019[3];
};

typedef char check_zbasegeomroomlist_size[(sizeof(void *) != 4 || (sizeof(ZBaseGeomRoomList) == 0x1c)) ? 1 : -1];

class ZBaseGeom {
    friend struct ZBaseGeomLayoutCheck;
    friend class ZGEOM;
    friend class ZTextureAnim;
    friend class ZGeomBuffer;

public:
    ZBaseGeom();
    ~ZBaseGeom();
    REF GetRef() const;
    static ZBaseGeom *RefToPtr(REF ref);
    uint32 GetColiBits() const;
    bool IsDerivedFromStdObj(uint32 type) const;
    void SetPrim(uint32 lPrim);
    void SetName(const char *name);
    const char *Name() const {
        const char *pName = m_Name;
        if (pName)
            return pName;
        return "<NONAME>";
    }
    ZBaseGeom *Parent() const {
        ZBaseGeom *pBaseGeom = m_pParent;
        return pBaseGeom;
    }
    ZGROUP *GetOwner(bool bCheckWorldGroups) const;
    ZTreeGroup *GetTreeGroup() const;
    ZTreeGroup *GetDynamicTreeGroup() const;
    ZGROUP *ParentGroup() const;
    void GetRootPoint(float *v0) const;
    void GetRootPointVect(float *p0, float *v0) const;
    void CopyData(const ZBaseGeom *Source);
    void GetRootVect(float *v0) const;
    void GetLocalVect(float *v0) const;
    void GetLocalPointVect(float *p0, float *v0) const;
    void HideRecursive(bool bHide);
    void SetMatSimple(const float *m0);
    void SetPosSimple(const float *p0);
    void SetCenSimple(const float *p0);
    void SetSizeSimple(const float *s0);
    void SetRadiusSimple(V1 t1);
    void SetRadius(V1 t1);
    void SetCen(V1 t1, V1 t2, V1 t3);
    void SetCen(const float *p0);
    void SetSize(const float *s0);
    void MakeActive();
    void MakeInactive();
    void MakeDynamic(bool bDynamic);
    void Hide(bool bHide);
    void SetOwnerDraw(bool bOwnerDraw);
    void SetAutoRoomAssign(bool bAssign);
    void CopyCenSizeRadius(const ZBaseGeom *pSource);
    void GetCen(float *p0) const;
    void GetPos(float *p0) const;
    void GetMat(float *m0) const;
    void GetMatPos(float *m0, float *p0) const;
    void GetLocalMatPos(float *m0, float *p0) const;
    void GetRootMatPos(float *m0, float *p0) const;
    void GetRootTM(float *RTMat, float *RTPos) const;
    void GetLocalMat(float *m0) const;
    void GetRootMat(float *m0) const;
    void Zvmmul(float *v0) const;
    ZBaseGeom *GetDynamicParent();
    ZBaseGeom *GetDynamicParentPtr();
    void SetMat(const float *m0);
    void SetPos(const float *p0);
    void SetMatPos(const float *m0, const float *p0);
    void SetRootPos(const float *RTPos);
    void SetRootTM(const float *RTMat, const float *RTPos);
    void GetLocalPoint(float *v0) const;
    void GetRootBox(float *vCen, float *vSize);
    bool GetParentBox(float *Cen1, float *Size1);
    bool ChkUpdateMinMax();
    void CopyMatPos(const ZBaseGeom *pSource);
    void GetSize(float *s0) const;
    void SetColiId(uint32 iColiId);
    void SetParent(ZBaseGeom *pParent);
    void SetControl(uint32 lAddBits, uint32 lRemBits);
    // Raising control bits alone is inlined at every call site; removing a bit
    // and the notifications a flag change triggers stay in SetControl.
    uint32 Control() const { return m_lControl; }
    void AddControl(uint32 lAddBits) { m_lControl |= lAddBits; }
    bool IsHidden() const {
        return (static_cast<int32>(m_lControl) >> 11) & 1;
    }
    bool IsInDrawList() const {
        return (static_cast<int32>(m_lControl) >> 12) & 1;
    }
    bool IsActive() const {
        return ((static_cast<int32>(m_lControl) >> 10) ^ 1) & 1;
    }
    bool Active() const {
        return IsActive();
    }
    void CalcMaxMin();
    bool CheckPointInside(const float *p0, float fDotDist);
    bool ChkEvents() const;
    ZROOM *GetOwnerRoom();
    bool WantCameraMsg() const;
    bool IsMovingObject() const;
    bool UpdateLight() const {
        if (m_lControl & BASEGEOM_UpdateLight) {
            return true;
        }
        return false;
    }
    ZBaseGeom *Next() const;
    ZBaseGeom *GetPrev() const;
    void SetPrev(ZBaseGeom *pBaseGeom);
    void SetNext(ZBaseGeom *pBaseGeom);
    void SetDynamicParentPtr(ZBaseGeom *pBaseGeom);
    void SetDynamicParent(ZBaseGeom *pDynamicParent);
    void RemoveDynamicParent();
    static ZBaseGeom *GetBaseGeomPtrFromOffset(uint32 iOffset);
    static uint32 GetBaseGeomOffsetFromPtr(ZBaseGeom *pBaseGeom);
    ZBaseGeomRoomList *GetRoomListPtr() const;
    void SetRoomList(ZBaseGeomRoomList *pRoomList);
    void LightNotifyPotentialDetachment(bool bIncrease);
    void FixLightList();
    void UpdateLightListForLight();
    void UpdateLightListForGeom();
    void AttachToRoomsDrawLists(ZROOM *pOnlyRoom);
    void DetachFromRoomsDrawLists(ZROOM *pOnlyRoom);
    void DetachFromDynamicContainer(ZGROUP *pOldParent);
    void Freeze(bool OnOff);
    void CalcCenSize(bool bCalledByZGEOM);
    bool CalcPrimCenSizeAlongMat(float *Cen1, float *Size1, float *mMat) const;
    void CreateUniquePrim();
    void AdjustMinMax(ZBaseGeom *pChildBaseGeom);
    void ForceCalcMaxMin();
    void FreeRoomList();
    void SetMainRoom(ZROOM *pRoom);
    void AddToRoomList(ZROOM *pRoom);
    void RemoveFromRoomList(ZROOM *pRoom);
    uint32 GetPrimHandle() const { return m_lPrim; }
    uint32 DrawId() const { return m_lDrawId; }
    const float *Cen() const { return m_vCen; }
    const float *Mat() const { return m_mMat; }
    const float *Pos() const { return m_vPos; }
    const float *Size() const { return m_vSize; }
    V1 Radius() const { return m_fRadius; }
    bool DisableParentBoundAdjust();
    bool RequestCustomDraw();
    bool DoInit();
    eGlobalTreeType GetBoundTreeType();
    ZGEOM *GetGeom() const { return m_pExtraGeom; }
    void SendCommand(ZMSG Msg, void *pData, ZGEOM *pCaller);
    void SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller);
    void DynamicPosChanged();
    void AttachToDynamicContainer();
    void AutoAssignToRooms();
    void AssignToRooms();
    void AdjustRoomList(ZROOM **InnerRoomList, uint32 lNrInnerRooms);
    void UpdateMovedGeom();
    void LoadSave(ISerializerStream &stream, const bool saving);
    MYSTR CalcTotalName(bool bRoot) const;

    // ZBaseGeom owns a fixed-size memory manager, so the delete operator has
    // an empty body and both operator new overloads take their storage from
    // the geometry buffer.
    static void *operator new(size_t size);
    static void *operator new(size_t size, const uint32 ref);
    static void operator delete(void *address);

    // Read by the group, light and room code that walks the geometry tree.
    M33 m_mMat;   // 0x00
    V3 m_vPos;   // 0x24
    V3 m_vCen;   // 0x30
    uint32 m_lControl;  // 0x3c, low byte carries the collision bits
    V3 m_vSize;   // 0x40
    V1 m_fRadius;   // 0x4c
    ZBaseGeom *m_pParent;  // 0x50

public:
    uint32 m_uListID : 24;    // 0x54
    uint32 m_lPotentialLightListChange : 7;  // 0x57
    uint32 m_bFreezeLightList : 1;   // 0x57, top bit

    union {
        uint16 m_lDrawId;   // 0x58
        uint16 m_lDrawEntryId;
    };

private:
    union {
        uint16 m_iRoomListNr;   // 0x5a
        uint16 m_iDynamicParentNr;
    };
    uint16 m_iPrev;     // 0x5c index into the base geom buffer
    uint16 m_iNext;     // 0x5e index into the base geom buffer

public:
    ZGEOM *m_pExtraGeom;                           // 0x60 runtime scene object
    CQuadtreeObj *m_pDynId;    // 0x64

private:
    uint32 m_lPrim;     // 0x68

public:
    const char *m_Name;    // 0x6c
};

// One geometry as it is stored in a compiled world file. GetBaseGeomListType
// reads only the class identifier, but the whole record is recovered because
// the loader hands these out as a flat array.
struct SCompiledGeom {
    endian_uint32 lOffsetName; // 0x00
    endian_uint32 lOffsetMat; // 0x04
    endian_uint32 lOffsetPos; // 0x08
    endian_uint32 lPrim;  // 0x0c
    endian_uint32 iColiId;  // 0x10
    endian_uint32 lGeomType; // 0x14
    endian_uint32 lEvents;  // 0x18
    endian_uint32 lGeomAndGroupCon; // 0x1c
    endian_uint32 lExData;  // 0x20
    endian_uint32 lDataBlock; // 0x24
    endian_uint32 lWorldFileId; // 0x28
    endian_uint32 lScripts;  // 0x2c
    endian_uint32 m_iGeomNr; // 0x30
    uint8 cLightCon;  // 0x34
    uint8 cAssumedGeomDrawList; // 0x35
    uint8 cDummy[2];  // 0x36

    bool CanExtraGeomBeZero() {
        if (!(lGeomAndGroupCon & BASEGEOM_OwnerDraw) && lGeomType == GEOMCLASS_StdObj && !lExData && !lEvents && !lScripts)
            return true;
        return false;
    }
};

typedef char check_scompiledgeom_size[(sizeof(SCompiledGeom) == 0x38) ? 1 : -1];

typedef char check_zbasegeom_size[(sizeof(void *) != 4 || (sizeof(ZBaseGeom) == 0x70)) ? 1 : -1];
typedef char check_zbasegeom_align[(sizeof(void *) != 4 || (__alignof__(ZBaseGeom) == 4)) ? 1 : -1];

// The parent link at 0x50 is the single field written by SetParent. The check
// struct is a friend because the recovered members are protected.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZBaseGeomLayoutCheck {
    typedef char check_zbasegeom_parent_offset[((unsigned int)&(((ZBaseGeom *)0)->m_pParent) == 0x50) ? 1 : -1];
    typedef char check_zbasegeom_extrageom_offset[((unsigned int)&(((ZBaseGeom *)0)->m_pExtraGeom) == 0x60) ? 1 : -1];
    typedef char check_zbasegeom_drawid_offset[((unsigned int)&(((ZBaseGeom *)0)->m_lDrawId) == 0x58) ? 1 : -1];
    typedef char check_zbasegeom_roomlist_offset[((unsigned int)&(((ZBaseGeom *)0)->m_iRoomListNr) == 0x5a) ? 1 : -1];
    typedef char check_zbasegeom_prev_offset[((unsigned int)&(((ZBaseGeom *)0)->m_iPrev) == 0x5c) ? 1 : -1];
    typedef char check_zbasegeom_next_offset[((unsigned int)&(((ZBaseGeom *)0)->m_iNext) == 0x5e) ? 1 : -1];
    typedef char check_zbasegeom_dynid_offset[((unsigned int)&(((ZBaseGeom *)0)->m_pDynId) == 0x64) ? 1 : -1];
    typedef char check_zbasegeom_prim_offset[((unsigned int)&(((ZBaseGeom *)0)->m_lPrim) == 0x68) ? 1 : -1];
    typedef char check_zbasegeom_name_offset[((unsigned int)&(((ZBaseGeom *)0)->m_Name) == 0x6c) ? 1 : -1];
    typedef char check_zbasegeom_size_offset[((unsigned int)&(((ZBaseGeom *)0)->m_vSize) == 0x40) ? 1 : -1];
};
#endif

#endif
