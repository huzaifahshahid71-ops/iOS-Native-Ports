#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZROOM_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZROOM_H

#include "engine/geomsbase/ztreegroup.h"
#include "engine/geomsbase/zrawdata.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zstackarray.h"
#include "openblood/engine_types.h"
#include "engine/system/poolallocreftab.h"

class ISerializerStream;
class ZBaseGeom;
class ZPoolAllocRefTab;
struct ZRoomViewEntry;
struct ZExitViewEntry;
struct ZGeomViewEntry;

struct ZTempRoom {
    ZTempRoom() {
        m_pRoomViewEntry = 0;
        m_pFirstExit = 0;
        m_pFirstGeom = 0;
        m_lNrExits = 0;
        m_bIsInside = false;
    }

    ZRoomViewEntry *m_pRoomViewEntry;  // 0x00
    ZExitViewEntry *m_pFirstExit;      // 0x04
    ZGeomViewEntry *m_pFirstGeom;      // 0x08
    uint32 m_lNrExits;                 // 0x0c
    bool m_bIsInside;                  // 0x10

    void AddGeom(ZGeomViewEntry *pGeomViewEntry);
};

typedef char check_ztemproom_size[(sizeof(void *) != 4 || (sizeof(ZTempRoom) == 0x14)) ? 1 : -1];
struct ZNeighborRoom {
    ZROOM *m_pNeighbor;               // 0x0
    uint32 m_lNrGeomsInExit;          // 0x4
    REF *m_pGeomsInExit;              // 0x8
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zneighborroom_size[(sizeof(ZNeighborRoom) == 0xc) ? 1 : -1];
#else
struct SNeighborRoomFileRecord {
    endian_uint32 lNeighbor;
    endian_uint32 lNrGeomsInExit;
    endian_uint32 lGeomsInExit;
};

struct SExitFileRecord {
    V3 p1;
    V3 p2;
    V3 p3;
    V3 p4;
    endian_uint32 lNeighbor;
    uint16 lNeighborExitIndex;
    uint8 lControl;
    uint8 lType;
};
#endif

struct ZROOMLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

enum ENoiseLevel {
    eSuperQuiet = 0,
    eQuiet = 1,
    eNormal = 2,
    eNoisy = 3,
    eVeryNoisy = 4,
    eNoEvents = 5
};

enum ELocation {
    eUNDEFINED = 0,
    eOUTSIDE = 1,
    eINSIDE = 2,
    eBOTH = 3
};

enum ELightState {
    eOff = 0,
    eOn = 1,
    eBroken = 2
};

// Bits of ZROOM::m_lRoomControl. SetNotInRoomTree and SetDisableAudiEvt pass
// these to SetRoomControl.
enum ERoomControl {
    ROOMCONTROL_NotInRoomTree = 0x4,
    ROOMCONTROL_DisableAudioEvents = 0x8
};

void vcross(float *vres, const float *v0, const float *v1);
float vnorm(float *v0);
void vmax(float *vres, const float *v0);
void vmin(float *vres, const float *v0);
void vpul(float *vres, const float *v0, const float *v1, const float t);
bool rectBoxColi(const float *mMat1, const float *vPos1, const float *a, const float *mMat2,
    const float *vPos2, const float *b);
void createmat(float *m0, const float *v0, const float *up);

ZGEOM *RemapGeom(uint32 lGeomIndex, const uint32 *pRemaps, uint32 lNrPackedGeoms);

class ZGEOMCLASSINFO;
class ZROOM : public ZTreeGroup {
    friend struct ZROOMLayoutCheck;

public:
    ZROOM(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZROOM();
    ELocation GetLocationType() const { return m_eLocationState; }
    bool IsOutside() const { return GetLocationType() == eOUTSIDE; }
    virtual ZROOM *CalcBestRoom(REF rOldRoom, const float *m0, const float *p0, const float *s0);
    virtual bool AddDynamicGeomToRoom(ZBaseGeom *pBaseGeom);
    virtual void RemoveDynamicGeomFromRoom(ZBaseGeom *pBaseGeom);
    virtual void SetRoomControl(uint32 lAdd, uint32 lRemove);
    virtual uint32 RoomControl();
    virtual ZBaseGeom **GetDynamicLightsInRoom(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd);
    virtual ZBaseGeom **GetStaticPrimDrawGeomsListsRecur(ZBaseGeom **pDrawGeomsList,
        ZBaseGeom **pDrawGeomsListEnd);
    virtual ZBaseGeom **GetStaticCustomDrawGeomsListsRecur(ZBaseGeom **pDrawGeomsList,
        ZBaseGeom **pDrawGeomsListEnd);
    virtual ZBaseGeom **GetStaticLightsRecur(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd);
    virtual bool NotInRoomTree();
    struct ZExit {
        enum EExitControl {
            EXIT_CLOSED = 0x1,
            EXIT_CONNECTED = 0x2,
            EXIT_REMAPPED = 0x4
        };

        V3 p1;
        V3 p2;
        V3 p3;
        V3 p4;
        ZROOM *m_pNeighbor;
        uint16 m_lNeighborExitIndex;
        uint8 m_lControl;
        uint8 m_lType;

        bool IsDynamic() const { return m_lType != 0; }
        bool IsGateOpen() const { return (m_lControl & EXIT_CLOSED) == 0; }
    };

    ZExit *GetExit(uint16 lExitIndex) { return &m_pExits[lExitIndex]; }
    const ZExit *GetExit(uint16 lExitIndex) const { return &m_pExits[lExitIndex]; }

    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit2();
    bool PostLoad(ISerializerStream &stream);
    void SetStaticContainer(const bool &static_container);
    void GetNotInRoomTree(bool &p);
    void SetNotInRoomTree(const bool &p);
    void GetDisableAudiEvt(bool &p);
    void SetDisableAudiEvt(const bool &p);
    void SetFogColor(uint32 lFogColor);
    uintptr GetAudioFilter() const { return m_lAudioFilter; }
    void SetAttachedDrawBaseGeom(ZBaseGeom *pBaseGeom);
    void AttachGeom(ZBaseGeom *pBaseGeom, bool bCalcMinMax);
    void AttachGeom(ZGEOM *pZGeom, bool bCalcMinMax);
    void DetachGeom(ZBaseGeom *pBaseGeom, bool bDestroying);
    static void CalcExitNormal(const ZExit *pExit, float *n0);
    static void CalcBoundFromExit(const ZExit *pExit, float *m0, float *p0, float *s0);
    void CalcBoundFromExit(uint16 lExitIndex, float *m0, float *p0, float *s0) const;
    uint32 GetExitsIndicesInsideBox(uint16 *pExitIndices, uint32 lMaxNumExits, const float *m0,
        const float *p0, const float *s0) const;
    void AddActorAwareOfBrokenLight(REF rActor);
    bool GetIsActorAwareOfBrokenLight(REF rActor);
    void FreeGeomsLists();
    void FreeDynamicGeomList();
    void GetEnvironmentLight(REF &environment);
    void SetEnvironmentLight(const REF &environment);
    ZBaseGeom **GetDynamicDrawGeomsLists(ZBaseGeom **pDrawGeomsList,
        ZBaseGeom **pDrawGeomsListEnd) const;
    void LoadSave(ISerializerStream &stream, const bool saving);
    void CopyData(const ZGEOM *Source);
    void ClassInit();
    void PostClassInit2();
    void GetExitsOffset(int &ExitsOffset);
    void SetExitsOffset(const int &ExitsOffset);
    void GetNeighborsOffset(int &NeighborsOffset);
    void SetNeighborsOffset(const int &NeighborsOffset);
    void RemapRefs(uint32 *pRemaps, uint32 lNrPackedGeoms);
#if !defined(OPENBLOOD_TARGET_PS2)
    void WidenFileRecords();
#endif
    void CalcRoomCenSizeRecur();

    static V3 DefaultWind;
#if defined(OPENBLOOD_TARGET_PS2)
    static char s_DynamicGeomsBuffer[0x2000 * sizeof(uintptr)];
#else
    static char s_DynamicGeomsBuffer[0x2000 * sizeof(uintptr) * 4];
#endif
    static ZPoolAllocator s_DynamicGeomsAllocator;

    uint32 m_lNrExits;                // 0x6c
    ZExit *m_pExits;                  // 0x70
    REF m_rAttachedDrawBaseGeoms[2];  // 0x74
    REF m_rTriangleList;              // 0x7c
    ZNeighborRoom *m_pNeighborRooms;  // 0x80
    uint8 m_lNrNeighborRooms;         // 0x84
    unsigned char unknown_085[3];
    uint32 m_lRoomOccl;               // 0x88
    uint32 m_lFogColor;               // 0x8c
    bool m_bIsOnDrawStack;            // 0x90
    unsigned char unknown_091[3];
    ZTempRoom *m_pTempRoom;           // 0x94
    uint32 m_lCacheIndex;             // 0x98
    int32 m_lSoundGraphId;            // 0x9c
    AUDIOREF m_dwRoomRef;             // 0xa0
    uintptr m_lAudioFilter;           // 0xa4
    uint32 m_iLastVisibleFrameCount;  // 0xa8
    uint32 m_iLightState;             // 0xac
    REFTAB m_LightSwitches;           // 0xb0
    REFTAB m_FurnitureList;           // 0xcc
    REFTAB *m_pActorsAwareOfBrokenLight;  // 0xe8
    ZPoolAllocRefTab *m_pDynamicGeoms;    // 0xec
    uint32 m_lRoomControl;            // 0xf0
    ZBaseGeom *m_pEnvironment;        // 0xf4
    uintptr m_lStaticGeomsCustomDrawList; // 0xf8
    uintptr m_lStaticGeomsPrimDrawList;   // 0xfc
    uintptr m_lDynamicGeomsDrawList;  // 0x100
    uint32 m_lMusicId;                // 0x104
    V3 m_vGeometryCen;                // 0x108
    V3 m_vGeometrySize;               // 0x114
    ENoiseLevel m_eNoiseLevel;        // 0x120
    ELocation m_eLocationState;       // 0x124
    ZRawData m_StaticShadowSampleData; // 0x128
    V3 m_vWind;                       // 0x130
};

typedef char check_zroom_exit_size[(sizeof(void *) != 4 || (sizeof(ZROOM::ZExit) == 0x38)) ? 1 : -1];
typedef char check_zroom_size[(sizeof(void *) != 4 || (sizeof(ZROOM) == 0x13c)) ? 1 : -1];
typedef char check_zroom_align[(sizeof(void *) != 4 || (__alignof__(ZROOM) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
struct ZROOMLayoutCheck {
    typedef char check_zroom_groupcon_offset[((unsigned int)&(((ZROOM *)0)->m_lGroupCon) == 0x28) ? 1 : -1];
    typedef char check_zroom_roomcontrol_offset[((unsigned int)&(((ZROOM *)0)->m_lRoomControl) == 0xf0) ? 1 : -1];
    typedef char check_zroom_environment_offset[((unsigned int)&(((ZROOM *)0)->m_pEnvironment) == 0xf4) ? 1 : -1];
    typedef char check_zroom_wind_offset[((unsigned int)&(((ZROOM *)0)->m_vWind) == 0x130) ? 1 : -1];
};
#endif

// ZBackdrop adds a stack array of up to 64 groups behind the ZROOM members.
class ZBackdrop : public ZROOM {
public:
    ZBackdrop(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBackdrop();
    virtual void ClassInit();
    virtual void SetStaticContainer(const bool &static_container);
    virtual void SetDynamicContainer(const bool &static_container);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetGeomList(REFTAB32 &geom_list);
    void SetGeomList(const REFTAB32 &geom_list);

    ZStackArray<64, ZGROUP *> m_Groups;  // 0x13c
};

typedef char check_zbackdrop_size[(sizeof(void *) != 4 || (sizeof(ZBackdrop) == 0x240)) ? 1 : -1];

#endif
