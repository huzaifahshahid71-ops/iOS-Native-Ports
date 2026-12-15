#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_RAGDOLL_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_RAGDOLL_H

#include "engine/drawing/zbonemodifybase.h"
#include "openblood/engine_types.h"
#include "engine/fysix/particle.h"

class CRagdoll2;
class ISerializerStream;
class ZLNKOBJ;
struct SPartColi {
    bool bCollision;  // 0x00
    bool bImpact;     // 0x01
    REF rGeom;        // 0x04
    V3 vel;           // 0x08
};

struct SRagdollCollisionInfo {
    SRagdollCollisionInfo() {
        bCollision = false;
        bInWater = false;
        rWaterBox = 0;
        bWaterImpact = false;
        nCollides = 0;
        SPartColi *pPartColi = sPartColi;
        int remaining = 5;
        do {
            pPartColi->bCollision = false;
            pPartColi->bImpact = false;
            pPartColi->rGeom = 0;
            pPartColi++;
        } while (--remaining != -1);
    }

    bool bCollision;          // 0x00
    bool bInWater;            // 0x01
    REF rWaterBox;            // 0x04
    bool bWaterImpact;        // 0x08
    uint16 nCollides;         // 0x0a
    SPartColi sPartColi[6];   // 0x0c
};

struct ParticleProperty {
    int32 timeout;   // 0x00
    bool fixed;      // 0x04
    V3 fixed_pos;    // 0x08
};

class CRagdoll2 {
public:
    CRagdoll2(bool bDragdoll = false);
    virtual ~CRagdoll2();

    bool Init(const ZLNKOBJ *pLnkObj, const ZBone *pGlobalBones, int m_lNumBones);
    void HandleCalcMatsMsg(ZBone *pGlobalBones, bool doLocal, int m_lNumBones);
    bool IsMoving() const;
    void Deactivate() { m_bActive = false; }
    bool IsActive() const { return m_bActive; }
    ZLNKOBJ *GetLinkObj() { return const_cast<ZLNKOBJ *>(m_pLnkObj); }
    bool IsDragdoll() const { return m_bDragdoll; }
    const SRagdollCollisionInfo &GetCollisionInfo() const { return m_ColiInfo; }
    bool Move(float *mGroundOffset, float *vGroundOffset, float fTimeStep);
    void Activate(const ZBone *bones, bool bFromAnim);
    void EnableTimeOut(bool bTimeOutEnabled);
    void SetDamping(float fDamping);
    void Hit(const float *p0, const float *vDir, const float fForce);
    bool FixParticle(int32 lParticle, const float *vPos);
    void UnfixParticle(int32 lParticle);
    void GetParticlePos(float *vPos, int32 lParticle) const;
    void GetParticleVel(float *vVel, int32 lParticle) const;
    void ReinitializeSpecialConstraint(int32 lConstraint, int32 lParticle1, int32 lParticle2, float fDist);
    void PrimChanged(uint32 lNewPrim);
    void LoadSave(ISerializerStream &stream, const bool isSaving);

private:
    void CreateParticles();
    void End();
    void ComputeParticlePositions(int m_lNumBones, const ZBone *bones);
    void ComputeParticlePositionsSub(const ZBone *bones, bool bInMotion);
    bool Setup(const ZLNKOBJ *pLnkObj);
    void CalcGroundOffset(float *mGroundOffset, float *vGroundOffset);
    void GetLocalPelvis(float *vBackward, float *vPelvis);
    bool GetLinkMatPos_global(long int lLinkNum, float *m0, float *p0, float *c0, float *s0, const ZBone *bones) const;
    void SetLinkMatPosByIx(int32 lLinkNr, float *m0, float *p0, ZBone *pGlobalBones) const;
    void LinkMats(int ix, ZBone *pGlobalBones) const;
    void CopyBone(int ix1, int ix2, ZBone *pGlobalBones) const;
    void InitIndices();
    uint16 GetBoneIndex(uint8 lBoneId) const;

    ParticleProperty m_aParticleProperty[16];  // 0x004
    uint16 m_nFixedPars;                       // 0x144
    unsigned char unknown_146[2];
    ConstrainedParticleSystem *m_pParticles;   // 0x148
    SRagdollCollisionInfo m_ColiInfo;          // 0x14c
    uint16 m_nPelvisIx;                        // 0x1d0
    uint16 m_nSpineIx;                         // 0x1d2
    uint16 m_nSpine1Ix;                        // 0x1d4
    uint16 m_nNeckIx;                          // 0x1d6
    uint16 m_nHeadIx;                          // 0x1d8
    uint16 m_nLClavicleIx;                     // 0x1da
    uint16 m_nLUpperArmIx;                     // 0x1dc
    uint16 m_nLLowerArmIx;                     // 0x1de
    uint16 m_nLHandIx;                         // 0x1e0
    uint16 m_nRClavicleIx;                     // 0x1e2
    uint16 m_nRUpperArmIx;                     // 0x1e4
    uint16 m_nRLowerArmIx;                     // 0x1e6
    uint16 m_nRHandIx;                         // 0x1e8
    uint16 m_nLThighIx;                        // 0x1ea
    uint16 m_nLCalfIx;                         // 0x1ec
    uint16 m_nLFootIx;                         // 0x1ee
    uint16 m_nRThighIx;                        // 0x1f0
    uint16 m_nRCalfIx;                         // 0x1f2
    uint16 m_nRFootIx;                         // 0x1f4
    uint16 m_nLForeTwistIx;                    // 0x1f6
    uint16 m_nRForeTwistIx;                    // 0x1f8
    unsigned char unknown_1fa[2];
    V3 m_vGroundToPelvis;                      // 0x1fc
    V3 m_vOldPos;                              // 0x208
    float m_fLastDeltaTime;                    // 0x214
    bool m_bTimeOutEnabled;                    // 0x218
    bool m_bActive;                            // 0x219
    bool m_bDragdoll;                          // 0x21a
    unsigned char unknown_21b;
    int32 m_nTimeOut;                          // 0x21c
    float m_fThreshold;                        // 0x220
    float m_fWeightedSpeed;                    // 0x224
    int32 m_nNoMove;                           // 0x228
    TIMETYPE m_fStartTime;                     // 0x22c
    const ZBone *m_pJesusLocalBones;           // 0x230
    const ZLNKOBJ *m_pLnkObj;                  // 0x234
};

typedef char check_zbone_size[(sizeof(void *) != 4 || (sizeof(ZBone) == 0x30)) ? 1 : -1];
typedef char check_crag2_size[(sizeof(void *) != 4 || (sizeof(CRagdoll2) == 0x238)) ? 1 : -1];
typedef char check_ragdollcoli_size[(sizeof(void *) != 4 || (sizeof(SRagdollCollisionInfo) == 0x84)) ? 1 : -1];

class ZRagdollContainer {
private:
    CRagdoll2 *m_pRagdolls;      // 0x0
    CRagdoll2 *m_pDragRagdoll;   // 0x4
    bool *m_pUsed;               // 0x8

public:
    ZRagdollContainer();
    ~ZRagdollContainer();
    CRagdoll2 *GetRagdoll(bool bDrag);
    void DeactivateRagdoll(CRagdoll2 *pRagdoll);
    bool DeactivateDragdoll();
    int NumberOfAvailableRagdolls() const;
    int MaxNumberOfRagdolls() const;
    bool IsDragdollAvailable() const;
    int GetTimeOutValue() const;
    float GetFlymoValue() const;
    float GetForceMultValue() const;
    float GetNailGunValue() const;

    friend struct ZRagdollContainerLayoutCheck;
};

// Global nail-gun damage scale, shared by every ragdoll container.
extern float g_fNailGun;
extern int g_lMaxRagdolls;

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZRagdollContainerLayoutCheck {
#if defined(OPENBLOOD_TARGET_PS2)
    typedef char check_zragdollcontainer_ragdolls_offset[(OPENBLOOD_MEMBER_OFFSET(ZRagdollContainer, m_pRagdolls) == 0x0) ? 1 : -1];
    typedef char check_zragdollcontainer_drag_offset[(OPENBLOOD_MEMBER_OFFSET(ZRagdollContainer, m_pDragRagdoll) == 0x4) ? 1 : -1];
    typedef char check_zragdollcontainer_used_offset[(OPENBLOOD_MEMBER_OFFSET(ZRagdollContainer, m_pUsed) == 0x8) ? 1 : -1];
#endif
};
#undef OPENBLOOD_MEMBER_OFFSET

typedef char check_zragdollcontainer_size[(sizeof(void *) != 4 || (sizeof(ZRagdollContainer) == 0xc)) ? 1 : -1];
typedef char check_zragdollcontainer_align[(sizeof(void *) != 4 || (__alignof__(ZRagdollContainer) == 4)) ? 1 : -1];

#endif
