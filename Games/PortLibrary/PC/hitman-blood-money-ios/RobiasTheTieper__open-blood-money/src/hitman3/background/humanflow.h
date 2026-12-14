#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HUMANFLOW_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HUMANFLOW_H

#include "openblood/engine_types.h"

namespace ZHFlowState {
enum STATE {
    NA = 0,
    STAND = 1,
    WALK = 2,
    BALCONYDANCE = 3,
    PANIC = 4,
    PARADE = 5,
    DEAD = 6,
    DRINK = 7,
    MAXSTATE = 8
};
}

#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/zdrawbuffer.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;
class ZRTString;
class REFTAB32;
class ZAnimBufferControler;
class ZGEOM;
inline int16 TurnTowardsDirection(int16 lAngle1, int16 lAngle2, int16 lTurnLimit) {
    int16 lDiff = lAngle2 - lAngle1;
    if (lDiff & 0x8000) {
        if (lDiff > -lTurnLimit)
            return lAngle2;
        lAngle1 -= lTurnLimit;
        return lAngle1;
    }
    if (lDiff < lTurnLimit)
        return lAngle2;
    lAngle1 += lTurnLimit;
    return lAngle1;
}
// The flow data file stores its block planes back to back after this header.
struct ZFlowPlaneBase {
    void Initialize(int32 lSizeX, int32 lSizeY) {
        m_lSize[0] = lSizeX;
        m_lSize[1] = lSizeY;
    }
    int32 SizeX() const { return m_lSize[0]; }
    int32 SizeY() const { return m_lSize[1]; }
    bool Inside(int32 lx, int32 ly) const {
        if (lx < 0 || lx >= m_lSize[0] || ly < 0 || ly >= m_lSize[1])
            return false;
        return true;
    }
    int32 m_lSize[2]; // 0x0
};
struct ZFlow32Plane : ZFlowPlaneBase {
    int32 DataByteSize() const { return SizeX() * SizeY() * sizeof(uint32); }
    uint32 *Map() { return reinterpret_cast<uint32 *>(this + 1); }
    uint32 Get(int32 lx, int32 ly) { return Map()[SizeX() * ly + lx]; }
};
struct ZFlowBitPlane : ZFlowPlaneBase {
    enum {
        BITS_PER_MAP_BYTE_SHIFT = 3,
        BITS_PER_MAP_BYTE_MASK = (1 << BITS_PER_MAP_BYTE_SHIFT) - 1
    };
    int32 DataByteSize() const { return (SizeX() >> BITS_PER_MAP_BYTE_SHIFT) * SizeY(); }
    uint8 *Map() { return m_Map; }
    bool Get(int32 lx, int32 ly) { return (Map()[(SizeX() >> BITS_PER_MAP_BYTE_SHIFT) * ly + (lx >> BITS_PER_MAP_BYTE_SHIFT)] >> (lx & BITS_PER_MAP_BYTE_MASK)) & 1; }
    void Set(int32 lx, int32 ly) {
        uint8 *pByte = &m_Map[(SizeX() >> BITS_PER_MAP_BYTE_SHIFT) * ly + (lx >> BITS_PER_MAP_BYTE_SHIFT)];
        *pByte |= 1 << (lx & BITS_PER_MAP_BYTE_MASK);
    }
    // The bits continue past the declared element, DataByteSize() bytes in all.
    uint8 m_Map[1];     // 0x8
};
// A byte plane is followed by a 256-entry palette.
struct ZFlowBytePlane : ZFlowPlaneBase {
    enum { PALETTE_ENTRIES = 256 };
    int32 DataByteSize() const { return SizeX() * SizeY() + PALETTE_ENTRIES * sizeof(uint32); }
    uint8 *Map() { return m_Map; }
    uint32 *Palette() { return reinterpret_cast<uint32 *>(Map() + SizeX() * SizeY()); }
    uint8 Get(int32 lx, int32 ly) { return Map()[SizeX() * ly + lx]; }
    // SizeX() * SizeY() map bytes continue past the declared element.
    uint8 m_Map[1];     // 0x8
};
struct ZFlowObstacleList {
    // The original stores a 4-byte aligned ZMatrix followed by the radius.
    struct ZObstacle {
        M33 m_PositionMatrix;   // 0x00
        V3 m_vPosition;         // 0x24
        float m_fRadius;        // 0x30
    };
    ZObstacle *Obstacles() { return reinterpret_cast<ZObstacle *>(this + 1); }
    uint32 m_lNumberObstacles;  // 0x0
};
typedef char check_zobstacle_size[(sizeof(ZFlowObstacleList::ZObstacle) == 0x34) ? 1 : -1];
struct ZFlowData {
    enum { LIGHT_TABLE_ENTRIES = ZFlowBytePlane::PALETTE_ENTRIES };
    uint32 m_lVersion;      // 0x0
    uint32 m_lDataByteSize; // 0x4
    uint32 m_Pad[2];        // 0x8
    ZFlow32Plane *DistancePlane() { return reinterpret_cast<ZFlow32Plane *>(this + 1); }
    ZFlowBitPlane *ColiBitPlane() {
        ZFlow32Plane *pPlane = DistancePlane();
        return reinterpret_cast<ZFlowBitPlane *>(reinterpret_cast<uint8 *>(pPlane->Map()) + pPlane->DataByteSize());
    }
    ZFlowBytePlane *LightBytePlane() {
        ZFlowBitPlane *pPlane = ColiBitPlane();
        return reinterpret_cast<ZFlowBytePlane *>(pPlane->Map() + pPlane->DataByteSize());
    }
    ZFlowBytePlane *DirectionPlane() {
        ZFlowBytePlane *pPlane = LightBytePlane();
        return reinterpret_cast<ZFlowBytePlane *>(pPlane->Map() + pPlane->DataByteSize());
    }
    SLightInfo *LightInfo() {
        ZFlowBytePlane *pPlane = DirectionPlane();
        return reinterpret_cast<SLightInfo *>(pPlane->Map() + pPlane->DataByteSize());
    }
    ZFlowObstacleList *ObstacleList() { return reinterpret_cast<ZFlowObstacleList *>(LightInfo() + LIGHT_TABLE_ENTRIES); }
};
typedef char check_zflowdata_size[(sizeof(ZFlowData) == 0x10) ? 1 : -1];
class ZBonesAlloc {
public:
    enum {
        MAX_SLOTS = 64,
        BONES_PER_SLOT = 10,
        FLOATS_PER_BONE = sizeof(ZMatrix) / sizeof(float),
        FLOATS_PER_SLOT = BONES_PER_SLOT * FLOATS_PER_BONE
    };

    ZBonesAlloc();
    void ResetBones(int32 lAllocIndex);
    void Reset() { m_lCurrentIndex = 1; }
    float *AllocBones() {
        if (m_lCurrentIndex == MAX_SLOTS)
            return 0;
        return m_pBones + m_lCurrentIndex++ * FLOATS_PER_SLOT;
    }
    float *FigureBones() { return m_pBones; }
    int32 m_lCurrentIndex;  // 0x0
    char *m_pBonesAlloc;    // 0x4
    float *m_pBones;        // 0x8
};
typedef char check_zbonesalloc_size[(sizeof(void *) != 4 || (sizeof(ZBonesAlloc) == 0xc)) ? 1 : -1];
class ZHFlowLnkObj;
struct ZSetup;
struct ZRawBonesHeader;
struct ZRawBonesAnimationHeader;
struct ZPushed {
    float m_fRemainTime;        // 0x00
    V3 m_vSpringPosition;       // 0x04
    float m_fSpringAngle;       // 0x10
    uint32 m_lFlowInstanceIndex; // 0x14
};
struct ZStatePrestore {
    float m_fMapSpeed; // 0x0
};

enum FlowLOD {
    FLOW_LOD_HIGH,
    FLOW_LOD_MEDIUM,
    FLOW_LOD_LOW,
    FLOW_LOD_COUNT
};

struct ZAttachedLODPrims {
    uint8 m_lGlobalIndices[FLOW_LOD_COUNT]; // 0x0
};
struct ZLOD {
    uint32 m_lPrim;                     // 0x0
    SBonesArray::SInstance *m_pInstance; // 0x4
    uint32 m_lCount;                    // 0x8
};
struct ZBaseGeomType {
    ZLOD m_LOD[FLOW_LOD_COUNT]; // 0x00
};
struct ZAttachPrimType {
    uint32 m_lCount;                    // 0x0
    uint32 m_lPrim;                     // 0x4
    uint32 m_lBoneIndex;                // 0x8
    SBonesArray::SInstance *m_pInstance; // 0xc
};
struct ZAnimHistory {
    ZAnimHistory() {
        m_lTime = 0;
        m_lState = 0;
        m_lMode = 0;
        m_lVariant = 0;
    }
    ZHFlowState::STATE State() const { return static_cast<ZHFlowState::STATE>(m_lState); }
    void Set(ZHFlowState::STATE lState, uint8 lVariant, uint8 lMode) {
        m_lMode = lMode;
        m_lState = lState;
        m_lVariant = lVariant;
        m_lTime = 0;
    }
    int32 m_lTime;
    uint8 m_lState;
    uint8 m_lVariant;
    uint8 m_lMode;
    uint8 m_lPad;
};
enum EFlowInstanceControl {
    FLOWCTRL_MALE = 0x02,
    FLOWCTRL_SECOND_ANIMATIONS = 0x04,
    FLOWCTRL_ALTERNATE_VARIANT = 0x08,
    FLOWCTRL_BEER_DRINKER = 0x10,
    FLOWCTRL_NOT_PANICKED = ~0x7f
};
class ZBoneArrayManager {
public:
    ZBoneArrayManager();
    ~ZBoneArrayManager();
    int32 Init(uint32 lNumberArrays, uint32 lNumberInstances, bool bDBuffer);
    SBonesArray *GetBoneArray(uint32 lNumberArrays);
    SBonesArray::SInstance *GetBoneInstances(uint32 lNumberInstances);
    void Flip();
    void Reset();
    uint32 GetNumFreeInstances() const { return m_lNumberAllocatedInstances - m_lNumberUsedInstances; }
private:
    friend class ZHFlow;
    static float m_ResetBones[ZBonesAlloc::FLOATS_PER_SLOT];
    uint32 m_lNumberAllocatedInstances; // 0x0
    uint32 m_lNumberUsedInstances; // 0x4
    uint32 m_lNumberInstances; // 0x8
    uint32 m_lNumberAllocateArrays; // 0xc
    uint32 m_lNumberUsedArrays; // 0x10
    SBonesArray *m_pBonesArrays; // 0x14
    SBonesArray::SInstance *m_pBoneInstancesArray; // 0x18
    SBonesArray::SInstance *m_pActiveBonesInstances; // 0x1c
};
typedef char check_zbonearraymanager_size[(sizeof(void *) != 4 || (sizeof(ZBoneArrayManager) == 0x20)) ? 1 : -1];
class ZHFlow : public ZSTDOBJ {
public:
    enum {
        ACCESSORIES_PER_GEOM = 18,
        NO_ATTACHED_PRIM = 0xff,
        MAX_ATTACHED_PRIMS = 96,
        MAX_VISIBLE_ATTACHMENTS = 100,
        MAX_PUSH_INSTANCES = 64
    };

    class ZFlowInstance;
    struct ZAttachedPrim {
        uint32 m_lPrim;     // 0x0
        uint8 m_lBoneIndex; // 0x4
    };
    ZHFlow(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHFlow();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void RegisterInstance(uint32 lInstanceCount);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual bool ChkLineColi(COLI *ColiPtr, bool bWantInvisible);
    virtual void CopyData(const ZGEOM *Source);
    virtual void ResetBones();
    virtual void UpdateBones();
    virtual bool ChkLineColiNoStateChange(COLI *ColiPtr);
    virtual void VisibleUpdateBegin();
    virtual void VisibleUpdateEnd();
    virtual void ExplodeBomb(const float *vPosition, float fRadius);
    virtual void AddPanicSource(const float *vPosition, float fRadius);
    uint32 GetInstancesFromMap(const ZFlowInstance **pFlowInstances, uint32 lMaxInstances, const float *vMapPosition, int32 lCheckRadius, const ZFlowInstance *pFlowInstanceSelf);
    uint8 AddAttachedPrim(ZAttachedPrim *pAttachedPrim);
    void CollectAccesories();
    virtual void SetLightList(const REFTAB32 &reftab);
    virtual void CreateInitialFlowInstances();
    virtual int32 CreateListOfAvaibleStartPositions(uint16 *pPositionsXY, uint32 lMaxNumberPositions);
    virtual void FlowInstanceActorCollision();
    virtual void FlowInstanceCollision();
    virtual void CreateLookupMap();
    virtual void UpdateLookupMap();
    const ZFlowInstance *FlowInstancesLookup(int32 lx, int32 ly) const;
    float GetRootToMapScale() const;
    uint16 RootVectorToMapDirection(const float *v0) const;
    void RootToMap(float *vMapPosition, const float *vRootPosition, int32 lMapSizeX, int32 lMapSizeY) const;
    void ProjectVertices(float *pVertices, uint32 lNumVertices);
    int32 CalcLineSteps(float *vd, const float *vst, const float *ven) const;
    void TraceVisibleMap(const float *pVertices, ZFlowBitPlane *pVisibleBitmap, ZFlowBitPlane *pColiPlane);
    void TraceTriangle(const float *v0, const float *v1, const float *v2, ZFlowBitPlane *pVisibleBitmap, ZFlowBitPlane *pColiPlane);
    void ExtendVisibleMap(ZFlowBitPlane *pVisibleBitmap);
    void AddLineMaxMin(float *pLineMin, float *pLineMax, const float *v0, const float *v1) const;
    void CalcProjectedFrustrum(float *pVertices, ZCameraSpace *pCameraSpace, ZFlowBitPlane *pColiPlane);
    int32 CollectFlowInstances(const ZFlowInstance **pFirstFlowInstances, uint32 lMaxNumInstances, const float *pVertices2D, uint32 lNumVertices) const;
    int32 PushInstancesAway(const float *vMapPosition, float fRadius, float fForce, const ZFlowInstance *pFlowInstanceSelf, ZFlowInstance **pFlowInstances, uint32 lMaxFlowInstances);
    float FlowInstanceLineColi(const float *vStart, const float *vEnd, const ZFlowInstance *pFlowInstance, const float *pBones) const;
    const ZFlowInstance *LineColi(float *pTime, const float *vStart, const float *vEnd) const;
    virtual void CalculateNewState(ZFlowInstance *pFlowInstance) const;
    virtual void CreateStates();
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;

    void GetFlowPictureProperty(ZRTString &filename);
    void SetFlowPictureProperty(const ZRTString &filename);
    void GetInstanceObjects(REFTAB32 &reftab);
    void SetInstanceObjects(const REFTAB32 &reftab);
    void GetLightList(REFTAB32 &reftab);
    void GetStaticBoxList(REFTAB32 &reftab);
    void SetStaticBoxList(const REFTAB32 &reftab);
    void GetObstaclesList(REFTAB32 &reftab);
    void SetObstaclesList(const REFTAB32 &reftab);
    void GetMovingBoxList(REFTAB32 &reftab);
    void SetMovingBoxList(const REFTAB32 &reftab);

    void GetFlowDataOffset(int &FlowDataOffset);
    void SetFlowDataOffset(const int &FlowDataOffset);
    void InitializeMovingFlowInstances();
    void UpdateMovingFlowInstances();
    static ZBonesAlloc *m_pBonesAlloc;
    void ChangeState(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const;

    struct ZStateScheduler {
        ZStateScheduler();
        void LoadSave(ZFlowInstance *pFlowInstances, ISerializerStream &stream, const bool saving);
        void Add(ZFlowInstance *pFlowInstance, char lFramesToNextUpdate);
        void Update(ZHFlow *pOwner);
        ZFlowInstance *m_FrameFlowInstance[256];    // 0x000
        uint32 m_lFrameCurrent;                     // 0x400
        float m_fNumSecondUpdate;                   // 0x404
        int32 m_lCurrentSecondUpdate;               // 0x408
        uint8 m_Random[256];                        // 0x40c
    };

    struct ZEntry {
        const ZFlowInstance *m_pFirstFlowInstance;  // 0x0
        ZEntry *m_pNext;                            // 0x4
    };

    struct ZVisibleFlowInstances {
        enum { DISTANCE_BUCKETS = 256,
            MAX_ENTRIES = 4000 };

        ZVisibleFlowInstances(int16 lObserverX, int16 lObserverY);
        void Add(const ZFlowInstance *pFirstFlowInstance, int16 lEntryX, int16 lEntryY);
        int16 m_lObserverX;                         // 0x0000
        int16 m_lObserverY;                         // 0x0002
        ZEntry *m_FirstEntries[DISTANCE_BUCKETS];                // 0x0004
        ZEntry m_Entries[MAX_ENTRIES];                     // 0x0404
        uint32 m_lNumEntries;                       // 0x8104
    };

    class ZStateBase {
    public:
        virtual void VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const;
        virtual uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) = 0;
        virtual bool AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const;
        virtual void StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance);
        virtual void StateLeave(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance);
        virtual const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const = 0;
        ZAnimBufferControler *GetAnimControler(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
        const float *GetBones(ZHFlowState::STATE lState, uint8 lMode, const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
        void UpdateBoneArrayInstance(SBonesArray::SInstance *pInstance, const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
        void Move(ZFlowInstance *pFlowInstance, float fSpeed, ZFlow32Plane *pDistancePlane, float fHeight) const;
        int16 CorrectDirection(uint32 lValue, int16 lDirection, int16 lDirectionSize, int32 lTurnLimit) const;
    };

    class ZStateDead : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        bool AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const;
        void StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
        void VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const;
    };

    class ZStatePanic : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        void StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };

    class ZStateStand : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };

    class ZStateWalk : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };

    class ZStateParade : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };

    class ZStateBalconyDance : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        bool AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const;
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };

    class ZStateBeerStand : public ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
        void VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const;
    };

    ZStateBase *GetState(const ZFlowInstance *pFlowInstance) const;
    void CollectAllVisibleLinks(ZVisibleFlowInstances *pVisibleLinks, const float *pVertices, ZFlowBitPlane *pVisibleBitmap);

    ZBoneArrayManager m_BoneArrayManager;   // 0x10
    ZAnimBufferControler *m_pAnimations[2]; // 0x30
    ZStackArray<16, ZGEOM *> m_StaticBoxes; // 0x38
    ZStackArray<16, ZGEOM *> m_MovingBoxes; // 0x7c
    ZStackArray<16, ZHFlowLnkObj *> m_Objects; // 0xc0
    ZFlowData *m_pFlowData; // 0x104
    uint32 m_lDrawBufferViewUpdateFrame; // 0x108
    // The original ZMatrix here is 4-byte aligned, so the shared 16-byte
    // aligned ZMatrix type cannot be used as one member.
    M33 m_RootTransformMatrix; // 0x10c
    V3 m_RootTransformPosition; // 0x130
    float m_fSizeX; // 0x13c
    float m_fSizeY; // 0x140
    bool m_bLightDoubleResolution; // 0x144
    unsigned char unknown_145[0x3];
    float m_fLightMultiplier; // 0x148
    uint32 m_lNumFlowInstances; // 0x14c
    ZStateScheduler *m_pStateScheduler;     // 0x150
    ZStateBase *m_States[8];                // 0x154
    ZPushed m_PushedList[8];                // 0x174
    int32 m_lReadPushedIndex;               // 0x234
    int32 m_lWritePushedIndex;              // 0x238
    V3 m_vHeroMapPosition;                  // 0x23c
    ZFlowInstance *m_pFlowInstances; // 0x248
    struct ZDelayedAttach {
        SBonesArray::SInstance *m_pAttachInstance;  // 0x0
        SBonesArray::SInstance *m_pInstance;        // 0x4
        const float *m_pOrigGlobalBones;            // 0x8
        int32 m_lBoneIndex;                         // 0xc
    };
    ZDelayedAttach m_DelayedAttach[MAX_VISIBLE_ATTACHMENTS]; // 0x24c
    uint32 m_lNumberDelayedAttach; // 0x88c
    ZStatePrestore m_Prestore[512]; // 0x890
    int16 *m_pFlowInstancesIndexLookupMap; // 0x1090
    const ZFlowInstance *m_pPushFlowInstances[MAX_PUSH_INSTANCES]; // 0x1094
    uint32 m_lNumPushFlowInstances; // 0x1194
    uint32 m_lMemoryUsed; // 0x1198
    ZAttachedLODPrims m_AttachedLODPrims[576]; // 0x119c
    ZStackArray<MAX_ATTACHED_PRIMS, ZAttachedPrim> m_AttachedPrims; // 0x185c
} __attribute__((aligned(16)));

// One bone of a raw animation frame: a position in 1/32 units followed by a
// quaternion in 1/32768 units. Frames store m_lNumBones of these back to back.
struct ZPackRawBone {
    int16 aPosition[3];
    int16 aRotation[4];
};

typedef char check_zpackrawbone_size[sizeof(ZPackRawBone) == 0xe ? 1 : -1];

struct ZRawBonesAnimationHeader {
    void CalculateInterpolatedBones(float *pBones, float fFrameTime) const;
    const ZPackRawBone *Bones(uint16 lFrameNumber) const {
        return reinterpret_cast<const ZPackRawBone *>(this + 1) + m_lNumBones * lFrameNumber;
    }
    char m_strAnimName[16];     // 0x00
    int16 m_lNumFrames;         // 0x10
    int8 m_lNumBones;           // 0x12
    int8 m_bLoop;               // 0x13
    float m_fFramesPerSecond;   // 0x14
    float m_fSpeedPerSecond;    // 0x18
};
typedef char check_zrawbonesanimationheader_size[(sizeof(ZRawBonesAnimationHeader) == 0x1c) ? 1 : -1];

struct ZRawBonesHeader {
    const ZRawBonesAnimationHeader *GetAnim(uint8 lAnimationIndex) const;
    uint8 FindRawAnimIndex(const char *pAnimationName) const;
    const uint32 *Offsets() const { return reinterpret_cast<const uint32 *>(this + 1); }
    uint8 m_lNumAnimations;         // 0x00
    uint8 m_lHFlowRunTimeIndex;     // 0x01
    uint16 m_lVersion;              // 0x02
    uint32 m_lPrevBoneIndices[10];  // 0x04
};
typedef char check_zrawbonesheader_size[(sizeof(ZRawBonesHeader) == 0x2c) ? 1 : -1];

struct ZAnimBufferSubset {
    const char *m_pName;    // 0x0
    uint8 m_lUsage;         // 0x4
    uint8 m_lMode;          // 0x5
};

struct ZAnimSubset {
    ZHFlowState::STATE m_lState;            // 0x0
    ZAnimBufferSubset *m_pAnimBufferSubset; // 0x4
};

class ZAnimBufferControler {
public:
    ZAnimBufferControler(ZHFlowLnkObj *pHFlowLnkObj, ZRawBonesHeader *pRawBonesHeader);
    ~ZAnimBufferControler();
    struct ZAnimBuffer;
    struct ZDelayedBlend {
        float *m_pDestBones;        // 0x0
        const float *m_pBones1;     // 0x4
        const float *m_pBones2;     // 0x8
        float m_fPercent;           // 0xc
    };

    struct ZStateGroup {
        void Create(ZHFlowState::STATE lState);
        void Destroy();
        void Update();
        ZHFlowState::STATE m_lState;    // 0x00
        ZAnimBuffer *m_AnimBuffers[8];  // 0x04
    };

    struct ZAnimBuffer {
        struct ZAnimEntry {
            uint8 m_lIndex;             // 0x0
            float m_fAmount;            // 0x4
            float m_fAmountAdd;         // 0x8
        };

        class ZAnimMode {
        public:
            ZAnimMode();
            virtual float BlendSpeed() const;
            virtual const float *HoldBones(uint32 lLoopCounter);
            float GetActiveFrameNumber(ZRawBonesHeader *pRawBonesHeader) const;
            void Update(ZAnimBufferControler *pControler);
            void UpdateBones(ZAnimBufferControler *pControler);
            ZAnimEntry *GetNewActiveAnim();
            void SetActiveAnim(ZAnimEntry *pAnimEntry, ZRawBonesHeader *pRawBonesHeader);
            ZStackArray<8, ZAnimEntry> m_AnimEntries;   // 0x04
            float m_fActiveAnimRemain;                  // 0x68
            uint32 m_lLoopCounter;                      // 0x6c
            uint32 m_lLastUpdateFrame;                  // 0x70
            float *m_pBones;                            // 0x74
            ZAnimEntry *m_pActiveAnimEntry;             // 0x78
        };

        class ZAnimModeHold : public ZAnimMode {
        public:
            ZAnimModeHold(const ZRawBonesAnimationHeader *pRawBonesAnimationHeader);
            virtual float BlendSpeed() const;
            virtual const float *HoldBones(uint32 lLoopNumber);
            unsigned char unknown_07c[0x4];
            float m_HoldBones[120];                     // 0x80
        };

        ZAnimBuffer(ZAnimBufferControler *pControler, uint8 lVariant, ZHFlowState::STATE lState, const ZAnimBufferSubset *pAnimSubsets);
        float FindNearestStartTime();
        void Update();
        ZAnimMode *m_pModes[3];                 // 0x00
        ZAnimBufferControler *m_pControler;     // 0x0c
    };

    const float *GetBones(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant, ZAnimHistory *pAnimHistory);
    const float *GetLoopBones(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant, uint32 lLoopNumber);
    bool Valid(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant) const;
    float GetSpeedPerSecond(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant) const;
    void Init(ZAnimSubset *pAnimSubsetLists);
    void AddBuffer(ZHFlowState::STATE lState, const ZAnimBufferSubset *pAnimSubsets);
    uint8 FindNearestStartTimeVariant(ZHFlowState::STATE lState);
    uint32 GetVariantLoopCounter(ZHFlowState::STATE lState, char lVariant);
    void Update();
    void ResetBones();
    void UpdateBones();
    void InterpolateBones(float *pDest, const float *pBones1, const float *pBones2, float fPercent);
    ZRawBonesHeader *m_pRawBonesHeader;         // 0x000
    uint32 m_lMemoryUsed;                       // 0x004
    bool m_bLocked;                             // 0x008
    ZStateGroup m_StateBuffers[16];             // 0x00c
    ZHFlowLnkObj *m_pHFlowLnkObj;               // 0x24c
    int32 m_lTime;                              // 0x250
    ZStackArray<64, ZDelayedBlend> m_CmdUpdate; // 0x254
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zanimbuffercontroler_size[(sizeof(ZAnimBufferControler) == 0x658) ? 1 : -1];
typedef char check_zanimbuffercontroler_state_buffers_offset[((unsigned int)&((ZAnimBufferControler *)0)->m_StateBuffers == 0xc) ? 1 : -1];
#endif

class ZHFlow::ZFlowInstance {
public:
    ZHFlowState::STATE State() const { return static_cast<ZHFlowState::STATE>(m_lState); }
    int8 BaseGeomType() const { return m_lBaseGeomTypeAndPushedIndex & 0xf; }
    void SetBaseGeomType(int8 lBaseGeomType) { m_lBaseGeomTypeAndPushedIndex = (m_lBaseGeomTypeAndPushedIndex & 0xf0) | lBaseGeomType; }
    ZAnimHistory m_AnimHistory;         // 0x00
    uint8 m_lChangeInSeconds;           // 0x08
    uint8 m_lControl;                   // 0x09
    uint8 m_lAttachedLODPrimIndex;      // 0x0a
    uint8 unknown_00b[0x1];
    float m_vMapPosition[3];            // 0x0c
    int16 m_lDirection;                 // 0x18
    uint8 m_lState;                     // 0x1a
    uint8 m_lBaseGeomTypeAndPushedIndex; // 0x1b
    ZFlowInstance *m_pNextSameLookup;   // 0x1c
    ZFlowInstance *m_pNextSameScheduleFrame; // 0x20
};
typedef char check_zstatescheduler_size[(sizeof(void *) != 4 || (sizeof(ZHFlow::ZStateScheduler) == 0x50c)) ? 1 : -1];
typedef char check_zvisibleflowinstances_size[(sizeof(void *) != 4 || (sizeof(ZHFlow::ZVisibleFlowInstances) == 0x8108)) ? 1 : -1];
typedef char check_zflowinstance_size[(sizeof(void *) != 4 || (sizeof(ZHFlow::ZFlowInstance) == 0x24)) ? 1 : -1];

inline ZHFlow::ZStateBase *ZHFlow::GetState(const ZFlowInstance *pFlowInstance) const {
    return m_States[pFlowInstance->m_lState];
}

// Accessory record stored after the ZSetup header: a name, the prim handles it
// replaces and the bone each prim is attached to.
struct Accessories {
    char m_Name[24];            // 0x00
    endian_uint32 m_lPrims[FLOW_LOD_COUNT];  // 0x18
    uint8 m_lBoneId[FLOW_LOD_COUNT];         // 0x24
};
typedef char check_accessories_size[(sizeof(Accessories) == 0x28) ? 1 : -1];

struct ZSetup {
    endian_uint32 m_lLODPrimMedium;     // 0x0
    endian_uint32 m_lLODPrimLow;        // 0x4
    endian_uint32 m_lNumberAccessories; // 0x8
};
typedef char check_zsetup_size[(sizeof(ZSetup) == 0xc) ? 1 : -1];

// Packed save record of one flow instance; positions are stored in 1/16 map units.
struct ZSaveFlowInstance {
    uint8 m_lChangeInSeconds;               // 0x0
    uint8 m_lControl;                       // 0x1
    uint8 m_lBaseGeomTypeAndState;          // 0x2
    uint8 m_lAttachedLODPrimIndex;          // 0x3
    int16 m_lDirection;                     // 0x4
    int16 m_lNextSameScheduleFrameIndex;    // 0x6
    int16 m_lMaxPositionX;                  // 0x8
    int16 m_lMaxPositionY;                  // 0xa
    int16 m_lMaxPositionZ;                  // 0xc
};
typedef char check_zsaveflowinstance_size[(sizeof(ZSaveFlowInstance) == 0xe) ? 1 : -1];

class ZHFlowLnkObj : public ZLNKOBJ {
    friend struct cProperties;
public:
    ZHFlowLnkObj(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHFlowLnkObj();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    static float m_ResetBones[2 * ZBonesAlloc::FLOATS_PER_BONE];
    virtual void GetSetupOffset(int &SetupOffset);
    virtual void SetSetupOffset(const int &SetupOffset);
    void GetRawBonesDataOffset(int &RawBonesDataOffset);
    void GetRawAnimFileProperty(ZRTString &filename);
    void SetRawAnimFileProperty(const ZRTString &filename);
    void GetLODGeomList(REFTAB32 &reftab);
    void SetLODGeomList(const REFTAB32 &reftab);
    void GetAccessoriesList(REFTAB32 &reftab);
    void SetAccessoriesList(const REFTAB32 &reftab);
    void SetRawBonesDataOffset(const int &RawBonesDataOffset);
    const float *GetGlobalPrimToDeformBones() const;
    const Accessories *GetAccessories() const { return reinterpret_cast<const Accessories *>(m_pSetup + 1); }
    Accessories *GetAccessory(uint8 lIndex) { return reinterpret_cast<Accessories *>(m_pSetup + 1) + lIndex; }
private:
    friend class ZHFlow;
    bool m_bIsMale; // 0xf4
    ZSetup *m_pSetup; // 0xf8
    bool m_bOnlyPrimNeeded; // 0xfc
    ZRawBonesHeader *m_pRawBonesData; // 0x100
};
typedef char check_zhflowlnkobj_size[(sizeof(void *) != 4 || (sizeof(ZHFlowLnkObj) == 0x104)) ? 1 : -1];

class ZHFlowObstacle : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZHFlowObstacle(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHFlowObstacle();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
private:
    float m_fRadius; // 0x10
};

class ZHFlowAccessory : public ZLNKOBJ {
    friend struct cProperties;
public:
    ZHFlowAccessory(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHFlowAccessory();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
private:
    bool m_bOnlyPrimNeeded; // 0xf4
    ZRTString m_pszBoneName; // 0xf8
};

class ZMardiGrassFloat;
namespace PF4 { class ZDynamicObstacle; }

class ZMardiGrassFloat : public ZGROUP {
public:
    ZMardiGrassFloat(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZMardiGrassFloat();
    void ClassInit();
    static bool m_bMoveEnabled;
    static void SetMoveEnabled(bool bEnabled) { m_bMoveEnabled = bEnabled; }
    void ClassFrameUpdate();
    void Move();
    void GetCornersList(REFTAB32 &reftab);
    void SetCornersList(const REFTAB32 &reftab);
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    float m_fWidth;                             // 0x4c
    float m_fLength;                            // 0x50
    uint32 m_lNumCorners;                       // 0x54
    // The original ZMatrix is 4-byte aligned; zcameraspace raises the type's
    // alignment to 16 for the camera matrices. These members keep the recorded
    // offsets by packing the arrays back to back.
    ZMatrix m_MovementCorners[9] __attribute__((packed)); // 0x58
    ZStackArray<16, ZGEOM *> m_Corners;         // 0x208
    REF m_rObstacleBase;                        // 0x24c
    ZMardiGrassFloat *m_pFloatGroup;            // 0x250
    M33 m_mTrackerPosition;                     // 0x254
    V3 m_vTrackerPosition;                      // 0x278
    uint32 m_lNextCorner;                       // 0x284
    M33 m_mPosition;                            // 0x288
    V3 m_vPosition;                             // 0x2ac
    ZMatrix m_PrevPosition __attribute__((packed)); // 0x2b8
    ZGEOM *m_pCenterGeom;                       // 0x2e8
    PF4::ZDynamicObstacle *m_pObstacle;         // 0x2ec
};

typedef char check_mardigrassfloat_size[(sizeof(void *) != 4 || (sizeof(ZMardiGrassFloat) == 0x2f0)) ? 1 : -1];

class ZMardiGrassHFlow : public ZHFlow {
public:
    ZMardiGrassHFlow(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZMardiGrassHFlow();
    virtual void CreateInitialFlowInstances();
    virtual int32 CreateListOfAvaibleStartPositions(uint16 *pPositionsXY, uint32 lMaxNumberPositions);
    virtual void CalculateNewState(ZFlowInstance *pFlowInstance) const;
    virtual void CreateStates();
    void ClassFrameUpdate();
    void FlowInstanceCollision();
    void ClassInit2();
    void CollideWithFloats();
    void CalcProjectedFloat(float *pVertices2D, ZMardiGrassFloat *pFloat);
    void GetFloatList(REFTAB32 &reftab);
    void SetFloatList(const REFTAB32 &reftab);
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
private:
    ZStackArray<16, ZMardiGrassFloat *> m_FloatList; // 0x1b60
};

class ZHFlowM11 : public ZHFlow {
public:
    ZHFlowM11(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHFlowM11();
    virtual void VisibleUpdateBegin();
    virtual void SetLightList(const REFTAB32 &reftab);
    virtual void CreateStates();
    void CalculateNewState(ZFlowInstance *pFlowInstance) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    class ZStateDanceM11 : public ZHFlow::ZStateBase {
    public:
        uint8 ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier);
        const float *Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const;
    };
private:
    ZStackArray<16, ZGEOM *> m_DynamicLightList; // 0x1b60
};

void GetLocalBone(ZMatrix *pBone, const float *pBones, const float *pOrigGlobalBones, int32 lBoneIndex);
void SetLocalBone(float *pBones, const ZMatrix *pBone, const float *pOrigGlobalBones, int32 lBoneIndex);

typedef char check_zhflow_size[(sizeof(void *) != 4 || (sizeof(ZHFlow) == 0x1b60)) ? 1 : -1];
typedef char check_zhflow_align[(sizeof(void *) != 4 || (__alignof__(ZHFlow) == 16)) ? 1 : -1];
typedef char check_zhflowm11_size[(sizeof(void *) != 4 || (sizeof(ZHFlowM11) == 0x1bb0)) ? 1 : -1];
typedef char check_zmardigrasshflow_size[(sizeof(void *) != 4 || (sizeof(ZMardiGrassHFlow) == 0x1bb0)) ? 1 : -1];

#endif
