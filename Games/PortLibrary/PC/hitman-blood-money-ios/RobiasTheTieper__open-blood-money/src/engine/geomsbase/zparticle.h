#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLE_H

#include "openblood/engine_types.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZDrawBuffer;
class ZCameraSpace;
class ZROOM;

typedef float V4[4];

class ZParticleTemplate : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZParticleTemplate(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZParticleTemplate();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual ZGEOM *DuplicateInit(ZGROUP *DestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive);
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    static REF FindTemplate(const char *templateName);
    void GetController(REF *prController, uint32 *pTableIndex);
    void CreateColorTable();
    uint32 ParticlePrim() { return m_lPrimsTable; }
    uint32 ControllerIndex() const { return m_lControllerIndex; }
    float GetMaxAge() const { return m_fMaxAge; }
    REF GetNextTemplate() const { return m_rNextTemplate; }
    const V3 &GetGravity() const { return m_vGravity; }
    const V3 &GetScaledGravity() const { return m_vScaledGravity; }
    float GetFriction() const { return m_fFriction; }
    float GetAgeVariation() const { return m_fAgeVariation; }
    const uint32 *GetEffectColorTable() const { return m_pColorTable; }
    float GetScale() const { return m_fScale; }
    float GetScaleVariation() const { return m_fScaleVariation; }
    float GetScaleVel() const { return m_fScaleVel; }
    float GetScaleAcc() const { return m_fScaleAcc; }
    float GetAngleSpeed() const { return m_fAngleSpeed; }
    float GetAngleSpeedVel() const { return m_fAngleSpeedVel; }
    float GetAngleSpeedAcc() const { return m_fAngleSpeedAcc; }
    bool GetRandomStartAngle() const { return m_bRandomStartAngle; }
    bool GetAlignWithEmitterDir() const { return m_bAlignWithEmitterDir; }
    bool GetAlignWithParticleDir() const { return m_bAlignWithParticleDir; }
    float GetAngleStart() const { return m_fAngleStart; }
    float GetMotionStretch() const { return m_fMotionStretch; }
    const V3 &GetWindSpeed() const { return m_vWindSpeed; }
    float GetWindForce() const { return m_fWindForce; }
    float GetCollisionRate() const { return m_fCollisionRate; }
    float GetRestitutionFactor() const { return m_fRestitutionFactor; }
    int32 GetColorRepeat() const { return m_lColorRepeat; }
    float GetChanceTransfer() const { return m_fChanceTransfer; }
    const float *GetColorKeys() const { return m_vColorKeys[0]; }
    bool GetFake3dRotation() const { return m_bFake3dRotation; }
    bool GetRandomTrajectoryEnvelope() const { return m_bRandomTrajectoryEnvelope; }
    bool GetRandomRotationDir() const { return m_bRandomRotationDir; }
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    V3 m_vGravity;                      // 0x10
    float m_fFriction;                  // 0x1c
    float m_fMaxAge;                    // 0x20
    float m_fAgeVariation;              // 0x24
    float m_fScale;                     // 0x28
    float m_fScaleVariation;            // 0x2c
    float m_fScaleVel;                  // 0x30
    float m_fScaleAcc;                  // 0x34
    float m_fAngleSpeed;                // 0x38
    float m_fAngleSpeedVel;             // 0x3c
    float m_fAngleSpeedAcc;             // 0x40
    bool m_bRandomStartAngle;           // 0x44
    bool m_bAlignWithEmitterDir;        // 0x45
    bool m_bAlignWithParticleDir;       // 0x46
    float m_fAngleStart;                // 0x48
    float m_fMotionStretch;             // 0x4c
    V3 m_vWindSpeed;                    // 0x50
    float m_fWindForce;                 // 0x5c
    float m_fCollisionRate;             // 0x60
    float m_fRestitutionFactor;         // 0x64
    int32 m_lColorRepeat;               // 0x68
    bool m_bFake3dRotation;             // 0x6c
    bool m_bRandomTrajectoryEnvelope;   // 0x6d
    bool m_bRandomRotationDir;          // 0x6e
    REF m_rNextTemplate;                // 0x70
    uint32 m_lPrimsTable;               // 0x74
    ZRTString m_pszFileName;            // 0x78
    ZRTString m_szNextTemplateName;     // 0x7c
    float m_fChanceTransfer;            // 0x80
    float m_vColorKeys[8][4];           // 0x84
    uint32 *m_pColorTable;              // 0x104
    V3 m_vScaledGravity;                // 0x108
    uint32 m_lControllerIndex;          // 0x114
};

typedef char check_zparticletemplate_size[(sizeof(void *) != 4 || (sizeof(ZParticleTemplate) == 0x118)) ? 1 : -1];

// A particle block's internal layout is not recovered. The fixed allocator
// stores 64 blocks of 0xb58 bytes followed by its free-element table.
struct SSpriteArrayElementParticle {
    float vC1[3];                       // 0x00
    float vC2[3];                       // 0x0c
    float fStartTime;                   // 0x18
    float fEndTime;                     // 0x1c
    float fStartAngle;                  // 0x20
    float fStartScale;                  // 0x24
    uint8 u8Flags;                      // 0x28
    uint8 u8Phase;                      // 0x29
    uint8 u8Extra1;                     // 0x2a
    uint8 u8Extra2;                     // 0x2b
};

enum {
    PARTICLE_FAKE3DROTATION = 0x02,
    PARTICLE_RANDOMTRAJECTORYENVELOPE = 0x04
};

typedef char check_sspritearrayelementparticle_size[(sizeof(SSpriteArrayElementParticle) == 0x2c) ? 1 : -1];

// Per-block copy of the template values the sprite array needs at draw time.
struct SSpriteArrayParticle : SSpriteArray {
    float fMaxAge;                      // 0x0c
    float fScale;                       // 0x10
    float fScaleVel;                    // 0x14
    float fScaleAcc;                    // 0x18
    float fAngleSpeed;                  // 0x1c
    float fAngleSpeedVel;               // 0x20
    float fAngleSpeedAcc;               // 0x24
    float fFriction;                    // 0x28
    float fMotionStretch;               // 0x2c
    bool bAlignWithDir;                 // 0x30
    int32 lColorRepeat;                 // 0x34
    V3 vScaledGravity;                  // 0x38
    const uint32 *piUnusedColorTable;   // 0x44
    const float *pfColorTable;          // 0x48
};

typedef char check_sspritearrayparticle_size[(sizeof(void *) != 4 || (sizeof(SSpriteArrayParticle) == 0x4c)) ? 1 : -1];

struct SParticleBlock {
    uint32 lNext;                                    // 0x000
    uint32 lCount;                                   // 0x004
    float fNextCheckTime;                            // 0x008
    SSpriteArrayElementParticle SpriteElements[64];  // 0x00c
    SSpriteArrayParticle SpriteArray;                // 0xb0c
};

typedef char check_sparticleblock_size[(sizeof(void *) != 4 || (sizeof(SParticleBlock) == 0xb58)) ? 1 : -1];

struct SParticleBlockPool {
    uint32 FreeCount() const {
        return m_lFreeElementCount;
    }

    SParticleBlock *Alloc() {
        m_lFreeElementCount--;
        return &m_Elements[m_iFreeElementsOffset[m_lFreeElementCount]];
    }

    void Free(const SParticleBlock *pElement) {
        m_iFreeElementsOffset[m_lFreeElementCount++] = pElement - m_Elements;
    }

    uint32 Index(const SParticleBlock *pElement) const {
        return pElement + 1 - m_Elements;
    }

    SParticleBlock *Element(uint32 lIndex) {
        if (lIndex == 0)
            return 0;
        return &m_Elements[lIndex - 1];
    }

    SParticleBlock m_Elements[64];
    uint32 m_iFreeElementsOffset[64];
    uint32 m_lFreeElementCount;
};

typedef char check_sparticleblockpool_size[(sizeof(void *) != 4 || (sizeof(SParticleBlockPool) == 0x2d704)) ? 1 : -1];

struct SParticleManager {
    REF rParticleTemplate;
    uint32 lBlocks;
};

struct SAttachedParticleRoom {
    REF refRoom;
    ZROOM *pRoom;
    int iRefCount;
};

enum {
    PARTICLE_CREATE_MESSAGE_MAGIC = 0x12345678
};

extern int g_lDisableParticles;

struct SParticleCreateMessage {
    uint32 m_lMagic;                    // PARTICLE_CREATE_MESSAGE_MAGIC
    uint32 m_lParticleTemplateIndex;
    V3 m_vPos;
};

class ZParticleController : public ZSTDOBJ {
public:
    ZParticleController(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZParticleController();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantDrawBufferControl();
    virtual void DrawUpdate();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual uint32 RegisterParticleTemplate(REF rParticleTemplate);
    virtual void CreateParticle(uint32 lTableIndex, const float *vPos, const float *vSpeed, const TIMETYPE fStartTime);
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;

private:
    SParticleManager m_ParticleManager[196];      // 0x010
    SParticleBlockPool *m_pParticleBlocks;        // 0x630
    SAttachedParticleRoom m_pAttachedRooms[3];    // 0x634
    ZMSG m_msgActivate;                           // 0x658
    uint32 m_lMemoryUsage;                        // 0x65c
};

typedef char check_zparticlecontroller_size[(sizeof(void *) != 4 || (sizeof(ZParticleController) == 0x660)) ? 1 : -1];

#endif
