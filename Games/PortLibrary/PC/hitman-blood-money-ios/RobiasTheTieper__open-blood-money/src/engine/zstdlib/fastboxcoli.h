#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FASTBOXCOLI_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FASTBOXCOLI_H

#include "openblood/engine_types.h"

struct REFTAB;
class ZBaseGeom;

// Triangle record the collision box collects. The layout is the one the
// engine/fysix/fysix_collision.h debug record gives (0x7c bytes); that header
// is outside this unit, so the record is declared here for AddFace.
struct SFastBoxColiTri {
    REF m_rGeom;                   // 0x00
    V3 m_vTriNorm;                 // 0x04
    M33 m_mTri;                    // 0x10
    V3 m_avVerts[3];               // 0x34
    V3 m_avEdgePerps[3];           // 0x58
};

typedef char check_fastboxcolitri_size[(sizeof(void *) != 4 || (sizeof(SFastBoxColiTri) == 0x7c)) ? 1 : -1];

// Axis-aligned collision box that collects the triangles of every geometry it
// touches. The layout is confirmed by the constructor at 0x00111de8 and by the
// fields SetBox, Update and GetFaces read: the face list pointer at 0x00, the
// "box set" flag at 0x04, the box centre, orientation and half size, then the
// extra space added to the size, the geometry collision mask and the two mode
// flags. m_lNrTrisInAll counts the faces collected by the last GetFaces pass.
class ZFastBoxColi {
public:
    ZFastBoxColi(float fExtraSpace, int32 lGeomConMask);
    ~ZFastBoxColi();

    void SetBox(const float (&vCen)[3], const float (&m)[9], const float (&vSize)[3], bool bRefresh);
    void Update();
    REFTAB *GetFacesPtr() const { return m_pFaceList; }
    void EnableExtendedMode(bool bEnable) { m_bExtendedMode = bEnable; }
    void IgnoreMovingObjects(bool bIgnore) { m_bIgnoreMovingObjects = bIgnore; }
    uint32 GetNumFaces() const { return m_lNrTrisInAll; }

protected:
    void GetFaces();
    void AddFace(const ZBaseGeom *pBaseGeom, const float *pVert0, const float *pVert1, const float *pVert2);

private:
    REFTAB *m_pFaceList;           // 0x00
    bool m_bBoxSet;                // 0x04
    V3 m_vCen;                     // 0x08
    M33 m_m;                       // 0x14
    V3 m_vSize;                    // 0x38
    float m_fExtraSpace;           // 0x44
    int32 m_lGeomConMask;          // 0x48
    bool m_bExtendedMode;          // 0x4c
    bool m_bIgnoreMovingObjects;   // 0x4d
    unsigned char unknown_04e[2];
    uint32 m_lNrTrisInAll;         // 0x50
};

float CalcDeterminant(const float *v1, const float *v2, const float *v3);
bool Invert3x3System(M33 &inv, const M33 &m);
bool TriangleAABBOverlap(float *pCenter, float *pSize, const float *mat,
    const float *v0, const float *v1, const float *v2);
bool TriangleAABBOverlap(float *pSize, float *v0, float *v1, float *v2);

typedef char check_fastboxcoli_size[(sizeof(void *) != 4 || (sizeof(ZFastBoxColi) == 0x54)) ? 1 : -1];
typedef char check_fastboxcoli_align[(sizeof(void *) != 4 || (__alignof__(ZFastBoxColi) == 4)) ? 1 : -1];

#endif
