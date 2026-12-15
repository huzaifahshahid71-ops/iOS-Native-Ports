#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD_ZCOLLISIONBOXOLD_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD_ZCOLLISIONBOXOLD_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmath.h"

class ZBaseGeom;
struct ZRawStrip;

// Eight-byte strip hit-cache identifier. STABS describes it as a union of one
// 64-bit id and its two 32-bit halves, with the halves observed through the
// low/high aliases. ZRawStrip stores one at 0x08.
struct STempStripsUniqueId {
    union {
        struct {
            endian_uint32 lIdLo;
            endian_uint32 lIdHi;
        };
        struct {
            uint16 lEntryCount;
            uint8 lEntryOffset;
            uint8 lChunkAndWinding;
        };
        unsigned long long lId;
    };
};

// One contact between a moving sphere and a collision primitive, 0x50 bytes
// as recorded in STABS (the strip id is 8-byte aligned).
struct ZActiveImpactPrim {
    uint32 m_lType;                     // 0x00
    uint32 m_lImpactTriangleNr;         // 0x04
    V3 m_vCorner1;                      // 0x08
    V3 m_vCorner2;                      // 0x14
    V3 m_vCorner3;                      // 0x20
    V3 m_vNormal;                       // 0x2c
    ZBaseGeom *m_pBaseGeom;             // 0x38
    STempStripsUniqueId m_StripId;      // 0x40
    bool m_bInvalid;                    // 0x48
    bool m_bNoEnter;                    // 0x49
    bool _pad[2];                       // 0x4a
};

struct ZSphereImpact {
    uint32 m_lNrActiveImpacts;          // 0x00
    uint32 m_lNrFramesOffGround;        // 0x04
    STempStripsUniqueId m_StripId;      // 0x08
    ZActiveImpactPrim m_ActiveImpacts[4]; // 0x10
    int32 m_iGroundMaterial;            // 0x150
    bool m_bLocal;                      // 0x154
    bool m_bGroundContact;              // 0x155
    bool _pad[2];                       // 0x156
};

struct SLineImpact {
    float fPercent;                     // 0x00
    V3 vPosition;                       // 0x04
    ZBaseGeom *pBaseGeom;               // 0x10
};

struct SExtendedImpactInfo : SLineImpact {
    V3 vP1;                             // 0x14
    V3 vP2;                             // 0x20
    V3 vP3;                             // 0x2c
    int32 lTriangleNr;                  // 0x38
    uint32 m_BoneId;                    // 0x3c
    STempStripsUniqueId m_HitCache;     // 0x40
    uint32 m_iColiMaterialDescId;       // 0x48

    void Reset() {
        fPercent = 1.0f;
        m_HitCache.lIdHi = 0;
        m_HitCache.lIdLo = 0;
        m_iColiMaterialDescId = 0;
    }
};

// Accumulated result of one push-out pass: the best scaled distance found so
// far and the direction that produced it, 0x10 bytes as recorded in STABS.
struct SPushWork {
    float fScaledDist;                  // 0x00
    V3 vDir;                            // 0x04
};

void vaddscalar(float *vDest, const float *vBase, const float *vDirection, float fScalar);
void vaddscalar(float *vDest, const float *vDirection, float fScalar);

bool CheckCutInside1(const float *vertexptr, const float *pn, const float *cp);

class ZCollisionBase;

class ZCollisionBox {
    friend class ZCollisionBase;

public:
    ZCollisionBox();
    void SetMemBuffer(char *pMemBuffer, uint32 lMemBufferSize);
    void Lock();
    void Unlock();
    bool IsLocked() const { return m_bLocked; }
    uint32 StripCount() const { return m_lNrStrips; }
    ZBaseGeom *GetDynamicContactGeom(ZSphereImpact *pSphereImpact, const ZBaseGeom *pOldContact) const;
    void GetStrips(uint32 lColiMask);
    void RandomUnitVector(float *v) const;
    void GetRootVect(float *vVector) const;
    void GetRootVect(float *vVector, const float *vVectorSource) const;
    void GetLocalVect(float *vVector, const float *vVectorSource) const;
    void GetRootPoint(float *vPosition) const;
    void GetRootPoint(float *vPosition, const float *vPositionSource) const;
    void GetLocalPoint(float *vPosition) const;
    void GetLocalPoint(float *vPosition, const float *vPositionSource) const;
    void SetBox(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions);
    bool PushSphereOut(float *p0, float *s0) const;
    bool PushLocalSphereOut(float *p0, float *s0) const;
    bool PushSphereOutOfMesh(ZSphereImpact *pSphereImpact, float *vSpherePosition, const float *vSphereDimensions, SPushWork *pWork) const;
    bool CalcLineCollision(SExtendedImpactInfo *pImpact, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const;
    bool CalcLineCollisionLocal(SExtendedImpactInfo *pImpact, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const;
    bool CheckBoxCollision(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions) const;
    bool CheckSphereCollision(const float *mSphereMatrix, const float *vSpherePosition, const float *vSphereDimensions) const;
    bool CheckSphereCollisionLocal(const float *mSphereMatrix, const float *vSpherePosition, const float *vSphereDimensions) const;
    bool MovingSphereCollision(ZSphereImpact *pSphereImpact, const float *vFrom, float *vTo, const float *vDimensions, float *vSpeed) const;
    void CalcOutFromImpact(float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr) const;
    void CalcOutFromImpact(float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr1, uint32 lNr2) const;
    bool CheckSpeedAllowed(const float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr) const;
    void CalcAllowedOutSpeed(float *vSpeed, ZSphereImpact *pSphereImpact, uint32 lNr1, uint32 lNr2) const;
    void CalcSpeedAndActiveImpacts(float *vSpeed, const float *vPosition, const float *vSphereDimensions, ZSphereImpact *pSphereImpact) const;
    void CleanupActiveImpacts(const float *vPosition, const float *vDimensions, ZSphereImpact *pSphereImpact) const;
    bool PushSphereOutOfStrips(ZSphereImpact *pSphereImpact, float *vSpherePosition, const float *vSphereDimensions, SPushWork *pWork) const;
    void CalcImpactNormal(ZActiveImpactPrim *pActiveImpact, const float *vPosition, const float *vSphereDimensions) const;
    float DeltaTime() const;
    void OverrideFrameTime(TIMETYPE fFrameTime, float fDeltaFrameTime);
    void SetPushBox(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions);
    bool Solve3x3System(float *base2, float *target2_global, float *lincomb) const;
    uint32 PushSphereOutOfTriangle(ZSphereImpact *pSphereImpact, V3 *triverts, float *spherepos, float radius, SPushWork *pWork, uint32 lPrim, float fCutoff) const;
    uint32 CollideSphereAndTriangle(V3 *triverts, float *spherepos, float fRadius, float *vDir0, float &fScaledDist) const;
    uint32 DistPointLineVar2(const float *a1, const float *b1, const float *b2, float &t, float &fMinDist, float &fDist, float *vDir, uint32 lColiPoint1, uint32 lColiPoint2, uint32 lColiEdge) const;
    void AddActiveImpact(ZSphereImpact *pSphereImpact, ZRawStrip *pRawStrip, uint32 lColiType, uint32 lTriangleNr) const;

protected:
    REF m_rContactGeom;                 // 0x00
    uint32 m_lNrStrips;                 // 0x04
    char *m_pMemBuffer;                 // 0x08
    uint32 m_lMemBufferSize;            // 0x0c
    M33 m_mBoxMatrix;                   // 0x10
    V3 m_vBoxPosition;                  // 0x34
    V3 m_vBoxDimensions;                // 0x40
    TIMETYPE m_fFrameTime;              // 0x4c
    float m_fDeltaFrameTime;            // 0x50
    M33 m_mPushBoxMatrix;               // 0x54
    V3 m_vPushBoxPosition;              // 0x78
    V3 m_vPushBoxDimensions;            // 0x84
    bool m_bPushBoxEnabled;             // 0x90
    bool m_bLocked;                     // 0x91
};

typedef char check_zsphereimpact_size[(sizeof(ZSphereImpact) == 0x158) ? 1 : -1];
typedef char check_zactiveimpactprim_size[(sizeof(ZActiveImpactPrim) == 0x50) ? 1 : -1];
typedef char check_sextendedimpactinfo_size[(sizeof(void *) != 4 || (sizeof(SExtendedImpactInfo) == 0x50)) ? 1 : -1];
typedef char check_zcollisionbox_size[(sizeof(void *) != 4 || (sizeof(ZCollisionBox) == 0x94)) ? 1 : -1];

#endif
