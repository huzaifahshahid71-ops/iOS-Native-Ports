#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_CLOTH_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_CLOTH_H

#include "openblood/engine_types.h"

class REFTAB32;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZCameraSpace;
class ZDrawBuffer;
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/system/scratchpad.h"

class ZGEOMCLASSINFO;
class ZBaseGeom;
class ISerializerStream;

float noise3d(float *pos);

class ZCloth;

struct ClothPositionPtr {
    float *m_pPositions;    // 0x0
    uint32 m_Prim;          // 0x4
    ZCloth *m_pOwner;       // 0x8
    float LastUsedTime;     // 0xc
};

#if !defined(OPENBLOOD_TARGET_PS2)
struct SClothPositionFileRecord {
    endian_uint32 m_lPositionsOffset;
    endian_uint32 m_Prim;
    endian_uint32 m_lOwner;
    float LastUsedTime;
};

typedef char check_clothpositionfilerecord_size[(sizeof(SClothPositionFileRecord) == 0x10) ? 1 : -1];
#endif

struct ClothConstraint {
    uint16 ix1;                     // 0x0 particle index
    uint16 ix2;                     // 0x2 particle index
    float m_fWeightedInvMassSum;    // 0x4
    float m_fSquare;                // 0x8 rest length squared
    float m_fDoubleSquare;          // 0xc
};

void generateLookupTables();

struct SColiPlane {
    M33 mat;   // 0x00
    V3 pos;    // 0x24
    V3 size;   // 0x30
};

struct SApplyWind {
    uint16 *pTriangles;             // 0x0
    float *pPositions;              // 0x4
    float *pParticlesInvMass;       // 0x8
};

#if defined(OPENBLOOD_TARGET_PS2)
enum EClothScratchpad {
    SPR_CLOTH_NORMALS = 0x70000000
};
#else
unsigned char *const SPR_CLOTH_NORMALS = g_Scratchpad;
#endif

class ZCloth : public ZSTDOBJ {
    friend struct cProperties;
public:
    void GetClothConstraints(uint32 &cloth);
    void GetCollisionPlanes(REFTAB32 &reftab);
    void GetAnchorBoxes(REFTAB32 &reftab);
    void SetClothConstraints(const uint32 &cloth);
    void SetCollisionPlanes(const REFTAB32 &reftab);
    void SetAnchorBoxes(const REFTAB32 &reftab);
    void DrawIt(const float *m0, const float *p0);
    float PerlinNoise(float *point);
    void HandleConstraint(ClothConstraint *pCur3, float *pPositions);
    void ApplyWind(float *pPositions, float fTimeStep);
    void ApplyGravity(float *pPositions, float *gravityVect, float *movementVect, float fTimeStep);
    void HandleObstacle(ZGEOM *pObstacle, float fRadius);
    void CollideWithTris(float *mMat, float *vPos, float fRadius);
    void CollidePlanes();
    void PrepareCloth(uint32 iClothNumber, float *gravityVect);
    enum ActorCollisionType {
        NONE = 0,
        HERO = 1,
        ALL = 2
    };

    enum WindType {
        NO = 0,
        STATIC = 1,
        PERLIN = 2,
        MOVEMENTBASED = 3
    };

    ZCloth(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZCloth();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual bool WantDrawBufferControl();
    virtual void DrawUpdate();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual void ClassInit();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void HandleTensions(float *pPositions);
    virtual void Initialize(bool PureStartup);

    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;

private:
    static ZMessageResolver m_msgChangeWindSpeed;
    static ZMessageResolver m_msgChangeElasticity;

protected:
    uint32 m_iIterations;               // 0x10
    uint32 m_iMaxNrVisible;             // 0x14
    ActorCollisionType m_iActorCollision; // 0x18
    WindType m_iUseWind;                // 0x1c
    V3 m_WindSpeed;                     // 0x20
    float m_fElasticity;                // 0x2c
    float m_fGravity;                   // 0x30
    float m_fDamping;                   // 0x34
    uint32 m_lNrClothPrims;             // 0x38
    uint32 m_lNrParticles;              // 0x3c
    uint32 m_lNrConstraints;            // 0x40
    ClothConstraint *m_pConstraints;    // 0x44
    uint16 *m_pCopyList;                // 0x48
    uint32 m_lCopyListLen;              // 0x4c
    float *m_pParticles;                // 0x50
    ClothPositionPtr *m_ppPositions;    // 0x54
    ClothPositionPtr *m_pCurClothPositionPtr; // 0x58
    float *m_pParticlesMass;            // 0x5c
    float *m_pParticlesInvMass;         // 0x60
    uint32 *m_pPrimIndex;               // 0x64
    uint32 m_lNrTriangles;              // 0x68
    uint16 *m_pTriangles;               // 0x6c
    uint32 m_lnrBoxes;                  // 0x70
    ZGEOM **m_pBoxes;                   // 0x74
    REF m_rHero;                        // 0x78
    ZGEOM *m_pHero;                     // 0x7c
    float *m_pGroupActiveTime;          // 0x80
    uint32 m_iOrgPrim;                  // 0x84
    uint32 m_lNrCollisionPlanes;        // 0x88
    uint32 m_lNrCollisionPlanesInAll;   // 0x8c
    ZBaseGeom **m_pCollisionPlanes;     // 0x90
    SColiPlane *m_pCollisionPlanes2;    // 0x94
    V3 m_OldPosition;                   // 0x98
    float m_fSyncTimeStep;              // 0xa4
    uint8 *m_pDataBlockPtr;             // 0xa8
};

class ZTie : public ZCloth {
    friend struct cProperties;
public:
    ZTie(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZTie();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantViewPrimHideUnhideRequest() const;
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual bool WantViewPrimHideMirrors(uint8 lLODControl) const;
    void HideTie(bool bHide);
    void HideTieInMirror(bool bHide);

    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;

private:
    bool m_bHidden;          // 0xac
    bool m_bHiddenInMirror;  // 0xad
};

typedef char check_zcloth_size[(sizeof(void *) != 4 || (sizeof(ZCloth) == 0xac)) ? 1 : -1];
typedef char check_ztie_size[(sizeof(void *) != 4 || (sizeof(ZTie) == 0xb0)) ? 1 : -1];

#endif
