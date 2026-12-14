#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZCAMERASPACE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZCAMERASPACE_H

// Layout recovered from HITMAN3.ELF debug types and confirmed by the original
// access offsets in this translation unit (IsMirror, operator=, GetViewport and
// GetLocalMatPos all address these fields at the offsets recorded below).
#include "openblood/engine_types.h"
#include "openblood/crt.h"

struct ZMatrix {
    float m0[3][3];
    V3 p0;
} __attribute__((aligned(16)));

typedef char check_zmatrix_size[(sizeof(ZMatrix) == 0x30) ? 1 : -1];
typedef char check_zmatrix_align[(__alignof__(ZMatrix) == 16) ? 1 : -1];
typedef char check_zmatrix_position_offset[(((char *)&((ZMatrix *)0)->p0 - (char *)0) == 0x24) ? 1 : -1];

typedef float ZClipPlane[4];

enum {
    CAMERA_CLIP_PLANE_CAPACITY = 12,
    CLIP_PLANE_COMPONENTS = sizeof(ZClipPlane) / sizeof(float),
    CLIP_PLANE_DISTANCE = CLIP_PLANE_COMPONENTS - 1,
    ACTIVE_CLIP_PLANE_COUNT = 0,
    ACTIVE_CLIP_PLANE_FIRST_INDEX = 1
};

enum ECameraClipPlane {
    CAMERA_CLIP_NEAR,
    CAMERA_CLIP_FAR,
    CAMERA_CLIP_RIGHT,
    CAMERA_CLIP_LEFT,
    CAMERA_CLIP_TOP,
    CAMERA_CLIP_BOTTOM,
    CAMERA_FIRST_SIDE_PLANE = CAMERA_CLIP_RIGHT,
    CAMERA_SIDE_PLANE_COUNT = CAMERA_CLIP_BOTTOM + 1 - CAMERA_FIRST_SIDE_PLANE
};

struct CCLIPPLANES {
    friend class ZCAMERA;

public:
    CCLIPPLANES();
    ~CCLIPPLANES();
    void Init();
    void Add(float *p0, uint32 lClipPlaneNr);
    uint32 GetClipPlanes(float *pClipPlanes) const;

private:
    uint32 m_lNrActiveClipPlanes;    // 0x00
    uint32 m_ActiveClipPlanes[CAMERA_CLIP_PLANE_CAPACITY + 1]; // 0x04
    union {
        float m_ClipPlanes[CAMERA_CLIP_PLANE_CAPACITY * CLIP_PLANE_COMPONENTS]; // 0x38
        ZClipPlane m_aClipPlanes[CAMERA_CLIP_PLANE_CAPACITY];
    };
};

typedef char check_cclipplanes_size[(sizeof(CCLIPPLANES) == 0xf8) ? 1 : -1];

class ZCAMERA;

struct ZCameraSpace {
    ZCameraSpace &operator=(const ZCAMERA *pCamera);
    ZMatrix m_CameraToRoot;          // 0x000
    union {
        float m_ClipPlanes[CAMERA_CLIP_PLANE_CAPACITY * CLIP_PLANE_COMPONENTS]; // 0x030
        ZClipPlane m_aClipPlanes[CAMERA_CLIP_PLANE_CAPACITY];
    };
    float m_fFogNear;                // 0x0f0
    float m_fFogFar;                 // 0x0f4
    uint32 m_lFogColor;              // 0x0f8
    float m_fNear;                   // 0x0fc
    float m_fFar;                    // 0x100
    float m_fFieldOfView;            // 0x104
    float m_fFieldOfViewFirstPerson; // 0x108
    float m_fPers;                   // 0x10c
    float m_fScaleX;                 // 0x110
    float m_fScaleY;                 // 0x114
    float m_fViewport[4];            // 0x118
    float m_fViewAspect;             // 0x128
    float m_vCameraStartPoint[3];    // 0x12c
    uint32 m_lNrClipPlanes;          // 0x138
    REF m_rTopNode;                  // 0x13c
    bool m_bIsOrthogonal;            // 0x140
    bool m_bIsMain;                  // 0x141
    bool m_bGatesEnabled;            // 0x142
    bool m_bGeomBoundsEnabled;       // 0x143

    void FlipXForMatrixAndPlanes();
    void Proj3D(float *vPosition3D, const float *v0) const;
    void Proj2D(float *v0, const float *vPosition3D) const;
    uint32 GetNrClipPlanes() const { return m_lNrClipPlanes; }
    const float *GetClipPlanes() const { return m_ClipPlanes; }
    float GetNear() const { return m_fNear; }
    float GetFar() const { return m_fFar; }
    float GetPers() const { return m_fPers; }
    float CalcFieldOfViewX() const { return tanf(m_fFieldOfView * 0.5f); }
    float GetScaleY() const { return m_fScaleY; }
    float GetFogNear() const { return m_fFogNear; }
    float GetFogFar() const { return m_fFogFar; }
    bool IsMain() const;
    bool IsMirror() const;
    void GetLocalMatPos(float *m0, float *v3Pos);
    void GetViewport(float *fViewport) const;
    void TransformInversMatPos(float *m0, float *p0) const;
} __attribute__((aligned(16)));

typedef char check_zcameraspace_size[(sizeof(ZCameraSpace) == 0x150) ? 1 : -1];
typedef char check_zcameraspace_align[(__alignof__(ZCameraSpace) == 16) ? 1 : -1];
typedef char check_zcameraspace_viewport_offset[(((char *)&((ZCameraSpace *)0)->m_fViewport - (char *)0) == 0x118) ? 1 : -1];

#endif
