#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGROUP_H

#include "openblood/eglobaltreetype.h"
#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct REFTAB;
struct ZBaseGeom;
class ZGEOM;
struct ZGROUPLayoutCheck;
class ISerializerStream;
class ZROOM;

// Group control bits stored in ZGROUP::m_lGroupCon. The light-shines flag
// occupies bit 24; the adjacent bit 25 holds the light-shines-out flag.
// OVERRIDE_NEAR_FAR is set while m_OverRideNearFar holds a non-zero range.
// BOUNDS_INVALID and CONTAINS_LIGHT are propagated up the parent chain by
// InvalidateBounds and GroupContainsLight. CopyData leaves
// KEEP_ON_COPY untouched on the destination.
enum ZGROUPControlFlag {
    GROUP_CONTROL_NO_FAR_CLIP = 0x00000080,
    GROUP_CONTROL_OVERRIDE_NEAR_FAR = 0x00000200,
    GROUP_CONTROL_NO_RECURSION = 0x00000400,
    GROUP_CONTROL_KEEP_ON_COPY = 0x00000800,
    GROUP_CONTROL_BOUNDS_INVALID = 0x00008000,
    GROUP_CONTROL_CONTAINS_LIGHT = 0x00010000,
    GROUP_CONTROL_POSITION_RESET = 0x40000000,
    GROUP_CONTROL_LIGHT_SHINES_IN = 0x01000000,
    GROUP_CONTROL_LIGHT_SHINES_OUT = 0x02000000
};

enum EGroupFindMask {
    GROUP_FIND_MASTER = 0x2,
    GROUP_FIND_LOAD_WORLD = 0x800
};

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;

class ZGROUP : public ZGEOM {
public:
    ZGROUP(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZGROUP();
    virtual bool IsRecursiveActivateAllowed();
    virtual bool DynamicGroupOnScreen();
    virtual bool CheckBoxInside(const float *m0, const float *p0, const float *s0) const;
    virtual ZGEOM *FindLoadWorldGeom(const char *pSearchName) const;
    virtual ZGEOM *FindMasterGeom(const char *pSearchName) const;
    virtual ZGEOM *FindGeom(const char *GName, ZBaseGeom *pZGeomContinue);
    virtual uint32 GroupDepth();
    virtual float GetPFResMultiplier() const;
    virtual void LinkBound(REF BoundRef);
    virtual void RemoveBound(REF BoundRef);
    virtual bool GetAmbientSettings(const float *p0, float *AmbientDir, float *AmbientLowColor,
        float *AmbientHiColor) const;
    virtual void CreateParentsRecur(ZGROUP *ZParent, ZGROUP **ZDest, bool bAllowLoadWorlds);
    virtual void SetOverRideNearFar(float *NearFar);
    virtual void CorrectCenSizeRecur();
    virtual void CorrectCenSize();
    virtual void InvalidateBounds();
    virtual void AttachGeom(ZBaseGeom *pBaseGeom, bool bCalcMinMax);
    virtual void AttachGeom(ZGEOM *pZGeom, bool bCalcMinMax);
    virtual void DetachGeom(ZBaseGeom *pBaseGeom, bool bDestroying);
    virtual void RecurGetNextGroup(const ZBaseGeom **pGroup) const;
    virtual void RecurGetNextExclRoom(const ZBaseGeom **ZGeom) const;
    virtual void SetGroupControl(uint32 lAddBits, uint32 lRemBits);
    virtual uint32 GroupControl() const;
    virtual void ResetGroupPosition(bool bReset);
    virtual void MakeActiveRecursive();
    virtual ZBaseGeom **GetStaticLights(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd);
    virtual void CalcCenSizeRecur();
    virtual void GetCenSizeRecur(float *vCen, float *vSize, bool bIgnoreHidden);
    virtual ZGEOM *FindMaskGeom(const char *pSearchName, int32 lMask) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    eGlobalTreeType GetBoundTreeType();
    void GetLightShinesIn(bool &flag);
    void SetLightShinesIn(const bool &flag);
    void GetLightShinesOut(bool &flag);
    void SetLightShinesOut(const bool &flag);
    ZGEOM *Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive);
    ZGEOM *DuplicateInit(ZGROUP *DestGroup, const float *m0, const float *p0, const char *DupName,
        bool Recursive);
    ZGEOM *DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName,
        bool Recursive);
    ZGEOM *DuplicateToResourceInit(ZGROUP *DestGroup, uint32 lGeomResourceId, const float *m0,
        const float *p0, const char *DupName, bool Recursive);
    void CopyData(const ZGEOM *Source);
    bool IsRoot() const;
    void LoadSave(ISerializerStream &stream, bool saving);
    virtual void PreSaveGame();
    void SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller);
    bool CheckPointInside(const float *p0, float fDotDist) const;
    V1 GetPointInsideDistance(const float *p0);
    bool DoInit();
    void GroupContainsLight();
    ZGEOM *CreateGeom(const char *pName, uint32 iGeomClassId, bool bCalcMinMax);
    ZGEOM *CreateResourceGeom(const char *pName, uint32 iGeomResourceId, uint32 lGeomClassType,
        bool bCalcMinMax);
    ZGEOM *CreateAndInitGeom(const char *pName, uint32 iGeomClassId, bool bCalcMinMax);
    void SetMoving(bool bMoving);
    void CalcCenSize();
    void Freeze(bool OnOff);
    SREF AddSound2d(int32 lSfxIdx);
    SREF AddSound3d(float *mOrientation, float *vPosition, int32 lSfxIdx, int32 lEvent, REF rSender,
        REF rSender2);
    void RecurGetNext(const ZBaseGeom **ZGeom) const;
    void SetRootTM(const float *RTMat, const float *RTPos);
    bool CalcRoomCenSizeRecur(float *vMin, float *vMax, float *vPos, float *mMat,
        ZROOM *pParentRoomDebugDraw);

    friend struct ZGROUPLayoutCheck;
    float m_vSizeInsideCheck[3];                  // 0x10
    float m_vCenInsideCheck[3];                   // 0x1c
    unsigned int m_lGroupCon;                     // 0x28
    float m_OverRideNearFar[2];                   // 0x2c
    REFTAB *m_pZBounds;                           // 0x34
    uintptr m_LightList;                          // 0x38
    ZBaseGeom *m_pGroupFirst;                     // 0x3c
    ZBaseGeom *m_pGroupLast;                      // 0x40
    float m_fPFResMultiplier;                     // 0x44
    unsigned short m_NrAttachGeom;                // 0x48
};

int32 ForGroupsCheck(const ZBaseGeom *ZGroup);
int32 ForNotGroupsCheck(const ZBaseGeom *pBaseGeom);

class ZEditorGroup : public ZGROUP {
public:
    ZEditorGroup(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZEditorGroup();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
};

typedef char check_zeditorgroup_size[(sizeof(void *) != 4 || (sizeof(ZEditorGroup) == 0x4c)) ? 1 : -1];
typedef char check_zgroup_size[(sizeof(void *) != 4 || (sizeof(ZGROUP) == 0x4c)) ? 1 : -1];
typedef char check_zgroup_align[(sizeof(void *) != 4 || (__alignof__(ZGROUP) == 4)) ? 1 : -1];

// GroupControl reads the control mask directly from the object at 0x28.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZGROUPLayoutCheck {
    typedef char check_zgroup_groupcon_offset[((unsigned int)&(((ZGROUP *)0)->m_lGroupCon) == 0x28) ? 1 : -1];
};
#endif

#endif
