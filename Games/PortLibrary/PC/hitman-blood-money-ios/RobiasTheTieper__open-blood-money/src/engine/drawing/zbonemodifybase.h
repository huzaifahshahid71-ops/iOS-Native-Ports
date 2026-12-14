#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZBONEMODIFYBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZBONEMODIFYBASE_H

#include "openblood/engine_types.h"
#include "engine/fysix/fysix_vector.h"

class ZBaseGeom;
class ZGEOM;
struct ZBone;
class ZLNKOBJ;
class CRagdoll2;
struct SRagdollCollisionInfo;
class ISerializerStream;
class ZDynamicsExtend;

typedef float Q4[4];

#include "engine/zstdlib/zstackarray.h"
#include "engine/system/scratchpad.h"

enum eBoneID {
    NA = 0,
    GROUND = 1,
    PELVIS = 2,
    SPINE = 3,
    SPINE_1 = 4,
    SPINE_2 = 5,
    NECK = 6,
    HEAD = 7,
    PONYTAIL = 8,
    LEFT_THIGH = 9,
    LEFT_CALF = 10,
    LEFT_FOOT = 11,
    LEFT_TOE = 12,
    RIGHT_THIGH = 13,
    RIGHT_CALF = 14,
    RIGHT_FOOT = 15,
    RIGHT_TOE = 16,
    LEFT_CLAVICLE = 17,
    LEFT_UPPER_ARM = 18,
    LEFT_FOREARM = 19,
    LEFT_HAND = 20,
    LEFT_FINGER_0 = 21,
    RIGHT_CLAVICLE = 22,
    RIGHT_UPPER_ARM = 23,
    RIGHT_FOREARM = 24,
    RIGHT_HAND = 25,
    RIGHT_FINGER_0 = 26,
    RIGHT_FINGER_0_1 = 27,
    RIGHT_FINGER_0_2 = 28,
    RIGHT_FINGER_0_3 = 29,
    RIGHT_FINGER_0_4 = 30,
    RIGHT_HAND_ATTACHER = 31,
    LEFT_HAND_ATTACHER = 32,
    FREE_ATTACHER = 33
};

struct SBoneDefinition {
    V3 Center;                                     // 0x00
    uint32 lPrevBoneNr;                            // 0x0c
    V3 Size;                                       // 0x10
    char Name[34];                                 // 0x1c
    uint8 Id;                                      // 0x3e
    uint8 BodyPart;                                // 0x3f
};

struct ZBone {
    M33 _Mat;                                      // 0x00
    V3 _Pos;                                       // 0x24
};

typedef char check_sbonedefinition_size[(sizeof(void *) != 4 || (sizeof(SBoneDefinition) == 0x40)) ? 1 : -1];
typedef char check_zbone_size[(sizeof(void *) != 4 || (sizeof(ZBone) == 0x30)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
enum EBoneShadowProjectScratchpad {
    SPR_BONE_SHADOW_PROJECT_PLANE = 0x70001480
};
#else
unsigned char *const SPR_BONE_SHADOW_PROJECT_PLANE = g_Scratchpad + 0x1480;
#endif

struct SBoneShadowProjectArgs {
    const uint8 *pBoundBoneIds;
    const uint8 *pBoneIdToIndexLookup;
    const SBoneDefinition *pBoneDefinitions;
    const ZBone *pBones;
    const float *mObjectToLight;
    const float *pObjectToLight;
};

struct ZDeltaBone {
    float m_OffsetQuat[4];                         // 0x00
    float m_OffsetPos[3];                          // 0x10

    void LoadSave(ISerializerStream &stream, bool saving);
};

typedef char check_zdeltabone_size[(sizeof(void *) != 4 || (sizeof(ZDeltaBone) == 0x1c)) ? 1 : -1];

class ZBoneModifyBase {
    friend struct ZGeomDrawEntry;
    friend class ZOldDrawPS2;
    friend class ZOldDrawSDL;
public:
    struct ZAttachGeom {
        REF m_rBaseGeom;
        uint32 m_lBoneId;
        M33 m_mOffset;
        V3 m_vOffset;
    };

    void SetAimBlendSpeed(float blendSpeed) { m_fAimBlendSpeed = blendSpeed; }
    float GetAimBlendSpeed() const { return m_fAimBlendSpeed; }
    void SetAimTarget(float fTimePrc, const float *p0) {
        m_fAimTimePrc = fTimePrc;
        vcopy(m_vAimTarget, p0);
    }
    void SetPassive(bool on) { m_bPassive = on; }
    bool IsPassive() const { return m_bPassive; }
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    ZBoneModifyBase(uint32 lNrBones);
    ~ZBoneModifyBase();
    bool HideBone(ZBaseGeom *pBaseGeom, uint8 lBoneId, bool bHide);
    bool AttachBaseGeomToBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId, const float *mOffset, const float *vOffset);
    void DetachBaseGeomFromBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId);
    uint32 GetAttachedBaseGeomBoneId(const ZBaseGeom *pBaseGeom);
    uint32 GetAttachedBaseGeomsNoGroupTraverse(ZBaseGeom **pBaseGeoms, ZLNKOBJ *pLnkObj);
    bool Update(ZLNKOBJ *pLnkObj, M33 &m0, V3 &p0);
    bool FindAttachedGeomMatPos(float *m0, float *p0, const ZBaseGeom *pBaseGeom, const ZLNKOBJ *pBoneOwner);
    bool ConnectPhysicsLinkage(const ZGEOM &rGeom);
    bool DisconnectPhysicsLinkage(const ZGEOM &rGeom);
    void UpdateConnectedPhysics(const ZBone *pBones) const;
    void SetDynamicsExtend(ZDynamicsExtend *pDynamicsExt, uint16 wBody) {
        m_pDynamicsExt = pDynamicsExt;
        m_wBody = wBody;
    }
    void GetBoneCenSize(float *vCenter, float *vSize, const ZLNKOBJ *pLnkObj, uint32 lBoneIndex) const;
    void GetBonesCenSize(float *vCenter, float *vSize, const ZLNKOBJ *pLnkObj) const;
    void GetBoneMatPos(float *m0, float *p0, uint32 lBoneId, const ZLNKOBJ *pLnkObj, ZBone *pBones) const;
    void CalcCenSize(const ZBone *pBone, const SBoneDefinition *pBoneDefinition);
    bool IsRagdoll() const;
    bool IsRagdollActive() const;
    const SRagdollCollisionInfo *GetCollisionInfo() const;
    void ForceRagdollDeactivation(ZLNKOBJ *pLnkObj);
    void PrimChanged(uint32 lNewPrim);
    bool DoAnimations() const;
    const ZBone *GetBones(const ZLNKOBJ *pLnkObj) const;
    void GetIKBone(const ZBone *pBones, const float *pConvBones, uint32 lBoneIndex, float *m0, float *p0) const;
    bool GetIKBoneMatPos(float *m0, float *p0, uint32 lBoneIndex, const ZLNKOBJ *pLnkObj, ZBone *pBones) const;
    void UpdateGlobalIK(ZBone *pBones, uint32 lPrim, ZLNKOBJ *pLnkObj);
    void UpdateConstraintBones(ZBone *pBones, uint32 lPrim, ZLNKOBJ *pLnkObj);
    bool InitRagdoll(const ZLNKOBJ *pLnkObj);
    bool ActivateRagdoll(ZLNKOBJ *pLnkObj, bool bActivate, bool bTimeOutEnabled, bool bDrag);
    void HitRagdoll(const float *p0, const float *vDir, const float fForce);
    int NumberOfAvailableRagdolls();
    bool IsRagdollMoving() const;
    bool IsDragdollAvailable() const;
    bool FixParticle(int32 lParticle, const float *vPos);
    void UnfixParticle(int32 lParticle);
    bool GetParticlePos(float *vPos, int32 lParticle) const;
    bool GetParticleVel(float *vVel, int32 lParticle) const;
    void ReinitializeSpecialConstraint(int32 lConstraint, int32 lParticle1, int32 lParticle2, float fDist);
    uint8 DecalLookup() const { return m_lDecalLookup; }
    uint32 NumActiveBones() const { return m_lNumActiveBones; }
    ZStackArray<4, uint32> &ConnectedPhysics() { return m_ConnectedPhysics; }
    uint32 GetHiddenBoneIds() const { return m_lHiddenBoneIds; }
    void SetNumActiveBones(uint32 lNrBones) { m_lNumActiveBones = lNrBones; }
    bool CalcShadowProjectPlane(const ZLNKOBJ *pLnkObj, float *vTans, const float *mObjectToLight, const float *pObjectToLight) const;
    bool CheckPointInside(const float *vPoint, const ZBone *pBone, const SBoneDefinition *pBoneDefinition) const;
    float HeadTimePrc() const { return m_fHeadTimePrc; }
    const V3 &Center() const { return m_vCenter; }
    const float &GetDistanceFromCamera() const { return m_fVisibleDistanceFromCamera; }
    uint8 GetShadowDrawLODMask() const {
        if (m_bIsPlayer) {
            return 1;
        }
        return 0x40;
    }
    void SetVisibleDistanceFromCamera(float fVisibleDistanceFromCamera) { m_fVisibleDistanceFromCamera = fVisibleDistanceFromCamera; }
    void SetGlobalBoneScale(float fScale) { m_fGlobalScale = fScale; }
    void SetHeadTimePrc(float fPrc) { m_fHeadTimePrc = fPrc; }
    void SetHeadTargetPos(const float *vTarget) { vcopy(m_vHeadTarget, vTarget); }

    bool m_bIsPlayer;                              // 0x000
protected:
    uint32 m_lHiddenBoneIds;                       // 0x004
    TIMETYPE m_fLastUpdateTime;                    // 0x008
    uint32 m_lLastUpdateFrameCount;                // 0x00c
    uint16 m_lNumActiveBones;                      // 0x010
    uint8 m_lDecalLookup;                          // 0x012
    bool m_bPassive;                               // 0x013
public:
    static void AnimDone();
    static void UpdateFirstPersonBones(int setFirstPerson);
    static int m_FirstPersonBonesSet;
    static V3 m_FirstPersonSpine[2];
    static Q4 m_FirstPersonSpineQuats[2];
    ZStackArray<12, ZAttachGeom> m_AttachedGeoms;  // 0x014
protected:
    float m_fHeadTimePrc;                          // 0x2b8
    V3 m_vHeadTarget;                              // 0x2bc
    V3 m_vRemHeadDirection;                        // 0x2c8
    float m_fAimTimePrc;                           // 0x2d4
    float m_fAimBlendSpeed;                        // 0x2d8
    V3 m_vAimTarget;                               // 0x2dc
    float m_fVisibleDistanceFromCamera;            // 0x2e8
    V3 m_vSize;                                    // 0x2ec
    V3 m_vCenter;                                  // 0x2f8
    float m_fGlobalScale;                          // 0x304
    CRagdoll2 *m_pRagdoll;                         // 0x308
    ZDynamicsExtend *m_pDynamicsExt;               // 0x30c
    uint16 m_wBody;                                // 0x310
    ZStackArray<4, uint32> m_ConnectedPhysics;     // 0x314
};

typedef char check_zbonemodifybase_size[(sizeof(void *) != 4 || (sizeof(ZBoneModifyBase) == 0x328)) ? 1 : -1];
typedef char check_zbonemodifybase_align[(sizeof(void *) != 4 || (__alignof__(ZBoneModifyBase) == 4)) ? 1 : -1];
typedef char check_zattachgeom_size[(sizeof(void *) != 4 || (sizeof(ZBoneModifyBase::ZAttachGeom) == 0x38)) ? 1 : -1];

#endif
